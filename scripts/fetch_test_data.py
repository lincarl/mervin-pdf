import errno
from http.client import IncompleteRead
import socket
import ssl
import time
from urllib.error import HTTPError, URLError
import urllib.request


WINSOCK_UNREACHABLE = (10051, 10065)


def is_transient(error: Exception) -> bool:
    if isinstance(error, HTTPError):
        return error.code in (500, 502, 503, 504)
    if isinstance(error, URLError):
        error = error.reason
    if isinstance(error, socket.gaierror):
        return error.errno == socket.EAI_AGAIN
    if isinstance(error, ssl.SSLError):
        return isinstance(error, ssl.SSLEOFError)
    if isinstance(error, (TimeoutError, ConnectionError, IncompleteRead)):
        return True
    return isinstance(error, OSError) and (
        error.errno in (errno.ENETUNREACH, errno.EHOSTUNREACH)
        or error.errno in WINSOCK_UNREACHABLE
        or getattr(error, "winerror", None) in WINSOCK_UNREACHABLE
    )


def download(url: str) -> bytes:
    delays = iter((1, 2))
    while True:
        try:
            with urllib.request.urlopen(url, timeout=60) as response:
                return response.read()
        except (OSError, IncompleteRead) as error:
            delay = next(delays, None)
            if delay is None or not is_transient(error):
                raise
            if isinstance(error, HTTPError):
                error.close()
            time.sleep(delay)
