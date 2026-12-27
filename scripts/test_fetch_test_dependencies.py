"""Check verified test-dependency downloads without making network requests."""

from contextlib import ExitStack, redirect_stdout
import errno
import hashlib
from http.client import IncompleteRead
import importlib.util
import io
from pathlib import Path
import socket
import ssl
import sys
import tempfile
import unittest
from unittest.mock import MagicMock, call, patch
from urllib.error import HTTPError, URLError


ROOT = Path(__file__).resolve().parents[1]


def load_script(name):
    """Load a fetch script without invoking its command-line entry point."""
    spec = importlib.util.spec_from_file_location(name, ROOT / "scripts" / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    with patch.object(sys, "path", [str(ROOT / "scripts"), *sys.path]):
        spec.loader.exec_module(module)
    return module


class FetchTests(unittest.TestCase):
    """Exercise the cache and verification contracts of both dependency fetchers."""

    def setUp(self):
        """Keep all scratch files in the current checkout."""
        scratch = ROOT / "dev-temp"
        scratch.mkdir(exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(dir=scratch, prefix="fetch-tests-")
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name)

    def run_case(self, kind, initial, response, fails=False, *, failures=()):
        payload = b"verified test dependency\x00\xff"
        digest = hashlib.sha256(payload).hexdigest()
        name = "eng.traineddata" if kind == "tessdata" else "fixture.otf"
        destination = Path(tempfile.mkdtemp(dir=self.directory))
        target = destination / name
        if initial is not None:
            target.write_bytes(initial)
        with ExitStack() as stack:
            network = stack.enter_context(patch("urllib.request.urlopen"))
            sleep = stack.enter_context(patch("time.sleep"))
            module = load_script(f"fetch-test-{kind}")
            if kind == "font":
                stack.enter_context(patch.object(module, "FILES", (("fixture.otf", name, digest),)))
                expected_url = (
                    "https://raw.githubusercontent.com/notofonts/noto-cjk/"
                    "523d033d6cb47f4a80c58a35753646f5c3608a78/fixture.otf"
                )
            else:
                stack.enter_context(patch.object(module, "SHA256", digest))
                expected_url = (
                    "https://raw.githubusercontent.com/tesseract-ocr/tessdata_best/"
                    "e12c65a915945e4c28e237a9b52bc4a8f39a0cec/eng.traineddata"
                )
            if not isinstance(response, Exception):
                response = io.BytesIO(payload if response is None else response)
            network.side_effect = [*failures, response]
            output = stack.enter_context(redirect_stdout(io.StringIO()))
            if fails:
                expected_error = type(response) if isinstance(response, Exception) else ValueError
                with self.assertRaises(expected_error):
                    module.fetch(destination)
            else:
                module.fetch(destination)
                self.assertEqual(output.getvalue().strip(), str(target))
            if initial == payload:
                network.assert_not_called()
            else:
                requests = [call(expected_url, timeout=60)] * (1 + len(failures))
                self.assertEqual(network.call_args_list, requests)
            self.assertEqual(sleep.call_args_list, [call(1), call(2)][:len(failures)])
        return target.read_bytes() if target.exists() else None

    def test_missing_and_corrupt_caches_download_exact_bytes(self):
        """Missing or corrupt cache entries must be replaced with verified data."""
        for kind in ("font", "tessdata"):
            for initial in (None, b"corrupt cache"):
                with self.subTest(kind=kind, initial=initial):
                    self.assertEqual(self.run_case(kind, initial, None), b"verified test dependency\x00\xff")

    def test_verified_cache_never_downloads(self):
        """A verified cached payload needs no network access."""
        for kind in ("font", "tessdata"):
            with self.subTest(kind=kind):
                payload = b"verified test dependency\x00\xff"
                self.assertEqual(self.run_case(kind, payload, OSError("must not connect")), payload)

    def test_bad_download_keeps_existing_bytes(self):
        """A failed hash check must not publish or overwrite a cache file."""
        for kind in ("font", "tessdata"):
            with self.subTest(kind=kind):
                self.assertEqual(self.run_case(kind, b"old", b"bad response", True), b"old")

    def test_transport_failure_does_not_publish(self):
        """An interrupted download must not leave a payload that looks complete."""
        for kind in ("font", "tessdata"):
            with self.subTest(kind=kind):
                self.assertIsNone(self.run_case(kind, None, OSError("interrupted"), True))

    def test_transient_failures_retry_the_same_download(self):
        for kind in ("font", "tessdata"):
            unreachable = OSError("host unreachable")
            unreachable.winerror = 10065
            for error in (
                HTTPError(kind, 503, "Backend.max_conn reached", {}, None),
                ConnectionResetError("connection reset"),
                URLError(TimeoutError("connect timed out")),
                URLError(ConnectionRefusedError("connection refused")),
                URLError(socket.gaierror(socket.EAI_AGAIN, "temporary DNS failure")),
                URLError(OSError(errno.ENETUNREACH, "network unreachable")),
                URLError(OSError(errno.EHOSTUNREACH, "host unreachable")),
                URLError(OSError(10051, "network unreachable")),
                URLError(unreachable),
                URLError(ssl.SSLEOFError("unexpected EOF during handshake")),
            ):
                with self.subTest(kind=kind, error=error):
                    data = self.run_case(kind, None, None, failures=[error])
                    self.assertEqual(data, b"verified test dependency\x00\xff")

    def test_interrupted_reads_restart_the_download(self):
        for kind in ("font", "tessdata"):
            for error in (TimeoutError("read timed out"), IncompleteRead(b"partial")):
                with self.subTest(kind=kind, error=error):
                    response = MagicMock()
                    response.__enter__.return_value.read.side_effect = error
                    data = self.run_case(kind, None, None, failures=[response])
                    self.assertEqual(data, b"verified test dependency\x00\xff")

    def test_persistent_outage_stops_after_three_attempts(self):
        for kind in ("font", "tessdata"):
            with self.subTest(kind=kind):
                errors = [HTTPError(kind, 503, "Service Unavailable", {}, None) for _ in range(3)]
                self.assertIsNone(self.run_case(kind, None, errors[2], True, failures=errors[:2]))

    def test_permanent_errors_and_rate_limits_fail_without_retry(self):
        for kind in ("font", "tessdata"):
            for error in (
                HTTPError(kind, 404, "Not Found", {}, None),
                HTTPError(kind, 429, "Too Many Requests", {}, None),
                URLError(ssl.SSLCertVerificationError("certificate verification failed")),
                URLError(ssl.SSLError("unsupported protocol")),
                URLError(OSError("unknown error")),
                URLError(socket.gaierror(socket.EAI_NONAME, "unknown host")),
            ):
                with self.subTest(kind=kind, error=error):
                    self.assertIsNone(self.run_case(kind, None, error, True))


if __name__ == "__main__":
    unittest.main()
