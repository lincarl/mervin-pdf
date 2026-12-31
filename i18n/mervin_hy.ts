<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="hy" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>Մուտքագրեք փաստաթղթի գաղտնաբառը.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>%1 պանակում %n ֆայլ արդեն գոյություն ունի։ Փոխարինե՞լ այն։</numerusform>
            <numerusform>%1 պանակում %n ֆայլ արդեն գոյություն ունի։ Փոխարինե՞լ դրանք։</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>«%1»-ը ստուգումից հետո փոխվել է, ուստի բաժանումը դադարեց՝ առանց այն փոխարինելու։</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Գործողությունը ձախողվեց</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Պահանջվում է գաղտնաբառ:</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>Գործողությունը ձախողվեց։

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>Էջեր (օրինակ՝ «%1», «1-%2», «1,3,5-9»):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>Կատարված է</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>Պահված՝
%1

Բացե՞լ հիմա:</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;Պտտեցնել էջերը</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;Ջնջել էջերը</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;Էջեր հանել</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>Պահպանեք յուրաքանչյուր էջ որպես առանձին ֆայլ</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;Միավորել PDF ֆայլերը</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;Անվտանգություն</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>Պահպանել որպես պատճեն</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>Տպիչին ուղարկված էջերը կարող են արդեն տպված լինել։</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>Չհաջողվեց ավարտել տպման առաջադրանքը։</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>Տպման սերվերը չընդունեց տպման աշխատանքը։</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>Ընտրեք այլ ֆայլի անուն. օգտագործեք Պահպանել խմբագրումները բնօրինակին հետ գրելու համար:</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>Նպատակակետը բաց է ներդիրում:</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>Չհաջողվեց պահպանել՝
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>Պահանջվում է գաղտնաբառ</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>Մուտքագրեք գաղտնաբառը %1-ի համար:</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>Պահպանել</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>Փակեք այս ֆայլի մյուս տեսքը պահպանելուց առաջ կամ պահեք պատճենը:</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>Ֆայլը փոխվել է</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 սկավառակի վրա փոխվել է այն բացվելուց հետո: Փոխարինե՞լ այն ձեր խմբագրված օրինակով:</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
Խմբագրված փաստաթուղթը պահվում է %2-ում:
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>Չպահպանել</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>Գրել է %n ֆայլ՝
%1</numerusform>
            <numerusform>Գրել է %n ֆայլ՝
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>Ֆայլը պահպանվել է, բայց չի կարող վերաբացել: Խմբագրված պատճենը մնում է բաց։</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>Պահված %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Չպահված փոփոխություններ</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Պահե՞լ փոփոխությունները %1-ում:</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>Արտահանում չափումների հետ</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>Չկան չափումներ արտահանելու համար։ Նախ ավելացրեք չափումներ:</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>Արտահանում</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>Չհաջողվեց արտահանել՝
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>Ֆայլը պահպանվել է, բայց հնարավոր չեղավ այն կրկին բացել։</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>Պտտեցնել էջերը</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° ժամացույցի սլաքի ուղղությամբ</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° ժամացույցի սլաքի հակառակ ուղղությամբ</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>Ռոտացիա:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>Պահել պտտվող պատճենը</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>Ընտրեք Ելքային թղթապանակ</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>Էջերի բաժանում</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>Տպել</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>Չհաջողվեց պատրաստել փաստաթուղթը.
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>Չհաջողվեց սկսել տպման աշխատանքը:</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>Չհաջողվեց սկսել հաջորդ տպագրված էջը:</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>Չհաջողվեց ցուցադրել %1 էջը:</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>Վերջերս</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>Կրկնօրինակեք նոր պատուհանում</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>Տեղափոխել նոր պատուհան</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>Փակեք բոլոր ներդիրները</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>Բացել</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>Բացեք նոր պատուհանում</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Պահպանեք խմբագրումները</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>Պահպանեք չափումները, ծանոթագրությունները և լրացված ձևի դաշտերը այս ֆայլում</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>Պահել որպես պատճեն…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>Փաստաթուղթը իր խմբագրումներով պահեք նոր ֆայլում</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>Արտահանել չափումներով…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>Արտահանեք պատճենը, որի չափումները ներառված են որպես չխմբագրվող նշաններ</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;Նոր պատուհան</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;Նոր ներդիր</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;Փակել ներդիրը</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;Կրկին բացեք փակ ներդիրը</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>Հաջորդ ներդիր</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>Նախորդ ներդիր</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>Նախորդ</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>Հաջորդը</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;Գտեք</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;Գտեք Հաջորդը</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;Գտնել Նախորդը</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>Գտեք</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>Գտնել (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;Պատճենել</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;Ընտրեք Բոլորը</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;OCR ընտրություն</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>OCR-ի ընտրություն. քաշեք տարածաշրջանը՝ դրա տեքստը ճանաչելու համար</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;Չափել</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Չափել</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;Լրացրեք ձևաթղթերը</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;Մեկնաբանություն</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>Մեկնաբանություն. ընդգծել տեքստը և ավելացնել կպչուն մեկնաբանություն</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>Մեծացնել</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>Մեծացնել</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>Ամբողջ էջ / լայնություն</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>Պտտել ձախ</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>Պտտել աջ</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;Շարունակական ոլորում</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;Մեկ էջի ոլորում</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;Երկու էջանոց տարածում</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;Ամբողջ էկրանով</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;Միշտ վերևում</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;Կարգավորումներ</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;Տպել</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>Հիմնական</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>Մենյու</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>Պահպանեք խմբագրումները, պահպանեք պատճենը կամ արտահանեք չափումների միջոցով</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>Փաստաթուղթ</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>Պտտեցնել, ջնջել, հանել, բաժանել կամ միավորել էջերը; փաստաթղթերի անվտանգություն</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin-ը չի կարող կարդալ այս ֆայլի չափումները։ Չափումն անջատված է, որպեսզի դրանք անփոփոխ մնան։</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Տեղավորել էջը</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Տեղավորել լայնությամբ</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>Տեսք</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>Ոլորում</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>Վահանակներ</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Անցեք փաստաթղթի ավանդական թեմային</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Անցեք հարմարավետ (մութ) փաստաթղթի թեմային</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>Պահանջվում է գաղտնաբառը</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>Բացեք URL-ից</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>Չհաջողվեց ստեղծել ներբեռնման պանակը:</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>Ներբեռնվում է %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Չեղարկել</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>Ներդիրը փակվել է։ Ֆայլը ջնջվել է։</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>Վերջերս փակված ներդիր չկա՝ վերաբացելու համար</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>Պահպանել էջը որպես</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>Բովանդակություն</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>Մանրապատկերներ</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>Մեկնաբանություններ</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>OCR ընտրություն</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>OCR լեզվի տվյալներ տեղադրված չեն:

Բացե՞լ լեզվի կառավարիչը՝ լեզու ավելացնելու համար (օրինակ՝ անգլերեն):</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>Ճանաչելով…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[OCR ձախողվեց՝ %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1 մնում է բեռնված: %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (թուղթ)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Մուտքագրեք էջեր, ինչպիսիք են 1-3, 5, 8-10:</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>«%1»-ը վավեր էջի համար չէ:</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>%1 էջը տիրույթից դուրս է (1-%2):</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>«%1»-ը վավեր էջի տիրույթ չէ:</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>«%1» միջակայքը տիրույթից դուրս է (1-%2):</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>«%1» միջակայքը հետընթաց է. գրեք այն որպես ցածր-բարձր:</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>Բոլորը</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>Տպել</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>Տպիչ</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>Տպիչներ չկան</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>Անունը:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>Թղթի չափը:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>Փոխարենը տպեք PDF ֆայլի վրա</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Կողմնորոշում</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>Ուղղաձիգ</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>Հորիզոնական</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>Էջեր</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>Բոլոր էջերը (էջ 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>Բոլոր էջերը (էջ 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>Ընթացիկ էջ (էջ %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>Էջեր</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>մինչև</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>օր. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>Էջի դասավորություն</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>Մեկ էջ յուրաքանչյուր թերթի վրա</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>Կրկնել էջը</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>Տողեր</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>Սյունակներ</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>Ինչպես ցուցադրված է</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>Էջի կողմնորոշում՝</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Ընտրանքներ</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>Ամբողջ տպման առաջադրանքի պատճենները։</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>Պատճենները:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>Գույն</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>Մոխրագույն սանդղակ</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>Սև ու սպիտակ</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>Գույնը:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>Սևագիր (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>Նորմալ (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>Բարձր (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Որակը:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>Համապատասխանում է էջին</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>Իրական չափը</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>Պատվերով կարգավորումներ</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>Պատվերով կարգավորումներ</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>Սանդղակ:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>Կենտրոնացված</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>Կենտրոնացված ուղղահայաց</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>Կենտրոնացված հորիզոնական</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>Վերևի ձախ կողմում</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>Հավասարեցում:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>Տպեք երկու կողմից</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>Երկկողմանի.</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>Նախադիտում</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>Նախադիտման նախորդ էջը</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>Հաջորդ նախադիտման էջը</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>%1 տպիչն այլևս հասանելի չէ։</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>Պատճեններ յուրաքանչյուր թերթի վրա՝ %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>Հարմարեցնել բջջին</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>Ընդհատվող ուղղորդիչ գծերը չեն տպվում</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>Կտրված գիծը ցույց է տալիս տպվող տարածքը</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>Տպել՝ օգտագործելով համակարգի երկխոսությունը…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Չեղարկել</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>Սպասում ենք, որ տպման սերվերը տրամադրի %1-ի կարգավորումները։</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>Այս փաստաթուղթը տպելու էջեր չունի:</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>Ընտրեք տպիչ կամ տպեք PDF ֆայլի վրա:</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>Ընտրեք թղթի չափը։</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>Բեռնվում է…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>Այս տպիչը չի ապահովում ընտրված թղթի չափը:</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>Չհաջողվեց կիրառել տպիչի կարգավորումները։</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>Ընտրված թղթի չափը չի կարող օգտագործել տպիչի այս լուսանցքները:</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>Չհաջողվեց ստուգել տպիչների ցանկը։</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>Ընտրված էջեր չկան</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>Էջ %1 %2-ից</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>Էջ %1 · Ընտրված է %2-ը %3-ից</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>փաստաթուղթ</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>Տպել ֆայլի մեջ</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF ֆայլեր (*.pdf)</translation>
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
        <translation>Վերև</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Ներքև</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>Բացել</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Պահպանեք խմբագրումները</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>Նոր պատուհան</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>Նոր ներդիր</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>Փակել ներդիրը</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>Կրկին բացեք փակ ներդիրը</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>Փոխարկել ներդիրները</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>Գտեք</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>Գտեք հաջորդ / նախորդը</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>Նախորդ / հաջորդ էջ</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>Մեծացնել / փոքրացնել</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>Հարմարեցրեք էջը / լայնությունը</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>Փոխարկել տեղավորել էջի / լայնությունը</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>Պտտեք ձախ / աջ</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>Պատճենել / Ընտրել բոլորը</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>Մեկնաբանություն</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>OCR ընտրություն</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>Չափել</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>Լրացրեք ձևաթղթերը</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>Տպել</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>Ամբողջ էկրանով</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Կարգավորումներ</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>Ընդհանուր</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Արտաքին տեսք</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>Դիտում</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>Անոտացիաներ</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>Չափում</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>Ձևաթղթեր</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>Ստեղնաշարի դյուրանցումներ</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>Թարմացում</translation>
    </message>
    <message>
        <source>About</source>
        <translation>Ծրագրի մասին</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>Լեզու</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Ցուցադրման լեզուն՝</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Մերվինը կվերագործարկվի։</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>Ֆայլերի բացում</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>Նոր ներդիր ընթացիկ պատուհանում</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>Նոր պատուհան</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>PDF-ը բացելիս.</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Վերաբացեք իմ ներդիրները, երբ Mervin-ը սկսի</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>Հիշողություն և սկուտեղ</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>Ազատել ոչ ակտիվ փաստաթղթերի հիշողությունը (րոպե հետո)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>Երբեք</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>Փակել համակարգային վահանակում</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>Mervin-ը շարունակում է աշխատել պատուհանը փակելուց հետո։ Դուրս գալու համար համակարգային վահանակի ցանկում ընտրեք Դուրս գալ Mervin-ից։</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>Վերջին ֆայլերը</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>Վերջին ցուցադրված ֆայլերը՝</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>Վերջին պատմությունը պահպանվում է.</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>Անուններ</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>Բովանդակություն</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>Բոլորը (անունները, ապա բովանդակությունը)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>Կանխադրված որոնում.</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>Հեռացված ֆայլերը պահեք ցանկում</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>Ինքնաշխատ թարմացնել գործարկելիս (30 օրը մեկ)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>Այս պատճենը չի կարող ինքն իրեն թարմացնել։ «Փնտրել թարմացում» կոճակը ցույց է տալիս, թե որտեղից կարելի է ներբեռնել նոր տարբերակը։</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Փնտրել թարմացում</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>Համակարգի ինտեգրում</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>Սահմանել որպես լռելյայն PDF հավելված</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>Անջատված է --profile-ով աշխատելիս</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Մերվինը չկարողացավ ինքնաբերաբար սահմանել որպես ձեր լռելյայն PDF դիտող:

Բացեք ձեր համակարգի Կարգավորումներ → Կանխադրված հավելվածներ (կամ սեղմեք աջ PDF-ի վրա → Բացեք հետ) և ընտրեք Mervin PDF ֆայլերը PDF ֆայլերի համար:</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Այս հավելվածի թարմացումները կառավարում է Microsoft Store-ը։</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Բացել Microsoft Store-ը</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>Ծրագիր</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>Ընթացիկ տարբերակ՝ %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>Ընտրեք շեշտադրման գույնը</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>Վերականգնել</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>Առոգանության գույնը.</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>Օգտագործեք համակարգի շեշտադրման գույնը</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>Փաստաթուղթ</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>Հարմարավետությունը մթնում է էջը և պահում լուսանկարները ընթեռնելի:</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Տեղավորել լայնությամբ</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Տեղավորել էջը</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>Կանխադրված խոշորացում.</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>Շարունակական ոլորում</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>Մեկ էջ</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>Կանխադրված ոլորում.</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>Ցուցադրել էջերը որպես երկու էջանոց տարածումներ</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>Կանխադրված ընդգծման գույնը.</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>Գույնը կիրառվել է նոր կարևորագույն կետերի և մեկնաբանությունների համար</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>Հեղինակի անունը.</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>Կանխադրված լեզու.</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>Տեղադրված լեզուներ</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>Ավելացնել լեզուներ...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>Բացեք Թղթապանակը</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>Կապել գագաթներին &amp;&amp; եզրերին</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>Կցեք վերջնակետերը գծագրի գծերին՝ CAD երկրաչափության ճշգրիտ ընտրության համար</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>Հեռավորությունը</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>Պոլիլայնի երկարությունը</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>Մակերես</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>Անկյուն</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>Կանխադրված տեսակը:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>Կանխադրված միավոր.</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>Տասնորդական տեղեր.</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>Գծի լայնությունը.</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>Բացեք փաստաթղթերը ձևաթղթերով Լրացրեք ձևաթղթերի ռեժիմում</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>Ավտոմատ կերպով մուտքագրեք «Լրացրեք ձևաթղթերի» ռեժիմը, երբ PDF-ն ունի լրացվող դաշտեր</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>Նշեք լրացվող ձևի դաշտերը</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>Ներկացրեք լրացվող ձևի դաշտերը, մինչ Լրացրեք ձևերը գործիքն ակտիվ է</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>Տարբերակ %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF-ը GNU AGPL v3 լիցենզիայով ազատ ծրագրային ապահովում է՝ առանց երաշխիքի։&lt;/p&gt;&lt;p&gt;&lt;b&gt;Բաց կոդով բաղադրիչներ&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;GNU LGPL v3 (դինամիկորեն կապված, գրադարանները կարող են փոխարինվել):&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex)՝ GNU AGPL v3 կամ կոմերցիոն: Ներկայացում, տեքստ, OCR:&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;Apache 2.0. Անվտանգություն և էջի գործառնություններ:&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;Apache 2.0 և &lt;b&gt;Leptonica&lt;/b&gt;BSD: Ընտրություն OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Կազմաձևման ֆայլ.&lt;/li&gt;&lt;li&gt;Միավորված MuPDF-ի կողմից՝ FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib:&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Տես &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; լիցենզիայի ամբողջական տեքստերի համար:&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>Մուտքագրեք 1-ից %1 ամբողջ րոպե կամ նշեք Երբեք:</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>Պահել փաստաթղթերը հիշողության մեջ, նաև համակարգային վահանակում աշխատելիս։</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>Չհաջողվեց պահել կարգավորումները:

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>Երբեք չստուգված</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>Վերջին անգամ ստուգվել է %1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>Ոչ մեկը</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>OCR-ին անհրաժեշտ է առնվազն մեկ լեզու</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>Հեռացնել %1-ը</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Տեղադրված OCR լեզուներ չկան</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Հեռացնել OCR լեզուն</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>Հեռացնե՞լ %1-ը: Դուք կարող եք այն կրկին ներբեռնել «Ավելացնել լեզուներ» միջոցով:</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>Չհաջողվեց հեռացնել %1 OCR լեզվի պանակից:</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Անգլերեն</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>արաբերեն</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ադրբեջաներեն</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>բելառուս</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>բուլղարերեն</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>բոսնիերեն</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>կատալոներեն</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Չեռնոգորիայի</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>չեխ</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>դանիերեն</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>գերմաներեն</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>հունարեն</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>իսպաներեն</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>էստոնական</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ֆիններեն</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ֆրանսերեն</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>իռլանդական</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>հինդի</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>խորվաթերեն</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>հունգարերեն</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>հայկ</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ինդոնեզերեն</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>իսլանդերեն</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Իտալական</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ճապոներեն</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>վրաց</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ղազախ</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>կորեերեն</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>լյուքսեմբուրգերեն</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>լիտվերեն</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>լատվիերեն</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>մակեդոնական</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>մալթերեն</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Նորվեգական Բոկմալ</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>հոլանդերեն</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Նորվեգիայի Նյունորսկ</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>լեհ</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Պորտուգալերեն, Բրազիլիա</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Պորտուգալերեն, Պորտուգալիա</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ռոմանշ</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ռումիներեն</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ռուսերեն</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>սլովակ</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>սլովեներեն</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ալբանացի</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>սերբերեն</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>շվեդ</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>թայերեն</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>թուրքական</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ուկրաինական</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Վիետնամերեն</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Չինարեն, պարզեցված</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Չինարեն, ավանդական</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>Մեկնաբանություն</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>Փակել մեկնաբանությունների գործիքը</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>Ընտրել</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>Ցուցիչ. ընտրել և պատճենել տեքստը (առանց անոտացիայի)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>Կտտացրեք էջը՝ կպչուն մեկնաբանություն թողնելու համար</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Գունանշել</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>Գունանշել ընտրված տեքստը</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Ընդգծել</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>Ընդգծի՛ր ընտրված տեքստը</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Վրագծել</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>Վրագծել ընտրված տեքստը</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>Փակել</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>Ավելացնել մեկնաբանություն…</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>Ջնջել ծանոթագրությունը</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>Անոտացիա</translation>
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
        <translation>Կալիբրացիա</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>Մուտքագրեք ձեր գծած գծի իրական երկարությունը՝ գծագրության սանդղակը սահմանելու համար:</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>Հայտնի երկարությունը.</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>Սահմանել մասշտաբը</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>Սահմանեք գծագրության սանդղակը` մուտքագրելով սանդղակի հարաբերակցությունը:</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>Մասշտաբ 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>Գունանշում</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>Ընդգծում</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>Վրագծում</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>Նշում</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>Անոտացիա</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>Անոտացիաներ դեռ չկան:

Օգտագործեք Highlight կամ Comment գործիքը՝ մի քանիսը ավելացնելու համար:</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>p.%1 %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>p.%1 %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>Չհաջողվեց գրել PDF-ը:</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>Չհաջողվեց ստեղծել ժամանակավոր փաստաթուղթ:</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>Փաստաթղթի թեմա</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>Ավանդական</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>Հարմարավետություն</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>Շրջված</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>Սպիտակ թուղթ, մուգ տեքստ և նկարներ իրենց սկզբնական գույներով</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>Մուգ մոխրագույն թուղթ, բաց տեքստ և ընթեռնելի լուսանկարներ</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>Սև թուղթ, բաց տեքստ և շրջված նկարների գույներ</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>Հետևեք UI թեմային</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>Արտահանում չափումների հետ</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>Այս փաստաթուղթը պարունակում է Mervin PDF չափումներ:
Երբ արտահանում եք պատճեն, չափումները ավելացվում են PDF-ում:
Այս արտահանվող չափումները ենթակա չեն խմբագրման:
Արտահանված ֆայլը դիտելի է ցանկացած PDF դիտիչում:</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>Ջնջել էջեր %1-ից</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>Էջեր հանել</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>Էջեր</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;Ավելացնել տիրույթ</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;Շարժվել վերև</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;Տեղափոխվել ներքև</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;Հեռացնել</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>Ջնջել էջը</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>Թողնել էջը</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>Հեռացնել</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;Գաղտնաբառ:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>Այս PDF-ը կոդավորված է</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;Պահպանել որպես՝</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;Թերթիր…</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;Բացեք, երբ պատրաստ է</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>Ջնջել էջերը</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>Առանձնացնել</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>օր. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>Մեկ էջ կամ տիրույթ, օրինակ՝ 5 կամ 5-7:</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>Ցույց տալ %1 էջերը</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>%1-ից</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 Չպահված փոփոխությունները ներառված չեն:</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>Այս PDF-ը հնարավոր չէ կարդալ էջեր ջնջելու համար։</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>Այս PDF-ը չի կարող կարդալ հանելու համար:</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>Մուտքագրեք այս PDF-ի գաղտնաբառը:</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>Այդ գաղտնաբառը ճիշտ չէ։</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>Պահպանեք խմբագրված պատճենը</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>Պահպանեք արդյունահանված էջերը</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>Էջերի քանակը փոխվել է։ Ստուգեք միջակայքերը և կրկին փորձեք։</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>«%1»-ն արդեն գոյություն ունի: Փոխարինե՞լ:</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>Չհաջողվեց գրել «%1»-ը։ Եթե այն բաց է այլ ծրագրում, փակեք այն և կրկին սեղմեք «Ջնջել էջերը» կամ ընտրեք այլ անուն։</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>Չհաջողվեց գրել «%1»-ը։ Եթե այն բաց է այլ ծրագրում, փակեք այն և կրկին սեղմեք Առանձնացնել կամ ընտրեք այլ անուն։</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>Մուտքագրեք էջ կամ ընդգրկույթ, օրինակ՝ 5-7:</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>Արդյունք՝ 1 էջ։</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>Ավելացրեք մի շարք էջեր՝ հանելու համար:</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>Տող %1՝ %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>Էջ %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>%1 էջը դառնում է քաղվածքի %2 էջ:</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>Արդյունք՝ %n էջ, ցուցադրված հերթականությամբ։</numerusform>
            <numerusform>Արդյունք՝ %n էջ՝ ցուցադրված հերթականությամբ։</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>Արդյունք՝ %1 էջից մնում է %n էջ (%2)։</numerusform>
            <numerusform>Արդյունք՝ %1 էջից մնում է %n էջ (%2)։</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>Սեղմեք ջնջվող էջերի վրա կամ ավելացրեք տիրույթ։</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>%1 էջը կջնջվի։ Սեղմեք՝ այն թողնելու համար։</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>Սեղմեք՝ %1 էջը ջնջելու համար։</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>Էջեր %1 (%n էջ): Սեղմեք դրանք ցույց տալու համար:</numerusform>
            <numerusform>Էջեր %1 (%n էջ): Սեղմեք դրանք ցույց տալու համար:</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>Ընտրեք, թե որտեղ պետք է պահվի խմբագրված պատճենը։</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>Ընտրեք, թե որտեղ պետք է պահվեն արդյունահանված էջերը:</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>Դա թղթապանակ է։ Ավելացնել ֆայլի անուն:</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>Այդ թղթապանակը գոյություն չունի։</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>Խմբագրված պատճենը չի կարող փոխարինել այն փաստաթուղթը, որից ստացվել է։</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>Քաղվածքը չի կարող փոխարինել այն փաստաթուղթը, որից ստացվել է:</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Այդ ֆայլը բաց է ներդիրում: Ընտրեք մեկ այլ անուն:</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>Ջնջվել է %n էջ %1 անունով պահված պատճենում</numerusform>
            <numerusform>Ջնջվել է %n էջ %1 անունով պահված պատճենում</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>%1 էջն առանձնացվել է %2 ֆայլում</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>Արդյունահանվել է %n էջ %1</numerusform>
            <numerusform>Արդյունահանվել է %n էջ %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>Հեռացնել</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>Պատճենել ֆայլը</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>Բացել թղթապանակը</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>Պատճենել ֆայլի ուղին</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>Պատճենել թղթապանակի ուղին</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Չհաջողվեց պատճենել «%1»-ը. ֆայլն այլևս գոյություն չունի:</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>Գտեք փաստաթղթում</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>Նախորդ համընկնումը (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>Հաջորդ համընկնումը (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>Տարբերակել մեծատառերն ու փոքրատառերը</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>Ամբողջ բառը</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>Փակել (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>Ոչ մի արդյունք</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 %2-ից</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Բարի գալուստ Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Ցուցադրման լեզուն՝</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>Ցուցադրման լեզուն</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>Ներբեռնել OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Դարձրեք Mervin PDF-ն իմ լռելյայն PDF դիտիչ</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>Windows-ի կարգավորումները բացվում են, որպեսզի կարողանաք հաստատել:</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Շարունակեք</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Մերվինը չկարողացավ ինքնաբերաբար սահմանել որպես ձեր լռելյայն PDF դիտող:

Բացեք ձեր համակարգի Կարգավորումներ → Կանխադրված հավելվածներ (կամ սեղմեք աջ PDF-ի վրա → Բացեք հետ) և ընտրեք Mervin PDF ֆայլերը PDF ֆայլերի համար:</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>Լեզուների որոնում</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>Լեզուներ</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>Կառավարեք OCR լեզուները</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>Կանխադրված լեզու</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>Կանխադրված OCR լեզու</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>Առկա - լավագույն մոդելները</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>Որոնեք լեզուներ կամ ծածկագրեր</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>Որոնեք հասանելի OCR լեզուները</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>Լավագույն որակյալ լեզուների մոդելների բեռնում...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>Լեզուների կատալոգն անհասանելի է</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Ստուգեք ձեր կապը, ապա նորից բացեք այս երկխոսությունը: %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>Լեզվի կատալոգը վերադարձրեց անվավեր պատասխան:</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>Աշխատանքային...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>Առկա է %n լավագույն որակի մոդել</numerusform>
            <numerusform>Առկա է %n լավագույն որակի մոդել</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>Հեռացնել</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Տեղադրված OCR լեզուներ չկան</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>Տեղադրված է (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>%1 ընդհանուր</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>Ավելացնել</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>Համընկնող լեզուներ չկան</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>OCR լեզվի ներբեռնում</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>Չհաջողվեց ներբեռնել %1:

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Չհաջողվեց պահել %1 OCR լեզվի պանակում:</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>Ներբեռնված մոդելը վավեր չէ և հեռացվել է:

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Հեռացնել OCR լեզուն</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Չհաջողվեց հեռացնել %1 OCR լեզվի պանակից:</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>Չափել</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>Փակեք չափիչ գործիքը</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Չափել - սեղմեք էջը միավորներ տեղադրելու համար; անջատել՝ տեքստ ընտրելու համար</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>Հեռավորությունը</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>Չափել ուղիղ հեռավորությունը</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>Պոլիլայնի երկարությունը</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>Չափել մի քանի հատվածի երկարությունը</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>Մակերես</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>Չափել բազմանկյան մակերեսը և պարագիծը</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>Անկյուն</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>Չափել անկյունը (երեք կետ)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>Մասշտաբ -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>Միավոր</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>Տասնորդականներ</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>Ավելի քիչ տասնորդականներ</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>Ավելի շատ տասնորդականներ</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>Գծի լայնությունը</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>Կալիբրացիա</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>Սահմանեք սանդղակը` գծելով հայտնի երկարության գիծ</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>Սահմանել մասշտաբը</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>Սահմանեք սանդղակը ձեռքով` մուտքագրելով հարաբերակցություն (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>Վերականգնել մասշտաբը</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>Հեռացնել ձեռքով չափաբերումը և վերականգնել PDF-ում ներառված մասշտաբը</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>Չափումներ</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>Մաքրել բոլոր չափումները</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>Պատճենել արժեքը</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Ջնջել չափումը</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>Հեռացրեք այս չափումը</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>Միավորել PDF ֆայլերը</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>Ֆայլերը միաձուլվում են վերևից ներքև՝ ցուցադրված հերթականությամբ:</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>Ֆայլ</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>Էջեր՝ ըստ հերթականության</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>Ավելացնել ֆայլեր…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>Շարժվել վերև</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>Տեղափոխվել ներքև</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>Կրկնօրինակեք</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>Հեռացնել</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>Միավորված ֆայլը գաղտնագրված չի լինի։</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>Պահպանել որպես՝</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>Ընտրեք, թե որտեղ պետք է գրվի միաձուլված PDF-ը</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Թերթիր…</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>Միաձուլել</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>Նպատակակետը փոխվել է։ Այն ստուգելու համար կրկին սեղմեք «Միաձուլել»։</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>Չհաջողվեց ստուգել նպատակակետը։ Կրկին փորձելու համար սեղմեք «Միաձուլել» կամ ընտրեք այլ անուն։</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>Ֆայլը չի ​​պարունակում էջեր:</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>Այս PDF-ը գաղտնագրված է։ Բացեք այն Mervin-ում, ընտրեք Փաստաթուղթ &gt; Անվտանգություն՝ ապակողպված պատճենը պահպանելու համար, ապա ավելացրեք այդ պատճենը։</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>Ավելացնել PDF-ներ միավորման համար</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf)</translation>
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
            <numerusform>Այս ֆայլերը չեն կարող միավորվել.

%1</numerusform>
            <numerusform>Այս ֆայլերը չեն կարող միավորվել.

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>Պահպանեք միավորված PDF-ը</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>օր. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>Էջերի սյունակում մուտքագրեք էջի տիրույթ, օրինակ՝ 1-3, 5, 8-10 - կամ %1: Էջերը վերցվում են ձեր մուտքագրման հերթականությամբ:</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>Ընտրեք, թե որտեղ պետք է պահպանվի միավորված PDF-ը:</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Այդ ֆայլը բաց է ներդիրում: Ընտրեք մեկ այլ անուն:</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>Միավորված ֆայլը չի ​​կարող փոխարինել միաձուլվող ֆայլերից մեկին: Ընտրեք այլ անուն:</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>«%1»-ն արդեն գոյություն ունի: Փոխարինե՞լ:</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>Միաձուլումը ձախողվեց «%1»-ում:</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>Չհաջողվեց գրել «%1»: Եթե ​​մեկ այլ ծրագիր այն բաց է, փակեք այն և նորից սեղմեք Միաձուլել կամ ընտրեք այլ անուն:</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>«%1»-ը դեռ ընթերցվում է։</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>«%1»-ը գաղտնագրված է և հնարավոր չէ միաձուլել:</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>«%1»-ը հնարավոր չէ կարդալ:</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>«%1»-ը էջեր չունի:</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Մուտքագրեք էջեր, ինչպիսիք են 1-3, 5, 8-10:</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>Ընթերցվում է…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>Կողպված է</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>Անընթեռնելի</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 %2-ից</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>Ավելացրեք PDF ֆայլեր միաձուլման համար:</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>Այս միաձուլումը դեռ չի կարող գործարկվել:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n ֆայլ</numerusform>
            <numerusform>%n ֆայլ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>Արդյունք՝ %n էջ %1-ից, ցուցադրված հերթականությամբ:</numerusform>
            <numerusform>Արդյունք՝ %n էջ %1-ից՝ ցուցադրված հերթականությամբ:</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>Տող %1՝ %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>OCR ընտրություն</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>Լեզու</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>Կառավարեք լեզուները</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>Ճանաչված տեքստը կհայտնվի այստեղ; կարող եք խմբագրել այն նախքան պատճենելը:</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>Պահպանել գծերի ընդմիջումները</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>Հեռացնել եզրային բացատները</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>Պատճենել</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>Անվավեր OCR հարցում:</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>Բացեք PDF-ը</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Բոլոր ֆայլերը (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf);;Բոլոր ֆայլերը (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;Ֆայլի անունը կամ URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;Նայեք՝</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;Ֆայլեր տեսակի.</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>Էջ %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(առանց բովանդակության)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>Էջը գոյություն չունի:</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>Հնարավոր չէ ջնջել բոլոր էջերը։</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>Այս գործողությունը չի աջակցվում XFA տվյալներ պարունակող PDF ձևաթղթերի համար։</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>Պտույտը պետք է լինի 90 աստիճանի բազմապատիկ:</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>Ունի %n էջ; %1 էջ գոյություն չունի:</numerusform>
            <numerusform>Ունի %n էջ; %1 էջ գոյություն չունի:</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>Հատկություններ</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>Փակել</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>Պատճենել հատկությունը</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>Տպման սերվերը %1 տպիչով տպելու համար պահանջում է օգտանուն և գաղտնաբառ։</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>Կապը գաղտնագրված չէ, ուստի ցանցում ուրիշները կարող են կարդալ գաղտնաբառը։</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;Օգտանուն:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;Գաղտնաբառ:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>Տպման սերվերը չընդունեց այդ օգտանունը և գաղտնաբառը։</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>Տպել նախադիտում</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>Չհաջողվեց ցուցադրել այս էջը:</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>Նախադիտման էջ չկա:</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>Բեռնվում է նախադիտումը…</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>Այս փաստաթուղթը բացելու համար անհրաժեշտ է գաղտնաբառ:</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>Ոչ մեկը</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>Անհայտ</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>Գաղտնաբառը պարունակում է նիշեր, որոնք AES-128-ը և RC4-128-ը չեն կարող օգտագործել։ Ընտրեք AES-256։</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>PDF-ի մշակումը դադարեցվել է կամ գերազանցել է անվտանգության սահմանաչափը։ Փորձեք ավելի փոքր փաստաթուղթ։</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>Դադարեցրեք</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>Բացել նոր պատուհանում</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>Մաքրել բացակայող ֆայլերը</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>Որոնում…</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>Որոնում %1 ֆայլը %2-ից</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>Դադարեցվեց</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>Ֆավորիտներ</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>Վերջերս</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>Վերջին ֆայլեր դեռ չկան</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>Ոչ մի ֆայլի անվանում «%1» չի պարունակում</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>Ոչ մի փաստաթուղթ չի պարունակում «%1»</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>Ոչ մի ֆայլի անվանում կամ փաստաթուղթ չի պարունակում «%1»</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>%1 աստղանշված, %2 վերջերս</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Այսօր</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Երեկ</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n օր առաջ</numerusform>
            <numerusform>%n օր առաջ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n էջ</numerusform>
            <numerusform>%n էջ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>Դադարեցվեց, գտնվեց %n ֆայլ</numerusform>
            <numerusform>Դադարեցվեց, գտնվեց %n ֆայլ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>Գտնվել է %n ֆայլ</numerusform>
            <numerusform>Գտնվել է %n ֆայլ</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
Համընկնել %2 էջում</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
Այս ֆայլն այլևս սկավառակի վրա չէ:</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n արդյունք</numerusform>
            <numerusform>%n արդյունք</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>Ձեր վերջին %n բացված փաստաթուղթը</numerusform>
            <numerusform>Ձեր վերջին %n բացված փաստաթղթերը</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>Ֆայլը չի գտնվել</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>«%1»-ը չի գտնվել:</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>Այն կարող է տեղափոխվել, վերանվանվել կամ ջնջվել:</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>Տեղադրեք</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>Հեռացնել պատմությունից</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>Գտեք «%1»</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf);;Բոլոր ֆայլերը (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>Մաքրել</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>Անուններ</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>Որոնել ֆայլերի անունները</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>Բովանդակություն</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>Փնտրեք փաստաթղթերի ներսում</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>Բոլորը</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>Որոնեք ֆայլերի անունները, այնուհետև փաստաթղթերի ներսում</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>Որոնեք անուններ և բովանդակություն</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>Չհաջողվեց հատկացնել փաստաթղթի համատեքստ:</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>Չհաջողվեց կարդալ փաստաթուղթը։</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>Ֆայլը չի գտնվել։</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>Ֆայլը վնասված է։</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>Այս փաստաթուղթը պաշտպանված է գաղտնաբառով:</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>Գաղտնաբառը չի ընդունվել։</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>Էջերի հաշվարկ</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>Ելքային էջեր</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>Քաշեք՝ վերադասավորելու համար</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>Հեռացրեք այս տողը</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>Թղթապանակը ստուգվում է…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>Փաստաթղթերի անվտանգություն</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>Ընթացիկ անվտանգություն</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>Գաղտնագրել / սահմանել գաղտնաբառը</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>թողնել դատարկ՝ առանց գաղտնաբառի բացելու համար</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>դատարկ լինելու դեպքում կիրառվում է բացման գաղտնաբառը</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>դատարկ լինելու դեպքում կիրառվում է պատահական գաղտնաբառ</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (խորհուրդ է տրվում)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (թույլ)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>Թույլատրել տպագրությունը</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>Թույլատրել տեքստի պատճենումը</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>Թույլատրել փոփոխությունները</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>Թույլատրել նշումներ կատարել</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>Բացման գաղտնաբառ</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>Թույլտվությունների գաղտնաբառ</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>Ալգորիթմ</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>Գաղտնագրեք և պահեք որպես</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>Հեռացնել կոդավորումը</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>Հեռացնել գաղտնաբառը (Պահել ապակոդավորված պատճենը)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>Հեռացրեք փաստաթղթերի թույլտվության սահմանափակումները</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;Չհաջողվեց կարդալ անվտանգության տեղեկատվությունը:&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256-ը օգտագործում է գաղտնաբառի միայն առաջին 127 բայթը։ Երկու գաղտնաբառերը պետք է տարբերվեն դրանց սահմաններում։</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128-ը և RC4-128-ը օգտագործում են գաղտնաբառի միայն առաջին 32 նիշը։ Երկու գաղտնաբառերը պետք է տարբերվեն դրանց սահմաններում։</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Պահանջվում է գաղտնաբառ:</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Թույլատրված է</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Չի թույլատրվում</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>Այս փաստաթուղթը &lt;b&gt;գաղտնագրված չէ&lt;/b&gt;։</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>Միայն ցածր լուծաչափով</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>Միայն էջերի հավաքում</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;Կոդավորված&lt;/b&gt; · %1 (%2-բիթ)&lt;br&gt;Տպագրություն՝ %3 · Պատճենում՝ %4 · Փոփոխում. %5 · Ծանոթագրում՝ %6&lt;br&gt;&lt;i&gt;Նշում․ Mervin-ը երբեք չի պարտադրում թույլտվությունների այս սահմանափակումները։&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>Պահպանել որպես</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF փաստաթղթեր (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>Թույլտվությունները սահմանափակելու համար օգտագործեք թույլտվությունների այլ գաղտնաբառ։</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>Սա գրում է պատճեն, որտեղ բոլոր սեփականատիրոջ գաղտնաբառի սահմանափակումները հանված են (տպումը, պատճենումը և խմբագրումը թույլատրվում են):

Շարունակե՞լ</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Գործողությունը ձախողվեց</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>Պահանջվում է ճիշտ գաղտնաբառը:</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>«%1»-ն արդեն գոյություն ունի։ Փոխարինե՞լ այն։</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>Նպատակակետը փոխվել է։ Այն ստուգելու համար կրկին փորձեք։</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>Չհաջողվեց ստուգել նպատակակետը։ Կրկին փորձեք կամ ընտրեք այլ անուն։</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>Գործողությունը ձախողվեց։

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>Չհաջողվեց ստեղծել փաստաթղթերի վերականգնման պանակը:</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Բացվում է %1 ֆայլը %2 թղթապանակից։ Սկավառակը չի պատասխանում։</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Պահվում է %1 թղթապանակում։ Սկավառակը չի պատասխանում։</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Կարդացվում է %1 ֆայլը %2 թղթապանակից։ Սկավառակը չի պատասխանում։</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>Կրկին փորձեք</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>Փակել</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>Դադարեցնել սպասումը</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>Այս ֆայլում տվյալներ են գրվում։ Կրկին փորձեք, երբ գործողությունն ավարտվի։</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>Փաստաթուղթը հեռացված է հիշողությունից։</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>Փաստաթուղթը դեռ բեռնվում է:</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>Չհաջողվեց պաշտպանել փաստաթղթի վերականգնման պատճենը:</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>Չհաջողվեց բեռնել այս փաստաթուղթը:</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>Բեռնվում է</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>Սպասումը դադարեցվել է։ Փաստաթուղթը մնում է արգելափակված, մինչև սկավառակը պատասխանի։</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>Տպում %1 տպիչով։ Տպիչը չի արձագանքում։</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1-ը վնասված է կամ թերի է (%2): Փոխարինեք այն լեզվի տվյալների թարմ պատճենով:</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>%1 բաղադրիչը չի սկսվում unichar թվով</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>%1 բաղադրիչը հայտարարում է %2 unichars, բայց պահում է %3</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>%1 բաղադրիչն ունի դատարկ unichar մուտք</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>%1 բաղադրիչը երկու անգամ թվարկում է «%2» unichar-ը</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>Հնարավոր չէ կարդալ %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ֆայլը չափազանց փոքր է վերնագիր պահելու համար</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>վերնագիրը կտրված է</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>բաղադրիչների անհավանական քանակ %1. սա հավանաբար Tesseract լեզվի տվյալներ չէ</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>օֆսեթ աղյուսակին անհրաժեշտ է %1 բայթ, բայց ֆայլը միայն %2 է</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>օֆսեթ աղյուսակը կտրված է</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>%1 բաղադրիչը սկսվում է %2-ից, %3-բայթ ֆայլից դուրս</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>%1 բաղադրիչը սկսվում է %2-ից՝ նախորդ բաղադրիչից առաջ</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>%1 բաղադրիչն ունի ոչ դրական երկարություն %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>չի կարող փնտրել %1 բաղադրիչ</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>%1 բաղադրիչը կտրված է</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>չինարեն (պարզեցված)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>չինարեն (ավանդական)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>Գերմանական Fraktur</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>Մաթեմատիկա / հավասարումների հայտնաբերում</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>Էջի կողմնորոշման և գրելու համակարգի հայտնաբերում</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Աֆրիկանս</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ամհարերեն</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>արաբերեն</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ասամերեն</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ադրբեջաներեն</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>բելառուս</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Բանգլա</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Տիբեթյան</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>բոսնիերեն</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Բրետոն</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>բուլղարերեն</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>կատալոներեն</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Սեբուանո</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>չեխ</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Չերոկի</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Կորսիկան</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ուելս</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>դանիերեն</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>գերմաներեն</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Դիվեհի</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ձոնգխա</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>հունարեն</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Անգլերեն</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Էսպերանտո</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>էստոնական</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>բասկերեն</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ֆարերերեն</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>պարսկ</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ֆիլիպիներեն</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ֆիններեն</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ֆրանսերեն</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>արևմտյան ֆրիզ</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Շոտլանդական Գելերեն</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>իռլանդական</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>գալիցերեն</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Հին հունարեն</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>գուջարաթի</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Հայիթի կրեոլ</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>եբրայերեն</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>հինդի</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>խորվաթերեն</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>հունգարերեն</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>հայկ</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ինուկտիտուտ</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ինդոնեզերեն</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>իսլանդերեն</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Իտալական</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ճավայերեն</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ճապոներեն</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Կաննադա</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>վրաց</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ղազախ</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>քմեր</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ղրղզ</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>կորեերեն</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Լաոս</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>լատիներեն</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>լատվիերեն</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>լիտվերեն</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>լյուքսեմբուրգերեն</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>մալայալամ</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Մարաթի</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>մակեդոնական</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>մալթերեն</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Մոնղոլական</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Մաորի</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>մալայերեն</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>բիրմայերեն</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Նեպալերեն</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>հոլանդերեն</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Օքսիտանական</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Օդիա</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>փենջաբերեն</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>լեհ</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>պորտուգալերեն</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>փուշթու</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Կեչուա</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ռումիներեն</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ռուսերեն</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սանսկրիտ</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Սինհալա</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սլովակ</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սլովեներեն</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սինդի</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>իսպաներեն</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ալբանացի</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սերբերեն</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սունդաներեն</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Սուահիլի</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>շվեդ</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>սիրիական</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>թամիլերեն</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>թաթար</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>թելուգու</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Տաջիկ</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>թայերեն</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Տիգրինյա</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Տոնգան</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>թուրքական</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ույղուր</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ուկրաինական</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ուրդու</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ուզբեկ</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Վիետնամերեն</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>իդիշ</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Յորուբա</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>UI թեմա</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>Մութ</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>Լուսավոր</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>Հետևեք համակարգին</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>Մուգ պատուհան, գործիքագոտիներ և երկխոսություններ</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>Թեթև պատուհան, գործիքագոտիներ և երկխոսություններ</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>Օպերացիոն համակարգով անցնում է լույսի և մութի միջև</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>Թարմացնել</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>Չհաջողվեց ստուգել թարմացումների առկայությունը:

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>Չհաջողվեց կարդալ թարմացումների սերվերի պատասխանը:</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Փնտրել թարմացում</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Դուք արդի եք:

Mervin PDF %1-ը վերջին տարբերակն է:</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>Թարմացումը պատրաստ է</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Mervin PDF %1-ը ներբեռնվել է։</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>Վերագործարկեք Mervin-ը հիմա՝ թարմացումը տեղադրելու համար, կամ ընտրեք «Ավելի ուշ»՝ այն Mervin-ի հաջորդ գործարկման ժամանակ տեղադրելու համար։</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>Ավելի ուշ</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>Հիմա</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>Հասանելի է թարմացում</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 հասանելի է:</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Դուք ունեք %1:</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>Բացեք Ներբեռնման էջը</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>Չհաջողվեց պահել թարմացումը:

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Ներբեռնվում է Mervin PDF %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Չեղարկել</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Թարմացման ներբեռնումը ձախողվեց:

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>Ներբեռնված թարմացումը ձախողվեց իր ամբողջականության ստուգման արդյունքում և հեռացվեց:</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>Չհաջողվեց պահել թարմացումը:</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>Չհաջողվեց փակել Mervin-ը՝ թարմացումն ավարտելու համար։

Փակեք Կարգավորումները և մյուս երկխոսությունները և սպասեք, մինչև ընթացիկ գործողություններն ավարտվեն։ Այնուհետև կրկին ընտրեք «Փնտրել թարմացում»։</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>Չհաջողվեց գործարկել տեղադրիչը: Այն պահվում է հետևյալ հասցեով՝

%1

Գործարկեք այն՝ թարմացումն ավարտելու համար:</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>Չհաջողվեց տեղադրել թարմացումը: %1

Նոր AppImage-ը պահվում է հետևյալ հասցեում՝

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Mervin PDF %1-ի տեղադրում…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>Թարմացումը չհաջողվեց տեղադրել:

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>Այս պատճենը չի աշխատում որպես AppImage:</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>Չհաջողվեց գրել %1-ին:</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>Չհաջողվեց փոխարինել %1-ը:</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>Պատճենել արժեքը</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Ջնջել չափումը</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>Գծեք հայտնի երկարությանը համապատասխան գիծ…</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>Մասշտաբ չկա - Չափաբերել (թուղթ · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>Մասշտաբ %1 · %2 · չափաբերված</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>Մասշտաբ %1 · %2 · ձեռքով</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>Մասշտաբ %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Ցուցադրել Mervin-ը</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Դուրս գալ Mervin-ից</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>Փաստաթուղթը մնում է բեռնված</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>Չափման անվավեր մետատվյալներ:</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>Չաջակցվող չափումների մետատվյալներ:</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>Չափումները չափազանց մեծ են պահպանելու համար։</translation>
    </message>
</context>
</TS>
