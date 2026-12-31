# Building Mervin PDF

Windows 11, x64, MSVC. The build uses CMake + Ninja, vcpkg (manifest mode) for
most C/C++ deps, patched Qt 6 built from pinned sources, and **MuPDF built from
source** (it is not in the vcpkg registry).

The pinned dependency set is Qt 6.12.0, MuPDF 1.28.6, qpdf 12.4.2 and toml++
3.4.0. `vcpkg.json` pins the 2026.10.16 registry release for qpdf, toml++ and
their dependencies, including zlib 1.3.2, libjpeg-turbo 3.2.0 and libspng 0.7.4.
Linux release packages bundle the same patched Qt and upstream vcpkg library versions.
MuPDF is built from the same source release on both platforms.
The minimum supported qpdf is 11.10.0, whose Flate decoder limit is required.
The Ubuntu 24.04 compatibility job builds that verified source release because
its distribution package is older. Current bundled Linux and Windows jobs also
exercise qpdf 12.

Windows vcpkg libraries use the `x64-windows-static-md` target triplet. This
links qpdf, toml++ and their library dependencies statically while keeping the
Microsoft C/C++ runtime dynamic (`/MD`, or `/MDd` for Debug), matching the
source-built Qt and MuPDF libraries. Build tools use the separate `x64-windows`
host triplet. Qt, its plugins and the redistributable Microsoft runtime remain
DLLs. Linux uses `x64-linux-dynamic` and keeps its bundled shared libraries in
Mervin's private application directory. Linux must not use static qpdf with
MuPDF's unprefixed static JPEG implementation. MuPDF's hidden symbols and the
shared qpdf dependencies keep their different JPEG ABIs separate.

## Bundled dependency limits

CI and release packages use the [patched Qt source build](#patched-qt-source-build).
It replaces Qt 6.12.0's embedded libpng 1.6.58 with
[1.6.59](http://www.libpng.org/pub/png/libpng.html), including CVE-2026-46675,
and PCRE2 10.48 with
[10.49](https://github.com/PCRE2Project/pcre2/releases/tag/pcre2-10.49).
It also includes Qt's official CVE-2026-105924 CBOR correction. The PCRE2 advisory
requires attacker-controlled patterns and Mervin uses fixed patterns. Mervin
does not currently parse CBOR. These applicability limits do not remove the
need to update the shipped libraries.

The official binary SDK supplies only Linux ICU 73.2 or the Windows non-Qt
graphics DLLs. Its Qt libraries must not enter the application or package search
paths. A build or validation failure stops the job without an official-Qt fallback.

The MuPDF patches update its Tesseract runtime sources from 5.5.2 to
[5.5.4](https://github.com/tesseract-ocr/tesseract/releases/tag/5.5.4), including
the model-deserialization fixes in both 5.5.3 and 5.5.4. They preserve Artifex's
OCR, allocation, compiler and platform integration. The same patch set updates
MuJS from 1.3.10 to
[1.3.11](https://github.com/ArtifexSoftware/mujs/compare/1.3.10...1.3.11).
It also corrects an index typo in that release's array-conversion rollback and
tests allocation failures with `tst_mujs`.
Mervin does not enable PDF JavaScript. Its OCR model-container checks remain a
first check; Tesseract now also validates internal dimensions, layer relationships,
scale vectors, null-character indices and recoder ranges when loading models.
`tst_tesseract_models` exercises these checks using malformed data and valid
controls against MuPDF's actual linked library. MuPDF 1.28.6 retains its Brotli
fork at a revision after 1.2.1.

Bundled Linux libraries receive updates through new Mervin packages rather than
the distribution's Qt or qpdf packages. Core operating-system and display-driver
libraries remain system dependencies. The supported distribution baselines and
compiler toolchains remain separate from the upstream application-library pins.
The latest released vcpkg registry also retains its tested Meson 1.9.0,
NASM 3.01 and Windows pkgconf 3.0.7 acquisition helpers. These build-only tools
are older than their individual upstream releases and are not shipped with
Mervin. Updating them requires vcpkg port changes beyond the registry update.

## Patched Qt source build

`scripts/build-qt-patched.py` builds the Qt 6.12.0 SDK selected by CI and packaging for
Linux x64 and native Windows x64. It downloads the official Qt Base, Svg, Tools
and Translations archives, verifies their pinned SHA-256 hashes, and applies
the tracked `scripts/qt-patches`. It updates bundled libpng to 1.6.59 and PCRE2
to 10.49, preserving Qt's configuration and symbol prefixes. It also applies
Qt's official [CVE-2026-105924 patch](https://download.qt.io/official_releases/qt/6.12/CVE-2026-105924-qtbase-6.12.diff)
for converting an empty CBOR URL to JSON. Mervin does not currently parse CBOR.

Mervin's [Windows printing patch](../scripts/qt-patches/0004-qtbase-report-windows-print-failures.patch)
makes `QPainter::end()` return `false` when the final `EndPage` or `EndDoc` call
fails. This lets Mervin warn the user when Windows cannot finish a print job.
Before preparing a new native Windows printer, Mervin calls the optional
`qt_mervinForgetPrinterForms` export in `Qt6PrintSupport.dll` to clear only
the selected queue's cached paper forms and two-sided printing support.
Mervin reads both on the setup thread before constructing `QPrinter`.
Qt can retry a failed support lookup on demand. A replacement DLL without
this export can retain outdated printer data or an empty paper list until
Mervin restarts.

Qt starts with the current settings returned by the Windows printer driver
through `DocumentProperties`. An unambiguous, supported default skips
the queue lookup and the extra validation of combined settings.
Qt reads the accepted paper and margins from the selected
printer context without reapplying them or querying the default a second time.
This keeps custom dimensions, including sizes reported by PostScript drivers.
Qt keeps the dimensions Windows lists for each paper form in tenths of a
millimeter. It uses them alongside the driver's paper ID and form name to
match the default and accepted paper before rounding can obscure the
difference between two sizes.
Qt checks unlisted defaults against the printer's custom paper limits.
When reading the default or the system print dialog's settings, Qt uses
a listed form if it alone matches dimensions outside those limits.
When the driver supplies a default paper ID without marking any paper
settings as valid, Qt checks the listed form against the physical sheet
in device pixels. It tries rounded counts first. It accepts
truncated counts only if no listed form matches by rounding and no
conflicting dimensions fit the sheet by either method.
If the ID matches but several forms fit, Qt checks whether the queue
explicitly selects one of them. Qt uses that form only if the driver
accepts it without changing the user's other standard Windows settings,
such as the tray or two-sided printing. Otherwise Qt keeps the user's
form and preferences. This check excludes settings private to the driver.
If the user's default is unusable, Qt tries the queue's paper
from `GetPrinter` with the user's preferences. The driver may adjust
those preferences to accept the paper. If that fails, Qt uses
the full queue settings only if they yield a usable, verified sheet.
Otherwise the print dialog resolves the paper.
When opening or switching printers, Qt verifies the queue's paper
by checking the accepted form and the physical sheet in the orientation
the driver returns. It allows for rounding in both device pixels and
registered paper sizes. For PostScript custom paper, Qt checks whether the
driver could have rounded or truncated the same dimensions independently
to whole points and device pixels. It uses the same check when Windows
and PostScript disagree on orientation.
If PostScript reports a custom width or height one point below the printer's
rounded minimum, Qt checks both dimensions against the original metric limits.
When several sizes fit, Qt can use explicit dimensions or a listed form
that Windows selects by ID or unique name. Both dimensions must agree
with the points, pixels and limits. Qt keeps the form ID only if neither
explicit dimension conflicts with the form.
An unresolved size cannot serve as a default. If the readings agree and fit
the limits, a job already accepted by Windows keeps its PostScript layout
and driver settings.
For an unresolved size on the same printer, the Windows print dialog can
return the previous `QPageSize` in its `_mervin_reprintPaper` property for
future jobs. Qt checks the registered form or custom dimensions against
both readings, the metric limits and the paper settings Windows marked
as valid. This uses the measurements already taken for the current job.
Use the headers and libraries from the same patched Qt build.
The patch adds `QPageSize::MervinCustom`, an opt-in matching policy that
keeps custom millimeter dimensions even when they match a standard size.
The Windows print engine uses it for recovered custom sizes. Mervin also uses it
when restoring saved custom paper if the policy is available.
For layout, Qt uses the driver's dimensions when they differ from the
standard by more than three points.
Paper limits round to points the same way as the sheet. Qt's exact millimeter lookup
keeps custom sizes that would otherwise round to a standard size in points.
When changing paper, Qt reads the printable margins from the updated job
so they include settings such as borderless printing.

The [Linux print dialog patch](../scripts/qt-patches/0005-qtbase-defer-pdf-confirmation.patch)
lets Mervin check a PDF destination before asking to replace it. Mervin
sets `_mervin_checksPrintDestination` on its system print dialog. Qt then
validates the name and permissions without opening or removing a test file.
Other dialogs retain Qt's usual checks. An unpatched Linux development
build can ask twice before overwriting a PDF through the system dialog.

The [Windows PDF printer patch](../scripts/qt-patches/0006-qtbase-create-pdf-printer.patch)
adds `qt_mervinCreatePdfPrinter` to `Qt6PrintSupport.dll`. It creates a
high-resolution `QPrinter` directly in PDF mode without loading the Windows
printer plugin or looking up the default printer. Existing constructor modes
keep Qt's usual printer discovery.
Mervin looks up the function at runtime in the already loaded DLL so the
application can still start with a replacement library that lacks the export.

Rebuild Qt in a new destination if your SDK predates these patches.

The builder needs Python 3.12 or newer, Git, CMake, Ninja and the platform's C++
compiler. Run Windows builds from an x64 MSVC developer shell. Linux builds
also need development headers for OpenGL/EGL, X11/XCB, xkbcommon, Wayland,
fontconfig, FreeType, D-Bus, OpenSSL, CUPS and GTK. On Ubuntu, include
`libxcb-util-dev`, `libxcb-cursor-dev`, `libxcb-icccm4-dev`, `libxcb-image0-dev`,
`libxcb-keysyms1-dev`, `libxcb-render-util0-dev`, `libxcb-shape0-dev`,
`libxcb-xfixes0-dev`, `libxcb-xinerama0-dev`, `libxcb-randr0-dev`,
`libxcb-sync-dev`, `libxcb-xkb-dev`, `libxkbcommon-x11-dev` and `libx11-xcb-dev`.

Use a new destination. The builder never installs over or inside the supplied
official SDK. A failed build can resume with the same command if preparation
finished. A changed recipe requires a new destination. For example:

```bash
python3 ~/projects/mervin-pdf/scripts/build-qt-patched.py \
  --official-sdk ~/dev-tools/Qt/6.12.0/gcc_64 \
  --destination ~/dev-tools/mervin-qt-6.12.0-patched --jobs 4
```

```powershell
python C:\projects\mervin-pdf\scripts\build-qt-patched.py `
  --official-sdk C:\dev\Qt\6.12.0\msvc2022_64 `
  --destination C:\dev-tools\mervin-qt-6.12.0-patched --jobs 4
```

The command prints the new `sdk` directory on success. Set `QT6_DIR` to that
absolute path and configure a fresh Mervin build with the existing preset.
Do not mix the two SDKs in `PATH` or `CMAKE_PREFIX_PATH`. The helper also builds
and runs `scripts/qt-check`, which exercises PNG decoding with malformed
compressed metadata, PCRE2 JIT matching and the CBOR regression through Qt's
actual APIs. `sdk/mervin-qt-build.json` records the recipe, copied support-file
hashes and complete installed-file inventory. Logs remain in the destination's
`logs` directory. `--recipe` prints a cache identity covering the source pins,
patches, builder and verification program. CI caches must also distinguish the
platform and compiler toolchain.

Linux copies only ICU 73.2 libraries from the official SDK and uses verified
matching ICU headers. Windows copies `opengl32sw.dll` from the official Qt SDK
and `dxcompiler.dll` and `dxil.dll` from the native Windows SDK's
`Redist/D3D/x64` directory, selected by `WindowsSdkDir`. The builder and cache
identity hash all three files. Qt's deployment tool selects the same Windows
redistributables, and packaging checks them against the copied SDK files.
All Qt modules used by Mervin are rebuilt
together as shared libraries. The C++ Linguist tools and translation catalogs
are included; QML translation tooling is omitted because Mervin has no QML.
The normal Qt and embedded-library notices remain applicable. Their source
provenance is documented in [the Qt notices](../licenses/qt/README.md).

`.github/actions/prepare-qt` installs the native development prerequisites,
restores an exact installed-SDK cache or runs the builder, validates the complete
inventory and provenance, and reruns the current Qt API checks. Only then does it
export `QT6_DIR`, `QT_ROOT_DIR`, `CMAKE_PREFIX_PATH` and the patched tools' `PATH`.
See [CI.md](CI.md#patched-qt-sdk-caches) for cache identity and trust rules.

Rebuilt Windows Qt DLLs and plugins do not carry Qt's original Authenticode
signatures. The copied graphics DLLs and Microsoft runtime retain their existing
signatures. Native Windows application, MSI and MSIX checks remain required;
Linux results do not qualify Windows. Future Qt updates must recheck the patches,
build features, runtime inventories and notices. Changed SDK inputs invalidate
both SDK caches and the corresponding source revision's CI evidence.

## Toolchain (one-time)

```powershell
# Compiler + Windows SDK (one UAC prompt)
winget install --id Microsoft.VisualStudio.2022.BuildTools --source winget --accept-source-agreements --accept-package-agreements `
  --override "--quiet --wait --norestart --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Tools.x86.x64 --add Microsoft.VisualStudio.Component.Windows11SDK.22621"
winget install --id WiXToolset.WiXCLI --version 7.0.0.0 --source winget --accept-source-agreements --accept-package-agreements
wix eula accept wix7
wix extension add --global WixToolset.UI.wixext/7.0.0
wix extension add --global WixToolset.Util.wixext/7.0.0
winget install --id Python.PythonInstallManager --source winget --accept-source-agreements --accept-package-agreements
# Open a new shell if pymanager is not yet on PATH.
pymanager install 3.15.1
pymanager exec -V:3.15 -m venv C:\dev-tools\mervin-build-venv
$env:Path = "C:\dev-tools\mervin-build-venv\Scripts;" + $env:Path
# Run from the repository. Downloads verified CMake 4.4.4 and Ninja 1.13.2 wheels.
python scripts\install-build-tools.py

# Qt 6.12.0 support files (official download, no Qt account)
# aqtinstall 3.3.0 cannot read Qt 6.11+ Windows repository paths; use the same
# merged fix as the release workflow until it ships in an aqtinstall release.
python -m pip install --upgrade "git+https://github.com/miurahr/aqtinstall.git@8c3695d4a4e1ceabf6a74dc6c79681656dc6b74b" "py7zr==1.1.4"
# py7zr 1.1.4 fixes archive extraction vulnerabilities. CI overrides the Qt
# installation action's older default and uses Python 3.15.1.
# Keep the official SDK separate. Its Qt libraries are not selected below.
python -m aqt install-qt windows desktop 6.12.0 win64_msvc2022_64 --outputdir C:\dev\Qt
# Build the selected SDK separately, from an x64 MSVC developer shell.
python scripts\build-qt-patched.py --official-sdk C:\dev\Qt\6.12.0\msvc2022_64 `
  --destination C:\dev-tools\mervin-qt-6.12.0-patched --jobs 4
# => C:\dev-tools\mervin-qt-6.12.0-patched\sdk

# vcpkg
git clone https://github.com/microsoft/vcpkg C:\dev\vcpkg
# From the Mervin source directory, align the registry and tool with the manifest.
$baseline = (Get-Content vcpkg.json | ConvertFrom-Json).'builtin-baseline'
git -C C:\dev\vcpkg checkout --detach $baseline
C:\dev\vcpkg\bootstrap-vcpkg.bat
```

## MuPDF from source (not in vcpkg)

```powershell
# Run from a VS Dev Shell. Use a new destination to retain earlier MuPDF builds.
$env:MUPDF_DIR = & scripts\build-mupdf-windows.ps1 -Dest C:\dev\src\mupdf-1.28.6-static-deps-source | Select-Object -Last 1
# => platform\win32\x64\Release\*.lib below MUPDF_DIR
```

The script verifies the official source archive, applies Mervin's MuPDF patches,
builds the libraries with the v143 toolset, and enables MuPDF's
`FZ_HIDE_INTERNAL_JPEG` symbol prefix. MuPDF bundles IJG JPEG 10, while qpdf's
libjpeg-turbo dependency uses the JPEG 6b ABI. Their identically named symbols
cannot safely share one statically linked executable. The prefix keeps MuPDF's
JPEG implementation separate. Linux builds do not use the prefix. They hide all of
MuPDF's symbols instead, as described in
[Linux development and verification](#linux-development-and-verification).

Rebuild MuPDF when migrating from the dynamic-vcpkg build. The script refuses
cached libraries from the older build configuration. Use a separate destination
instead of replacing libraries another checkout still uses. For faster test
builds, add `-NoLtcg` and use another destination. That mode retains JPEG symbol
isolation while avoiding repeated link-time optimization in each test executable.

`cmake/FindMuPDF.cmake` locates and links the `.lib` files under `MUPDF_DIR`.

Notes:
- MuPDF's Release config uses `/MD` (dynamic CRT), matching Qt - do not mix with `/MT`.
- Only the **Release** libs were built; an `x64-debug` app build would need the Debug
  MuPDF libs (`/t:libmupdf /p:Configuration=Debug`).

### MuPDF patches

Both build scripts apply the patches in `scripts/mupdf-patches` to the MuPDF
source with `git apply`, so they need `git` on `PATH`. The patches fix MuPDF
defects that the pinned release still has (see
[MuPDF patches](design.md#mupdf-patches)). The scripts record the patch set's
SHA-256 in `mervin-patch-set.sha256` beside the libraries, and
`cmake/FindMuPDF.cmake` stops with an error when that file is missing or names
another patch set. The scripts delete that file before they change the source or
rebuild, so an interrupted build never counts as patched.

Builds made before Mervin carried patches, and builds with an older patch set,
need the script run again with the same destination (and `-NoLtcg` on Windows if
the destination was built with it). The script then applies the current patches,
first reverting an older set from the copies it keeps in `mervin-patches` in the
destination, and rebuilds only the files they change. When the current patches do
not apply, the script stops and leaves the source at the patch set it records,
putting back a set it has just reverted. If they do not apply to the unchanged
release either, for example because the MuPDF source tree was modified, delete
that destination and run the script again.

## Configure & build

The Ninja generator needs the MSVC environment, so launch the VS Dev Shell first.
Set the Qt, vcpkg and MuPDF roots before configuring.

```powershell
$env:VCPKG_ROOT = "C:\dev\vcpkg"
$env:QT6_DIR    = "C:\dev-tools\mervin-qt-6.12.0-patched\sdk"
$env:MUPDF_DIR  = "C:\dev\src\mupdf-1.28.6-static-deps-source"
& "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -SkipAutomaticLocation
cmake --preset x64-release
cmake --build --preset x64-release
# => build\x64-release\MervinPDF.exe
```

When migrating an existing dynamic-vcpkg build, move its build directory aside
and configure a fresh one. Merely changing the triplet or using `cmake --fresh`
can leave obsolete DLLs beside old executables. Rebuild the application and its
deployment tree together. Do not remove DLLs from an old dynamic executable's
deployment tree and treat it as a static build.

## Run

An unpackaged development build needs the Qt DLLs on `PATH`. It does not need
a vcpkg runtime directory:

```powershell
$env:Path = "C:\dev-tools\mervin-qt-6.12.0-patched\sdk\bin;" + $env:Path
.\build\x64-release\MervinPDF.exe --profile "C:\dev-temp\mervin-review-abcd\profile" "path\to\generated-test.pdf"
```

## Package

Build a self-contained tree and the per-user MSI installer. The release build is the
GUI subsystem (no console window) by default, so no extra flag is needed - just
run the deploy script from a VS Dev Shell with `QT6_DIR` set:

```powershell
cmake --preset x64-release -DMERVIN_VERSION=1.2.3
cmake --build --preset x64-release
powershell -ExecutionPolicy Bypass -File scripts\deploy.ps1 -Installer -Version 1.2.3
# => build\x64-release\deploy\           (self-contained: runs with nothing on PATH)
# => build\x64-release\MervinPDF-<version>.msi       (per-user, no UAC)
```

Stable releases derive this value from a `vMAJOR.MINOR.PATCH` Git tag. Automatic
prereleases use `vMAJOR.MINOR.PATCH-rcN`, starting at `rc1` and retaining the same
target version until the stable release. Local builds accept either form without
the `v` prefix and default to `0.0.0` unless `MERVIN_VERSION` is overridden.

After CI passes for a push to `main`, the packaging workflow assigns the next RC
tag and publishes a GitHub prerelease. Publish the numeric stable tag only when
the user asks and CI has passed. The in-app updater offers only stable releases,
including the stable version that succeeds an installed candidate with the same
base version. See [RELEASING.md](RELEASING.md) for the full policy and package
version mapping.

`scripts/deploy.ps1` runs `windeployqt` to preserve Qt's DLLs and runtime-loaded
plugins. It copies no vcpkg DLLs. MuPDF and the required vcpkg libraries are
linked into the executable. Deployment requires the SDK used at configure time
and verifies that it copies its DLLs unchanged. Rebuilt Qt DLLs are unsigned. The copied non-Qt graphics and
Microsoft runtime DLLs retain their original embedded signatures.
It skips Qt's translation files, because the UI catalogs, Qt's own strings
included, are compiled into `MervinPDF.exe`.
The script copies the active MSVC toolchain's redistributable runtime DLLs beside
the app. No separate Visual C++ runtime installation or administrator access is
needed. Runtime security updates must ship in new Mervin releases.
The existing application and dependency notices remain in the deployment tree.
The deployment script also copies the target vcpkg packages' copyright files
into `licenses/vcpkg`, including notices for statically linked code.
`packaging/wix/mervin.wxs` installs to `%LOCALAPPDATA%\Mervin PDF` by default,
adds a Start menu shortcut and an Installed apps entry. Installers and Linux
packages include no OCR language models. The application downloads models into
the writable user profile. The interactive wizard lets users choose the installation
folder and launch the app when installation finishes. Silent installs do not launch the app. See
[WiX packaging](../packaging/wix/README.md) for install, repair, and uninstall
commands.

## Microsoft Store package

For a Microsoft Store upload, package the same deployed files as MSIX. Use a
nonzero major version and build the executable with that version first.
The Windows SDK supplies MakeAppx and MakePri. MakePri indexes the icon variants
in `resources.pri`, as described in the [MSIX notes](../packaging/windows/msix/README.md).

```powershell
scripts\build-msix.ps1 -Version 1.2.3
# => build\x64-release\MervinPDF-1.2.3-x64.msix
```

This package is unsigned and intended for Partner Center. Store certification
supplies its distribution signature. Do not install the unsigned file or submit
a package signed with a local test certificate. See
[RELEASING.md](RELEASING.md#microsoft-store-packages) for the workflow and version
rules. Native lifecycle verification uses `scripts/test-windows-msix.ps1` on
a disposable Windows account or hosted runner.

## Windows payload verification

Deployment runs `scripts/check-windows-payload.py` before building the MSI and
writes `build/x64-release/windows-payload.json`. The check inventories every
packaged EXE and DLL, reads ordinary and delayed PE imports, and rejects missing
dependencies without searching development directories or `PATH`. It also checks
required runtime-loaded Qt plugins and graphics libraries. These cannot all be
discovered from the executable's import table alone.

The payload must contain and import none of `tomlplusplus-3.dll`, `qpdf30.dll`,
`jpeg62.dll`, `turbojpeg.dll`, `spng.dll` or `z.dll`. On Windows, rerun the check
against the staged or extracted installer directory with:

```powershell
python scripts/check-windows-payload.py --directory build/x64-release/deploy --report build/x64-release/windows-payload.json
```

An off-Windows inspection must provide an actual Windows system directory with
`--system-directory`. Passing this check does not verify Authenticode trust or
application-control policy acceptance. `MervinPDF.exe` and the MSI remain
unsigned. A policy that requires trusted application binaries still needs an
appropriate signing or administrator approval process outside this build change.

Run the existing tests against the rebuilt application libraries. The focused
cases cover settings parsing and saving, qpdf operations, document output and
rendering. The `tst_qpdf::jpegDecodersCoexist` case, which Linux also runs,
encodes a JPEG with Qt and decodes it with qpdf and MuPDF in one process to catch
JPEG ABI collisions. CI runs the complete required suite:

```powershell
ctest --test-dir build/x64-release --output-on-failure -R '^(tst_settings_store|tst_qpdf|tst_document|tst_document_output|tst_render_lifetime|tst_measure_export)$'
```

Use a disposable Windows VM or account for installation and launch checks. Keep
development and dependency directories out of the launched application's `PATH`,
use a separate `--profile` directory, and open only generated test PDFs. The
existing `scripts/test-windows-installer.ps1` exercises silent installation,
startup, upgrade, downgrade rejection, repair and uninstall. It requires a
disposable account or hosted CI runner and refuses existing Mervin installations
and data. `scripts/test-windows-installer-ui.ps1` exercises the interactive wizard
on a disposable GitHub-hosted runner. See the [installer guide](../packaging/wix/README.md)
for their requirements. Do not run installer tests on an installed daily-driver
copy or change real PDF associations. PE inspection alone does not establish that
the native installer and application work.


## Linux development and verification

Release builds use the `linux-bundled` preset with patched Qt 6.12.0 and the
manifest's vcpkg libraries. Install a C++20 compiler, git, curl, tar, zip, unzip,
pkg-config, NASM and patchelf. Qt Gui configuration also needs OpenGL development
headers and linker files, provided by `libgl1-mesa-dev` on Ubuntu or
`mesa-libGL-devel` on Fedora. Install the distribution's X11/XCB, xkbcommon,
font, GTK 3, CUPS and Wayland runtime packages. Linux builds also use one of Qt's private
print support headers, `qpa/qplatformprintplugin.h`, which the official and patched
Qt SDKs include. A distribution Qt needs its private development package, such as
`qt6-base-private-dev` on Ubuntu. Configuration stops when the header is missing. No
CUPS development package is needed: printer searches and print jobs find the CUPS
functions they use at run time in the libcups that Qt's print support loads. Keep Ubuntu 26.04 as the minimum
package baseline. Fedora packages build on Fedora 44. The compiler and
operating-system libraries remain managed by those supported distributions.

Use a separate Python environment for build tools. The portable Python helper
requires a new destination and does not replace the system interpreter. Its
recorded extension compiler is Clang. The example selects GCC explicitly when
pip builds archive-extraction extensions that have no Python 3.15 wheels.

```bash
build_python="$(scripts/bootstrap-python-linux.sh "$HOME/dev-tools/mervin-python-3.15.1")"
"$build_python" -m venv "$HOME/dev-tools/mervin-build-venv"
source "$HOME/dev-tools/mervin-build-venv/bin/activate"
python scripts/install-build-tools.py
CC=gcc CXX=g++ LDSHARED="gcc -shared" \
python -m pip install "git+https://github.com/miurahr/aqtinstall.git@8c3695d4a4e1ceabf6a74dc6c79681656dc6b74b" "py7zr==1.1.4"
python -m aqt install-qt linux desktop 6.12.0 linux_gcc_64 --outputdir "$HOME/dev-tools/Qt"
bash scripts/install-qt-build-deps.sh
python scripts/build-qt-patched.py \
  --official-sdk ~/dev-tools/Qt/6.12.0/gcc_64 \
  --destination ~/dev-tools/mervin-qt-6.12.0-patched --jobs 4
export QT6_DIR=~/dev-tools/mervin-qt-6.12.0-patched/sdk
export VCPKG_ROOT="$(scripts/bootstrap-vcpkg-linux.sh)"
export MUPDF_DIR="$(scripts/build-mupdf-linux.sh "$HOME/dev-tools/mupdf-1.28.6-source")"
cmake --preset linux-bundled
cmake --build --preset linux-bundled --parallel 2
python scripts/fetch-test-font.py build/linux-bundled/test-fonts
python scripts/fetch-test-tessdata.py build/linux-bundled/test-tessdata
QT_QPA_PLATFORM=offscreen \
LD_LIBRARY_PATH="$PWD/build/linux-bundled/vcpkg_installed/x64-linux-dynamic/lib" \
MERVIN_TEST_FONT="$PWD/build/linux-bundled/test-fonts/NotoSansCJKsc-Regular.otf" \
ctest --test-dir build/linux-bundled --output-on-failure -LE optional-corpus
```

MuPDF's helper applies the current [patches](#mupdf-patches). Run it again at the
same destination when CMake reports an older patch set. Existing local development
builds can continue using the `linux-release` preset with compatible system
libraries, including Qt 6.9 or newer and qpdf 11.10 or newer. That preset does not
produce the bundled release layout.

The build-tree test command supplies the vcpkg library path because Qt's own
search path can otherwise select the system zlib. Installed packages use their
private libraries without this environment variable.

The bundled install keeps its executable, shared libraries and Qt plugins under
`/usr/lib/mervin-pdf`, with a launcher at `/usr/bin/MervinPDF`. The application
uses relative library search paths and its own `qt.conf`. It does not replace
system Qt files or export library paths to applications it launches.

Stage and inspect a package without installing it on the development machine.

```bash
DESTDIR="$PWD/dev-temp/AppDir" cmake --install build/linux-bundled --prefix /usr
python scripts/check-linux-runtime.py dev-temp/AppDir/usr
cpack --config build/linux-bundled/CPackConfig.cmake -G DEB -B dev-temp/packages
# On a Fedora builder, use -G RPM instead.
bash scripts/make-appimage.sh 0.0.0 dev-temp/AppDir
```

The AppImage uses the same private runtime as the native packages. Packaging
checks verify library resolution and startup with an isolated profile. Native
DEB/RPM dependency metadata describes external operating-system libraries rather
than requiring a second Qt or qpdf from the distribution.

CMake generates required PDF fixtures from `tests/generate_fixtures.py`. No personal
documents are needed. Encryption/form tests generate their own inputs. Real OCR
tests use a pinned English `tessdata_best` model fetched by
`scripts/fetch-test-tessdata.py` into the build directory. CI fetches this test-only
model on both platforms. Set `MERVIN_TEST_TESSDATA_DIR` to use a different test
model directory. Test data is never included in application packages. The optional
photographic corpus is described in `examples/README.md`.
Run `ctest -R tst_perf -V` to inspect performance measurements; use the same machine,
build configuration, and workload for comparisons.

For memory and undefined-behavior checks, configure a separate Debug build with
`-DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"` and
`-DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"`. First build the ordinary
application from the same revision, then give the sanitizer build its absolute
path with `-DMERVIN_TEST_QPDF_EXECUTABLE=/absolute/path/to/release/MervinPDF`.
The resource-limited qpdf helper cannot accommodate ASan's virtual shadow memory.
This test-only setting keeps the helper's production bounds and instruments its
parent's IPC and publication. See [Bounded qpdf workers](QPDF-WORKERS.md).
CI disables leak detection for the separately built Qt/dependency binaries;
address and undefined-behavior checks remain enabled.

MuPDF's archives bundle libjpeg, FreeType, zlib and Brotli. Shared qpdf,
Qt and Qt's plugins must resolve their own dependencies separately.
`cmake/FindMuPDF.cmake` links the archives with `-Wl,--exclude-libs`, which keeps
all of MuPDF's symbols out of the executables' dynamic symbol tables. Without it,
GNU ld exports MuPDF's definitions of the names those libraries use, the dynamic
linker binds the libraries to MuPDF's copies, and colour printing writes empty
page images. The `linux_symbol_exports` test runs `scripts/check-linux-exports.py`
on the application and three test executables. The Linux release jobs build
without tests and run the script on the application:

```bash
python3 scripts/check-linux-exports.py build/linux-release/MervinPDF
```

CI's `linux-tests` jobs retain Ubuntu 24.04 and qpdf 11.10 to test minimum-version
compatibility, with patched Qt 6.12.0. Those older qpdf binaries are test-only.
The `linux-system-qt-tests` job keeps its historical identifier for the required
CI gate, but now builds and tests the upstream libraries on Ubuntu 26.04. It also
checks a staged bundled runtime. AppImage and DEB packages use that dependency
set. RPM packages build it on Fedora 44 and check exported symbols and the staged
runtime. Native Windows CI verifies the application, MSI and MSIX installers.

## Qt modules for the UI translations

The build embeds the UI catalogs in `i18n/`, Qt's own catalogs and the standard
widget supplements in `i18n/qt/`. It needs Qt's LinguistTools (`lupdate`, `lrelease`)
and Qt's translation catalogs (`qtbase_<id>.qm`). Configure stops with an error
when a language has neither an installed Qt catalog nor a maintained supplement.
Packages and installers need neither at run time.

| Qt install for local development | What to add |
| --- | --- |
| Patched source SDK used by CI and packages | Nothing. The builder installs C++ Linguist tools and catalogs without QML tooling. |
| aqtinstall for other local development | Nothing for a plain `install-qt`, which installs every archive. With `--archives`, include `qttools`, `qtdeclarative` (`lupdate` and `lrelease` link Qt Qml) and `qttranslations`. |
| Ubuntu 26.04 | `qt6-tools-dev`, which pulls `qt6-tools-dev-tools` and `qt6-l10n-tools` (`lprodump`, `lupdate`, `lrelease`; `qt6-l10n-tools` alone lacks the CMake package), and `qt6-translations-l10n`. |
| Fedora 44 | `qt6-qttools-devel`, which requires `qt6-linguist`, and `qt6-qttranslations`. |

The normal build never changes `i18n/*.ts`. After changing UI text, rewrite them
from the sources (use `--preset x64-release` on Windows):

```bash
cmake --build --preset linux-release --target update_translations
```

Then translate the new strings as described in [TRANSLATING.md](TRANSLATING.md).
The `i18n_catalogs` test fails until the catalogs match the sources and every
message is finished.

## Repeatable corpus profiling

`mervin_benchmark` is built with the tests but runs only when explicitly invoked.
Supply local PDFs; it does not download files or modify them:

```bash
build/linux-release/tests/mervin_benchmark /path/to/*.pdf > before.json
# Rebuild after a change, then run the same files:
build/linux-release/tests/mervin_benchmark /path/to/*.pdf > after.json
python3 scripts/compare-benchmarks.py before.json after.json
```

Each file records its SHA-256, page count, five open times, five render times per
case, rendered pixel hashes, and exact matches for a whole-word search for “the”.
Render cases use the first, quarter, middle, three-quarter and last pages, in Light
and Comfort at 1.5x full-page and 5x clipped to a 1200×900 region. The first search
includes extraction; subsequent searches use cached text. Times include worker
queue/delivery overhead but exclude hashing. `first_ms` is the first measured run,
**not** a cold filesystem-cache measurement; five samples make p95 the maximum.
The comparison script rejects changed pixels, search results or workloads, and
reports timings without treating noisy wall-clock results as correctness failures.

The October 2026 pass used these public documents locally (no PDFs are committed):

| Input | Pages | SHA-256 |
| --- | ---: | --- |
| [LaTeX introduction, CTAN](https://mirrors.ctan.org/info/lshort/english/lshort.pdf) | 153 | `ecef13f225de55549ee5214f70cca30998f3251dee65c6b00931aae18b7736c2` |
| [NASA HECC December 2024 report](https://www.nas.nasa.gov/hecc/assets/monthlies/pdf/HECC_12-24.pdf) | 51 | `27f38757d3be658a421072bcf92da39d2f2b272ce6a997ff1ce64fab7c80c079` |
| [NASA scanned technical report](https://ntrs.nasa.gov/api/citations/19970026889/downloads/19970026889.pdf) | 164 | `e5e7cb62e14fe01d95746b8ead479c067338f3540e62b6ef689bf2a0ca6e98e9` |

On Ubuntu 26.04, GCC 15 Release, Qt 6.12.0 and MuPDF 1.28.5, with four exposed
Core 3 100U CPUs, all 60 before/after render hashes and all search results matched.
Baseline median opens were 2.15/0.95/1.27 ms respectively; first searches were
124.6/75.4/404.6 ms and cached searches 1.20/0.15/1.55 ms. This sample covers text,
illustrations and scans; it is not an exhaustive PDF compatibility corpus.

The focused `tst_perf_render imageRegionPass` case (128 image regions, 1.92 MP,
15 samples) measured 3.33 → 2.94 ms median after reusing row plans between rectangle
boundaries. A follow-up alternating old/new transforms in the same process (five
warm-ups, 30 measured pairs) measured 2.28 → 1.85 ms at 1.92 MP and 4.52 → 3.82 ms
at 3.15 MP for 128 regions, with identical pixels. Whole-document timings varied
substantially, including in unchanged
Light rendering, so they do not establish an overall rendering speedup. The
10,000-page layout benchmark separately verifies indexed lookup against a full
scan. Run benchmarks with competing builds stopped and repeat before drawing
performance conclusions on another machine.

## Benchmark the desktop application

With tests enabled, build the `mervin_app_benchmark` target and run it on a desktop.
It runs only on request. For example, from a configured Linux checkout, replace
`/path/to/mervin-pdf` with the checkout path.

```bash
/usr/bin/cmake --build --preset linux-release --target mervin_app_benchmark
/path/to/mervin-pdf/build/linux-release/tests/mervin_app_benchmark
/path/to/mervin-pdf/build/linux-release/tests/mervin_app_benchmark --runs 5 --query pump /path/to/examples
```

On Windows, use the `x64-release` preset and run `mervin_app_benchmark.exe` in
`build\x64-release\tests` with Qt's DLLs on `PATH`. The default is three runs
with the query `an` and six generated PDFs covering a 10,000-page document,
images, a scan, links, a drawing and a form with comments. To replace them,
pass individual local PDFs or directories. Directories contribute their
top-level `*.pdf` files in name order. Duplicate paths are used once. Choose
files that open without a password or other prompts.

Each scenario starts a fresh process with a temporary profile and updates disabled.
The benchmark observes the viewer's paints. It cannot measure when the monitor
displays them.

- `cold_open_ms` runs from launching a benchmark build of the application to a
  visible, freshly rendered page. It excludes process exit. The operating system's
  file cache stays intact.
- After visiting every tab once, `switch_ms` measures the time from selecting
  each tab to a sharp view. The benchmark then explicitly unloads each inactive,
  unmodified tab before selecting it again. `resume_ms` measures selection
  through reload and a sharp view, excluding the unload and the usual inactivity
  wait. Both need two files.
- `tray_open_ms` measures launching Mervin PDF with the second file while the
  first is open in the system tray, until the second file is freshly rendered.
  It requires two files and a system tray.
- In a separate process for each PDF, `zoom_ms` measures one zoom-in command
  until the view is sharp. The benchmark then scrolls and jumps between the
  ends of the document. `jump_ms` runs from the page command to a sharp view
  at the destination.
- `scroll` moves up to three view heights over 960 ms, updating the scrollbar
  about every 16 ms. `frames` counts the first paint at each changed position.
  `blank_frames` counts paints where at least one visible page has neither an
  image nor a preview.
  `p95_frame_ms` and `max_frame_ms` give the 95th percentile and longest gap
  between these paints, including the wait for the first paint. `settle_ms` runs
  from the final scrollbar change to a sharp view. `distance_px` is the distance
  in logical pixels.
- With the PDF already visible, `print_dialog_ms` measures Ctrl+P to the first
  paint of the Print dialog. `print_preview_ms` measures the additional time
  until the first preview image finishes painting. `print_total_ms` covers both
  steps from Ctrl+P. The dialog's printer search is included, and on Linux
  with no default printer it runs alongside Qt's own search. Linux searches for
  printers ahead of Print on its own only from 2.5 s after the application
  starts, which is normally after this measurement, so the benchmark does not
  show how quickly a later Print opens. On a slow machine or with a slow
  document, Ctrl+P can come after that search and measure the faster path.
- `print_redraw_ms` measures changing Colour to Black and white until the new
  preview finishes painting. This mode requires a fresh render without edge
  smoothing to preserve thin lines. The first settings change after a 100 ms
  pause renders at once. Further changes within 100 ms of each other wait for
  a 100 ms pause and render only the final state, and typed page selections
  always wait for that pause. The benchmark cancels the dialog without sending
  a print job.
- `find_ms` and `find_repeat_ms` measure opening Find with the query already
  supplied until the match count arrives, first and again in the same tab.
  They exclude typing and waiting for the results to repaint.
- Recent searches use the supplied files as the history. Names filters by
  filename. For content search performance, compare `recent_contents_scan_ms`
  and `recent_all_scan_ms`, measured from the scan request to completion.
  All skips files already matched by name. The end-to-end times
  `recent_contents_ms` and `recent_all_ms` include the intentional 400 ms
  pause that lets the user finish typing before a scan starts.

Standard output is JSON with the platform, architecture, Qt version, build type,
query, run count, filenames, SHA-256 hashes, page counts and match counts.
Timings and scroll measurements include samples in run order and their median.
An `unsupported` reason replaces an unavailable measurement, such as a page jump
in a one-page PDF. Find counts occurrences and Recent counts files. Failures,
timeouts and inconsistent page or match counts stop the run.
With the generated PDFs and default query,
the benchmark also checks the known Find count for each PDF and expects Recent
to match one file by name, four by content and five overall.
There are no speed thresholds. Compare reports
from the same desktop, build settings, ordered inputs and query. The corpus
comparison script above uses a different report format.
