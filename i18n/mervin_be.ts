<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="be" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>Увядзіце пароль дакумента:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>%n файл у папцы %1 ужо існуе. Замяніць?</numerusform>
            <numerusform>%n файлы ў папцы %1 ужо існуюць. Замяніць іх?</numerusform>
            <numerusform>%n файлаў у папцы %1 ужо існуюць. Замяніць іх?</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>Файл «%1» змяніўся пасля праверкі, таму падзел спыніўся, не замяніўшы яго.</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Аперацыя няўдалая</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Патрабуецца пароль.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>Аперацыя правалілася.

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>Старонкі (напрыклад, &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>Гатова</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>Захавана ў:
%1

Адкрыць зараз?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;Паварот старонак</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;Выдаліць старонкі</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;Выняць старонкі</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>Захавайце кожную старонку ў асобны файл</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;Аб&apos;яднаць PDF-файлы</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;Бяспека</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>Захаваць як копію</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>PDF дакументы (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>Старонкі, адпраўленыя на прынтар, маглі ўжо надрукавацца.</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>Не ўдалося завяршыць заданне друку.</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>Сервер друку не прыняў заданне друку.</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>Выберыце іншую назву файла - выкарыстоўвайце &quot;Захаваць змены&quot;, каб запісаць назад да арыгіналу.</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>Пункт прызначэння адкрыты ва ўкладцы.</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>Не атрымалася захаваць:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>Патрабуецца пароль</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>Увядзіце пароль для %1.</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>Захаваць</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>Зачыніце іншы выгляд гэтага файла перад захаваннем або захавайце копію.</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>Файл зменены</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 зменены на дыску пасля яго адкрыцця. Замяніць яго адрэдагаванай копіяй?</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
Адрэдагаваны дакумент захоўваецца ў %2.
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>Не захоўваць</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>Запісаны %n файл у:
%1</numerusform>
            <numerusform>Запісаныя %n файлы ў:
%1</numerusform>
            <numerusform>Запісана %n файлаў у:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>Файл быў захаваны, але не можа быць паўторна адкрыты. Адрэдагаваная копія застаецца адкрытай.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>Захавана %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Незахаваныя змены</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Захаваць змены ў %1?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>Экспарт з вымярэннямі</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>Няма вымярэнняў для экспарту. Спачатку дадайце памеры.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>Экспарт</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>Не атрымалася экспартаваць:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>Файл захаваны, але яго не ўдалося адкрыць зноў.</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>Паварот старонак</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° па гадзіннікавай стрэлцы</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° супраць гадзіннікавай стрэлкі</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>Кручэнне:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>Захаваць павернутую копію</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>Абярыце Вывадная папка</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>Раздзяліць старонкі</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>Друк</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>Не атрымалася падрыхтаваць дакумент:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>Не атрымалася запусціць заданне друку.</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>Немагчыма пачаць наступную друкаваную старонку.</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>Немагчыма адлюстраваць старонку %1.</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>Апошнія</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>Дубляваць у новае акно</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>Перайсці ў новае акно</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>Закрыць усе ўкладкі</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>Адкрыць</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>Адкрыць у новым акне</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Захаваць праўкі</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>Захавайце вымярэнні, анатацыі і запоўненыя палі формы ў гэты файл</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>Захаваць як копію…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>Захавайце дакумент з яго праўкамі ў новы файл</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>Экспарт з вымярэннямі…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>Экспартуйце копію з захаванымі вымярэннямі ў выглядзе нерэдагуемых адзнак</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;Новае акно</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;Новая ўкладка</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;Закрыць укладку</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;Зноў адкрыць закрытую ўкладку</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>Наступная ўкладка</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>Папярэдняя ўкладка</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>Папярэдні</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>Далей</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;Знайсці</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;Знайсці далей</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;Знайсці папярэдні</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>Знайсці</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>Знайсці (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;Капіяваць</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;Выбраць усе</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;Выбар OCR</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>OCR Selection: перацягнуць вобласць, каб распазнаць яе тэкст</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;Вымерайце</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Вымерайце</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;Запоўніце формы</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;Каментарый</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>Каментар: вылучайце тэкст і дадавайце каментарыі</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>Павялічыць</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>Паменшыць</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>Па старонцы / шырыні</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>Паварот налева</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>Паварот направа</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;Бесперапынная пракрутка</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;Пракрутка адной старонкі</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;Двухстаронкавы разварот</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;Поўны экран</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;Заўсёды на вышыні</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;Налады</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;Друк</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>Асноўны</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>Меню</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>Захавайце змены, захавайце копію або экспартуйце з вымярэннямі</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>Дакумент</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>Паварот, выдаленне, выманне, раздзяленне або аб&apos;яднанне старонак; бяспека дакументаў</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin не можа прачытаць вымярэнні гэтага файла. Вымярэнне выключана, каб яны засталіся без змен.</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Па старонцы</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Па шырыні</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>Выгляд</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>Пракрутка</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>Панэлі</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Пераключыцеся на традыцыйную тэму дакумента</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Пераключыцеся на камфортную (цёмную) тэму дакумента</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>Патрабуецца пароль</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>Адкрыць з URL</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>Не ўдалося стварыць папку спампоўкі.</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>Спампоўка %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Адмяніць</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>Укладка закрытая. Файл выдалены.</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>Няма нядаўна закрытых укладак для паўторнага адкрыцця</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>Захаваць старонку як</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>Змест</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>Эскізы</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>Каментарыі</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>Выбар OCR</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>Моўныя даныя OCR не ўстаноўлены.

Адкрыць дыспетчар моў, каб дадаць мову (напрыклад, англійскую)?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>Распазнаванне...</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[Збой OCR: %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1 застаецца загружаным. %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (папера)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Увядзіце такія старонкі, як 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>&quot;%1&quot; не з&apos;яўляецца правільным нумарам старонкі.</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>Старонка %1 па-за дыяпазонам (1-%2).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>&quot;%1&quot; не з&apos;яўляецца дапушчальным дыяпазонам старонак.</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>Дыяпазон &quot;%1&quot; па-за дыяпазонам (1-%2).</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>Дыяпазон &quot;%1&quot; знаходзіцца ў зваротным кірунку - запішыце яго як нізкі-высокі.</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>Усе</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>Друк</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>Прынтэр</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>Няма даступных прынтараў</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>Імя:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>Памер паперы:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>Замест гэтага раздрукуйце ў файл PDF</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Арыентацыя</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>Кніжная</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>Альбомная</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>старонкі</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>Усе старонкі (старонка 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>Усе старонкі (старонка 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>Бягучая старонка (старонка %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>Старонкі з</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>да</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>напр. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>Макет старонкі</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>Адна на аркушы</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>Паўтараць старонку</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>Радкі</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>Слупкі</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>Як паказана</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>Арыентацыя старонкі:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Параметры</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>Копіі ўсяго задання друку.</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>Копіі:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>Колер</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>Адценні шэрага</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>Чорна-белы</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>Колер:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>Чарнавік (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>Нармальны (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>Высокі (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>якасць:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>Падагнаць да старонкі</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>Фактычны памер</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>Карыстальніцкія налады</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>Карыстальніцкія налады</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>Маштаб:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>Па цэнтры</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>Па цэнтры вертыкальна</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>Па цэнтры па гарызанталі</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>Уверсе злева</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>Выраўноўванне:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>Друк з двух бакоў</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>Двухбаковы:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>Папярэдні прагляд</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>Папярэдняя старонка папярэдняга прагляду</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>Наступная старонка папярэдняга прагляду</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>Прынтэр %1 больш недаступны.</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>Копій на аркушы: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>Падагнаць да ячэйкі</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>Пункцірныя накіравальныя не друкуюцца</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>Пункцірная лінія паказвае вобласць друку</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>Друк з дапамогай сістэмнага дыялогу…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Адмяніць</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>Чаканне, пакуль сервер друку перадасць налады %1.</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>У гэтым дакуменце няма старонак для друку.</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>Выберыце прынтэр або раздрукуйце ў PDF-файл.</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>Выберыце памер паперы.</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>Загрузка…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>Гэты прынтар не падтрымлівае абраны памер паперы.</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>Не ўдалося ўжыць налады прынтара.</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>Выбраны памер паперы не можа выкарыстоўваць гэтыя палі прынтара.</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>Не ўдалося праверыць спіс прынтараў.</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>Старонкі не выбраны</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>Старонка %1 з %2</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>Старонка %1 · %2 з %3 выбрана</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>дакумент</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>Раздрукаваць у файл</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF файлы (*.pdf)</translation>
    </message>
</context>
<context>
    <name>QShortcut</name>
    <message>
        <source>Home</source>
        <extracomment>Key name in the keyboard shortcut list. Write it as printed on the key or as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Home</translation>
    </message>
    <message>
        <source>Up</source>
        <extracomment>Key name in the keyboard shortcut list: the up arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Уверх</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Уніз</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>Адкрыць</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Захаваць праўкі</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>Новае акно</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>Новая ўкладка</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>Закрыць укладку</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>Зноў адкрыць закрытую ўкладку</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>Пераключаць укладкі</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>Знайсці</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>Знайсці наступны / папярэдні</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>Папярэдняя / наступная старонка</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>Павелічэнне / памяншэнне</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>Адпавядаць старонцы / шырыні</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>Пераключыць падганянне старонкі / шырыню</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>Паварот налева / направа</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>Скапіраваць / Выбраць усё</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>Каментарый</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>Выбар OCR</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>Вымерайце</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>Запоўніце формы</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>Друк</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>Поўны экран</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Налады</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>Агульныя</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Знешні выгляд</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>Прагляд</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>Анатацыі</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>Вымярэнне</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>Формы</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>Спалучэнні клавіш</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>Абнаўленне</translation>
    </message>
    <message>
        <source>About</source>
        <translation>Аб</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>мова</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Мова адлюстравання:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Мервін перазапусціцца.</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>Адкрыццё файлаў</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>Новая ўкладка ў бягучым акне</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>Новае акно</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>Пры адкрыцці PDF:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Паўторна адкрыць мае ўкладкі, калі пачне Мервін</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>Памяць і латок</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>Выгрузіць неактыўныя дакументы з памяці праз (хвілін)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>ніколі</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>Закрываць у трэй</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>Mervin працягвае працаваць пасля закрыцця акна. Для выхаду выберыце Выйсці з Mervin у меню трэя.</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>Апошнія файлы</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>Апошнія паказаныя файлы:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>Нядаўняя гісторыя захоўваецца:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>Імёны</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>Змест</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>Усе (імёны, потым змест)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>Пошук па змаўчанні:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>Захаваць выдаленыя файлы ў спісе</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>Аўтаматычна абнаўляць пры запуску (кожныя 30 дзён)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>Гэтая копія не можа абнавіць сябе. Кнопка «Праверыць наяўнасць абнаўлення» пакажа, дзе спампаваць новую версію.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Праверыць наяўнасць абнаўлення</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>Сістэмная інтэграцыя</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>Усталяваць у якасці праграмы PDF па змаўчанні</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>Адключана падчас працы з --profile</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin не змог аўтаматычна ўсталяваць сябе ў якасці праграмы прагляду PDF па змаўчанні.

Адкрыйце сістэмныя налады → Прыкладанні па змаўчанні (або пстрыкніце PDF правай кнопкай мышы → Адкрыць з дапамогай) і абярыце Mervin PDF для файлаў PDF.</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Microsoft Store кіруе абнаўленнямі гэтай праграмы.</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Адкрыць Microsoft Store</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>Праграма</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>Бягучая версія: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>Выберыце колер акцэнту</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>Скінуць</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>Акцэнтны колер:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>Выкарыстоўвайце сістэмны колер акцэнту</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>Дакумент</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>Камфорт зацямняе старонку і робіць фатаграфіі чытэльнымі.</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Па шырыні</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Па старонцы</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>Стандартны маштаб:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>Бесперапынная пракрутка</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>Адна старонка</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>Пракрутка па змаўчанні:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>Паказаць старонкі ў выглядзе двухстаронкавых разваротаў</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>Колер вылучэння па змаўчанні:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>Колер ужыты да новых вылучэнняў і каментарыяў</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>Імя аўтара:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>Мова па змаўчанні:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>Усталяваныя мовы</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>Дадаць мовы...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>Адкрыць тэчку</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>Прывязка да вяршыняў &amp;&amp; рэбраў</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>Прывяжыце канцавыя кропкі да ліній чарцяжа для дакладнага выбару геаметрыі САПР</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>Дыстанцыя</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>Даўжыня ломанай</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>Плошча</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>Вугал</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>Тып па змаўчанні:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>Адзінка па змаўчанні:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>Дзесятковы знак:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>Шырыня лініі:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>Адкрывайце дакументы з формамі ў рэжыме запаўнення формаў</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>Аўтаматычны ўваход у рэжым запаўнення формаў, калі PDF мае палі, якія можна запоўніць</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>Вылучыце палі формы, якія можна запоўніць</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>Адцяніце палі формы, якія можна запоўніць, калі інструмент &quot;Запоўніць формы&quot; актыўны</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>Версія %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF - свабоднае праграмнае забеспячэнне пад ліцэнзіяй GNU AGPL v3, без гарантый.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Кампаненты з адкрытым зыходным кодам&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (дынамічна звязаны; бібліятэкі могуць быць заменены).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 або камерцыйны. Візуалізацыя, тэкст, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Аперацыі бяспекі і старонак.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0 і &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Выбар OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Файл канфігурацыі.&lt;/li&gt;&lt;li&gt;У камплекце MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Глядзіце &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; для поўных тэкстаў ліцэнзій.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>Увядзіце ад 1 да %1 цэлых хвілін або адзначце Ніколі.</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>Трымаць дакументы ў памяці, у тым ліку падчас працы ў трэі.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>Не ўдалося захаваць налады.

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>Ніколі не правяраў</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>Апошні раз праверана %1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>Няма</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>Для OCR патрабуецца хаця б адна мова</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>Выдаліць %1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Мовы OCR не ўсталяваны</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Выдаліць мову OCR</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>Выдаліць %1? Вы можаце загрузіць яго зноў, націснуўшы &quot;Дадаць мовы&quot;.</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>Немагчыма выдаліць %1 з моўнай папкі OCR.</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>англійская</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>арабская</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Азербайджанская</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>беларускі</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>балгарская</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>басьнійскі</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>каталонская</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Чарнагорскі</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>чэшская</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>дацкая</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>нямецкі</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>грэцкі</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>іспанскі</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>эстонскі</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>фінская</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>французскі</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ірландскі</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Хіндзі</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>харвацкая</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>венгерскі</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>армянская</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>інданезійскі</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ісландская</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>італьянскі</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Японскі</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>грузінскі</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>казахская</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>карэйская</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Люксембургскі</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>літоўскі</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Латышскі</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Македонская</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>мальтыйская</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Нарвежская букмол</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>галандскі</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Нарвежскі нюнорск</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>польская</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Партугальская, Бразілія</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Партугальская, Партугалія</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>раманш</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>румынская</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>рускі</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>славацкая</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Славенская</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>албанец</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>сербская</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>шведская</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Тайская</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>турэцкая</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>украінскі</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>в&apos;етнамская</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Кітайская, спрошчаная</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Кітайская, традыцыйная</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>Каментарый</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>Зачыніць інструмент для каментавання</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>Выберыце</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>Паказальнік: выбраць і скапіяваць тэкст (без анатацыі)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>Пстрыкніце старонку, каб пакінуць каментарый</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Вылучыць</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>Вылучыце вылучаны тэкст</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Падкрэсліце</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>Падкрэсліце вылучаны тэкст</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Закрэсліць</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>Закрэсліць вылучаны тэкст</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>Блізка</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>Дадаць каментарый…</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>Выдаліць анатацыю</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>Анатацыя</translation>
    </message>
    <message>
        <source>%1  ·  %2</source>
        <extracomment>Header of an annotation&apos;s card. %1 is the author (or &quot;Annotation&quot;), %2 the date it was last changed.</extracomment>
        <translation>%1  ·  %2</translation>
    </message>
</context>
<context>
    <name>mervin::CalibrationDialog</name>
    <message>
        <source>Calibrate</source>
        <extracomment>Window title (verb): set the drawing scale from a line of known length.</extracomment>
        <translation>Адкалібраваць</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>Увядзіце рэальную даўжыню лініі, якую вы намалявалі, каб усталяваць маштаб малюнка.</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>Вядомая даўжыня:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>Задаць маштаб</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>Задайце маштаб чарцяжа, увёўшы каэфіцыент маштабу.</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>Маштаб 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>Вылучэнне</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>Падкрэсліванне</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>Закрэсліванне</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>Заўвага</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>Анатацыя</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>Пакуль няма анатацый.

Каб дадаць некаторыя, выкарыстоўвайце інструмент &quot;Вылучыць&quot; ці &quot;Каментарый&quot;.</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>п.%1 %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>с.%1 %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>Не атрымалася запісаць PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>Не атрымалася стварыць часовы дакумент.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>Тэма дакумента</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>Традыцыйная</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>Камфорт</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>Перавернуты</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>Белая папера, цёмны тэкст і малюнкі ў арыгінальных колерах</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>Цёмна-шэрая папера, светлы тэкст і чытэльныя фатаграфіі</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>Чорная папера, светлы тэкст і перавернутыя колеры малюнкаў</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>Выконвайце тэму карыстацкага інтэрфейсу</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>Экспарт з вымярэннямі</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>Гэты дакумент змяшчае вымярэнні Mervin PDF.
Калі вы экспартуеце копію, вымярэнні дадаюцца ў PDF.
Гэтыя экспартаваныя вымярэнні нельга рэдагаваць.
Экспартаваны файл можна праглядзець у любой праграме прагляду PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>Выдаліць старонкі з %1</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>Выняць старонкі</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>старонкі</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;Дадаць дыяпазон</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;Рухацца ўверх</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;Рухацца ўніз</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;Выдаліць</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>Выдаліць старонку</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>Пакінуць старонку</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>Выдаліць</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;Пароль:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>Гэты PDF зашыфраваны</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;Захаваць як:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;Прагляд...</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;Адкрыйце, калі скончыце</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>Выдаліць старонкі</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>Выняць</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>напр. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>Адна старонка або дыяпазон, напрыклад, 5 або 5-7.</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>Паказаць старонкі %1</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>з %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 Незахаваныя змены не ўключаны.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>Гэты PDF нельга прачытаць для выдалення старонак.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>Гэты PDF нельга прачытаць для распакавання.</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>Увядзіце пароль для гэтага PDF.</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>Гэты пароль няправільны.</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>Захаваць адрэдагаваную копію</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>Захаваць вынятыя старонкі</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF дакументы (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>Колькасць старонак змянілася. Праверце дыяпазоны і паспрабуйце яшчэ раз.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; ужо існуе. Замяніць?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>Немагчыма запісаць &quot;%1&quot;. Калі файл адкрыты ў іншай праграме, зачыніце яго і зноў націсніце «Выдаліць старонкі» або выберыце іншую назву.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>Немагчыма запісаць &quot;%1&quot;. Калі ён адкрыты ў іншай праграме, зачыніце яго і зноў націсніце «Выняць» або выберыце іншую назву.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>Увядзіце старонку або дыяпазон, напрыклад 5-7.</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>Вынік: 1 старонка.</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>Дадайце дыяпазон старонак для вымання.</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>Радок %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>Старонка %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>Старонка %1 становіцца старонкай %2 вытрымкі.</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>Вынік: %n старонка ў паказаным парадку.</numerusform>
            <numerusform>Вынік: %n старонкі ў паказаным парадку.</numerusform>
            <numerusform>Вынік: %n старонак у паказаным парадку.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>Вынік: застаецца %n старонка з %1 (%2).</numerusform>
            <numerusform>Вынік: застаюцца %n старонкі з %1 (%2).</numerusform>
            <numerusform>Вынік: застаецца %n старонак з %1 (%2).</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>Націсніце на старонкі, якія трэба выдаліць, або дадайце дыяпазон.</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>Старонка %1 будзе выдалена. Націсніце, каб пакінуць яе.</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>Націсніце, каб выдаліць старонку %1.</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>Старонкі %1 (%n старонка). Націсніце, каб паказаць іх.</numerusform>
            <numerusform>Старонкі %1 (%n старонкі). Націсніце, каб паказаць іх.</numerusform>
            <numerusform>Старонкі %1 (%n старонак). Націсніце, каб паказаць іх.</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>Выберыце месца для захавання адрэдагаванай копіі.</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>Выберыце месца для захавання вынятых старонак.</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>Гэта папка. Дадайце імя файла.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>Гэтая папка не існуе.</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>Адрэдагаваная копія не можа замяніць дакумент, з якога яна зроблена.</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>Выпіска не можа замяніць дакумент, з якога яна паходзіць.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Гэты файл адкрыты ва ўкладцы. Выберыце іншае імя.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>Выдалена %n старонка ў копіі, захаванай як %1</numerusform>
            <numerusform>Выдалены %n старонкі ў копіі, захаванай як %1</numerusform>
            <numerusform>Выдалена %n старонак у копіі, захаванай як %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>Старонка %1 вынята ў %2</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>Вынята %n старонка ў %1</numerusform>
            <numerusform>Выняты %n старонкі ў %1</numerusform>
            <numerusform>Вынята %n старонак у %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>Выдаліць</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>Скапіраваць файл</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>Адкрыць тэчку</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>Скапіраваць шлях да файла</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>Скапіраваць шлях да папкі</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Не атрымалася скапіяваць &quot;%1&quot;: файл больш не існуе.</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>Знайсці ў дакуменце</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>Папярэдняе супадзенне (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>Наступнае супадзенне (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>Улічваць рэгістр</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>Цэлае слова</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>Зачыніць (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>Няма вынікаў</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 з %2</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Сардэчна запрашаем у Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Мова адлюстравання:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>Мова адлюстравання</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>Спампаваць OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Зрабіце Mervin PDF маім стандартным праглядальнікам PDF</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>Адкрываюцца налады Windows, каб вы маглі пацвердзіць.</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Працягнуць</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin не змог аўтаматычна ўсталяваць сябе ў якасці праграмы прагляду PDF па змаўчанні.

Адкрыйце сістэмныя налады → Прыкладанні па змаўчанні (або пстрыкніце PDF правай кнопкай мышы → Адкрыць з дапамогай) і абярыце Mervin PDF для файлаў PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>Пошук моў</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>Мовы</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>Кіраванне мовамі OCR</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>Мова па змаўчанні</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>Мова OCR па змаўчанні</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>У наяўнасці - лепшыя мадэлі</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>Пошук моў або кодаў</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>Пошук даступных моў OCR</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>Загрузка моўных мадэляў лепшай якасці...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>Моўны каталог недаступны</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Праверце падключэнне, затым зноў адкрыйце гэта дыялогавае акно. %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>Моўны каталог вярнуў несапраўдны адказ.</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>Працуе...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>Даступная %n мадэль лепшай якасці</numerusform>
            <numerusform>Даступны %n мадэлі лепшай якасці</numerusform>
            <numerusform>%n даступных мадэляў лепшай якасці</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>Выдаліць</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Мовы OCR не ўсталяваны</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>Усталяваны (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>Усяго %1</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>Дадаць</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>Няма адпаведных моў</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>Спампаваць мову OCR</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>Немагчыма спампаваць %1.

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Немагчыма захаваць %1 у моўнай папцы OCR.</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>Спампаваная мадэль несапраўдная і была выдалена.

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Выдаліць мову OCR</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Немагчыма выдаліць %1 з моўнай папкі OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>Вымярэнне</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>Зачыніце вымяральны інструмент</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Вымераць - пстрыкніце старонку, каб размясціць кропкі; выключыць, каб выбраць тэкст</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>Дыстанцыя</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>Вымерайце прамую адлегласць</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>Даўжыня ломанай</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>Вымерайце шматадрэзкавую даўжыню</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>Плошча</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>Вымерайце плошчу і перыметр шматкутніка</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>Вугал</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>Вымерайце вугал (тры кропкі)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>Маштаб -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>Адзінка</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>Дзесятковы знак</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>Менш знакаў пасля коскі</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>Больш дзесятковых знакаў</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>Шырыня лініі</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>Адкалібраваць</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>Усталюйце маштаб, правёўшы лінію вядомай даўжыні</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>Задаць маштаб</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>Усталюйце маштаб уручную, увёўшы суадносіны (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>Аднавіць маштаб</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>Выдаліць ручную каліброўку і аднавіць маштаб, убудаваны ў PDF</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>Вымярэнні</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>Ачысціць усе вымярэнні</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>Капіяваць значэнне</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Выдаліць вымярэнне</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>Выдаліце гэта вымярэнне</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>Аб&apos;яднаць PDF-файлы</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>Файлы аб&apos;ядноўваюцца зверху ўніз у паказаным парадку.</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>Файл</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>Старонкі, па парадку</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>Дадаць файлы…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>Рухацца ўверх</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>Рухацца ўніз</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>Дублікат</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>Выдаліць</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>Аб&apos;яднаны файл не будзе зашыфраваны.</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>Захаваць як:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>Выберыце, куды запісаць аб&apos;яднаны PDF</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Прагляд...</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>Аб&apos;яднаць</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>Мэтавы файл змяніўся. Націсніце «Аб&apos;яднаць» яшчэ раз, каб праверыць яго.</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>Не ўдалося праверыць мэтавы файл. Націсніце «Аб&apos;яднаць», каб паўтарыць спробу, або выберыце іншае імя.</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>Файл не змяшчае старонак.</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>Гэты PDF зашыфраваны. Адкрыйце яго ў Mervin, выкарыстайце «Дакумент &gt; Бяспека», каб захаваць разблакіраваную копію, а потым дадайце яе.</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>Дадаць PDF для аб’яднання</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF дакументы (*.pdf)</translation>
    </message>
    <message>
        <source>%1 - %2</source>
        <extracomment>One line of the &quot;cannot be merged&quot; list: %1 is a file name, %2 why.</extracomment>
        <translation>%1 - %2</translation>
    </message>
    <message numerus="yes">
        <source>These files cannot be merged:

%1</source>
        <extracomment>%1 is a list of files, one per line. The number of files picks the singular or plural form.</extracomment>
        <translation>
            <numerusform>Гэтыя файлы не могуць быць аб&apos;яднаны:

%1</numerusform>
            <numerusform>Гэтыя файлы не могуць быць аб&apos;яднаны:

%1</numerusform>
            <numerusform>Гэтыя файлы не могуць быць аб&apos;яднаны:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>Захаваць аб&apos;яднаны PDF</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>напр. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>Увядзіце дыяпазон старонак у слупок Старонкі, напрыклад 1-3, 5, 8-10 - або %1. Старонкі бяруцца ў парадку іх уводу.</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>Выберыце, дзе захаваць аб&apos;яднаны PDF.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Гэты файл адкрыты ва ўкладцы. Выберыце іншае імя.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>Аб&apos;яднаны файл не можа замяніць адзін з файлаў, якія аб&apos;ядноўваюцца. Выберыце іншую назву.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; ужо існуе. Замяніць?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>Аб&apos;яднанне не атрымалася на &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>Немагчыма запісаць &quot;%1&quot;. Калі ён адкрыты ў іншай праграме, зачыніце яго і зноў націсніце «Аб&apos;яднаць» або выберыце іншую назву.</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>&quot;%1&quot; яшчэ чытаецца.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; зашыфраваны і не можа быць аб&apos;яднаны.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Немагчыма прачытаць &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; не мае старонак.</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Увядзіце такія старонкі, як 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>Чытанне…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>Заблакаваны</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>Нечытэльны</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 з %2</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>Дадаць PDF для аб&apos;яднання.</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>Гэта аб&apos;яднанне пакуль не можа быць выканана.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n файл</numerusform>
            <numerusform>%n файла</numerusform>
            <numerusform>%n файлаў</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>Вынік: %n старонка з %1 у паказаным парадку.</numerusform>
            <numerusform>Вынік: %n старонкі з %1 у паказаным парадку.</numerusform>
            <numerusform>Вынік: %n старонак з %1 у паказаным парадку.</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>Радок %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>Выбар OCR</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>мова</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>Кіраванне мовамі</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>Тут з&apos;явіцца распазнаны тэкст; вы можаце адрэдагаваць яго перад капіраваннем.</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>Захаваць разрывы радкоў</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>Выдаліць крайнія прабелы</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>Капіяваць</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>Няправільны запыт OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>Адкрыць PDF</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>PDF дакументы (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Усе файлы (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>PDF дакументы (*.pdf);;Усе файлы (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;Імя файла або URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;Глядзіце ў:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;Файлы тыпу:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>Старонка %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(няма зместу)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>Старонка не існуе.</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>Нельга выдаліць усе старонкі.</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>Гэта аперацыя не падтрымліваецца для PDF-формаў з данымі XFA.</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>Паварот павінен быць кратным 90 градусам.</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>Ён мае %n старонку; старонка %1 не існуе.</numerusform>
            <numerusform>Ён мае %n старонкі; старонка %1 не існуе.</numerusform>
            <numerusform>У ім %n старонак; старонка %1 не існуе.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>Уласцівасці</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>Закрыць</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>Капіяваць уласцівасць</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>Сервер друку патрабуе імя карыстальніка і пароль для друку на %1.</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>Злучэнне не зашыфравана, таму іншыя ў сетцы могуць прачытаць пароль.</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;Імя карыстальніка:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;Пароль:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>Сервер друку не прыняў гэтыя імя карыстальніка і пароль.</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>Папярэдні прагляд для друку</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>Немагчыма адлюстраваць гэту старонку.</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>Няма старонкі для папярэдняга прагляду.</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>Загрузка папярэдняга прагляду...</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>Каб адкрыць гэты дакумент, патрабуецца пароль.</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>Няма</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>Невядомы</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>Пароль змяшчае сімвалы, якія AES-128 і RC4-128 не могуць выкарыстоўваць. Выберыце AES-256.</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>Апрацоўка PDF спынілася або перавысіла ліміт бяспекі. Паспрабуйце меншы дакумент.</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>Стоп</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>Адкрыць у новым акне</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>Ачысціць адсутныя файлы</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>Пошук...</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>Пошук файла %1 з %2</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>Спыніліся</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>Выбранае</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>Апошнія</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>Апошніх файлаў пакуль няма</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>Імёны файлаў не ўтрымліваюць &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>Няма дакументаў, якія змяшчаюць &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>Імёны файлаў або дакументы не ўтрымліваюць &quot;%1&quot;</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>%1 пазначана, %2 нядаўна</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>сёння</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Учора</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n дзень таму</numerusform>
            <numerusform>%n дні таму</numerusform>
            <numerusform>%n дзён таму</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n старонка</numerusform>
            <numerusform>%n старонкі</numerusform>
            <numerusform>%n старонак</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>Спынена, знойдзены %n файл</numerusform>
            <numerusform>Спынена, знойдзены %n файлы</numerusform>
            <numerusform>Спынена, знойдзена %n файлаў</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>%n файл знойдзены</numerusform>
            <numerusform>Знойдзена %n файла</numerusform>
            <numerusform>Знойдзена %n файлаў</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
Супадзенне на старонцы %2</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
Гэтага файла больш няма на дыску.</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n вынік</numerusform>
            <numerusform>%n вынікі</numerusform>
            <numerusform>%n вынікаў</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>Ваш апошні %n адкрыты дакумент</numerusform>
            <numerusform>Вашы апошнія %n адкрытыя дакументы</numerusform>
            <numerusform>Вашы апошнія %n адкрытых дакументаў</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>Файл не знойдзены</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Немагчыма знайсці &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>Магчыма, ён быў перамешчаны, перайменаваны або выдалены.</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>Знайдзіце</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>Выдаліць з гісторыі</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>Знайдзіце &quot;%1&quot;</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>PDF дакументы (*.pdf);;Усе файлы (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>Ачысціць</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>Імёны</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>Пошук імёнаў файлаў</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>Змест</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>Пошук у дакументах</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>Усе</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>Пошук па імёнах файлаў, затым у дакументах</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>Пошук імёнаў і змесціва</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>Не атрымалася вылучыць кантэкст дакумента.</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>Не ўдалося прачытаць дакумент.</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>Файл не знойдзены.</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>Файл пашкоджаны.</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>Гэты дакумент абаронены паролем.</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>Пароль не прыняты.</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>Колькасць старонак</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>Вывадныя старонкі</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>Перацягнуць, каб змяніць парадак</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>Выдаліць гэты радок</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>Праверка папкі…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>Бяспека дакументаў</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>Бягучая бяспека</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>Зашыфраваць / усталяваць пароль</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>пакіньце пустым, каб адкрыць без пароля</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>калі пуста, выкарыстоўваецца пароль адкрыцця</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>калі пуста, выкарыстоўваецца выпадковы пароль</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (рэкамендуецца)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (слабы)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>Дазволіць друк</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>Дазволіць капіраванне тэксту</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>Дазволіць мадыфікацыю</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>Дазволіць анатаванне</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>Пароль адкрыцця</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>Пароль дазволаў</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>Алгарытм</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>Зашыфраваць і захаваць як</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>Выдаліць шыфраванне</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>Выдаліць пароль (захаваць расшыфраваную копію)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>Зняць абмежаванні дазволу дакументаў</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;Не ўдалося прачытаць інфармацыю бяспекі.&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256 выкарыстоўвае толькі першыя 127 байтаў пароля. Зрабіце так, каб два паролі адрозніваліся ў іх межах.</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128 і RC4-128 выкарыстоўваюць толькі першыя 32 сімвалы пароля. Зрабіце так, каб два паролі адрозніваліся ў іх межах.</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Патрабуецца пароль.</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Дазволена</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Не дазволена</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>Гэты дакумент &lt;b&gt;не зашыфраваны&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>Толькі з нізкай раздзяляльнасцю</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>Толькі зборка старонак</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;Зашыфраваны&lt;/b&gt; · %1 (%2-біт)&lt;br&gt;Друк: %3 · Капіраванне: %4 · Змена: %5 · Анатаванне: %6&lt;br&gt;&lt;i&gt;Заўвага: Mervin ніколі не прымушае выконваць гэтыя абмежаванні дазволаў.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>Захаваць як</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF дакументы (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>Каб абмежаваць дазволы, выкарыстоўвайце іншы пароль дазволаў.</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>Гэта запісвае копію са зняццем усіх абмежаванняў па паролі ўладальніка (друк, капіраванне і рэдагаванне становяцца дазволенымі).

Працягнуць?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Аперацыя няўдалая</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>Патрабуецца правільны пароль.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>«%1» ужо існуе. Замяніць яго?</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>Мэтавы файл змяніўся. Паўтарыце спробу, каб праверыць яго.</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>Не ўдалося праверыць мэтавы файл. Паўтарыце спробу або выберыце іншае імя.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>Аперацыя правалілася.

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>Не атрымалася стварыць папку для аднаўлення дакумента.</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Адкрыццё %1 з %2. Дыск не адказвае.</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Захаванне ў %1. Дыск не адказвае.</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Чытанне %1 з %2. Дыск не адказвае.</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>Паўтарыць</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>Закрыць</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>Спыніць чаканне</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>У гэты файл ідзе запіс. Паўтарыце спробу пасля завяршэння аперацыі.</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>Дакумент выгружаны з памяці.</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>Дакумент яшчэ загружаецца.</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>Не ўдалося абараніць копію для аднаўлення дакумента.</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>Не атрымалася загрузіць гэты дакумент.</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>Загрузка</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>Чаканне спынена. Дакумент застаецца заблакіраваным, пакуль дыск не адкажа.</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>Друк на %1. Прынтар не адказвае.</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1 пашкоджаны або няпоўны (%2). Заменіце яго новай копіяй моўных дадзеных.</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>кампанент %1 не пачынаецца з падліку unichar</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>кампанент %1 заяўляе %2 знакі unichar, але змяшчае %3</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>кампанент %1 мае пусты запіс Unichar</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>кампанент %1 змяшчае знак unichar &quot;%2&quot; двойчы</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>Немагчыма прачытаць %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>файл занадта малы, каб змясціць загаловак</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>загаловак абрэзаны</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>непраўдападобная колькасць кампанентаў %1 - верагодна, гэта не дадзеныя мовы Tesseract</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>Табліцы зрушэнняў патрабуецца %1 байт, але файл складае толькі %2</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>афсетная табліца абрэзана</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>кампанент %1 пачынаецца з %2, па-за %3-байтавым файлам</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>кампанент %1 пачынаецца з %2, перад папярэднім кампанентам</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>кампанент %1 мае недадатную даўжыню %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>немагчыма перайсці да кампанента %1</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>кампанент %1 абрэзаны</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Кітайская (спрошчаная)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Кітайская (традыцыйная)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>Нямецкая фрактура</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>Матэматыка / выяўленне ўраўнення</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>Вызначэнне арыентацыі старонкі і сістэмы пісьма</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>афрыкаанс</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Амхарская</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>арабская</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Асамская</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Азербайджанская</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>беларускі</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>бангла</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Тыбецкая</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>басьнійскі</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Брэтонская</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>балгарская</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>каталонская</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>себуанскі</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>чэшская</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Чэрокі</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Карсіканскі</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>валійская</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>дацкая</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>нямецкі</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Дзівехі</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Дзонгха</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>грэцкі</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>англійская</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Эсперанта</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>эстонскі</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Баскская</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Фарэрская</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>фарсі</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>філіпінскі</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>фінская</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>французскі</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>заходнефрызская</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>шатландская гэльская</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ірландскі</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>галісійскі</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>старажытнагрэчаская</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Гуджараці</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Гаіцянская крэольская</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>іўрыт</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Хіндзі</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>харвацкая</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>венгерскі</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>армянская</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Інуктытут</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>інданезійскі</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ісландская</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>італьянскі</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>яванскі</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Японскі</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>каннада</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>грузінскі</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>казахская</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>кхмерская</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>кіргізская</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>карэйская</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Лаоская</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>лацінка</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Латышскі</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>літоўскі</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Люксембургскі</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Малаялам</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Маратхі</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Македонская</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>мальтыйская</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Мангольская</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Маоры</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>малайская</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>бірманскі</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>непальская</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>галандскі</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>аксітанская</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Одыя</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Панджабі</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>польская</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>партугальская</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>пушту</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Кечуа</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>румынская</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>рускі</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>санскрыт</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>сінгальская</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>славацкая</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Славенская</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>сіндхі</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>іспанскі</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>албанец</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>сербская</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>сунданская</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Суахілі</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>шведская</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>сірыйскі</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>тамільская</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>татарскі</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Тэлугу</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>таджыкская</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Тайская</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Тыгрынья</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>танганская</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>турэцкая</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>уйгурскі</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>украінскі</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Урду</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>узбекская</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>в&apos;етнамская</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ідыш</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ёруба</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>Тэма карыстацкага інтэрфейсу</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>Цёмны</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>Светлая</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>Сачыце за сістэмай</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>Цёмнае акно, панэлі інструментаў і дыялогі</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>Светлае акно, панэлі інструментаў і дыялогі</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>Пераключаецца паміж светлым і цёмным з дапамогай аперацыйнай сістэмы</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>Абнаўленне</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>Не ўдалося праверыць наяўнасць абнаўленняў.

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>Не ўдалося прачытаць адказ сервера абнаўленняў.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Праверыць наяўнасць абнаўлення</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Усталявана апошняя версія.

Mervin PDF %1 - апошняя версія.</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>Абнаўленне гатова</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Mervin PDF %1 спампаваны.</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>Перазапусціце Mervin зараз, каб усталяваць абнаўленне, або выберыце «Пазней», каб усталяваць яго пры наступным запуску Mervin.</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>Пазней</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>Зараз</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>Абнаўленне даступна</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 даступны.</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>У вас ёсць %1.</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>Адкрыць старонку загрузкі</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>Не ўдалося захаваць абнаўленне.

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Спампоўка Mervin PDF %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Адмяніць</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Памылка спампоўкі абнаўлення.

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>Спампаванае абнаўленне не прайшло праверку цэласнасці і было адхілена.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>Не ўдалося захаваць абнаўленне.</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>Не ўдалося закрыць Mervin, каб завяршыць абнаўленне.

Закрыйце Налады і іншыя дыялогі і дачакайцеся завяршэння бягучых аперацый. Потым зноў выберыце «Праверыць наяўнасць абнаўлення».</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>Не атрымалася запусціць праграму ўстаноўкі. Ён захаваны па адрасе:

%1

Запусціце яго, каб завяршыць абнаўленне.</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>Не ўдалося ўсталяваць абнаўленне. %1

Новы AppImage захоўваецца па адрасе:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Усталяванне Mervin PDF %1…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>Не ўдалося ўсталяваць абнаўленне.

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>Гэта копія не працуе як AppImage.</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>Немагчыма запісаць у %1.</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>Немагчыма замяніць %1.</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>Капіяваць значэнне</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Выдаліць вымярэнне</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>Правядзіце лінію над вядомым памерам...</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>Няма маштабу малюнка - Каліброўка (папера · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>Маштаб чарцяжа %1 · %2 · адкалібраваны</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>Маштаб %1 · %2 · уручную</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>Маштаб %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Паказаць Mervin</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Выйсці з Mervin</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>Дакумент застаецца загружаным</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>Няправільныя метаданыя вымярэння.</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>Метададзеныя вымярэння не падтрымліваюцца.</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>Вымярэнні занадта вялікія, каб іх захаваць.</translation>
    </message>
</context>
</TS>
