# Mervin PDF

**A fast, private PDF reader built for people who live in the PDF reader**

Mervin PDF is a fast, private reader for technical drawings and everyday documents, with tools for measurement, OCR, forms, annotations, page editing, and PDF security. Everything runs locally, with no accounts or telemetry.

[Install from Microsoft Store](https://apps.microsoft.com/detail/9PPM4Z5G1LD0),
the recommended Windows download. [MSI and Linux downloads](https://github.com/lincarl/mervin-pdf/releases/latest)
are available on GitHub.

## What makes Mervin different?

Most lightweight PDF readers stop at viewing and annotation. Full PDF suites include more, but can feel heavy, account-driven, or cloud-first. Mervin aims for the useful space between them:

| | Mervin PDF |
|---|---|
| **Technical drawings** | Detects embedded CAD scales or lets you calibrate a page, then measures distance, paths, area, perimeter, and angles with vertex and edge snapping. |
| **Local-first tools** | Selection OCR, search, page operations, form filling, annotations, and security operations run on your computer. |
| **Comfortable reading** | Traditional, inverted, and Comfort document themes are independent of the application theme. |
| **Real document workflow** | Detachable and mergeable tabs, session restore, per-file view state, thumbnails, outlines, and continuous or spread layouts. |
| **Document memory controls** | Restore tabs on demand, unload inactive documents after a configurable interval, and keep windows available from the system tray. |
| **Open source** | The complete application source is available under the AGPL-3.0 license. |

The measuring workflow is the main distinction. Mervin understands rectilinear PDF measurement metadata exported by CAD software, supports manual calibration when metadata is absent, and can preserve measurements for later editing or burn them into a portable PDF that any reader can display.

## Features

- No telemetry or accounts. Document processing and OCR run on your computer.
- Fast native rendering with MuPDF
- Comfort document view (dark mode for PDF) - Under development
- Zoom from 8% to 1000%
- Open PDF from URL
- Close to taskbar. with document unload to save memory
- Recent list with search for files and content
- Continuous, single-page, and two-page spread layouts
- Zoom from 8% to 1000%, Fit Page, Fit Width, rotation, pan, and zoom-to-cursor
- Text selection, document search, thumbnails, and outlines
- Distance, path, area, perimeter, and angle measurement
- Automatic scale detection, manual calibration, and CAD geometry snapping
- Editable saved measurements, flattened measurement export, and measurement-aware printing
- OCR with support for additional Tesseract languages
- AcroForm filling for text fields, check boxes, radio buttons, combo boxes, and list boxes
- Highlights, underlines, strikeouts, sticky notes, and a comments panel
- Rotate, delete, extract, split, and merge pages
- Inspect, add, change, or remove PDF encryption and permissions using qpdf
- Multiple windows, detachable tabs, recent files, session recovery, and per-document resume
- Inactive document unloading, lazy session restore, and Close to tray
- Dark, light UI themes
- Multiple languge user interface

The print dialog shows a live preview of the selected pages, including current form,
annotation, and measurement edits. The preview always fits the output sheet. Paper
size, orientation, scale, alignment, and colour settings apply to both the preview
and the printout. Switching printers selects the new printer's reported default
paper size, keeping the current size if the driver reports no default.
Alignment defaults to centering on both axes, with vertical-only,
horizontal-only, and top-left placement available within the printable area.
Grayscale keeps shades of gray; Black and white converts them to pure black or white.
Fit to page and Actual size show the applied percentage in a disabled field. Custom
keeps the last percentage you entered. Mervin remembers the settings for each
document when you confirm printing. For file output, choosing No at the
overwrite prompt lets you pick another name with the same print settings.
Cancel leaves the saved settings unchanged.
Repeat page prints each selected PDF page several times on its own sheet. Choose
1–8 rows and columns, for example 2 rows × 4 columns for eight repetitions.
The grid divides the printable area into equal cells. Fit to cell scales each
repetition to its cell, while Actual size and Custom clip at cell boundaries.
Page orientation rotates the repeated content to Portrait or Landscape independently
of the paper orientation. As shown keeps the viewer's orientation. The Copies
control retains its usual whole-job meaning, and preview guides do not print.

## Platforms

Mervin PDF supports Windows 11 x64 and Linux x86-64.

- **Windows, recommended.** [Microsoft Store](https://apps.microsoft.com/detail/9PPM4Z5G1LD0)
  provides a free package signed by Microsoft, with updates managed by the Store.
- **Windows, direct download.** The [MSI installer](https://github.com/lincarl/mervin-pdf/releases/latest)
  and its application executable remain unsigned. This installation checks GitHub
  for updates.
- **Linux.** [AppImage, DEB, and RPM](https://github.com/lincarl/mervin-pdf/releases/latest)
  packages are available. Ubuntu 26.04 or a compatible distribution is the current baseline.

The unsigned MSIX produced by GitHub Actions is for Microsoft Store submission.
Use the Store link to install the signed package.

The [privacy policy](docs/PRIVACY.md) explains local data storage, document
downloads, OCR model downloads, and application updates.

## Build from source

Mervin is a C++20 and Qt 6 application. It uses MuPDF for rendering and OCR, qpdf for structural and security operations, and CMake for its build.

The build requires Qt 6.9 or newer (including the Qt SVG module, which renders the Lucide icons, and Qt's LinguistTools and translations, which build the UI language catalogs), MuPDF 1.28.6 built from source with the patches in `scripts/mupdf-patches`, qpdf, and toml++. Windows uses MSVC and vcpkg; Linux uses CMake/Ninja and the corresponding development packages.

See [docs/BUILDING.md](docs/BUILDING.md) for detailed Windows setup and build instructions, and [docs/TRANSLATING.md](docs/TRANSLATING.md) for updating translations or adding a language.

## Contributing

Bug reports and focused pull requests are welcome. Before starting a substantial change, please open an issue so the intended behavior and scope can be discussed. Keep changes small, include tests where practical, and run the existing test suite before submitting.

## License

Mervin PDF is licensed under the [GNU Affero General Public License v3.0](LICENSE).

Mervin includes and links to third-party open-source components with their own licenses. See [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) for details. MuPDF is used under the AGPL; distributors must comply with the licenses of Mervin and all bundled dependencies.
