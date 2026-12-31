# Bundled Qt notices

These notices accompany the patched Qt 6.12.0 runtime shipped by Mervin PDF.
Qt's own license texts are in the parent directory.

The selected source build in `scripts/build-qt-patched.py` uses the same Qt
release with the modifications in `scripts/qt-patches`. It updates libpng to
1.6.59 and PCRE2 to 10.49 and applies Qt's CVE-2026-105924 CBOR correction.
Mervin PDF also modified Qt GUI and Qt PrintSupport on 2026-12-30 to report
failures from the final `EndPage` and `EndDoc` calls on Windows, retain paper IDs
and dimensions for driver forms and preserve custom sizes and margins. The changes are in
`scripts/qt-patches/0004-qtbase-report-windows-print-failures.patch`.
On 2026-12-31, Mervin PDF extended the same patch in `qwindowsprintdevice.cpp`
to let Mervin clear a Windows printer's cached paper forms and two-sided
printing modes before preparing it. If the driver query for two-sided support
fails, Qt lets the next printer object try again.
On 2026-12-30, Mervin PDF modified Qt PrintSupport's Unix print dialog in
`scripts/qt-patches/0005-qtbase-defer-pdf-confirmation.patch`.
On Linux, Mervin can ask Qt to check the PDF filename and permissions
without opening or removing a file. Mervin then handles overwrite confirmation.
On 2026-12-31, Mervin PDF modified Qt PrintSupport's `qprinter.cpp` and
`qprinter.h` in `scripts/qt-patches/0006-qtbase-create-pdf-printer.patch`.
On Windows, the new `qt_mervinCreatePdfPrinter` function creates a
high-resolution PDF printer without querying the default printer.
The upstream license texts are unchanged by these updates, so the verbatim
notices below also apply to this build. Its ICU libraries still come from the
official Linux SDK at version 73.2. The helper records their hashes and all
produced files in `sdk/mervin-qt-build.json`.

The modified source consists of the pinned Qt source archives listed in that
helper plus the tracked patches at the Mervin release's source revision. The
library updates come from [libpng 1.6.59](https://github.com/pnggroup/libpng/tree/v1.6.59)
and [PCRE2 10.49](https://github.com/PCRE2Project/pcre2/tree/pcre2-10.49).
Keep the complete matching source archives, patches and reproducible builder
with the corresponding source offer. The shared libraries remain replaceable.
Windows Qt DLLs and plugins are rebuilt without Qt's original Authenticode
signatures. The copied non-Qt graphics DLLs retain their original signatures.
The existing source links in `qtbase-NOTICES.txt` identify the unchanged license
texts' original provenance; they do not imply that a patched runtime still uses
the older library versions.

- `qtbase-NOTICES.txt` retains Qt Base and Qt Svg copyright statements and
  complete upstream license texts. Each entry names its source URL, version
  when available, and applicable documents. Each complete document includes
  its source URL and SHA-256 hash. Upstream text is unchanged.
- `Wayland-NOTICES.txt` retains notices from 33 runtime protocol XML files,
  including Qt extension protocols, plus full supporting license texts. The
  inventory covers the shared Wayland client library and all deployed
  platform, decoration, shell, and graphics integration client plugins. It
  also covers compiled protocols omitted from Qt's binary SBOM.
- `ICU-LICENSE.txt` is the complete, unchanged ICU 73.2 license, including ICU's
  own third-party notices. It accompanies the ICU libraries deployed from the
  official Linux Qt SDK.

This software is based in part on the work of the Independent JPEG Group.
Qt also includes code from the FreeType Project.

## Provenance

The Qt notices come from the official
[`qt/qtbase` v6.12.0 sources](https://github.com/qt/qtbase/tree/v6.12.0).
The original official SDK identifies Qt Base commit
`025bdad181de241e81bf853c8a2d7bf3d19261a9`. The downloaded attribution files
match the checksums in its `qtbase-6.12.0.source.spdx` source inventory.

`qt_attribution.json` supplies the component names, versions, copyright text,
and license document paths. When it supplies only a license identifier, the
corresponding text comes from Qt's `LICENSES/` directory at the same tag.
Qt Svg's additional XSVG attribution comes from
[`qt/qtsvg` v6.12.0, `src/svg/REUSE.toml`](https://github.com/qt/qtsvg/blob/v6.12.0/src/svg/REUSE.toml),
at commit `883a58532078d003cefef0a549bfe9f885ce41f5`. It covers code in both
Qt Gui and Qt Svg.

The notice file also retains the relevant Apache Tika and PRONOM attribution
excerpts from Tika's `NOTICE.txt` at the exact commit recorded by Qt.

ICU's license comes from
[`unicode-org/icu`, tag `release-73-2`, `icu4c/LICENSE`](https://github.com/unicode-org/icu/blob/release-73-2/icu4c/LICENSE).
The Qt Linux SDK's `qtbase-6.12.0.spdx.json` identifies ICU 73.2, matching its
`libicu*.so.73.2` libraries. This ICU version is separate from the Unicode
character and locale data embedded directly in Qt Core.

The selected build uses the following component versions. Linux uses system
FreeType and links zlib from the private application runtime; the Windows SDK
embeds the FreeType and zlib versions shown below.

| Component | Version |
| --- | --- |
| libpng | 1.6.59 |
| PCRE2 and SLJIT | 10.49 |
| HarfBuzz | 14.5.0 |
| double-conversion | 3.4.0 |
| TinyCBOR | 7.0 |
| MD4C | 0.5.3 |
| libjpeg-turbo | 3.2.0 |
| zlib | 1.3.2 |
| FreeType | 2.14.3 |
| Vulkan Memory Allocator | 3.3.0 |
| D3D12 Memory Allocator | 3.1.0 |
| ICU in the Linux SDK | 73.2 |

## Scope

The selection covers third-party code and data attributed to Qt Core, Gui,
Network, Widgets, PrintSupport, Svg, and their desktop platform dependencies.
It includes embedded algorithms, MIME and Unicode data, XCB input support,
D-Bus headers, Windows tablet and graphics support, and Wayland client,
shell, and graphics integration protocols. Source build rules and installed
binaries supplement the SDK SBOMs, which omit seven compiled Wayland
protocol attributions and Qt Svg's XSVG attribution. The KDE appmenu protocol
carries LGPL-2.1-or-later,
whose full text is included in `Wayland-NOTICES.txt`.

The deployed `dmabuf-server`, `drm-egl-server`, `shm-emulation-server`, and
`vulkan-server` plugins are Wayland client plugins despite their names. Their
Qt server-buffer protocol notices are included with the BSD-3-Clause terms.
The inventory follows each deployed plugin's protocol generation build inputs.

The set deliberately covers some optional desktop backends as well. Including
FreeType, zlib, OpenGL ES, Vulkan, D3D12, and Windows notices here does not mean
every platform binary contains all those components. In particular, the
Linux SDK uses system FreeType and zlib; the Windows SDK bundles them. Both
bundle HarfBuzz, libpng, libjpeg-turbo, PCRE2, double-conversion, and MD4C.
Linux ICU libraries are
copied into the application's private runtime directory. System libraries
that the installer does not copy are outside this notice selection.

Test fixtures, Qt build tools, SQL drivers, Android, WebAssembly, macOS-only
code, and ARM-only Pixman assembly are excluded. Wayland protocol exclusions
follow the deployed client libraries and plugins, rather than protocol names
or source directory labels. Notices for other application dependencies remain
in the parent directory.

The bundled public suffix data is under MPL-2.0. Qt records its original
[source list at commit `e452c7058d6946bd76952b128c12f5ce87a5acb8`](https://github.com/publicsuffix/list/blob/e452c7058d6946bd76952b128c12f5ce87a5acb8/public_suffix_list.dat).
The generated Qt representation is
[`src/3rdparty/libpsl/psl_data.cpp`](https://github.com/qt/qtbase/blob/v6.12.0/src/3rdparty/libpsl/psl_data.cpp).

## Updating

For a Qt update, compare the new SDK's module SBOMs and configuration summary
with the files actually deployed. Recheck the selected desktop attribution
files at that Qt release tag, including referenced license and copyright files,
and retain their text unchanged. Update ICU from the release identified by the
SDK, rather than assuming its version matches Qt. When the deployed plugin set
changes, reconcile every plugin's generated protocol inputs with the notice
inventory, including graphics integration plugins whose names contain `server`.
