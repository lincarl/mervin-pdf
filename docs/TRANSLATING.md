# Translating Mervin PDF

Mervin's UI text is written in English in the source code. Every other language
has a Qt Linguist catalog in `i18n/`, named `mervin_<id>.ts`, where `<id>` is Qt's
locale ID, such as `sv` for Swedish and `zh_CN` for Simplified Chinese.
Montenegrin uses the explicit app ID `cnr`, described below. The build
compiles the catalogs into the application, so there are no translation files to
install. [design.md](design.md#ui-languages) explains how Mervin picks and loads a
language.

The translations are drafted with AI or machine translation and reviewed against
the English source before they are marked finished. Structural checks do not
replace linguistic review. Native-speaker review remains useful for terminology
and natural phrasing.

The app ships 53 UI languages. European coverage includes national and EU official
languages, both Norwegian written standards, European Portuguese, Romansh, and
national languages of transcontinental countries. Regional and minority languages
are outside this expansion, except languages that are national elsewhere, such as
Catalan in Andorra. Japanese, Korean, Arabic, Hindi, Indonesian, Vietnamese, Thai,
Brazilian Portuguese, Simplified Chinese and Traditional Chinese are also included.
Traditional Chinese uses `zh_TW` and Taiwan terminology. Taiwan, Hong Kong, Macao
and explicit Traditional Han OS preferences select this catalog. Its first-run
OCR model is `chi_tra.traineddata`, following the existing language and script
mapping rules.

## English is the source of truth

Base every existing translation, revision and new language directly on the current
English source text and its translator notes. Do not translate from another
translation. If the English wording or intended behavior is unclear, clarify it
in the source before translating it. Preserve conditions such as "if left empty"
and "defaults to", and distinguish actions such as removing a setting from merely
ignoring it.

Prefer short, clear UI text and translations. Use concise labels and remove
unnecessary words. Preserve the meaning, conditions and established terminology;
do not force a translation to match the English character count. If a correct,
concise translation needs more room, fix the layout rather than omit information.

The authoritative English strings live in C++ translation calls such as
`tr("Reset")`. `lupdate` copies them into each catalog's `<source>` fields. Edit
the C++ source to change the English text, then regenerate the catalogs.
`mervin_en.ts` contains only English plural forms, not a complete English catalog.

## Explain purpose and intent in the source

Add a `//:` translator comment immediately before the translation call when adding
or changing ambiguous wording, technical terms, placeholders, destructive actions
or security text. Review the existing comment when revising a translation. A class
name identifies the component but does not explain what the user sees or does.

Explain where the text appears, what action or state it describes, and any
distinction that affects its meaning. For each placeholder, describe its value
and give a representative example when useful. For destructive actions, state
what is removed and what remains. For security text, explain the password or
permission involved and what an empty field means. Straightforward labels need
no comment that merely repeats their text.

```cpp
//: Placeholder in the owner-password field while a permission below is not
//: allowed. If empty, Mervin protects the permission settings with a random
//: owner password that nobody is told. The user can enter one instead.
const QString ownerIsRandom = tr("defaults to a random password");
```

`lupdate` copies these comments into `<extracomment>`. Keep explanations specific
to a string in its source comment rather than editing the extracted comment in
the catalog. `lupdate` reads a comment's backslashes as escapes, so `\\server\docs`
arrives as `\serverdocs`. Describe a Windows path in words instead. Qt 6.10's
`lupdate` drops a comment that opens a brace-less `if` or `for` body inside a lambda
passed as an argument, so put braces around such a body. When a fix reveals a
reusable translation lesson, add it to this guide in the same change so later
translators and agents can apply it.

When a command moves out of a menu, update its translator notes and remove
unneeded menu mnemonic markers. Reuse its existing toolbar wording and
translations when the meaning is unchanged.

## Terminology

Use the same term for the same concept throughout each language. These meanings
guide the choice of words, even when the English term has several translations.
Before translating a new message, look up how each catalog already translates its
key words, such as "encrypted" or "merged", and reuse those words. A correct
synonym still reads as a different concept next to the existing text.

| English term | Meaning in Mervin |
| --- | --- |
| Open password | Password needed to open an encrypted PDF. An empty value means no open password is required. |
| Owner password | Password guarding the PDF permission settings. An empty field uses the open password while every permission is allowed, and a random password nobody is told otherwise. It does not refer to an account owner. |
| Permissions | PDF flags for printing, copying, modifying and annotating. Mervin does not enforce these flags. |
| Measure | The measuring tool, which measures distances, paths, areas and angles on the page. Use the verb or the word for measuring, not a noun for a step, a unit, a size or an event. Each label may take its natural form, such as an imperative for the action and a verbal noun for the panel title. |
| Scale | Drawing scale, such as 1:100, used to convert page distances to real distances. Distinguish it from the viewer's zoom level. |
| Calibrate | Set the drawing scale using a line of known real length. |
| Reset calibration | Remove the user's scale override and restore the scale embedded in the PDF. |
| OCR script | A writing system, such as Latin or Cyrillic, rather than a program or text detection. |
| Print server | The system service, such as CUPS, that takes print jobs for printers. It can ask for the user name and password of an account it knows, which is not a PDF password. |

Short labels need their interface context. A search "match" is an occurrence of
the query, and "Match case" distinguishes uppercase and lowercase letters.
"Close to tray" describes keeping the application running in the notification
area. "Strip Owner Restrictions" removes PDF permission restrictions. Font names
such as "Light" and "Black" describe weight, while "Sat" in a color dialog means
saturation. Review these senses against the English notes.

In print dialogs, "Collate" groups pages into complete copies, and "facing pages"
means pairs of pages shown together. In font dialogs, preserve the distinction
between writing systems, such as Malayalam and Malay. Review reused Qt text
against these meanings as well.

For print layouts, distinguish a document page from a physical paper sheet. A
repeated-page layout puts repetitions of the same source page in grid cells on
one sheet. Copies of the print job repeat the complete selected output. Keep the
two counts distinct, and translate a grid cell as a rectangular layout area.
Rows and columns need each language's own table terminology. Traditional Chinese
uses 列 for rows and 欄 for columns, while Simplified Chinese uses 行 and 列.

Distinguish stopping a wait from finishing a file operation. A drive call can
continue after Stop waiting. A document that remains locked during that call is
temporarily unavailable for use, rather than password-protected. Preserve the
condition that it becomes usable when the drive responds. Follow the source note
for each notice instead of implying that Stop immediately releases the document.

Action titles such as "Split Pages" describe what a tool does. Do not translate
them as completed-result adjectives such as "split pages" or "separated pages".
Use the action form and grammatical case appropriate to the language. Keep
drawing-scale terminology consistent between calibration, tooltips and readouts.
French text uses nonbreaking spaces before question marks and inside guillemets
so punctuation stays with the neighboring word or placeholder.

A printer wait notice names the printer system, which can continue handling a call
after Stop waiting. Distinguish a failure to finish submitting a print job from a
failure to open the document. Earlier pages may already have reached the printer.
A submission warning describes pages sent to the printer system, not a count of
physical sheets. Preserve the possibility that those pages have already printed,
even after cancellation.

Distinguish access-key ampersands from literal conjunctions. The plain menu
heading "Text & Forms" means "Text and Forms". A translation that spells
out the conjunction must not gain an access-key marker. A menu section heading
reuses the words of the items under it, such as the word for forms in Fill Forms
and Highlight Form Fields.

For document failures, keep a failed read separate from a damaged format or a rejected
open password. A read failure means the app could not obtain all the file bytes.
Damage is a format error the reader could not repair. Do not turn an unclassified
reader message into a diagnosis. Follow each source's note for those distinctions.

A processing safety limit is a resource restriction, not a PDF password or a
finding that a document is unsafe. Preserve uncertainty when a worker may have
stopped or exceeded a limit, and keep the suggested smaller-document recovery.

When a status notice explains an automatic action, keep its cause separate from
its effect. Closing a tab after its source file was deleted does not delete the
file. Preserve that order of events instead of attributing the deletion to the app.

An "operation" in a document failure means a software action. Use the same term
as the related failure title, and avoid a medical sense such as surgery when the
language distinguishes these meanings.

Preserve recovery states such as retained, kept, saved and open. A path alone does
not say that the app kept the edits, and a retained copy need not already be open.

For update messages, distinguish an app that updates itself from one whose updates
are managed by Microsoft Store. Naming another update provider does not mean that
updates are disabled. A button that opens that provider must describe opening it,
without implying that the app has checked for updates.

When displaying a release number in translated text, wrap the value in a
left-to-right isolate in code (U+2066 and U+2069). This keeps a suffix such as
`-rc1` after the digits in Arabic. Translators keep the placeholder as written.

In the downloaded-update prompt, Later means install at the next application
start, not after a timed delay. When the explanation names Later or Now, use the
same words as the translated buttons.

When a translation service batches strings, verify each source-to-target pairing.
Matching output counts or separator counts do not prove alignment. Redraft broken
entries individually. Preserve product names, command-line switches, file-filter
patterns and license identifiers. Use the local written standard deliberately,
including Bokmål versus Nynorsk and European versus Brazilian Portuguese.
Translate Chinese written standards independently from English. Use Traditional
Chinese terminology consistently, such as 檔案 for file, 儲存 for save and 列印
for print, rather than converting Simplified Chinese characters mechanically.

## Update the catalogs after a code change

The normal build never changes `i18n/*.ts`. After adding or changing UI text, build
the `update_translations` target:

```bash
cmake --build --preset linux-release --target update_translations
# Windows: cmake --build --preset x64-release --target update_translations
```

It runs `lupdate` over the application's sources and rewrites every catalog. New
strings arrive unfinished, strings the code no longer has are dropped, and no
source line numbers are written, which keeps the diffs small. Review the diff,
translate the new messages, and commit the catalogs together with the code change.
The build needs Qt's LinguistTools for this; see
[BUILDING.md](BUILDING.md#qt-modules-for-the-ui-translations).

## Translate messages

Edit `i18n/mervin_<id>.ts` in Qt Linguist (`linguist`, part of Qt's tools) or in a
text editor. A message looks like this:

```xml
<message>
    <source>Done</source>
    <extracomment>Title of the message after a new file was written.</extracomment>
    <translation type="unfinished"></translation>
</message>
```

Write the translation, then mark the message finished. In Qt Linguist, mark it
done. In a text editor, remove `type="unfinished"`. The build leaves unfinished
messages out, so they show in English rather than as drafts.

Before you commit, build `update_translations` once more. It rewrites the catalogs
in `lupdate`'s exact format and keeps the translations. The `i18n_catalogs` test
compares the files byte for byte, ignoring only line endings. Without that step a
catalog edited by hand or by a script can fail it, for example over a `"` or `'`
that `lupdate` writes as `&quot;` or `&apos;`, or over indentation.

- `<extracomment>` comes from a `//:` comment in the code and explains what the
  text is for. `<comment>` tells apart two messages with the same English text.
- Keep every placeholder. `%1`, `%2` and so on may move within the sentence. `%n`
  is the number in a plural message.
- Keep `&` access-key markers, line breaks and HTML tags. Keep closing punctuation
  such as `:` or `…` in the form the language uses.
- A plural message (`numerus="yes"`) has one `<numerusform>` per plural form of
  the language, two for Swedish and one for Chinese. Qt Linguist shows the right
  number of fields.

Fill every plural slot required by Qt even when the translated wording is
identical. Georgian and Kazakh require two slots and Macedonian three. Missing
slots can make the whole message fall back to English without an `lrelease`
warning. The UI-language test probes representative counts in the compiled files.

## English plural forms

The English source text writes plurals as `%n page(s)`. `mervin_en.ts` holds only
the plural messages, and gives the real English forms:

```xml
<message numerus="yes">
    <source>%n page(s)</source>
    <translation>
        <numerusform>%n page</numerusform>
        <numerusform>%n pages</numerusform>
    </translation>
</message>
```

Fill both forms and mark the message finished whenever `update_translations` adds
one. Until then English shows the `(s)` text, for example "1 page(s)". A singular
form changes every word that agrees with the number, not only the noun, as in
"%n file in %1 already exists. Replace it?".

In other languages, a form can also cover numbers other than the one its English
form names. Russian-style rules put 21 and 31 in the singular form, and Slovenian
puts 101 there. Qt's Macedonian rule puts every number that ends in 1 in the first
form, 11 and 111 included, so that form needs wording that suits singular and plural
counts alike. Check that each form reads correctly for all its numbers. A question
that needs no pronoun, such as "Replace?", helps, and so does a count after a plural
noun phrase, as the Arabic, Irish, Maltese and Macedonian catalogs word Split's
replacement question.

## The i18n_catalogs test

The `i18n_catalogs` CTest test (`cmake/CheckTranslations.cmake`) runs the same
`lupdate` as `update_translations`, on copies in the build directory, and never
changes the committed catalogs. CI runs it on Linux and Windows with Qt 6.12.0 and
on Ubuntu 26.04 with its Qt 6.10. Run it alone with:

```bash
ctest --test-dir build/linux-release -R i18n_catalogs --output-on-failure
```

It fails when:

- `lupdate` warns about a source file. The usual warnings mean a string that can
  never be translated:
  - "Class 'X' lacks Q_OBJECT macro": `tr()` in a class without `Q_OBJECT`. At run
    time that `tr()` looks the text up in another context than the one `lupdate`
    filed it under. Add `Q_OBJECT` to a class declared in a header, or
    `Q_DECLARE_TR_FUNCTIONS(X)` to one in a `.cpp` file, or call
    `QCoreApplication::translate("X", "text")`.
  - "Cannot invoke tr() like this": `tr()` called through an object or pointer.
    Call the class's own `tr()` or `QCoreApplication::translate()`.
- A catalog differs from what `update_translations` would write, because strings
  were added or removed or because the file is not in `lupdate`'s format. Build
  that target, translate any new strings and commit the catalogs.
- A message in any catalog is still unfinished. The test lists the first ten per
  catalog.

`lupdate` reads only the files the current platform builds, so a file under
`src/platform/win` is read on Windows and not on Linux. Text to translate in such a
file would make the catalogs differ between platforms and fail the test on one of
them. Keep it in shared files; `lupdate` reads both branches of an `#ifdef`.

## Check text in the interface

Catalog checks establish that messages are extracted and finished. They do not
prove that a translation preserves the English meaning or fits where it appears.
Review translated wording against the English text and notes, then check its
actual interface context. Do not shorten a translation by dropping a condition or
changing an action just to make it fit.

A path or file name inside a translated sentence needs a bidirectional isolate in the
code (U+2068 before it, U+2069 after it), as the tab's slow load notice and wait bar do
(`fitFileSentence` in `ui/WaitBar`).
Without one, Arabic shows a path's leading slash at the wrong end and can reorder its
folders. Translators keep the placeholder as it is. A long path also needs the code to
mark where it may wrap. Qt allows no line break after a backslash, so a Windows folder
otherwise wraps nowhere, and it can end a line on the `\\` of a network share or the
`/` a path starts with.

`QMessageBox` can wrap a translated sentence while clipping a long filename with
no break opportunities. Polish the message box before measuring its font, then
use `elidedLabelText` to shorten only the filename in the middle to a conservative
share of the available screen width. Keep its bidirectional isolate and the full
translated question. Check the real message box with an unbroken filename, since
a wrapped-label check alone does not establish that the question fits. A printer
name is shortened in the same way, to half the screen width, as in the print job's
message about a printer that is gone: CUPS queue names contain no spaces, so they
have no break opportunities either. Check it with an unbroken queue name wider than
the screen. The Print dialog's preview notice shortens the name in the middle to the
preview's minimum width instead. A folder in
a message box, as in Split's replacement question, goes through `fitFileSentence`
with the same half-screen width. It marks where the folder may wrap and shortens
only a folder name that is still too wide.

Thai writes words without spaces, and Qt finds the line breaks inside a Thai run only
through libthai, which Windows does not have. There a run without spaces cannot wrap.
In a narrow wrapped place, such as the Print dialog's preview notice, keep Thai runs
short, with spaces at phrase boundaries and around a placeholder as Thai writing allows.
Check such text with libthai unavailable, as on Windows.

Run the translation and layout checks after building the test targets. For a
local Linux run, set `mervin_build_dir` to your existing isolated build directory:

```bash
mervin_build_dir=/absolute/path/to/isolated/build
python3 scripts/fetch-test-font.py "$HOME/dev/mervin-layout-fonts"
MERVIN_TEST_FONT="$HOME/dev/mervin-layout-fonts/NotoSansCJKsc-Regular.otf" \
QT_QPA_PLATFORM=offscreen ctest --test-dir "$mervin_build_dir" \
  -R 'i18n_catalogs|i18n_content|tst_text_fit|tst_translation_layout' --output-on-failure
```

With `QT_QPA_PLATFORM=offscreen`, the translation-layout executable supplies a
1536 by 835 logical screen, matching the baseline Linux work area. It checks
every main-menu column at both font sizes in dark and light themes, and that every
window fits the work area. An explicit offscreen configuration remains unchanged.

For offscreen checks at 125 percent scaling, configure the virtual screen as well
as `QT_SCALE_FACTOR=1.25`. Scaling either the suite's logical screen or Qt's default
800 by 800 screen reduces the work area and can produce unrelated sizing failures. Use
`QT_QPA_PLATFORM=offscreen:configfile=<path>` with a screen configuration matching
the 1920 by 1080 physical baseline and its measured available work area. Verify
that Qt reports 1536 by 864 logical pixels and device pixel ratio 1.25. An available
physical area of 1920 by 1032 becomes approximately 1536 by 826 logical pixels. This emulates geometry; native checks still
verify the visible taskbar and window decorations.

For a desktop acceptance run, set `MERVIN_LAYOUT_DESKTOP=baseline` and run the
executable on a real or isolated desktop with a window manager and visible taskbar.
The suite requires 1536 by 864 logical screen pixels at device pixel ratio 1.25,
checks window frames against the actual available work area, and checks footer
actions. At the default font and window size, Settings General must show every
group without scrolling. `MERVIN_LAYOUT_DESKTOP=compact` checks smaller work areas
and verifies that scrolling reaches each General control. In every mode, scrolling
must reach each control and text in a dialog's `ContentScroll`, also at the smallest
size, and the warnings and errors next to the footer must show in full. These modes
show the windows instead of hiding them. Run desktop cases serially so concurrent
windows do not affect placement. Linux runs do not establish Windows-only control fit.

GitHub Actions supplies the same pinned Noto Sans fonts on Linux and Windows.
The fetch script verifies every font and its SIL OFL license by SHA-256. The set
covers extended Latin, Greek, Cyrillic, Armenian, Georgian, Arabic, Devanagari,
Thai and CJK scripts. It includes separate Simplified Chinese, Traditional Chinese,
Japanese and Korean fonts to preserve their Han glyph shapes.

`MERVIN_TEST_FONT` continues to point to `NotoSansCJKsc-Regular.otf`; the test loads
the complete set from the same directory. When the variable is unset, install all
families listed in the test. The suite checks glyph coverage for every application
and supplemental Qt catalog, including all plural forms. Missing glyphs must fail instead of occupying
less space and appearing to fit.

The fonts are test dependencies, not bundled application fonts. At runtime the
app uses installed system fonts. Linux installations need fonts covering the
selected language, such as Noto Sans and the corresponding Noto CJK families.

`tst_translation_layout` opens the eleven custom dialogs in `src/dialogs/`, plus the
measurement and annotation panels, the Recent and main menu toolbar buttons, the
document tab row, and a tab's slow load notice and wait bar in the main window, using
real Qt widgets and the default dark stylesheet. It discovers every
compiled language through `i18n::availableLanguages()` and repeats each scenario at
the default size and at the smallest size a user can resize each dialog to, with
10-point and 15-point base fonts. CTest runs a separate
`tst_translation_layout_<id>` test for each language to keep failures and timeouts
independent. `MERVIN_TEST_LANGUAGE=<id>` selects one language when invoking the
executable directly; without it the executable checks them all. Text with a fixed
pixel font size in the stylesheet retains that size.

The scenarios include both calibration modes, all Settings pages, long filenames,
populated lists, document security states, Split's replacement question and kept-file
warning, print range validation and selected input, native print submission warnings,
the print server's password request with its refusal and its warning about an unencrypted
connection, the Print dialog waiting for a
printer's settings,
failed-page recovery, file and network errors. Toolbar checks scroll every command
into view at compact widths while keeping the main menu visible. The slow
load notice and the wait bar are checked at the main window's narrowest width, with a
long folder and a file name that cannot wrap. The OCR language catalog uses a fake
network reply so the test exercises the real dialog without external requests.
Theme cards use their actual painted caption and indicator rectangles for font
fit and overlap checks. Their caption height follows the current font metrics.
`tst_text_fit` checks that the fitting helper accepts valid layouts and rejects
deliberate clipping. Both tests run through CTest in GitHub Actions without AI.

When adding a dialog or a state with different text, extend
`tests/tst_translation_layout.cpp` with a representative scenario. Add a test
slot and a matching `_data` slot that calls `addLanguageMatrix()`. Include long
placeholder values, error messages and the smallest supported size where they
affect layout. When fixing a clipping problem, add a focused regression case.
Editable values may scroll horizontally, and scrollable lists may extend beyond
their viewport. For other intentional text clipping, record a specific allowance
and its reason in the test. Do not exempt a whole dialog to hide one failure.

Compact windows need wrapping notices and space for complete action labels. Move
an action below its notice when the side-by-side layout cannot fit its translation.
QStatusBar's built-in temporary-message painter cannot wrap; use a wrapped label
for notices that must remain readable at compact widths.

A dialog's minimum size must follow its layout. Qt stops raising a window's minimum
once code sets one, and a minimum measured in the constructor misses later growth,
such as a list gaining its scroll bar or a longer translated choice. Give the
dialog's smallest comfortable size to `followLayoutMinimum()` in
`src/dialogs/LayoutMinimum.h` instead of calling `setMinimumSize()`. Settings sizes
its minimum width from General's controls and the available screen width. Its
pages scroll when the work area cannot hold their contents. Security, Extract,
Delete and Merge put their controls above the footer in a `ContentScroll`
(`src/dialogs/ContentScroll.h`), which scrolls them when the work area cannot hold
them and grows the window toward the work area otherwise. Keep every message that
explains, warns about or holds back the footer's action outside the scrolling part,
beside the action, so it cannot scroll out of view. Include scrollbar width
when sizing a navigation list or a page that can gain a scrollbar, so a shorter
window does not hide a label or a dropdown arrow.

Inside a scroll area, `QFormLayout` can lay out a word-wrapped field for its
preferred width while the field is narrower, cutting off its last lines. Security's
refusal line therefore reports the height it needs at its own width instead of
relying on the form. A label that should stay on one line where space allows still
needs to wrap on a narrower screen. `QLabel` word wrap alone suggests a width of
about 80 characters and wraps such a line everywhere, so Security's summary asks
for the width of its longest line and wraps only below it.

New windows also pass through `keepWindowsOnScreen()` in
`src/ui/WindowPlacement.h`. It fits their native frames to the current screen's
available work area after Qt finishes placement. A layout's minimum still needs
to fit, with scrolling for content that needs more room. Desktop checks must map
the native window after clearing `WA_DontShowOnScreen`, not only capture its
widgets.

Use a layout's minimum height for width when measuring a dialog's minimum.
Its preferred height can include an entire scroll viewport and prevent the
window from shrinking. Elided filename labels with an ignored size policy still
need enough minimum width for the ellipsis when a scrollbar appears.

A message that appears in an open dialog, such as Security's refusal below the owner
password, needs that minimum too, or Qt squeezes the message and the controls below
it. Inside a `ContentScroll`, the content keeps that minimum and scrolls instead.
Show the dialog in the layout scenario before the message appears, as the user
sees it, because growing an open window takes a different path from sizing a new
one. After the message clears, recompute the layout before removing height that
was added for the error. Preserve deliberate user resizing.

Wrapped labels need enough height at the dialog's minimum width, including after
their text changes. Check sibling overlap as well as each label's own text area.
A preview and its navigation can overlap even when both pass individual fitting
checks, so these cases need geometry assertions and screenshot inspection.

For widgets embedded in list items, derive the item's size from its polished
layout. Verify that the item contains its controls and that scrolling can reach
the full content. A child's own text can fit while the list still hides it or
overlaps it with the next row.

For a composite form field, give its nested layout a `SetMinimumSize` constraint.
Qt can allocate less than its minimum size hint near a form's wrapping boundary.
Check widths around that boundary, including with the page scrollbar present,
and verify that the controls fit their field and the field fits its group.

Layout checks cover only the states and widgets the tests exercise. Inspect
custom rendering, native platform dialogs, the separate open-file picker and
untested states manually, and record any remaining verification limits with the
change. These checks do not compare screenshots or establish fitting with every
theme, system font or display scale. Automated checks cannot judge translation
meaning.

## Add a language

1. Add the ID to `I18N_TRANSLATED_LANGUAGES` in `CMakeLists.txt` and a native and
   English name to `kNames` in `src/i18n/UiLanguage.cpp`. The English name must use
   `QT_TRANSLATE_NOOP("UiLanguage", ...)` so search works in the selected language.
2. Provide standard widget translations. Prefer Qt's `qtbase_<id>.qm`. If Qt does
   not provide one or it lacks current dialog contexts, translate `i18n/qt/qt_ui_source.ts` into
   `i18n/qt/qtbase_<id>.ts`. Keep its exact contexts, sources and disambiguation
   comments. Configure fails when neither catalog exists. Kazakh also has a
   supplement because supported Linux distributions omit Qt's Kazakh catalog.
   Arabic, Slovak and Traditional Chinese fill missing current contexts in Qt's
   supplied catalogs. Supplements load after upstream text, preserving its
   translations outside the reference.
3. Build `update_translations`, translate every application message directly from
   English and its comments, then run that target again to normalize the files.
4. Keep the required plural forms. Montenegrin is not a Qt locale, so its files
   are named with `cnr` but their TS language is `sr_Latn_ME` for Qt's compatible
   plural rules. This does not substitute a Serbian translation. The picker uses
   Montenegrin text and an explicit `cnr` language tag selects it. An OS that drops
   unrecognized locale tags may require manual selection. The catalog is Latin;
   an explicit `cnr-Cyrl` preference does not select it.
5. Check font coverage and CJK fallback. `preferLanguageFont()` chooses installed
   Simplified Chinese, Traditional Chinese, Japanese or Korean fonts and removes
   its previous fallback when the UI language changes. It also selects a primary font for these languages
   and Arabic and Thai so controls size themselves for
   the script's height. It preserves size and weight and restores the original
   font families when returning to other languages. Add pinned test fonts if a
   new script needs them.
6. Run the catalog, content, picker and layout checks. Inspect representative
   dialogs and smallest supported sizes. Record native-platform or linguistic
   verification that could not be performed.

`i18n_content` compares supplemental catalogs with their checked-in English
reference and rejects missing messages, drafts, empty translations, changed
placeholders, lost line breaks and altered HTML. It performs the same structural
checks on application catalogs. The existing `i18n_catalogs` check still uses
`lupdate` to verify application source extraction and canonical formatting.

Application and Qt catalogs are embedded separately. The loader installs Qt's
catalog first, then the application's, preserving app overrides and Swedish OK
capitalization. Supplements cover the standard controls and dialogs in their
reference, not Qt's complete internal error-message catalog. Some low-level Qt
errors can therefore remain English. OS-owned dialogs can follow the operating
system's language, including the native Windows file picker. See
`i18n/qt/README.md` for the reference's source and maintenance.
