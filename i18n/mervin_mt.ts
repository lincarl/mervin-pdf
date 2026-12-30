<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="mt" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>Daħħal il-password tad-dokument:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>Fajls li diġà jeżistu fil-folder %1: %n. Trid tissostitwihom?</numerusform>
            <numerusform>Fajls li diġà jeżistu fil-folder %1: %n. Trid tissostitwihom?</numerusform>
            <numerusform>Fajls li diġà jeżistu fil-folder %1: %n. Trid tissostitwihom?</numerusform>
            <numerusform>Fajls li diġà jeżistu fil-folder %1: %n. Trid tissostitwihom?</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>“%1” inbidel wara l-kontroll, għalhekk il-qsim waqaf u l-fajl ma ġiex issostitwit.</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>L-operazzjoni falliet</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Hija meħtieġa password.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>L-operazzjoni falliet.

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>Paġni (eż. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>Magħmul</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>Issejvjat lil:
%1

Iftaħ issa?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;Dawwar Paġni</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;Ħassar Paġni</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;Oħroġ paġni</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>Aqsam il-Paġni Kollha f&apos;Fajl Wieħed Kull wieħed</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;Għaqqad PDFs</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;Sigurtà</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>Issejvja kopja</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>Dokumenti PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>Il-paġni mibgħuta lill-istampatur jistgħu jkunu diġà ġew stampati.</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>Ma setax jitlesta x-xogħol tal-istampar.</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>Is-server tal-istampar ma aċċettax ix-xogħol tal-istampar.</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>Agħżel isem ieħor. Uża Issejvja l-bidliet biex tikteb fil-fajl oriġinali.</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>Id-destinazzjoni hija miftuħa f&apos;tab.</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>Ma setgħetx issalva:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>Password meħtieġa</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>Daħħal il-password għal %1.</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>Issejvja</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>Agħlaq il-veduta l-oħra ta&apos; dan il-fajl qabel issalva, jew issalva kopja.</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>Il-fajl inbidel</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 inbidel fuq id-diska minn meta nfetaħ. Ibdelha bil-kopja editjata tiegħek?</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
Dokument editjat miżmuma f&apos;%2.
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>Tissejvjax</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>Fajls miktuba: %n. Destinazzjoni:
%1</numerusform>
            <numerusform>Fajls miktuba: %n. Destinazzjoni:
%1</numerusform>
            <numerusform>Fajls miktuba: %n. Destinazzjoni:
%1</numerusform>
            <numerusform>Fajls miktuba: %n. Destinazzjoni:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>Il-fajl ġie salvat, iżda ma setax jerġa&apos; jinfetaħ. Il-kopja editjata tibqa&apos; miftuħa.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>Issejvjat %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Bidliet mhux salvati</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Issejvja l-bidliet f&apos;%1?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>Esporta bil-kejl</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>M&apos;hemm l-ebda kejl għall-esportazzjoni. Żid il-kejl l-ewwel.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>Esporta</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>Ma setgħetx tesporta:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>Il-fajl ġie ssejvjat, iżda ma setax jerġa&apos; jinfetaħ.</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>Dawwar Paġni</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° lejn l-arloġġ</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° kontra l-arloġġ</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>Rotazzjoni:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>Issejvja kopja mdawra</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>Agħżel il-folder tal-output</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>Aqsam il-paġni</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>Stampa</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>Ma setgħetx tipprepara d-dokument:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>Ma setax jibda x-xogħol tal-istampar.</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>Ma setgħetx tibda l-paġna stampata li jmiss.</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>Ma setgħetx tirrendi l-paġna %1.</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>Riċenti</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>Idduplika għal tieqa ġdida</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>Mexxi għal tieqa ġdida</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>Agħlaq it-tabs kollha</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>Iftaħ</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>Iftaħ f&apos;Tieqa Ġdida</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Issejvja l-bidliet</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>Issejvja kejl, annotazzjonijiet u oqsma tal-formola mimlija f&apos;dan il-fajl</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>Issejvja kopja…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>Issejvja d-dokument bil-modifiki tiegħu f&apos;fajl ġdid</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>Esporta bil-kejl…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>Esporta kopja bil-kejl bħala marki li ma jistgħux jiġu editjati</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;Tieqa Ġdida</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;Tab Ġdida</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;Agħlaq Tab</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;Erġa&apos; tiftaħ Tab Magħluqa</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>Li jmiss Tab</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>Preċedenti Tab</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>Preċedenti</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>Li jmiss</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;Sib</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;Sib Li jmiss</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;Sib Preċedenti</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>Sib</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>Sib (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;Ikkopja</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;Agħżel Kollha</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;Għażla OCR</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>Għażla OCR: drag reġjun biex tagħraf it-test tiegħu</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;Kejjel</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Kejjel</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;Imla Formoli</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;Kumment</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>Kumment: enfasizza test u żid kummenti li jwaħħlu</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>Kabbar</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>Ċekken</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>Adatta għall-paġna / għall-wisa&apos;</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>Dawwar ix-Xellug</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>Dawwar lejn il-lemin</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;Skrolljar Kontinwu</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;Skrollja Paġna Unika</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;Mifrux fuq Żewġ Paġni</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;Skrin sħiħ</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;Dejjem fuq Fuq</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;Issettjar</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;Stampa</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>Prinċipali</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>Menu</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>Issejvja l-bidliet, issejvja kopja jew esporta bil-kejl</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>Dokument</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>Dawwar, ħassar, estratt, jaqsam jew jgħaqqad paġni; sigurtà tad-dokumenti</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin ma jistax jaqra l-kejl ta&apos; dan il-fajl. Il-kejl huwa mitfi biex jibqa&apos; bla tibdil.</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Adatta għall-paġna</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Adatta għall-wisa&apos;</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>Wiri</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>Skrollja</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>Pannelli</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Aqleb għat-tema tad-dokument tradizzjonali</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Aqleb għat-tema tad-dokument tal-kumdità (skur).</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>Password Meħtieġa</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>Iftaħ mill-URL</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>Ma setgħetx toħloq il-folder tat-tniżżil.</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>Niżżel %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ikkanċella</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>It-tab ingħalqet. Il-fajl tħassar.</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>L-ebda tab magħluqa reċentement biex terġa &apos;tinfetaħ</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>Issejvja paġna bħala</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>Werrej</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>Miniatures</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>Kummenti</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>Għażla OCR</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>L-ebda data tal-lingwa OCR mhi installata.

Iftaħ il-maniġer tal-lingwa biex iżżid lingwa (eż. Ingliż)?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>Nagħrfu...</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[OCR falla: %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1 jibqa&apos; mgħobbi. %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (karta)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Daħħal paġni bħal 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>&quot;%1&quot; mhuwiex numru ta&apos; paġna validu.</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>Il-paġna %1 hija barra mill-firxa (1-%2).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>&quot;%1&quot; mhix firxa ta&apos; paġna valida.</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>Il-firxa &quot;%1&quot; hija barra mill-firxa (1-%2).</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>Il-firxa &quot;%1&quot; hija lura - iktebha bħala baxxa-għola.</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>Kollha</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>Stampa</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>Printer</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>Ebda printers disponibbli</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>Isem:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>Daqs tal-karta:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>Ipprintja f&apos;fajl PDF minflok</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Orjentazzjoni</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>Vertikali</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>Orizzontali</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>Paġni</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>Il-paġni kollha (paġna 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>Il-paġni kollha (paġna 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>Paġna kurrenti (paġna %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>Paġni minn</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>sa</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>eż. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>Tqassim tal-paġna</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>Waħda għal kull folja</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>Irrepeti l-paġna</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>Ringieli</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>Kolonni</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>Kif murija</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>Orjentazzjoni tal-paġna:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Għażliet</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>Kopji tax-xogħol kollu tal-istampar.</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>Kopji:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>Kulur</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>Skala griża</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>Iswed u abjad</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>Kulur:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>Abbozz (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>Normali (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>Għoli (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Kwalità:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>Adatta għall-paġna</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>Daqs attwali</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>Personalizzat</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>Personalizzat</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>Skala:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>Iċċentrat</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>Iċċentrat vertikalment</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>Iċċentrat orizzontalment</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>Fuq ix-xellug</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>Allinjament:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>Stampa fuq iż-żewġ naħat</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>Fuq żewġ naħat:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>Previżjoni</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>Il-paġna ta&apos; preview ta&apos; qabel</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>Il-paġna ta&apos; preview li jmiss</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>Il-printer %1 m&apos;għadux disponibbli.</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>Kopji għal kull folja: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>Adatta għaċ-ċella</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>Il-linji gwida miksura ma jiġux stampati</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>Il-linja miksura turi ż-żona li tista&apos; tiġi stampata</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>Stampa bl-użu tad-djalogu tas-sistema...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ikkanċella</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>Qed nistennew li s-server tal-istampar jagħti s-settings ta&apos; %1.</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>Dan id-dokument m&apos;għandux paġni x&apos;jistampa.</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>Agħżel printer jew ipprintja f&apos;fajl PDF.</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>Agħżel daqs tal-karta.</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>Qed jitgħabba…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>Dan l-istampatur ma jappoġġjax id-daqs tal-karta magħżul.</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>Is-settings tal-printer ma setgħux jiġu applikati.</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>Id-daqs tal-karta magħżul ma jistax juża dawn il-marġini tal-printer.</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>Ma setgħetx tiġi ċċekkjata l-lista tal-printers.</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>Ebda paġni magħżula</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>Paġna %1 minn %2</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>Paġna %1 · %2 minn %3 magħżula</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>dokument</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>Stampa fil-fajl</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>Fajls PDF (*.pdf)</translation>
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
        <translation>Fuq</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>&apos;l isfel</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>Iftaħ</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Issejvja l-bidliet</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>Tieqa ġdida</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>Tab ġdida</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>Agħlaq tab</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>Erġa&apos; tiftaħ tab magħluqa</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>Aqleb bejn it-tabs</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>Sib</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>Sib li jmiss / preċedenti</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>Il-paġna ta&apos; qabel/li jmiss</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>Kabbar / ċekken</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>Adatta għall-paġna / għall-wisa&apos;</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>Aqleb bejn adattament għall-paġna u għall-wisa&apos;</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>Dawwar xellug / lemin</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>Ikkopja / Agħżel kollha</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>Kumment</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>Għażla OCR</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>Kejjel</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>Imla l-formoli</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>Stampa</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>Skrin sħiħ</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Issettjar</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>Ġenerali</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Dehra</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>Wiri</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>Annotazzjonijiet</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>Kejl</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>Formoli</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>Shortcuts tat-tastiera</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>Aġġornament</translation>
    </message>
    <message>
        <source>About</source>
        <translation>Dwar</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>Lingwa</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Lingwa tal-wiri:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Mervin se jerġa&apos; jibda.</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>Fajls tal-ftuħ</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>Tab ġdida fit-tieqa attwali</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>Tieqa ġdida</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>Meta tiftaħ PDF:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Erġa&apos; niftaħ it-tabs tiegħi meta jibda Mervin</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>Memorja u trej</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>Ħatt dokumenti inattivi wara (minuti)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>Qatt</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>Agħlaq fit-trej tas-sistema</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>Żomm lil Mervin jaħdem meta tagħlaq it-tieqa. Uża Nieqaf Mervin mill-menu tat-trej biex toħroġ.</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>Fajls riċenti</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>Fajls riċenti murija:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>Storja reċenti miżmuma:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>Ismijiet</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>Kontenut</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>Kollha (ismijiet, imbagħad kontenut)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>Tfittxija default:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>Żomm fajls imneħħija fil-lista</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>Aġġorna awtomatikament mal-bidu (kull 30 jum)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>Din il-kopja ma tistax taġġorna ruħha. Il-buttuna “Iċċekkja għal aġġornament” turi minn fejn tista’ tniżżel verżjoni ġdida.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Iċċekkja għal aġġornament</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>Integrazzjoni tas-sistema</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>Issettja bħala App PDF Default</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>Diżattivat meta taħdem b&apos;--profile</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin ma setax jistabbilixxi lilu nnifsu bħala t-telespettatur PDF default tiegħek awtomatikament.

Iftaħ is-Settings tas-sistema tiegħek → Applikazzjonijiet Default (jew ikklikkja bil-lemin PDF → Iftaħ Bil) u agħżel Mervin PDF għall-fajls PDF.</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Microsoft Store jimmaniġġja l-aġġornamenti ta’ din l-app.</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Iftaħ Microsoft Store</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>Applikazzjoni</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>Verżjoni kurrenti: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>Agħżel kulur aċċent</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>Irrisettja</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>Kulur tal-aċċent:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>Uża l-kulur tal-aċċent tas-sistema</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>Dokument</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>Kumdità tiskura l-paġna u żżomm ir-ritratti ċari.</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Adatta għall-wisa&apos;</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Adatta għall-paġna</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>Żum awtomatiku:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>Skrolljar kontinwu</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>Paġna waħda</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>Skrolljar default:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>Uri żewġ paġni maġenb xulxin</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>Kulur tal-enfasi default:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>Kulur għal enfasi u kummenti ġodda</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>Isem l-awtur:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>Lingwa default:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>Lingwi installati</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>Żid Lingwi...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>Iftaħ folder</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>Waħħal mal-vertiċi &amp;&amp; mat-truf</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>Waħħal il-punti tat-tarf mal-linji tat-tpinġija għal għażla preċiża tal-ġeometrija CAD</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>Distanza</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>Linja maqsuma</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>Erja</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>Angolu</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>Tip default:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>Unità default:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>Postijiet deċimali:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>Wisa&apos; tal-linja:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>Iftaħ dokumenti b&apos;formoli fil-modalità Imla Formoli</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>Idħol awtomatikament fil-modalità Imla Formoli meta PDF ikollu oqsma li jistgħu jimtlew</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>Jenfasizza l-oqsma tal-formola li jistgħu jimtlew</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>Lewn l-oqsma tal-formola li jistgħu jimtlew waqt li l-għodda Imla Formoli tkun attiva</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>Verżjoni %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF huwa softwer liberu taħt il-GNU AGPL v3, mingħajr garanzija.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Komponenti open-source&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (konnessa dinamikament; il-libreriji jistgħu jiġu sostitwiti).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 jew kummerċjali. Rendering, test, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Operazzjonijiet ta &apos;sigurtà u paġna.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, u &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Għażla OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Fajl ta&apos; konfigurazzjoni.&lt;/li&gt;&lt;li&gt;Miġbura minn MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Ara &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; għal testi tal-liċenzja sħaħ.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>Daħħal 1 sa %1 minuti sħaħ, jew iċċekkja Qatt.</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>Żomm id-dokumenti mgħobbija, inkluż fit-trej.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>Ma setgħetx issalva s-settings.

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>Qatt iċċekkjat</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>Iċċekkjat l-aħħar %1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>Xejn</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>OCR jeħtieġ mill-inqas lingwa waħda</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>Neħħi %1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>L-ebda lingwa OCR installata</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Neħħi l-Lingwa OCR</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>Neħħi %1? Tista&apos; tniżżlu mill-ġdid b&apos;Żid Lingwi.</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>Ma setgħetx tneħħi %1 mill-folder tal-lingwa OCR.</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ingliż</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Għarbi</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ażerbajġani</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Belarussu</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Bulgaru</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Bosnijan</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Katalan</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Montenegrin</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ċek</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Daniż</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ġermaniż</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Grieg</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Spanjol</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Estonjan</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Finlandiż</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Franċiż</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Irlandiż</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ħindi</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Kroat</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ungeriż</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Armenjan</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Indoneżjan</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Iżlandiż</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Taljan</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ġappuniż</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ġorġjan</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Każak</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Korean</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Lussemburgiż</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Litwan</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Latvjan</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Maċedonjan</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Malti</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Norveġiż Bokmål</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Olandiż</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ninorsk Norveġiż</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Pollakk</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Portugiż, Brażil</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Portugiż, Portugall</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Romansh</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Rumen</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Russu</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Slovakk</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Sloven</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Albaniż</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Serb</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Svediż</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Tajlandiż</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Tork</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ukrain</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Vjetnamiż</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ċiniż, Simplifikat</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ċiniż, tradizzjonali</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>Kumment</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>Agħlaq l-għodda tal-kummenti</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>Agħżel</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>Pointer: agħżel u kkopja test (l-ebda annotazzjoni)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>Ikklikkja l-paġna biex tpoġġi kumment b&apos;nota li twaħħal</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Enfasizza</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>Immarka t-test magħżul</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Issottolinja</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>Issottolinja t-test magħżul</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Aqta&apos; b&apos;linja</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>Aqta&apos; b&apos;linja t-test magħżul</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>Agħlaq</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>Żid kumment...</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>Ħassar annotazzjoni</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>Annotazzjoni</translation>
    </message>
    <message>
        <source>%1  ·  %2</source>
        <extracomment>Header of an annotation&apos;s card. %1 is the author (or &quot;Annotation&quot;), %2 the date it was last changed.</extracomment>
        <translation>%1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::CalibrationDialog</name>
    <message>
        <source>Calibrate</source>
        <extracomment>Window title (verb): set the drawing scale from a line of known length.</extracomment>
        <translation>Ikkalibra</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>Daħħal it-tul reali tal-linja li ġibdet biex tissettja l-iskala tat-tpinġija.</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>Tul magħruf:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>Issettja Skala</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>Issettja l-iskala tat-tpinġija billi ttajpja proporzjon tal-iskala.</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>Proporzjon tal-iskala 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>Enfasizza</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>Issottolinja</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>Linja fuq it-test</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>Nota</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>Annotazzjoni</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>Għad m&apos;hemmx annotazzjonijiet.

Uża l-għodda Enfasizza jew Kumment biex iżżidhom.</translation>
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
        <translation>Ma setgħetx tikteb il-PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>Ma setgħetx toħloq dokument temporanju.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>Tema tad-dokument</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>Tradizzjonali</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>Kumdità</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>Maqlub</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>Karta bajda, test skur u stampi fil-kuluri oriġinali tagħhom</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>Karta griża skura, test ħafif u ritratti li jinqraw</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>Karta sewda, test ħafif u kuluri ta &apos;stampa maqluba</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>Segwi t-tema tal-interfaċċa</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>Esporta bil-kejl</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>Dan id-dokument fih kejl Mervin PDF.
Meta tesporta kopja, il-kejl jiżdied mal-PDF.
Dan il-kejl esportat ma jistax jiġi editjat.
Il-fajl esportat jista&apos; jara fi kwalunkwe viewer PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>Ħassar paġni minn %1</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>Oħroġ paġni</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>Paġni</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;Żid Firxa</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;Nimxu &apos;l fuq</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;Nimxu &apos;l isfel</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;Neħħi</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>Ħassar il-Paġna</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>Żomm il-Paġna</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>Neħħi</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;Password:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>Dan il-PDF huwa kriptat</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;Issejvja bħala:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;Ibbrawżja...</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;Iftaħ meta jkun lest</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>Ħassar il-paġni</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>Oħroġ</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>eż. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>Paġna jew firxa waħda, bħal 5 jew 5-7.</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>Uri l-Paġni %1</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>ta&apos; %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 Bidliet mhux salvati mhumiex inklużi.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>Dan il-PDF ma jistax jinqara biex jitħassru paġni.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>Dan il-PDF ma jistax jinqara għall-estrazzjoni.</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>Daħħal il-password għal dan il-PDF.</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>Dik il-password mhix korretta.</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>Issejvja kopja editjata</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>Issejvja l-paġni estratti</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>Dokumenti PDF (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>In-numru ta&apos; paġni nbidel. Iċċekkja l-firxiet u erġa&apos; pprova.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; diġà jeżisti. Ibdelha?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>Ma setax jinkiteb &quot;%1&quot;. Jekk programm ieħor għandu l-fajl miftuħ, agħlqu u erġa&apos; agħfas Ħassar il-paġni, jew agħżel isem ieħor.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>Ma setax jinkiteb &quot;%1&quot;. Jekk programm ieħor għandu l-fajl miftuħ, agħlqu u erġa&apos; agħfas Oħroġ, jew agħżel isem ieħor.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>Daħħal paġna jew firxa, bħal 5-7.</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>Riżultat: paġna 1.</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>Żid firxa ta &apos;paġni għall-estratt.</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>Ringiela %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>Paġna %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>Il-paġna %1 issir il-paġna %2 tal-estratt.</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>Riżultat: paġni: %n, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n, fl-ordni murija.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>Riżultat: paġni li jibqgħu: %n minn %1 (%2).</numerusform>
            <numerusform>Riżultat: paġni li jibqgħu: %n minn %1 (%2).</numerusform>
            <numerusform>Riżultat: paġni li jibqgħu: %n minn %1 (%2).</numerusform>
            <numerusform>Riżultat: paġni li jibqgħu: %n minn %1 (%2).</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>Ikklikkja l-paġni li trid tħassar, jew żid firxa.</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>Il-paġna %1 se titħassar. Ikklikkja biex iżżommha.</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>Ikklikkja biex tħassar il-paġna %1.</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>Paġni %1 (għadd: %n). Ikklikkja biex turihom.</numerusform>
            <numerusform>Paġni %1 (għadd: %n). Ikklikkja biex turihom.</numerusform>
            <numerusform>Paġni %1 (għadd: %n). Ikklikkja biex turihom.</numerusform>
            <numerusform>Paġni %1 (għadd: %n). Ikklikkja biex turihom.</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>Agħżel fejn tissejvja l-kopja editjata.</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>Agħżel fejn issalva l-paġni estratti.</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>Dan huwa folder. Żid isem tal-fajl.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>Dak il-folder ma jeżistix.</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>Il-kopja editjata ma tistax tissostitwixxi d-dokument li ġejja minnu.</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>L-estratt ma jistax jissostitwixxi d-dokument li ġej minnu.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Dak il-fajl huwa miftuħ f&apos;tab. Agħżel isem ieħor.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>Paġni mħassra: %n. Il-kopja ġiet salvata bħala %1</numerusform>
            <numerusform>Paġni mħassra: %n. Il-kopja ġiet salvata bħala %1</numerusform>
            <numerusform>Paġni mħassra: %n. Il-kopja ġiet salvata bħala %1</numerusform>
            <numerusform>Paġni mħassra: %n. Il-kopja ġiet salvata bħala %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>Paġna estratta %1 għal %2</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>Paġni estratti: %n. Destinazzjoni: %1</numerusform>
            <numerusform>Paġni estratti: %n. Destinazzjoni: %1</numerusform>
            <numerusform>Paġni estratti: %n. Destinazzjoni: %1</numerusform>
            <numerusform>Paġni estratti: %n. Destinazzjoni: %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>Neħħi</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>Ikkopja l-fajl</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>Iftaħ folder</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>Ikkopja l-mogħdija tal-fajl</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>Ikkopja l-mogħdija tal-folder</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Ma setgħetx tikkopja &quot;%1&quot;: il-fajl m&apos;għadux jeżisti.</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>Sib fid-dokument</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>Riżultat ta&apos; qabel (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>Riżultat li jmiss (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>Iddistingwi ittri kbar u żgħar</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>Kelma sħiħa</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>Agħlaq (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>Ebda riżultati</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 minn %2</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Merħba għal Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Lingwa tal-wiri:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>Lingwa tal-wiri</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>Niżżel OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Agħmel Mervin PDF it-telespettatur PDF default tiegħi</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>L-issettjar tal-Windows jinfetaħ sabiex tkun tista&apos; tikkonferma.</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Kompli</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin ma setax jistabbilixxi lilu nnifsu bħala t-telespettatur PDF default tiegħek awtomatikament.

Iftaħ is-Settings tas-sistema tiegħek → Applikazzjonijiet Default (jew ikklikkja bil-lemin PDF → Iftaħ Bil) u agħżel Mervin PDF għall-fajls PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>Fittex il-lingwi</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>Lingwi</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>Immaniġġja l-Lingwi OCR</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>Lingwa default</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>Lingwa OCR default</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>Disponibbli - l-aħjar mudelli</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>Fittex lingwi jew kodiċi</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>Fittex lingwi OCR disponibbli</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>Tagħbija mudelli tal-lingwa tal-aqwa kwalità...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>Il-katalgu tal-lingwa mhux disponibbli</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Iċċekkja l-konnessjoni tiegħek, imbagħad iftaħ mill-ġdid dan id-djalogu. %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>Il-katalgu tal-lingwa rritorna tweġiba invalida.</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>Xogħol...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>Mudelli tal-aqwa kwalità disponibbli: %n</numerusform>
            <numerusform>Mudelli tal-aqwa kwalità disponibbli: %n</numerusform>
            <numerusform>Mudelli tal-aqwa kwalità disponibbli: %n</numerusform>
            <numerusform>Mudelli tal-aqwa kwalità disponibbli: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>Neħħi</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>L-ebda lingwa OCR installata</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>Installat (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>%1 totali</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>Żid</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>Ebda lingwi li jaqblu</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>Niżżel il-Lingwa OCR</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>Ma setgħetx tniżżel %1.

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Ma setax isalva %1 fil-folder tal-lingwa OCR.</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>Il-mudell imniżżel mhuwiex validu u tneħħa.

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Neħħi l-Lingwa OCR</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Ma setgħetx tneħħi %1 mill-folder tal-lingwa OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>Kejjel</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>Agħlaq l-għodda tal-kejl</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Kejjel: ikklikkja l-paġna biex tqiegħed punti; itfi l-għodda biex tagħżel test</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>Distanza</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>Kejjel distanza dritta</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>Linja maqsuma</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>Kejjel tul b&apos;ħafna segmenti</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>Erja</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>Kejjel żona u perimetru tal-poligonu</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>Angolu</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>Kejjel angolu (tliet punti)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>Skala -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>Unità</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>Deċimali</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>Inqas deċimali</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>Aktar deċimali</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>Wisa&apos; tal-linja</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>Ikkalibra</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>Issettja l-iskala billi tfassal linja ta &apos;tul magħruf</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>Issettja Skala</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>Issettja l-iskala manwalment billi ttajpja proporzjon (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>Irrisettja</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>Neħħi l-kalibrazzjoni manwali u uża l-iskala maħżuna fil-PDF</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>Kejl</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>Ċara l-kejl kollu</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>Ikkopja l-valur</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Ħassar il-kejl</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>Neħħi dan il-kejl</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>Għaqqad PDFs</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>Fajls huma magħquda minn fuq għal isfel, fl-ordni murija.</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>Fajl</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>Paġni, fl-ordni</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>Żid Fajls...</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>Nimxu &apos;l fuq</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>Nimxu &apos;l isfel</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>Idduplika</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>Neħħi</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>Il-fajl magħqud mhux se jkun kriptat.</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>Issejvja bħala:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>Agħżel fejn tikteb il-PDF magħqud</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Ibbrawżja...</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>Għaqqad</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>Id-destinazzjoni nbidlet. Agħfas “Għaqqad” mill-ġdid biex tirrevediha.</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>Ma setgħetx tiġi ċċekkjata d-destinazzjoni. Agħfas “Għaqqad” biex terġa&apos; tipprova, jew agħżel isem ieħor.</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>Il-fajl ma fih l-ebda paġni.</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>Dan il-PDF huwa kriptat. Iftaħu f&apos;Mervin, uża Dokument &gt; Sigurtà biex issalva kopja mingħajr kriptaġġ, imbagħad żid dik il-kopja minflok.</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>Żid PDFs biex Jingħaqdu</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>Dokumenti PDF (*.pdf)</translation>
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
            <numerusform>Dawn il-fajls ma jistgħux jingħaqdu:

%1</numerusform>
            <numerusform>Dawn il-fajls ma jistgħux jingħaqdu:

%1</numerusform>
            <numerusform>Dawn il-fajls ma jistgħux jingħaqdu:

%1</numerusform>
            <numerusform>Dawn il-fajls ma jistgħux jingħaqdu:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>Issejvja PDF magħqud</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>eż. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>Ittajpja firxa ta&apos; paġna fil-kolonna Paġni, pereżempju 1-3, 5, 8-10 - jew %1. Il-paġni jittieħdu fl-ordni li ttajpjahom.</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>Agħżel fejn issalva l-PDF magħqud.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Dak il-fajl huwa miftuħ f&apos;tab. Agħżel isem ieħor.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>Il-fajl magħqud ma jistax jissostitwixxi wieħed mill-fajls li qed jingħaqdu. Agħżel isem differenti.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; diġà jeżisti. Ibdelha?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>L-amalgamazzjoni falliet fuq &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>Ma setax jinkiteb &quot;%1&quot;. Jekk programm ieħor għandu l-fajl miftuħ, agħlqu u erġa&apos; agħfas Għaqqad, jew agħżel isem ieħor.</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>&quot;%1&quot; għadu qed jinqara.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; huwa kriptat u ma jistax jingħaqad.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; ma setax jinqara.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; m&apos;għandux paġni.</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Daħħal paġni bħal 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>Qed jinqara…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>Imsakkar</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>Ma jinqarax</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 minn %2</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>Żid PDFs biex jingħaqdu.</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>Din l-għaqda għadha ma tistax taħdem.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>fajls: %n</numerusform>
            <numerusform>fajls: %n</numerusform>
            <numerusform>fajls: %n</numerusform>
            <numerusform>fajls: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>Riżultat: paġni: %n; %1, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n; %1, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n; %1, fl-ordni murija.</numerusform>
            <numerusform>Riżultat: paġni: %n; %1, fl-ordni murija.</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>Ringiela %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>Għażla OCR</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>Lingwa</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>Immaniġġja l-Lingwi</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>It-test rikonoxxut se jidher hawn; tista teditjaha qabel tikkopja.</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>Ippreserva l-waqfiet tal-linja</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>Neħħi spazji esterni awtomatikament</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>Ikkopja</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>Talba OCR invalida.</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>Iftaħ PDF</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Dokumenti PDF (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Il-fajls kollha (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>Dokumenti PDF (*.pdf);;Il-fajls kollha (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;Isem tal-fajl jew URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;Ħares ġewwa:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;Fajls tat-tip:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>Paġna %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(l-ebda werrej)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>Il-paġna ma teżistix.</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>Ma tistax tħassar il-paġni kollha.</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>Din l-operazzjoni mhix appoġġjata għal formoli PDF b’data XFA.</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>Ir-rotazzjoni trid tkun multiplu ta&apos; 90 grad.</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>Għadd ta’ paġni: %n; il-paġna %1 ma teżistix.</numerusform>
            <numerusform>Għadd ta’ paġni: %n; il-paġna %1 ma teżistix.</numerusform>
            <numerusform>Għadd ta’ paġni: %n; il-paġna %1 ma teżistix.</numerusform>
            <numerusform>Għadd ta’ paġni: %n; il-paġna %1 ma teżistix.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>Proprjetajiet</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>Agħlaq</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>Ikkopja proprjetà</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>Is-server tal-istampar qed jitlob isem tal-utent u password biex jistampa fuq %1.</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>Il-konnessjoni mhix ikkriptata, għalhekk oħrajn fuq in-netwerk jistgħu jaqraw il-password.</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;Isem tal-utent:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;Password:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>Is-server tal-istampar ma aċċettax dak l-isem tal-utent u l-password.</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>Previżjoni tal-istampar</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>Ma setgħetx tirrendi din il-paġna.</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>Ebda paġna biex tipprevedi.</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>Tagħbija preview...</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>Hija meħtieġa password biex tiftaħ dan id-dokument.</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>Xejn</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>Mhux magħruf</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>Password fiha karattri li AES-128 u RC4-128 ma jistgħux jużaw. Agħżel AES-256.</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>L-ipproċessar tal-PDF waqaf jew qabeż limitu ta’ sigurtà. Ipprova dokument iżgħar.</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>Waqqaf</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>Iftaħ f&apos;tieqa ġdida</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>Ċar fajls nieqsa</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>Qed tfittex...</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>Tiftix fajl %1 minn %2</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>Imwaqqaf</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>Favoriti</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>Riċenti</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>Għadu l-ebda fajl riċenti</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>L-ebda ismijiet ta&apos; fajls ma fihom &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>L-ebda dokument ma fih &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>L-ebda ismijiet ta&apos; fajls jew dokumenti ma fihom &quot;%1&quot;</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>%1 bi stilla, %2 riċenti</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Illum</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Ilbieraħ</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>Jiem ilu: %n</numerusform>
            <numerusform>Jiem ilu: %n</numerusform>
            <numerusform>Jiem ilu: %n</numerusform>
            <numerusform>Jiem ilu: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>Paġni: %n</numerusform>
            <numerusform>Paġni: %n</numerusform>
            <numerusform>Paġni: %n</numerusform>
            <numerusform>Paġni: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>Imwaqqaf. Fajls misjuba: %n</numerusform>
            <numerusform>Imwaqqaf. Fajls misjuba: %n</numerusform>
            <numerusform>Imwaqqaf. Fajls misjuba: %n</numerusform>
            <numerusform>Imwaqqaf. Fajls misjuba: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>Fajls misjuba: %n</numerusform>
            <numerusform>Fajls misjuba: %n</numerusform>
            <numerusform>Fajls misjuba: %n</numerusform>
            <numerusform>Fajls misjuba: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
Taqbila f&apos;paġna %2</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
Dan il-fajl m&apos;għadux fuq disk.</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>Riżultati: %n</numerusform>
            <numerusform>Riżultati: %n</numerusform>
            <numerusform>Riżultati: %n</numerusform>
            <numerusform>Riżultati: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>L-aħħar dokumenti li ftaħt: %n</numerusform>
            <numerusform>L-aħħar dokumenti li ftaħt: %n</numerusform>
            <numerusform>L-aħħar dokumenti li ftaħt: %n</numerusform>
            <numerusform>L-aħħar dokumenti li ftaħt: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>Fajl mhux misjub</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>&quot;%1&quot; ma setax jinstab.</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>Jista&apos; jkun ġie mċaqlaq, isem ġdid jew imħassra.</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>Sib</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>Neħħi mill-istorja</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>Sib &quot;%1&quot;</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>Dokumenti PDF (*.pdf);;Il-fajls kollha (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>Ċara</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>Ismijiet</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>Fittex l-ismijiet tal-fajls</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>Kontenut</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>Fittex ġewwa dokumenti</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>Kollha</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>Fittex l-ismijiet tal-fajls, imbagħad ġewwa d-dokumenti</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>Fittex ismijiet u kontenut</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>Ma setgħetx talloka kuntest ta&apos; dokument.</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>Ma setax jinqara d-dokument.</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>Il-fajl ma nstabx.</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>Il-fajl huwa bil-ħsara.</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>Dan id-dokument huwa protett minn password.</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>Il-password ma ġietx aċċettata.</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>Għadd</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>Output</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>Iddreggja biex tordna mill-ġdid</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>Neħħi din ir-ringiela</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>Qed jiġi ċċekkjat il-folder...</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>Sigurtà tad-Dokument</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>Sigurtà kurrenti</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>Ikkodifika / issettja password</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>ħalli vojt biex tiftaħ mingħajr password</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>tuża l-password tal-ftuħ b&apos;mod awtomatiku</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>tuża password każwali b&apos;mod awtomatiku</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (rakkomandat)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (dgħajjef)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>Ħalli l-istampar</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>Ħalli l-ikkupjar tat-test</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>Ħalli l-modifika</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>Ħalli l-annotazzjoni</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>Password tal-ftuħ</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>Password tas-sid</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>Algoritmu</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>Ikkodifika u ssejvja bħala</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>Neħħi l-kriptaġġ</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>Neħħi l-password (issejvja kopja dekriptata)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>Neħħi r-restrizzjonijiet tas-sid</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;Ma setax jaqra l-informazzjoni tas-sigurtà.&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256 juża biss l-ewwel 127 byte ta&apos; password. Agħmel iż-żewġ passwords differenti fihom.</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128 u RC4-128 jużaw biss l-ewwel 32 karattru ta&apos; password. Agħmel iż-żewġ passwords differenti fihom.</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Hija meħtieġa password.</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Permess</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Mhux permess</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>Dan id-dokument &lt;b&gt;mhuwiex kriptat&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>B&apos;riżoluzzjoni baxxa biss</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>Assemblaġġ tal-paġni biss</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;Kriptat&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Stampar: %3 · Ikkupjar: %4 · Modifika: %5 · Annotazzjoni: %6&lt;br&gt;&lt;i&gt;Nota: Mervin qatt ma jinforza dawn l-indikaturi tal-permessi.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>Issejvja bħala</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>Dokumenti PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>Uża password tas-sid differenti biex tirrestrinġi l-permessi.</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>Dan jikteb kopja bir-restrizzjonijiet kollha tas-sid-password mneħħija (l-istampar, l-ikkuppjar, u l-editjar isiru permessi).

Kompli?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>L-operazzjoni falliet</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>Il-password korretta hija meħtieġa.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>“%1” diġà jeżisti. Trid tissostitwih?</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>Id-destinazzjoni nbidlet. Erġa&apos; pprova biex tirrevediha.</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>Ma setgħetx tiġi ċċekkjata d-destinazzjoni. Erġa&apos; pprova jew agħżel isem ieħor.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>L-operazzjoni falliet.

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>Ma setgħetx toħloq il-folder għall-irkupru tad-dokument.</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Qed jinfetaħ %1 minn %2. Id-drajv mhux qed iwieġeb.</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Qed jissejvja fi %1. Id-drajv mhux qed iwieġeb.</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Qed jinqara %1 minn %2. Id-drajv mhux qed iwieġeb.</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>Ipprova mill-ġdid</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>Agħlaq</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>Waqqaf l-istennija</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>Qed jinkiteb f&apos;dan il-fajl. Erġa&apos; pprova meta l-operazzjoni tintemm.</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>Id-dokument tneħħa mill-memorja.</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>Id-dokument għadu qed jgħabbi.</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>Ma setgħetx tipproteġi l-kopja ta&apos; rkupru tad-dokument.</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>Ma setax jgħabbi dan id-dokument.</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>Tagħbija</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>L-istennija twaqqfet. Id-dokument jibqa&apos; msakkar sakemm id-drajv iwieġeb.</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>Qed jistampa fuq %1. L-istampatur mhux qed iwieġeb.</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1 huwa bil-ħsara jew mhux komplut (%2). Ibdelha b&apos;kopja ġdida tad-dejta tal-lingwa.</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>komponent %1 ma jibdax b&apos;għadd unichar</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>il-komponent %1 jiddikjara %2 unichars iżda jżomm %3</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>il-komponent %1 għandu dħul unichar vojt</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>komponent %1 jelenka l-unichar &quot;%2&quot; darbtejn</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>Ma jistax jaqra %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>il-fajl huwa żgħir wisq biex iżomm intestatura</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>l-intestatura hija maqtugħa</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>Għadd ta&apos; komponenti mhux plawżibbli %1 - din x&apos;aktarx mhix data tal-lingwa Tesseract</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>it-tabella tal-offsets teħtieġ %1 bytes, iżda l-fajl għandu %2 biss</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>it-tabella tal-offsets hija maqtugħa</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>komponent %1 jibda f&apos;%2, barra mill-fajl %3-byte</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>komponent %1 jibda f&apos;%2, qabel il-komponent preċedenti</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>il-komponent %1 għandu tul mhux pożittiv %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>ma jistax ifittex il-komponent %1</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>komponent %1 huwa maqtugħ</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Ċiniż (Simplifikat)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Ċiniż (Tradizzjonali)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>Ġermaniż Fraktur</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>Matematika / sejbien ta &apos;ekwazzjoni</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>Sejbien tal-orjentazzjoni u tas-sistema tal-kitba</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Afrikans</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Amhariku</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Għarbi</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Assamese</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ażerbajġani</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Belarussu</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bangla</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tibetan</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bosnijan</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Breton</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bulgaru</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Katalan</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cebuano</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ċek</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cherokee</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Korsiku</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Welsh</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Daniż</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ġermaniż</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Divehi</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Dzongkha</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Grieg</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ingliż</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Esperanto</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Estonjan</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bask</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Faroese</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Persjan</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Filippin</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Finlandiż</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Franċiż</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Friż tal-Punent</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Galliku Skoċċiż</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Irlandiż</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Galizjan</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Grieg Antik</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gujarati</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Kreol Ħaitjan</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ebrajk</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ħindi</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Kroat</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ungeriż</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Armenjan</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Inuktitut</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Indoneżjan</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Iżlandiż</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Taljan</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ġavaniż</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ġappuniż</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Kannada</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ġorġjan</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Każak</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Khmer</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Kirgiż</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Korean</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Lao</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Latin</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Latvjan</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Litwan</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Lussemburgiż</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Malajalam</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Marathi</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Maċedonjan</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Malti</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Mongoljan</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Māori</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Malajan</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Burmiż</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Nepaliż</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Olandiż</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Oċċitan</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Odia</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Punġabi</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Pollakk</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Portugiż</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Pashto</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Quechua</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Rumen</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Russu</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sanskrit</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sinhala</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Slovakk</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sloven</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sindhi</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Spanjol</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Albaniż</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Serb</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sundaniż</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Swaħili</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Svediż</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sirjaku</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tamil</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tatar</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Telugu</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Taġik</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tajlandiż</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tigrinya</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tongan</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tork</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ujgur</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ukrain</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Urdu</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Użbek</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Vjetnamiż</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Jiddix</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Joruba</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>Tema UI</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>Skur</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>Ċar</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>Segwi sistema</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>Tieqa, vireg tal-għodod u djalogi skuri</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>Tieqa, vireg tal-għodod u djalogi ċari</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>Taqleb bejn id-dawl u d-dlam bis-sistema operattiva</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>Aġġornament</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>Ma setgħetx tiċċekkja għal aġġornamenti bħalissa.

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>It-tweġiba tas-server tal-aġġornamenti ma setgħetx tinqara.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Iċċekkja għal aġġornament</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Int aġġornat.

Mervin PDF %1 hija l-aħħar verżjoni.</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>L-aġġornament lest</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Mervin PDF %1 tniżżel.</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>Erġa&apos; ibda Mervin issa biex tinstalla l-aġġornament, jew agħżel “Aktar tard” biex tinstallah id-darba li jmiss li tibda Mervin.</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>Aktar tard</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>Issa</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>Aġġornament disponibbli</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 huwa disponibbli.</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Għandek %1.</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>Iftaħ il-paġna tat-tniżżil</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>Ma setgħetx issalva l-aġġornament.

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Niżżel Mervin PDF %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ikkanċella</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>It-tniżżil tal-aġġornament falla.

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>L-aġġornament imniżżel falla l-kontroll tal-integrità tiegħu u ġie mormi.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>Ma setgħetx issalva l-aġġornament.</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>Mervin ma setax jingħalaq biex jitlesta l-aġġornament.

Agħlaq l-Issettjar u d-djalogi l-oħra u stenna sakemm jintemmu l-operazzjonijiet li għaddejjin. Imbagħad erġa&apos; agħżel “Iċċekkja għal aġġornament”.</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>Ma setgħetx tibda l-installatur. Huwa ffrankat fuq:

%1

Mexxiha biex tispiċċa l-aġġornament.</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>Ma setgħetx tinstalla l-aġġornament. %1

L-AppImage l-ġdida hija ssejvjata fuq:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Qed ninstalla Mervin PDF %1...</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>L-aġġornament ma setax jiġi installat.

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>Din il-kopja mhix qed taħdem bħala AppImage.</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>Ma setgħetx tikteb lil %1.</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>Ma setax jissostitwixxi %1.</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>Ikkopja l-valur</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Ħassar il-kejl</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>Pinġi linja fuq dimensjoni magħrufa...</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>Ebda skala - Ikkalibra (karta · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>Skala %1 · %2 · kalibrat</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>Skala %1 · %2 · manwal</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>Skala %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Uri Mervin</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Nieqaf Mervin</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>Id-dokument jibqa&apos; mgħobbi</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>Metadata tal-kejl invalida.</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>Metadejta tal-kejl mhux appoġġjata.</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>Il-kejl huwa kbir wisq biex jiġi ssalvat.</translation>
    </message>
</context>
</TS>
