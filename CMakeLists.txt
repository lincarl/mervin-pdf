cmake_minimum_required(VERSION 3.25)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/Version.cmake)
project(MervinPDF VERSION ${MERVIN_VERSION_BASE} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# ---- Dependencies ----------------------------------------------------------
# Network: QLocalServer/QLocalSocket (IPC + single-instance) live in QtNetwork.
# PrintSupport: QPrinter/QPrintDialog for Document -> Print.
# LinguistTools: lupdate/lrelease for the UI translations (see "Translations"
# below). Keep Qt 6.9 as the supported minimum for the translation toolchain.
find_package(Qt6 6.9 REQUIRED COMPONENTS Core Gui Widgets Network PrintSupport Svg LinguistTools)
# English is the source language; each translated language has a catalog
# i18n/mervin_<id>.ts. Qt widget catalogs are bundled separately below.
qt_standard_project_setup(
    I18N_SOURCE_LANGUAGE en
    I18N_TRANSLATED_LANGUAGES
        ar az be bg bs ca cnr cs da de el es et fi
        fr ga hi hr hu hy id is it ja ka kk ko lb
        lt lv mk mt nb nl nn pl pt_BR pt_PT rm ro ru sk
        sl sq sr sv th tr uk vi zh_CN zh_TW)
find_package(MuPDF REQUIRED)
# Prefer a system/vcpkg config package for tomlplusplus. The vcpkg port builds a
# compiled library. Fall back to the header-only CMake release so distros without
# libtomlplusplus-dev (e.g. Fedora) still configure cleanly.
find_package(tomlplusplus CONFIG QUIET)
if(NOT tomlplusplus_FOUND)
    include(FetchContent)
    FetchContent_Declare(tomlplusplus
        GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
        GIT_TAG 30172438cee64926dc41fdd9c11fb3ba5b2ba9de)
    FetchContent_MakeAvailable(tomlplusplus)
endif()
# Security and page operations need the Flate decoding limit added in qpdf 11.10.
# Check the version separately because qpdf's SameMajorVersion package policy would
# reject qpdf 12 for a find_package request naming 11.10.
find_package(qpdf CONFIG REQUIRED)
if(NOT qpdf_VERSION OR qpdf_VERSION VERSION_LESS "11.10.0")
    message(FATAL_ERROR "qpdf 11.10.0 or newer is required for bounded Flate decoding (found ${qpdf_VERSION}).")
endif()
if(WIN32 AND VCPKG_TARGET_TRIPLET STREQUAL "x64-windows-static-md")
    # qpdf 12.4.2 exports bare pkg-config library names without their install
    # directories. Preserve its configuration expressions and other dependencies,
    # but resolve zlib and JPEG through their configuration-aware imported targets.
    find_package(ZLIB REQUIRED)
    find_package(JPEG REQUIRED)
    get_target_property(_mervin_qpdf_links qpdf::libqpdf INTERFACE_LINK_LIBRARIES)
    list(TRANSFORM _mervin_qpdf_links REPLACE
        "(^|>:)(zs|zsd)([.]lib)?(>|$)" "\\1ZLIB::ZLIB\\4")
    list(TRANSFORM _mervin_qpdf_links REPLACE
        "(^|>:)jpeg([.]lib)?(>|$)" "\\1JPEG::JPEG\\3")
    set_property(TARGET qpdf::libqpdf PROPERTY INTERFACE_LINK_LIBRARIES "${_mervin_qpdf_links}")
endif()

option(MERVIN_BUILD_TESTS "Build the Qt Test unit tests" ON)

# ---- Generated version header ----------------------------------------------
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/package-version.json.in
    ${CMAKE_BINARY_DIR}/generated/package-version.json
    @ONLY)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/version.h.in
    ${CMAKE_BINARY_DIR}/generated/mervin_version.h
    @ONLY)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/mervin-pdf.metainfo.xml
    ${CMAKE_BINARY_DIR}/generated/mervin-pdf.metainfo.xml
    @ONLY)

# ---- Generated Win32 resource (icon + version info) ------------------------
# The version resource's FileDescription is the friendly name Windows shows in
# the "Open with" menu and Settings > Default apps. Configured here so the name
# and version stay sourced from cmake/Version.cmake. The icon is referenced by
# an absolute, forward-slashed path because the generated .rc lives in the build
# tree, not next to mervin-icon.ico (forward slashes avoid RC backslash escapes).
if(WIN32)
    set(MERVIN_RC_ICON ${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/mervin-icon.ico)
    configure_file(
        ${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/mervin.rc.in
        ${CMAKE_BINARY_DIR}/generated/mervin.rc
        @ONLY)
endif()

# ---- mervin_core: rendering + IPC/single-instance core (GUI-free, testable) -
# Holds all MuPDF usage AND the GUI-free IPC / single-instance core so the test
# targets can link it without pulling in the widgets executable.
add_library(mervin_core STATIC
    src/render/RenderTypes.h
    src/render/ComfortTransform.cpp
    src/render/ComfortTransform.h
    src/render/Document.cpp
    src/render/Document.h
    src/render/RenderEngine.cpp
    src/render/RenderEngine.h
    src/render/OpenPrefetch.cpp
    src/render/OpenPrefetch.h
    src/render/MuPdfLocks.h
    src/render/PageCache.cpp
    src/render/PageCache.h
    src/render/PreviewLayer.cpp
    src/render/PreviewLayer.h
    src/render/ViewerQueries.cpp
    src/render/ViewerQueries.h
    src/render/DocumentSearch.cpp
    src/render/DocumentSearch.h
    src/render/TextIndex.cpp
    src/render/TextIndex.h
    src/render/ContentSearch.cpp
    src/render/ContentSearch.h
    src/render/OcrService.cpp
    src/render/OcrService.h
    src/render/ThumbnailCache.h
    src/render/SelectionModel.h
    src/render/MeasureTypes.h
    src/render/MeasureMath.h
    src/render/MeasureModel.h
    src/render/MeasureContent.cpp
    src/render/MeasureContent.h
    src/render/FormTypes.h
    src/render/FormModel.cpp
    src/render/FormModel.h
    src/render/AnnotTypes.h
    src/render/AnnotModel.cpp
    src/render/AnnotModel.h
    src/ocr/TessdataManager.cpp
    src/ocr/TessdataManager.h
    src/ocr/TessdataFile.cpp
    src/ocr/TessdataFile.h
    src/ocr/OcrLanguageMapping.cpp
    src/ocr/OcrLanguageMapping.h
    src/ocr/OcrProvisioner.cpp
    src/ocr/OcrProvisioner.h
    src/session/SessionStore.cpp
    src/session/SessionStore.h
    src/session/SessionEnd.cpp
    src/session/SessionEnd.h
    src/session/StartupPlan.cpp
    src/session/StartupPlan.h
    src/session/ClosedTabStack.cpp
    src/session/ClosedTabStack.h
    src/render/ViewLayout.cpp
    src/render/ViewLayout.h
    src/render/ZoomAnimation.cpp
    src/render/ZoomAnimation.h
    src/print/PageRange.cpp
    src/print/PageRange.h
    src/print/PrintLayout.cpp
    src/print/PrintLayout.h
    src/print/PrintPreferences.cpp
    src/print/PrintPreferences.h
    src/net/UrlOpen.cpp
    src/net/UrlOpen.h
    src/net/UrlDownload.cpp
    src/net/UrlDownload.h
    src/net/UrlDownloadLocation.h
    src/merge/MergePlan.cpp
    src/merge/MergePlan.h
    src/merge/RowMoves.h
    src/extract/ExtractPlan.cpp
    src/extract/ExtractPlan.h
    src/config/ConfigPaths.cpp
    src/config/ConfigPaths.h
    src/config/Settings.cpp
    src/config/Settings.h
    src/io/AppFiles.cpp
    src/io/AppFiles.h
    src/io/Background.cpp
    src/io/Background.h
    src/io/FileFacts.h
    src/io/FileProbe.cpp
    src/io/SourceStamp.cpp
    src/io/SourceStamp.h
    src/io/FileProbe.h
    src/io/JobContext.cpp
    src/io/JobContext.h
    src/io/MemoryFiles.cpp
    src/io/MemoryFiles.h
    src/io/SaveCheck.cpp
    src/io/SaveCheck.h
    src/recent/RecentEntry.h
    src/recent/ViewState.h
    src/recent/PathKey.h
    src/recent/MountTable.cpp
    src/recent/MountTable.h
    src/recent/RecentStore.cpp
    src/recent/RecentStore.h
    src/recent/ViewStateStore.cpp
    src/recent/ViewStateStore.h
    src/ipc/Handoff.cpp
    src/ipc/Handoff.h
    src/ipc/Message.cpp
    src/ipc/Message.h
    src/ipc/PipeName.cpp
    src/ipc/PipeName.h
    src/ipc/SingleInstanceServer.cpp
    src/ipc/SingleInstanceServer.h
    src/security/QpdfService.cpp
    src/security/QpdfService.h
    src/security/AtomicPdfWriter.cpp
    src/security/AtomicPdfWriter.h
    src/io/DestinationConsent.cpp
    src/io/DestinationConsent.h
    src/security/DocumentOutput.cpp
    src/security/DocumentOutput.h
    src/security/MeasurementPages.cpp
    src/security/MeasurementPages.h
    src/security/PageOps.cpp
    src/security/PageOps.h
    src/security/QpdfSource.cpp
    src/security/QpdfSource.h
    src/security/QpdfWorker.cpp
    src/security/QpdfWorker.h
    src/security/MeasureExport.cpp
    src/security/MeasureExport.h
    src/platform/PlatformIntegration.h
    src/platform/FileClipboard.cpp
    src/platform/FileClipboard.h
    src/platform/ExternalOpen.cpp
    src/platform/ExternalOpen.h
    src/i18n/UiLanguage.cpp
    src/i18n/UiLanguage.h
    # The colour vocabulary. Values only (QColor/QPalette, no widgets), so it
    # lives here rather than in the application target: the widget-level test
    # targets compile app sources that read it, and this way they get it from
    # mervin_core instead of each listing it separately.
    src/ui/ThemeTokens.cpp
    src/ui/ThemeTokens.h
)
set_target_properties(mervin_core PROPERTIES AUTOMOC ON)
target_include_directories(mervin_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_BINARY_DIR}/generated)
target_link_libraries(mervin_core
    PUBLIC Qt6::Core Qt6::Gui Qt6::Network
    PRIVATE MuPDF::MuPDF tomlplusplus::tomlplusplus qpdf::libqpdf)

# Default-PDF-app integration is platform-specific. Windows uses package identity
# or HKCU registry capabilities; other platforms use xdg-mime
# (DesktopIntegration.cpp). Both define mervin::PlatformIntegration.
if(WIN32)
    target_sources(mervin_core PRIVATE src/platform/win/WindowsIntegration.cpp)
    # advapi32 reads the single-instance pipe server's token (ipc/Handoff.cpp).
    target_link_libraries(mervin_core PRIVATE shlwapi advapi32 shell32 ole32)
else()
    target_sources(mervin_core PRIVATE src/platform/linux/DesktopIntegration.cpp)
endif()

# ---- mervin_icons: the Lucide icon set ---------------------------------------
# Icons.cpp renders the vendored Lucide SVGs (resources/icons/lucide, ISC). It is
# a library of its own so the application and every test that paints icons link
# one copy of the renderer, and the Qt resource holding the SVGs travels with it.
add_library(mervin_icons STATIC
    src/ui/Icons.cpp
    src/ui/Icons.h
    src/ui/IconList.h)
target_include_directories(mervin_icons PUBLIC src)
target_link_libraries(mervin_icons PUBLIC Qt6::Gui PRIVATE Qt6::Svg Qt6::Widgets)
file(GLOB MERVIN_LUCIDE_SVGS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/lucide/*.svg")
qt_add_resources(mervin_icons "lucide_icons"
    PREFIX "/icons/lucide"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/lucide"
    FILES ${MERVIN_LUCIDE_SVGS})

# Use the approved PNG frames on every platform without an ICO image plugin.
file(GLOB MERVIN_APP_ICON_FRAMES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons/mervin-icon/*.png")
qt_add_resources(mervin_icons "app_icon"
    PREFIX "/icons"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/resources/icons"
    FILES resources/icons/mervin-icon.png ${MERVIN_APP_ICON_FRAMES})

# Shared viewer implementation for the application and widget regressions.
add_library(mervin_viewer STATIC
    src/ui/ViewerWidget.cpp
    src/ui/ViewerWidget.h
    src/ui/ViewerQueryTools.cpp
    src/ui/ViewerDocumentTools.cpp
    src/ui/ViewerMeasurements.cpp
    src/ui/AnnotPopup.cpp
    src/ui/AnnotPopup.h
    src/ui/PanelStack.cpp
    src/ui/PanelStack.h
    src/ui/PdfPropertiesPopup.cpp
    src/ui/PdfPropertiesPopup.h
)
target_link_libraries(mervin_viewer PUBLIC mervin_core mervin_icons Qt6::Widgets)

# ---- MervinPDF: the application --------------------------------------------
add_library(mervin_app STATIC
    src/app/Relaunch.cpp
    src/app/Relaunch.h
    src/app/WindowManager.cpp
    src/app/WindowManager.h
    src/dialogs/FirstRunDialog.cpp
    src/dialogs/FirstRunDialog.h
    src/ui/LanguageCombo.cpp
    src/ui/LanguageCombo.h
    src/ui/DocumentActions.cpp
    src/ui/CloseFlow.cpp
    src/ui/CloseFlow.h
    src/ui/MainWindow.cpp
    src/ui/MainWindowLifecycle.cpp
    src/ui/MainWindow.h
    src/ui/SidebarLayout.h
    src/ui/OpenPdfDialog.cpp
    src/ui/OpenPdfDialog.h
    src/ui/Theme.cpp
    src/ui/Theme.h
    src/ui/WindowPlacement.cpp
    src/ui/WindowPlacement.h
    src/ui/DocumentThemePicker.cpp
    src/ui/DocumentThemePicker.h
    src/ui/ThemeCard.cpp
    src/ui/ThemeCard.h
    src/ui/UiThemePicker.cpp
    src/ui/UiThemePicker.h
    src/ui/RecentFilesPanel.cpp
    src/ui/RecentFilesPanel.h
    src/ui/DetachableTabBar.cpp
    src/ui/DetachableTabBar.h
    src/ui/OutlineSidebar.cpp
    src/ui/OutlineSidebar.h
    src/ui/ThumbnailSidebar.cpp
    src/ui/ThumbnailSidebar.h
    src/ui/CommentsSidebar.cpp
    src/ui/CommentsSidebar.h
    src/ui/TabPage.cpp
    src/ui/TabPage.h
    src/ui/StillPicture.cpp
    src/ui/StillPicture.h
    src/ui/WaitBar.cpp
    src/ui/WaitBar.h
    src/ui/MeasureTypes.h
    src/ui/AnnotPanel.cpp
    src/ui/AnnotPanel.h
    src/dialogs/ExportMeasureDialog.cpp
    src/dialogs/ExportMeasureDialog.h
    src/ui/MeasurePanel.cpp
    src/ui/MeasurePanel.h
    src/ui/FindCard.cpp
    src/ui/FindCard.h
    src/ui/RecentSearchField.cpp
    src/ui/RecentSearchField.h
    src/ui/SearchLineEdit.cpp
    src/ui/SearchLineEdit.h
    src/ui/FileContextMenu.cpp
    src/ui/FileContextMenu.h
    src/dialogs/PrintDialog.cpp
    src/dialogs/PrintDialog.h
    src/dialogs/PrintPasswordDialog.cpp
    src/dialogs/PrintPasswordDialog.h
    src/print/PrintOutput.cpp
    src/print/PrintOutput.h
    src/print/PrintPreviewWidget.cpp
    src/print/PrintPreviewWidget.h
    src/print/PrintServer.cpp
    src/print/PrintServer.h
    src/print/PrinterPreparation.cpp
    src/print/PrinterPreparation.h
    src/print/PrinterSearch.cpp
    src/print/PrinterSearch.h
    src/dialogs/SettingsDialog.cpp
    src/dialogs/SettingsDialog.h
    src/dialogs/SecurityDialog.cpp
    src/dialogs/SecurityDialog.h
    src/dialogs/OcrPopup.cpp
    src/dialogs/OcrPopup.h
    src/dialogs/CalibrationDialog.cpp
    src/dialogs/CalibrationDialog.h
    src/dialogs/ManageLanguagesDialog.cpp
    src/dialogs/ManageLanguagesDialog.h
    src/dialogs/MergeDialog.cpp
    src/dialogs/MergeDialog.h
    src/dialogs/RowList.cpp
    src/dialogs/RowList.h
    src/dialogs/ExtractDialog.cpp
    src/dialogs/ExtractDialog.h
    src/dialogs/ExtractStrip.cpp
    src/dialogs/ExtractStrip.h
    src/dialogs/ContentScroll.cpp
    src/dialogs/ContentScroll.h
    src/dialogs/LayoutMinimum.cpp
    src/dialogs/LayoutMinimum.h
    src/update/Installer.cpp
    src/update/Installer.h
    src/update/ReleaseConfig.h
    src/update/UpdatePlan.cpp
    src/update/UpdatePlan.h
    src/update/Updater.cpp
    src/update/Updater.h
)
qt_add_executable(MervinPDF src/main.cpp)
target_compile_definitions(mervin_core PRIVATE MERVIN_QPDF_EXECUTABLE="$<TARGET_FILE_NAME:MervinPDF>")
# ASan reserves terabytes of virtual shadow memory before main. Its executable
# cannot run under the production 1 GiB address-space limit. Tests must launch an
# ordinary build of the same application revision; the instrumented parent keeps
# all IPC, destination checks and publication under ASan. Release builds have no
# executable override and always use their own installed application.
set(MERVIN_TEST_QPDF_EXECUTABLE "" CACHE FILEPATH "Same-revision unsanitized application for ASan tests")
if(CMAKE_CXX_FLAGS MATCHES "-fsanitize=[^ ]*address")
    if(NOT MERVIN_BUILD_TESTS OR NOT IS_ABSOLUTE "${MERVIN_TEST_QPDF_EXECUTABLE}"
       OR NOT EXISTS "${MERVIN_TEST_QPDF_EXECUTABLE}")
        message(FATAL_ERROR "ASan tests require MERVIN_TEST_QPDF_EXECUTABLE pointing to an unsanitized build of this revision. Worker resource limits are not relaxed for ASan.")
    endif()
    target_compile_definitions(mervin_core PRIVATE MERVIN_TEST_QPDF_EXECUTABLE="${MERVIN_TEST_QPDF_EXECUTABLE}")
elseif(MERVIN_TEST_QPDF_EXECUTABLE)
    message(FATAL_ERROR "MERVIN_TEST_QPDF_EXECUTABLE is allowed only in ASan test builds.")
endif()
target_link_libraries(MervinPDF PRIVATE mervin_app)
target_link_libraries(mervin_app PUBLIC mervin_viewer mervin_core mervin_icons Qt6::Widgets Qt6::Network
    Qt6::PrintSupport)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Only Qt's private print support API creates the print support without asking
    # the print server (printing::loadPrintSupport). Its header includes only public
    # headers, while the Qt6::PrintSupportPrivate target also requires the CUPS
    # development package, so only the header directory is added.
    get_target_property(_mervin_print_include Qt6::PrintSupport INTERFACE_INCLUDE_DIRECTORIES)
    list(GET _mervin_print_include 0 _mervin_print_include)
    set(_mervin_print_qpa "${_mervin_print_include}/${Qt6PrintSupport_VERSION}/QtPrintSupport")
    if(NOT EXISTS "${_mervin_print_qpa}/qpa/qplatformprintplugin.h")
        message(FATAL_ERROR "Qt's private print support headers are missing from ${_mervin_print_qpa}. "
                            "Install them, for example with qt6-base-private-dev on Ubuntu.")
    endif()
    target_include_directories(mervin_app PRIVATE "${_mervin_print_qpa}")
    # Printer searches and print jobs find CUPS's functions in the libcups that Qt's
    # print support loads (printing::refusingPasswords, printing::queueState), so they
    # need no CUPS development package either.
    target_link_libraries(mervin_app PRIVATE ${CMAKE_DL_LIBS})
endif()

# The Linux package this build is for, which is how the in-app updater knows to
# install a new .deb or .rpm (Windows installs and AppImages are recognised at
# runtime instead). release.yml sets it for the package jobs; leave it empty for
# every other build so a dev build never tries to replace a system package.
set(MERVIN_PACKAGE_FORMAT "" CACHE STRING "Linux package this build is for: deb, rpm, or empty")
set_property(CACHE MERVIN_PACKAGE_FORMAT PROPERTY STRINGS "" deb rpm)
if(NOT MERVIN_PACKAGE_FORMAT MATCHES "^(|deb|rpm)$")
    message(FATAL_ERROR "MERVIN_PACKAGE_FORMAT must be deb, rpm, or empty (got '${MERVIN_PACKAGE_FORMAT}')")
endif()
target_compile_definitions(mervin_app PRIVATE MERVIN_PACKAGE_FORMAT="${MERVIN_PACKAGE_FORMAT}")

# Embed the application icon + version info (generated above) as a Win32
# resource so Explorer, the Start menu, and the "default app for .pdf" picker
# show the icon, and "Open with" / Default apps show the FileDescription name
# "Mervin PDF" instead of the bare filename. The running window/taskbar icon is
# set separately at runtime via QApplication::setWindowIcon. MSVC compiles the
# .rc automatically. The ICO and runtime PNG frames contain the same artwork.
if(WIN32)
    target_sources(MervinPDF PRIVATE ${CMAKE_BINARY_DIR}/generated/mervin.rc)
    # Native caption colour defaults (DwmSetWindowAttribute in MainWindow.cpp).
    target_link_libraries(mervin_app PUBLIC comctl32 dwmapi ole32 shell32 uuid winspool)
    # MSI runs this before installing any payload, so it uses only Windows DLLs
    # and a static CRT, independently of the application's Qt/runtime files.
    add_library(MervinInstallerActions SHARED packaging/wix/CloseMervin.cpp)
    target_include_directories(MervinInstallerActions PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    target_link_libraries(MervinInstallerActions PRIVATE msi user32 bcrypt)
    set_target_properties(MervinInstallerActions PROPERTIES
        AUTOMOC OFF AUTOUIC OFF AUTORCC OFF
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Build as a Windows GUI (no-console) app by DEFAULT so launching Mervin never
# pops up a stray terminal window behind it (a console-subsystem exe makes Windows
# allocate a console on every launch - from Explorer, the Start menu, or a file
# double-click). qDebug()/stderr is NOT lost in dev: main.cpp calls
# AttachConsole(ATTACH_PARENT_PROCESS) so output still appears when Mervin is run
# from an existing terminal. Set -DMERVIN_WIN32_SUBSYSTEM=OFF for a pure
# console-subsystem build. Windows-only; WIN32_EXECUTABLE is a no-op elsewhere.
option(MERVIN_WIN32_SUBSYSTEM "Build MervinPDF as a Windows GUI app (no console)" ON)
if(WIN32)
    set_target_properties(MervinPDF PROPERTIES WIN32_EXECUTABLE ${MERVIN_WIN32_SUBSYSTEM})
endif()

# ---- Translations ------------------------------------------------------------
# lupdate reads the app's sources into i18n/mervin_<id>.ts (run the
# update_translations target by hand; see docs/TRANSLATING.md). The build turns
# each .ts into a .qm and compiles it into mervin_core under :/i18n, so every
# package format and the tests carry the catalogs without install rules.
# mervin_en.ts holds only English plural forms ("%n pages"). Unfinished
# messages are left out, so they show in English instead of as drafts.
# Standard widget text comes from Qt where available. Missing upstream
# languages have maintained supplements for Qt's controls and dialogs.
if(QT_INTERNAL_ABSOLUTE_TRANSLATIONS_DIR)
    set(MERVIN_QT_TRANSLATIONS_DIR "${QT_INTERNAL_ABSOLUTE_TRANSLATIONS_DIR}")
else()
    set(MERVIN_QT_TRANSLATIONS_DIR "${QT6_INSTALL_PREFIX}/${QT6_INSTALL_TRANSLATIONS}")
endif()
set(MERVIN_QT_CATALOGS "")
set(MERVIN_QT_SUPPLEMENTS "")
foreach(lang IN LISTS QT_I18N_TRANSLATED_LANGUAGES)
    set(qt_catalog "${MERVIN_QT_TRANSLATIONS_DIR}/qtbase_${lang}.qm")
    set(supplement "${CMAKE_CURRENT_SOURCE_DIR}/i18n/qt/qtbase_${lang}.ts")
    if(EXISTS "${qt_catalog}")
        list(APPEND MERVIN_QT_CATALOGS "${qt_catalog}")
    endif()
    if(EXISTS "${supplement}")
        list(APPEND MERVIN_QT_SUPPLEMENTS "${supplement}")
    elseif(NOT EXISTS "${qt_catalog}")
        message(FATAL_ERROR
            "No standard-widget translation for ${lang}. Install Qt's translation "
            "catalog qtbase_${lang}.qm, or provide the reviewed supplement "
            "${supplement}. See docs/TRANSLATING.md.")
    endif()
endforeach()
foreach(qt_catalog IN LISTS MERVIN_QT_CATALOGS)
    get_filename_component(qt_name "${qt_catalog}" NAME)
    set_source_files_properties("${qt_catalog}" PROPERTIES QT_RESOURCE_ALIAS "${qt_name}")
endforeach()
if(MERVIN_QT_SUPPLEMENTS)
    qt_add_lrelease(
        TS_FILES ${MERVIN_QT_SUPPLEMENTS}
        LRELEASE_TARGET mervin_qt_lrelease
        OPTIONS -nounfinished
        QM_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/i18n-qt"
        QM_FILES_OUTPUT_VARIABLE supplement_qms)
    # Retain upstream internal diagnostics while filling gaps in dialog text.
    foreach(qt_catalog IN LISTS supplement_qms)
        get_filename_component(qt_name "${qt_catalog}" NAME)
        string(REPLACE "qtbase_" "qtbase_supplement_" qt_name "${qt_name}")
        set_source_files_properties("${qt_catalog}" PROPERTIES QT_RESOURCE_ALIAS "${qt_name}")
    endforeach()
    list(APPEND MERVIN_QT_CATALOGS ${supplement_qms})
endif()
qt_add_resources(mervin_core mervin_qt_translations
    PREFIX "/i18n"
    FILES ${MERVIN_QT_CATALOGS})
# tests/CMakeLists.txt runs lupdate the same way for its catalog check.
set(MERVIN_LUPDATE_OPTIONS -locations none -no-obsolete)
qt_add_translations(
    TARGETS mervin_core
    SOURCE_TARGETS mervin_core mervin_icons mervin_viewer mervin_app MervinPDF
    TS_FILE_BASE mervin
    TS_FILE_DIR i18n
    LUPDATE_OPTIONS ${MERVIN_LUPDATE_OPTIONS}
    LRELEASE_OPTIONS -nounfinished)

# ---- Tests -----------------------------------------------------------------
if(MERVIN_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ---- Linux install rules + packaging (.deb / .rpm via CPack) ----------------
# The CI jobs build with -DMERVIN_WIN32_SUBSYSTEM unused here and run
# `cpack -G DEB` / `cpack -G RPM` (generator chosen at pack time). Desktop entry,
# icon, MIME and AppStream metainfo all install under
# /usr so file managers, menus, and "Open with" pick Mervin up.
if(UNIX AND NOT APPLE)
    include(GNUInstallDirs)

    option(MERVIN_BUNDLE_LINUX_RUNTIME "Install a private application and Qt runtime" OFF)
    if(MERVIN_BUNDLE_LINUX_RUNTIME)
        if(Qt6_VERSION VERSION_LESS "6.12.0")
            message(FATAL_ERROR "Linux runtime bundling requires Qt 6.12.0 or newer.")
        endif()
        # Keep the application runtime out of the distribution's shared Qt paths.
        # A fixed relative layout also lets AppImage reuse the installed tree.
        set(MERVIN_LINUX_RUNTIME_DIR "lib/mervin-pdf")
        set(MERVIN_LINUX_DEPENDENCY_PREFIX "")
        if(VCPKG_INSTALLED_DIR AND VCPKG_TARGET_TRIPLET)
            set(MERVIN_LINUX_DEPENDENCY_PREFIX
                "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")
            install(DIRECTORY "${MERVIN_LINUX_DEPENDENCY_PREFIX}/share/"
                DESTINATION "${CMAKE_INSTALL_DATADIR}/doc/mervin-pdf/licenses/vcpkg"
                FILES_MATCHING PATTERN copyright PATTERN "*LICENSE*" PATTERN "*NOTICE*")
        endif()
        set_target_properties(MervinPDF PROPERTIES
            INSTALL_RPATH "$ORIGIN/../lib"
            INSTALL_RPATH_USE_LINK_PATH FALSE)
        # RPATH covers indirect dependencies too, including vcpkg libraries
        # without their own search paths. It avoids exporting LD_LIBRARY_PATH
        # into browsers or other applications started by Mervin.
        target_link_options(MervinPDF PRIVATE "LINKER:--disable-new-dtags")
        install(TARGETS MervinPDF RUNTIME DESTINATION "${MERVIN_LINUX_RUNTIME_DIR}/bin")
        configure_file(packaging/linux/MervinPDF.in generated/MervinPDF-launcher @ONLY)
        install(PROGRAMS "${CMAKE_BINARY_DIR}/generated/MervinPDF-launcher"
                DESTINATION ${CMAKE_INSTALL_BINDIR} RENAME MervinPDF)
        configure_file(packaging/linux/deploy-runtime.cmake.in
            generated/deploy-linux-runtime.cmake @ONLY)
        file(READ "${CMAKE_BINARY_DIR}/generated/deploy-linux-runtime.cmake"
             _mervin_deploy_content)
        qt_policy(SET QTP0008 NEW)
        qt_generate_deploy_script(TARGET MervinPDF
            OUTPUT_SCRIPT _mervin_deploy_script CONTENT "${_mervin_deploy_content}")
        install(SCRIPT "${_mervin_deploy_script}")
    else()
        install(TARGETS MervinPDF RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    endif()
    install(FILES packaging/linux/mervin-pdf.desktop
            DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES ${CMAKE_BINARY_DIR}/generated/mervin-pdf.metainfo.xml
            DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
    install(FILES resources/icons/mervin-icon.png
            DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps
            RENAME mervin-pdf.png)
    # hicolor indexes these raster sizes. Other ICO sizes stay in Qt resources.
    set(MERVIN_LINUX_ICON_SIZES 16 24 32 36 48 64 72 96 128)
    foreach(icon_size IN LISTS MERVIN_LINUX_ICON_SIZES)
        install(FILES resources/icons/mervin-icon/${icon_size}.png
                DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/${icon_size}x${icon_size}/apps
                RENAME mervin-pdf.png)
    endforeach()
    install(FILES resources/icons/mervin-icon.svg
            DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
            RENAME mervin-pdf.svg)
    install(FILES LICENSE THIRD_PARTY_LICENSES.md
            DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/mervin-pdf)
    install(DIRECTORY licenses/
            DESTINATION ${CMAKE_INSTALL_DATADIR}/doc/mervin-pdf/licenses)

    # ---- Shared package metadata (sourced from cmake/Version.cmake) ----------
    set(CPACK_PACKAGE_NAME "mervin-pdf")
    set(CPACK_PACKAGE_VERSION "${MERVIN_VERSION}")
    set(CPACK_PACKAGE_VENDOR "${MERVIN_ORG_NAME}")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A lightweight, trustworthy PDF reader")
    set(CPACK_PACKAGE_CONTACT "Mervin PDF maintainers <289399892+lincarl@users.noreply.github.com>")
    set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/lincarl/mervin-pdf")
    set(CPACK_PACKAGING_INSTALL_PREFIX "/usr")
    set(CPACK_STRIP_FILES ON)
    set(CPACK_PACKAGE_FILE_NAME "mervin-pdf_${MERVIN_VERSION}_amd64")

    # ---- DEB (dpkg-shlibdeps resolves external shared libraries) ------------
    set(CPACK_DEBIAN_PACKAGE_MAINTAINER "${CPACK_PACKAGE_CONTACT}")
    set(CPACK_DEBIAN_PACKAGE_VERSION "${MERVIN_PACKAGE_VERSION}")
    set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
    set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
    set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
    set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "${CPACK_PACKAGE_HOMEPAGE_URL}")
    set(CPACK_DEBIAN_PACKAGE_CONTROL_EXTRA
        "${CMAKE_SOURCE_DIR}/packaging/linux/postinst;${CMAKE_SOURCE_DIR}/packaging/linux/postrm")
    if(MERVIN_BUNDLE_LINUX_RUNTIME)
        set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS_PRIVATE_DIRS
            "/usr/${MERVIN_LINUX_RUNTIME_DIR}/lib")
        set(CPACK_DEBIAN_PACKAGE_GENERATE_SHLIBS OFF)
        # The official Qt TLS plugin loads OpenSSL with dlopen, which ELF
        # dependency scanning cannot see. Trust roots remain OS-managed.
        set(CPACK_DEBIAN_PACKAGE_DEPENDS "libssl3t64, ca-certificates")
    endif()

    # ---- RPM (rpmdeps AUTOREQ auto-resolves the runtime deps) ----------------
    set(CPACK_RPM_PACKAGE_LICENSE "AGPL-3.0-only")
    set(CPACK_RPM_PACKAGE_VERSION "${MERVIN_PACKAGE_VERSION}")
    set(CPACK_RPM_PACKAGE_GROUP "Applications/Productivity")
    set(CPACK_RPM_PACKAGE_AUTOREQ ON)
    if(MERVIN_BUNDLE_LINUX_RUNTIME)
        set(CPACK_RPM_PACKAGE_REQUIRES "openssl-libs, ca-certificates")
        list(APPEND CPACK_PRE_BUILD_SCRIPTS
            "${CMAKE_CURRENT_SOURCE_DIR}/packaging/linux/package-runtime.cmake")
    endif()
    set(CPACK_RPM_PACKAGE_URL "${CPACK_PACKAGE_HOMEPAGE_URL}")
    set(CPACK_RPM_FILE_NAME "mervin-pdf-${MERVIN_VERSION}.x86_64.rpm")
    set(CPACK_RPM_POST_INSTALL_SCRIPT_FILE "${CMAKE_SOURCE_DIR}/packaging/linux/rpm-post.sh")
    set(CPACK_RPM_POST_UNINSTALL_SCRIPT_FILE "${CMAKE_SOURCE_DIR}/packaging/linux/rpm-postun.sh")
    # Don't claim ownership of standard freedesktop dirs (avoids rpmbuild file
    # conflicts with filesystem/-provided directories).
    set(CPACK_RPM_EXCLUDE_FROM_AUTO_FILELIST_ADDITION
        "/usr/share/applications" "/usr/share/icons" "/usr/share/icons/hicolor"
        "/usr/share/icons/hicolor/256x256" "/usr/share/icons/hicolor/256x256/apps"
        "/usr/share/icons/hicolor/scalable" "/usr/share/icons/hicolor/scalable/apps"
        "/usr/share/metainfo")
    foreach(icon_size IN LISTS MERVIN_LINUX_ICON_SIZES)
        list(APPEND CPACK_RPM_EXCLUDE_FROM_AUTO_FILELIST_ADDITION
            "/usr/share/icons/hicolor/${icon_size}x${icon_size}"
            "/usr/share/icons/hicolor/${icon_size}x${icon_size}/apps")
    endforeach()

    include(CPack)
endif()
