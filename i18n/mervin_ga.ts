<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ga" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>Cuir isteach pasfhocal an doiciméid:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>Líon na gcomhad atá ann cheana san fhillteán %1: %n. Ionadaigh iad?</numerusform>
            <numerusform>Líon na gcomhad atá ann cheana san fhillteán %1: %n. Ionadaigh iad?</numerusform>
            <numerusform>Líon na gcomhad atá ann cheana san fhillteán %1: %n. Ionadaigh iad?</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>Athraíodh “%1” tar éis na seiceála, mar sin stad an scoilteadh gan é a ionadú.</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Theip ar an oibríocht</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Tá pasfhocal ag teastáil.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>Theip ar an oibríocht.

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>Leathanaigh (m.sh. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>Críochnaithe</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>Sábháilte chuig:
%1

Oscail anois é?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;Rothlaigh Leathanaigh</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;Scrios Leathanaigh</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;Bain leathanaigh amach</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>Scoilt na Leathanaigh go léir in Aon Chomhad Gach Ceann</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;Comhcheangail PDF</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;Slándáil</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>Sábháil mar Chóip</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>Doiciméid PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>Seans go bhfuil na leathanaigh a seoladh chuig an printéir priontáilte cheana féin.</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>Níorbh fhéidir an jab priontála a chríochnú.</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>Níor ghlac an freastalaí priontála leis an jab priontála.</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>Roghnaigh ainm comhaid eile - úsáid Sábháil athruithe chun scríobh ar ais go dtí an bunleagan.</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>Tá an ceann scríbe oscailte i gcluaisín.</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>Níorbh fhéidir sábháil:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>Pasfhocal ag teastáil</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>Cuir isteach an focal faire le haghaidh %1.</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>Sábháil</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>Dún an radharc eile den chomhad seo roimh shábháil, nó sábháil cóip.</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>Comhad athraithe</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>D&apos;athraigh %1 ar diosca ó osclaíodh é. Cuir do chóip curtha in eagar ina áit?</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
Cáipéis curtha in eagar coinnithe ag %2.
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>Ná sábháil</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>Comhaid scríofa: %n. Ceann scríbe:
%1</numerusform>
            <numerusform>Comhaid scríofa: %n. Ceann scríbe:
%1</numerusform>
            <numerusform>Comhaid scríofa: %n. Ceann scríbe:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>Sábháladh an comhad, ach níorbh fhéidir é a oscailt arís. Tá an chóip atheagraithe fós ar oscailt.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>Sábháilte %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Athruithe gan sábháil</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Sábháil na hathruithe ar %1?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>Easpórtáil le tomhais</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>Níl aon tomhais le honnmhairiú. Cuir tomhais leis ar dtús.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>Easpórtáil</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>Níorbh fhéidir easpórtáil:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>Sábháladh an comhad, ach níorbh fhéidir é a oscailt arís.</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>Rothlaigh Leathanaigh</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° deiseal</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° tuathalach</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>Rothlú:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>Sábháil Cóip Rothlaithe</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>Roghnaigh Fillteán Aschuir</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>Scoilt leathanaigh</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>Priontáil</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>Níorbh fhéidir an doiciméad a ullmhú:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>Níorbh fhéidir an jab priontála a thosú.</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>Níorbh fhéidir an chéad leathanach clóite eile a thosú.</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>Níorbh fhéidir leathanach %1 a rindreáil.</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>Le Déanaí</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>Déan cóip den fhuinneog nua</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>Bog go fuinneog nua</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>Dún gach cluaisín</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>Oscail</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>Oscail i bhFuinneog Nua</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Sábháil athruithe</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>Sábháil tomhais, nótaí agus réimsí foirme líonta isteach sa chomhad seo</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>Sábháil mar chóip…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>Sábháil an doiciméad agus na hathruithe air go comhad nua</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>Easpórtáil le tomhais…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>Easpórtáil cóip agus na tomhais dóite isteach mar mharcanna do-eagarthóireachta</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;Fuinneog Nua</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;Cluaisín Nua</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;Dún Cluaisín</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;Athoscail Cluaisín Dúnta</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>An Chéad Chluaisín Eile</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>Cluaisín Roimhe Seo</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>Roimhe Seo</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>Ar Aghaidh</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;Aimsigh</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;Aimsigh Ar Aghaidh</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;Faigh Roimhe</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>Aimsigh</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>Faigh (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;Cóipeáil</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;Roghnaigh Uile</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;Roghnú OCR</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>OCR Roghnú: tarraing réigiún chun a théacs a aithint</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;Tomhais</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Tomhais</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;Foirmeacha a Líonadh</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;Nóta tráchta</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>Nóta tráchta: aibhsigh téacs agus cuir nótaí greamaitheacha leis</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>Súmáil Isteach</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>Súmáil Amach</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>Oiriúnaigh don leathanach / don leithead</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>Rothlaigh ar Chlé</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>Rothlaigh ar Dheis</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;Scrollaigh Leanúnach</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;Scrollaigh Leathanach Aonair</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;Dhá leathanach le chéile</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;Lánscáileán</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;I gcónaí ar an mbarr</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;Socruithe</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;Priontáil</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>Príomh</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>Roghchlár</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>Sábháil athruithe, sábháil cóip, nó easpórtáil le tomhais</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>Doiciméad</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>Rothlaigh, scrios, asbhaint, scoilt nó cumasc leathanaigh; slándáil doiciméad</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Ní féidir le Mervin tomhais an chomhaid seo a léamh. Tá tomhas múchta ionas go bhfanfaidh siad gan athrú.</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Oiriúnaigh don leathanach</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Oiriúnaigh don leithead</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>Amharc</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>Scrollaigh</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>Painéil</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Téigh go dtí an téama doiciméad traidisiúnta</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Athraigh go téama an doiciméid chompord (dorcha).</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>Pasfhocal de dhíth</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>Oscail ó URL</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>Níorbh fhéidir an fillteán íoslódála a chruthú.</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>%1 á íosluchtú...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cealaigh</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>Dúnadh an cluaisín. Scriosadh an comhad.</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>Níl aon chluaisín dúnta le hathoscailt</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>Sábháil an Leathanach Mar</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>Clár ábhair</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>Mionsamhlacha</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>Nótaí tráchta</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>Roghnú OCR</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>Níl aon sonraí teanga OCR suiteáilte.

Oscail an bainisteoir teanga chun teanga a chur leis (m.sh. Béarla)?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>Á aithint…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[Theip ar OCR: %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>Tá %1 fós luchtaithe. %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (páipéar)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Cuir isteach leathanaigh mar 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>Ní uimhir leathanaigh bhailí é &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>Tá leathanach %1 as raon (1-%2).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>Ní raon bailí leathanaigh é &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>Tá raon &quot;%1&quot; as raon (1-%2).</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>Tá raon &quot;%1&quot; ar gcúl - scríobh mar íseal-ard é.</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>Gach</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>Priontáil</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>Printéir</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>Níl aon printéirí ar fáil</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>Ainm:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>Méid páipéir:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>Priontáil chuig comhad PDF ina ionad sin</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Treoshuíomh</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>Portráid</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>Tírdhreach</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>Leathanaigh</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>Gach leathanach (leathanach 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>Gach leathanach (leathanach 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>Leathanach reatha (leathanach %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>Leathanaigh ó</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>go</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>e.g. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>Leagan amach leathanaigh</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>Ceann amháin sa bhileog</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>Athdhéan an leathanach</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>Rónna</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>Colúin</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>Mar a thaispeántar</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>Treoshuíomh leathanaigh:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Roghanna</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>Cóipeanna den jab priontála iomlán.</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>Cóipeanna:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>Dath</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>Liathscála</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>Dubh agus bán</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>Dath:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>Dréacht (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>Gnáth (300 pso)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>Ard (600 pso)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Cáilíocht:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>Oiriúnaigh don leathanach</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>Méid iarbhír</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>Saincheaptha</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>Saincheaptha</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>Scála:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>Láraithe</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>Láraithe go hingearach</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>Láraithe go cothrománach</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>Barr ar chlé</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>Ailíniú:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>Priontáil ar an dá thaobh</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>Dhá thaobh:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>Réamhamharc</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>Leathanach réamhamhairc roimhe seo</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>An chéad leathanach réamhamhairc eile</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>Níl an printéir %1 ar fáil a thuilleadh.</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>Cóipeanna sa bhileog: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>Oiriúnaigh don chill</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>Ní phriontáiltear na treoirlínte briste</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>Léiríonn an líne bhriste an limistéar inphriontáilte</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>Priontáil ag úsáid dialóg córais…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cealaigh</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>Ag fanacht go dtabharfaidh an freastalaí priontála socruithe %1.</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>Níl aon leathanach sa doiciméad seo le priontáil.</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>Roghnaigh printéir nó priontáil chuig comhad PDF.</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>Roghnaigh méid páipéir.</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>Á luchtú…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>Ní thacaíonn an printéir seo leis an méid páipéir roghnaithe.</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>Níorbh fhéidir socruithe an phrintéara a chur i bhfeidhm.</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>Ní féidir le méid an pháipéir roghnaithe na himill printéir seo a úsáid.</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>Níorbh fhéidir liosta na bprintéirí a sheiceáil.</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>Níl aon leathanach roghnaithe</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>Leathanach %1 de %2</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>Leathanach %1 · %2 de %3 roghnaithe</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>doiciméad</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>Priontáil go comhad</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>Comhaid PDF (*.pdf)</translation>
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
        <translation>Suas</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Síos</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>Oscail</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Sábháil athruithe</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>Fuinneog nua</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>Cluaisín Nua</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>Dún cluaisín</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>Athoscail cluaisín dúnta</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>Athraigh idir cluaisíní</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>Aimsigh</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>Aimsigh an chéad cheann eile / roimhe seo</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>Leathanach roimhe / seo chugainn</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>Súmáil isteach / amach</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>Oiriúnaigh don leathanach / don leithead</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>Athraigh idir oiriúnú don leathanach agus don leithead</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>Rothlaigh ar chlé / ar dheis</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>Cóipeáil / Roghnaigh go léir</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>Nóta tráchta</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>Roghnú OCR</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>Tomhais</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>Foirmeacha a líonadh</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>Priontáil</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>Scáileán iomlán</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Socruithe</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>Ginearálta</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Dealramh</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>Amharc</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>Nótaí</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>Tomhas</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>Foirmeacha</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>Aicearraí méarchláir</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>Nuashonrú</translation>
    </message>
    <message>
        <source>About</source>
        <translation>Maidir</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>Teanga</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Teanga taispeána:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Atosóidh Mervin.</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>Comhaid a oscailt</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>Cluaisín nua sa bhfuinneog reatha</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>Fuinneog nua</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>Agus PDF á oscailt:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Athoscail mo chuid cluaisíní nuair a thosaíonn Mervin</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>Cuimhne agus tráidire</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>Díluchtaigh doiciméid neamhghníomhacha tar éis (nóiméid)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>Choíche</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>Dún go tráidire an chórais</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>Coinnigh Mervin ag rith nuair a dhúnann tú an fhuinneog. Úsáid Scoir Mervin i roghchlár an tráidire chun scoir.</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>Comhaid le déanaí</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>Taispeántar na comhaid le déanaí:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>Stair le déanaí coinnithe:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>Ainmneacha</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>Inneachar</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>Gach (ainmneacha, ansin ábhar)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>Cuardach réamhshocraithe:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>Coinnigh comhaid a bhaintear sa liosta</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>Nuashonraigh go huathoibríoch ag am tosaithe (gach 30 lá)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>Ní féidir leis an gcóip seo í féin a nuashonrú. Léiríonn an cnaipe “Seiceáil le haghaidh nuashonraithe” cá háit le leagan nua a íoslódáil.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Seiceáil le haghaidh nuashonraithe</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>Comhtháthú córais</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>Socraigh mar Feidhmchlár Réamhshocraithe PDF</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>Díchumasaithe agus é ag rith le --profile</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Níorbh fhéidir le Mervin é féin a shocrú mar d&apos;amharcóir réamhshocraithe PDF go huathoibríoch.

Oscail Socruithe do chórais → Feidhmchláir Réamhshocraithe (nó deaschliceáil ar PDF → Oscail Le) agus roghnaigh Mervin PDF le haghaidh chomhaid PDF.</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Bainistíonn Microsoft Store nuashonruithe don aip seo.</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Oscail Microsoft Store</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>Feidhmchlár</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>Leagan reatha: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>Roghnaigh dath accent</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>Athshocraigh</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>Dath accent:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>Úsáid dath accent an chórais</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>Doiciméad</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>Dorchaíonn Compord an leathanach agus coinníonn sé na grianghraif inléite.</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Oiriúnaigh don leithead</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Oiriúnaigh don leathanach</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>Súmáil réamhshocraithe:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>Scrollbharra leanúnach</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>Leathanach amháin</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>Scrolláil réamhshocraithe:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>Taispeáin na leathanaigh mar leatháin dhá leathanach</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>Dath réamhshocraithe aibhsithe:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>Dath le haghaidh aibhsiú agus nótaí tráchta nua</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>Ainm an údair:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>Teanga réamhshocraithe:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>Teangacha suiteáilte</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>Cuir Teangacha leis...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>Oscail fillteán</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>Léim go rinn &amp;&amp; imill</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>Léim na críochphointí go línte na líníochta le haghaidh roghnú cruinn ar chéimseata CAD</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>Fad</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>Líne bhriste</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>Achar</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>Uillinn</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>Cineál réamhshocraithe:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>Aonad réamhshocraithe:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>Áiteanna Deachúla:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>Leithead líne:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>Oscail doiciméid le foirmeacha i mód Líon na bhFoirmeacha</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>Cuir isteach mód Líon na bhFoirmeacha go huathoibríoch nuair a bhíonn réimsí inlíonta ag PDF</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>Aibhsigh réimsí foirmeacha inlíonta</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>Cuir dath ar réimsí inlíonta agus an uirlis Foirmeacha a líonadh gníomhach</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>Leagan %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Is bogearraí saora é Mervin PDF faoin GNU AGPL v3, gan bharántas.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Comhpháirteanna foinse oscailte&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (nasctha go dinimiciúil; féadfar leabharlanna a athsholáthar).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 nó tráchtála. Rindreáil, téacs, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Oibríochtaí slándála agus leathanaigh.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, agus &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Roghnú OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Comhad cumraíochta.&lt;/li&gt;&lt;li&gt;Cuachta ag MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Féach &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; le haghaidh téacsanna láncheadúnais.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>Iontráil idir 1 agus %1 nóiméad iomlán, nó roghnaigh Choíche.</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>Coinnigh na doiciméid lódáilte, lena n-áirítear sa tráidire.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>Níorbh fhéidir na socruithe a shábháil.

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>Níor seiceáladh riamh</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>Seiceáladh %1 an uair dheireanach</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>Dada</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>Teastaíonn teanga amháin ar a laghad ó OCR</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>Bain %1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Níl aon teanga OCR suiteáilte</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Bain Teanga OCR</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>Bain %1? Is féidir leat é a íoslódáil arís le Cuir Teangacha leis.</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>Níorbh fhéidir %1 a bhaint den fhillteán teanga OCR.</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Béarla</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Araibis</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Asarbaiseáinis</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Bealarúisis</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Bulgáiris</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Boisnis</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Catalóinis</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Montainéagrín</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Seicis</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Danmhairgis</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Gearmáinis</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Gréigis</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Spáinnis</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Eastóinis</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Fionlainnis</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Fraincis</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Gaeilge</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Hiondúis</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Cróitis</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ungáiris</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Airméinis</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Indinéisis</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Íoslainnis</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Iodáilis</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Seapáinis</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Seoirsis</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Kazakh</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Cóiréis</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Lucsambuirgis</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Liotuáinis</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Laitvis</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Macadóinis</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Máltais</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Bokmål Ioruais</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ollainnis</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ioruais Nynorsk</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Polainnis</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Portaingéilis, an Bhrasaíl</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Portaingéilis, an Phortaingéil</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Réata-Rómáinis</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Rómáinis</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Rúisis</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Slóvaicis</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Slóivéinis</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Albáinis</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Seirbis</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Sualainnis</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Téalainnis</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Tuircis</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Úcráinis</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Vítneaimis</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Sínis, Simplithe</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Sínis, thraidisiúnta</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>Nóta tráchta</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>Dún an uirlis tráchta</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>Roghnaigh</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>Pointeoir: roghnaigh agus cóipeáil téacs (gan anótáil)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>Cliceáil ar an leathanach chun nóta greamaitheacha a scaoileadh</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Aibhsigh</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>Aibhsigh an téacs roghnaithe</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Cuir líne faoi</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>Cuir líne faoin téacs roghnaithe</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Cuir líne tríd</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>Cuir líne tríd an téacs roghnaithe</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>Dún</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>Cuir nóta tráchta leis…</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>Scrios an nóta</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>Anótáil</translation>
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
        <translation>Calabraigh</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>Cuir isteach fíorfhad na líne a tharraing tú chun an scála líníochta a shocrú.</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>Fad atá ar eolas:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>Socraigh scála</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>Socraigh an scála líníochta trí chóimheas scála a chlóscríobh.</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>Cóimheas scála 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>Aibhsigh</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>Cuir líne faoi</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>Líne tríd</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>Nóta</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>Anótáil</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>Gan nótaí fós.

Úsáid an uirlis Aibhsithe nó Trácht chun roinnt a chur leis.</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>lch.%1 %2</translation>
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
        <translation>Níorbh fhéidir an PDF a scríobh.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>Níorbh fhéidir doiciméad sealadach a chruthú.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>Téama an doiciméid</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>Traidisiúnta</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>Compord</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>Inbhéartaithe</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>Páipéar bán, téacs dorcha agus pictiúir ina ndathanna bunaidh</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>Páipéar dorcha liath, téacs éadrom agus grianghraif inléite</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>Páipéar dubh, téacs éadrom agus dathanna pictiúr inbhéartaithe</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>Lean téama an chomhéadain</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>Easpórtáil le tomhais</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>Tá tomhais Mervin PDF sa doiciméad seo.
Nuair a easpórtálann tú cóip, cuirtear na tomhais leis an PDF.
Ní féidir na tomhais easpórtála seo a chur in eagar.
Is féidir an comhad easpórtáilte a fheiceáil in aon amharcóir PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>Scrios leathanaigh as %1</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>Bain leathanaigh amach</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>Leathanaigh</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;Cuir Raon leis</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;Bog Suas</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;Bog Síos</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;Bain</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>Scrios Leathanach</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>Coinnigh Leathanach</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>Bain</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;Pasfhocal:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>Tá an PDF seo criptithe</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;Sábháil mar:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;Brabhsáil…</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;Oscail nuair a dhéantar é</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>Scrios leathanaigh</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>Bain amach</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>e.g. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>Leathanach amháin nó raon, amhail 5 nó 5-7.</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>Taispeáin Leathanaigh %1</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>de %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 Níl athruithe gan sábháil san áireamh.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>Ní féidir an PDF seo a léamh chun leathanaigh a scriosadh.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>Ní féidir an PDF seo a léamh le haghaidh eastóscadh.</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>Cuir isteach an pasfhocal don PDF seo.</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>Níl an focal faire sin ceart.</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>Sábháil Cóip Curtha in Eagar</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>Sábháil Leathanaigh Bainte</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>Doiciméid PDF (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>Tá líon na leathanach athraithe. Seiceáil na raonta agus bain triail eile as.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>Tá &quot;%1&quot; ann cheana. Ionadaigh é?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a scríobh. Má tá sé oscailte i ríomhchlár eile, dún an ríomhchlár agus brúigh Scrios leathanaigh arís, nó roghnaigh ainm eile.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a scríobh. Má tá sé oscailte i ríomhchlár eile, dún an ríomhchlár agus brúigh Bain amach arís, nó roghnaigh ainm eile.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>Cuir isteach leathanach nó raon, cosúil le 5-7.</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>Toradh: 1 leathanach.</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>Cuir raon leathanach leis an sliocht.</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>Ró %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>Leathanach %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>Déantar leathanach %1 mar leathanach %2 den sliocht.</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>Toradh: leathanaigh: %n, san ord a thaispeántar.</numerusform>
            <numerusform>Toradh: leathanaigh: %n, san ord a thaispeántar.</numerusform>
            <numerusform>Toradh: leathanaigh: %n, san ord a thaispeántar.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>Toradh: leathanaigh fágtha: %n as %1 (%2).</numerusform>
            <numerusform>Toradh: leathanaigh fágtha: %n as %1 (%2).</numerusform>
            <numerusform>Toradh: leathanaigh fágtha: %n as %1 (%2).</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>Cliceáil ar na leathanaigh atá le scriosadh, nó cuir raon leis.</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>Scriosfar leathanach %1. Cliceáil chun é a choinneáil.</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>Cliceáil chun leathanach %1 a scriosadh.</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>Leathanaigh %1 (líon: %n). Cliceáil chun iad a thaispeáint.</numerusform>
            <numerusform>Leathanaigh %1 (líon: %n). Cliceáil chun iad a thaispeáint.</numerusform>
            <numerusform>Leathanaigh %1 (líon: %n). Cliceáil chun iad a thaispeáint.</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>Roghnaigh cá háit a sábhálfar an chóip curtha in eagar.</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>Roghnaigh cá háit is féidir na leathanaigh a bhaintear a shábháil.</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>Is fillteán é sin. Cuir ainm comhaid leis.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>Níl an fillteán sin ann.</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>Ní féidir an chóip curtha in eagar a chur in ionad an doiciméid as a dtagann sí.</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>Ní féidir an sliocht a chur in ionad an doiciméid as a dtagann sé.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Tá an comhad sin oscailte i gcluaisín. Roghnaigh ainm eile.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>Leathanaigh scriosta: %n. Sábháladh an chóip mar %1</numerusform>
            <numerusform>Leathanaigh scriosta: %n. Sábháladh an chóip mar %1</numerusform>
            <numerusform>Leathanaigh scriosta: %n. Sábháladh an chóip mar %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>Baineadh leathanach %1 go %2</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>Leathanaigh bainte amach: %n. Ceann scríbe: %1</numerusform>
            <numerusform>Leathanaigh bainte amach: %n. Ceann scríbe: %1</numerusform>
            <numerusform>Leathanaigh bainte amach: %n. Ceann scríbe: %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>Bain</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>Cóipeáil comhad</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>Oscail fillteán</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>Conair an chomhaid a chóipeáil</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>Cóipeáil cosán an fhillteáin</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a chóipeáil: níl an comhad ann a thuilleadh.</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>Faigh sa doiciméad</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>Toradh roimhe seo (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>An chéad toradh eile (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>Déan idirdhealú idir ceannlitreacha agus litreacha beaga</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>Focal iomlán</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>Dún (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>Níl aon torthaí</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 as %2</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Fáilte go Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Teanga taispeána:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>Teanga taispeána</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>Íoslódáil OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Déan Mervin PDF mar an t-amharcóir PDF réamhshocraithe agam</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>Osclaítear Socruithe Windows ionas gur féidir leat deimhniú.</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Lean ar aghaidh</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Níorbh fhéidir le Mervin é féin a shocrú mar d&apos;amharcóir réamhshocraithe PDF go huathoibríoch.

Oscail Socruithe do chórais → Feidhmchláir Réamhshocraithe (nó deaschliceáil ar PDF → Oscail Le) agus roghnaigh Mervin PDF le haghaidh chomhaid PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>Cuardaigh teangacha</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>Teangacha</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>Bainistigh Teangacha OCR</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>Teanga réamhshocraithe</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>Teanga réamhshocraithe OCR</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>Ar Fáil - samhlacha is fearr</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>Cuardaigh teangacha nó cóid</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>Cuardaigh na teangacha OCR atá ar fáil</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>Samhlacha teanga den chaighdeán is fearr á lódáil...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>Níl an chatalóg teangacha ar fáil</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Seiceáil do cheangal, ansin athoscail an dialóg seo. %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>Thug an chatalóg teangacha freagra neamhbhailí.</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>Ag obair...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>Samhlacha den chaighdeán is fearr ar fáil: %n</numerusform>
            <numerusform>Samhlacha den chaighdeán is fearr ar fáil: %n</numerusform>
            <numerusform>Samhlacha den chaighdeán is fearr ar fáil: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>Bain</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Níl aon teanga OCR suiteáilte</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>Suiteáilte (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>%1 san iomlán</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>Cuir</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>Níl aon teanga ag teacht leis</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>OCR Teanga Íoslódáil</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>Níorbh fhéidir %1 a íoslódáil.

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Níorbh fhéidir %1 a shábháil san fhillteán teanga OCR.</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>Níl an tsamhail íosluchtaithe bailí agus baineadh é.

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Bain Teanga OCR</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Níorbh fhéidir %1 a bhaint den fhillteán teanga OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>Tomhais</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>Dún uirlis tomhais</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Tomhais: cliceáil ar an leathanach chun pointí a chur; múch an uirlis chun téacs a roghnú</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>Fad</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>Tomhais achar díreach</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>Líne bhriste</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>Tomhais fad ildeighleog</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>Achar</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>Tomhais achar polagán agus imlíne</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>Uillinn</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>Tomhais uillinn (trí phointe)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>Scála -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>Aonad</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>Deachúlacha</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>Níos lú deachúlacha</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>Tuilleadh deachúlacha</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>Leithead líne</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>Calabraigh</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>Socraigh an scála trí líne a bhfuil an fad aitheanta air a tharraingt</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>Socraigh scála</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>Socraigh an scála de láimh trí chóimheas a chlóscríobh (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>Athshocraigh</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>Bain an calabrú láimhe agus úsáid an scála atá stóráilte sa PDF</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>Tomhais</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>Glan gach tomhas</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>Cóipeáil luach</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Scrios tomhas</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>Bain an tomhas seo</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>Comhcheangail PDF</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>Cumaisctear comhaid ó bharr go bun, san ord a thaispeántar.</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>Comhad</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>Leathanaigh, in ord</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>Cuir Comhaid leis…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>Bog Suas</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>Bog Síos</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>Dúblaigh</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>Bain</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>Ní bheidh an comhad cumaiscthe criptithe.</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>Sábháil mar:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>Roghnaigh cá háit a scríobhfaidh an PDF cumaisc</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Brabhsáil…</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>Cumaisc</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>Tá an ceann scríbe athraithe. Brúigh “Cumaisc” arís chun é a athbhreithniú.</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>Níorbh fhéidir an ceann scríbe a sheiceáil. Brúigh “Cumaisc” chun triail eile a bhaint as, nó roghnaigh ainm eile.</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>Níl aon leathanach sa chomhad.</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>Tá an PDF seo criptithe. Oscail i Mervin é, bain úsáid as Doiciméad &gt; Slándáil chun cóip dhíghlasáilte a shábháil, ansin cuir an chóip sin leis ina áit.</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>Cuir PDFanna le Cumasc</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>Doiciméid PDF (*.pdf)</translation>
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
            <numerusform>Ní féidir na comhaid seo a chumasc:

%1</numerusform>
            <numerusform>Ní féidir na comhaid seo a chumasc:

%1</numerusform>
            <numerusform>Ní féidir na comhaid seo a chumasc:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>Sábháil PDF Cumaiscthe</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>e.g. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>Clóscríobh raon leathanach sa cholún Leathanaigh, mar shampla 1-3, 5, 8-10 - nó %1. Tógtar na leathanaigh san ord a chlóscríobhann tú iad.</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>Roghnaigh cá háit is féidir an PDF cumaisc a shábháil.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Tá an comhad sin oscailte i gcluaisín. Roghnaigh ainm eile.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>Ní féidir an comhad cumaiscthe a chur in ionad ceann de na comhaid atá á gcumasc. Roghnaigh ainm eile.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>Tá &quot;%1&quot; ann cheana. Ionadaigh é?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>Theip ar an gcumasc ar &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a scríobh. Má tá sé oscailte ag ríomhchlár eile, dún é agus brúigh Cumaisc arís, nó roghnaigh ainm eile.</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>Tá &quot;%1&quot; fós á léamh.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Tá &quot;%1&quot; criptithe agus ní féidir é a chumasc.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a léamh.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Níl leathanaigh ar bith ag &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Cuir isteach leathanaigh mar 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>Á léamh…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>Faoi Ghlas</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>Neamhléite</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 as %2</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>Cuir PDFanna leis chun cumasc.</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>Ní féidir leis an gcumasc seo rith fós.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>comhaid: %n</numerusform>
            <numerusform>comhaid: %n</numerusform>
            <numerusform>comhaid: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>Toradh: leathanaigh: %n; %1, san ord a thaispeántar.</numerusform>
            <numerusform>Toradh: leathanaigh: %n; %1, san ord a thaispeántar.</numerusform>
            <numerusform>Toradh: leathanaigh: %n; %1, san ord a thaispeántar.</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>Ró %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>Roghnú OCR</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>Teanga</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>Bainistigh Teangacha</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>Beidh téacs aitheanta le feiceáil anseo; is féidir leat é a chur in eagar sula ndéantar é a chóipeáil.</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>Caomhnaigh sosanna líne</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>Uath-chóiriú</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>Cóipeáil</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>Iarratas OCR neamhbhailí.</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>PDF a oscailt</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Doiciméid PDF (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Gach comhad (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>Doiciméid PDF (*.pdf);;Gach comhad (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;Ainm comhaid nó URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;Féach isteach:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>Comhaid den &amp;chineál:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>Leathanach %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(gan clár ábhair)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>Níl an leathanach ann.</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>Ní féidir gach leathanach a scriosadh.</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>Ní thacaítear leis an oibríocht seo d’fhoirmeacha PDF ina bhfuil sonraí XFA.</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>Caithfidh an rothlú a bheith ina iolraí de 90 céim.</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>Líon na leathanach: %n; níl leathanach %1 ann.</numerusform>
            <numerusform>Líon na leathanach: %n; níl leathanach %1 ann.</numerusform>
            <numerusform>Líon na leathanach: %n; níl leathanach %1 ann.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>Airíonna</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>Dún</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>Cóipeáil airí</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>Iarrann an freastalaí priontála ainm úsáideora agus pasfhocal chun priontáil ar %1.</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>Níl an ceangal criptithe, mar sin d’fhéadfadh daoine eile ar an líonra an pasfhocal a léamh.</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;Ainm úsáideora:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;Pasfhocal:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>Níor ghlac an freastalaí priontála leis an ainm úsáideora agus an pasfhocal sin.</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>Réamhamharc priontála</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>Níorbh fhéidir an leathanach seo a rindreáil.</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>Gan leathanach le réamhamharc.</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>Réamhamharc á lódáil…</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>Tá pasfhocal ag teastáil chun an doiciméad seo a oscailt.</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>Dada</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>Anaithnid</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>Tá carachtair i bpasfhocal nach féidir le AES-128 agus RC4-128 a úsáid. Roghnaigh AES-256.</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>Stop próiseáil an PDF nó sáraíodh teorainn sábháilteachta. Bain triail as doiciméad níos lú.</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>Stop</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>Oscail i bhfuinneog nua</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>Glan na comhaid atá ar iarraidh</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>Á gcuardach…</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>Comhad %1 de %2 á chuardach</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>Stoptha</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>Ceanáin</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>Le Déanaí</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>Níl aon chomhaid le déanaí fós</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>Níl &quot;%1&quot; in ainm comhaid</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>Níl &quot;%1&quot; in aon cháipéis</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>Níl &quot;%1&quot; in aon chomhaid nó cáipéis</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>Le réalta: %1, le déanaí: %2</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Inniu</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Inné</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>Laethanta ó shin: %n</numerusform>
            <numerusform>Laethanta ó shin: %n</numerusform>
            <numerusform>Laethanta ó shin: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>Leathanaigh: %n</numerusform>
            <numerusform>Leathanaigh: %n</numerusform>
            <numerusform>Leathanaigh: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>Stoptha. Comhaid aimsithe: %n</numerusform>
            <numerusform>Stoptha. Comhaid aimsithe: %n</numerusform>
            <numerusform>Stoptha. Comhaid aimsithe: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>Comhaid aimsithe: %n</numerusform>
            <numerusform>Comhaid aimsithe: %n</numerusform>
            <numerusform>Comhaid aimsithe: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
Meaitseáil ar leathanach %2</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
Níl an comhad seo ar diosca a thuilleadh.</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>Torthaí: %n</numerusform>
            <numerusform>Torthaí: %n</numerusform>
            <numerusform>Torthaí: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>Do dhoiciméid is déanaí a osclaíodh: %n</numerusform>
            <numerusform>Do dhoiciméid is déanaí a osclaíodh: %n</numerusform>
            <numerusform>Do dhoiciméid is déanaí a osclaíodh: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>Comhad gan aimsiú</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Níorbh fhéidir &quot;%1&quot; a aimsiú.</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>Seans gur bogadh, athainmníodh nó gur scriosadh é.</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>Aimsigh</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>Bain den stair</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>Aimsigh &quot;%1&quot;</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>Doiciméid PDF (*.pdf);;Gach comhad (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>Glan</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>Ainmneacha</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>Cuardaigh ainmneacha comhaid</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>Inneachar</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>Cuardaigh taobh istigh de dhoiciméid</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>Gach</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>Cuardaigh ainmneacha comhaid, ansin taobh istigh de dhoiciméid</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>Cuardaigh ainmneacha agus inneachar</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>Níorbh fhéidir comhthéacs doiciméid a leithdháileadh.</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>Níorbh fhéidir an doiciméad a léamh.</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>Níor aimsíodh an comhad.</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>Tá an comhad damáistithe.</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>Tá an doiciméad seo cosanta ag pasfhocal.</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>Níor glacadh leis an bhfocal faire.</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>Líon</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>Aschur</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>Tarraing chun athordú</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>Bain an tsraith seo</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>An fillteán á sheiceáil…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>Slándáil Doiciméad</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>Slándáil reatha</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>Criptigh / socraigh pasfhocal</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>fág folamh chun oscailt gan phasfhocal</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>úsáidtear an pasfhocal oscailte de réir réamhshocraithe</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>úsáidtear pasfhocal randamach de réir réamhshocraithe</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (molta)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (lag)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>Ceadaigh priontáil</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>Ceadaigh téacs a chóipeáil</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>Ceadaigh modhnú</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>Ceadaigh anótáil</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>Pasfhocal oscailte</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>Pasfhocal úinéara</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>Algartam</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>Criptigh agus Sábháil Mar</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>Bain criptiú</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>Bain Pasfhocal (Sábháil Cóip Díchriptithe)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>Bain srianta an úinéara</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;Níorbh fhéidir an fhaisnéis slándála a léamh.&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>Ní úsáideann AES-256 ach an chéad 127 beart de phasfhocal. Bíodh an dá phasfhocal difriúil laistigh díobh.</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>Ní úsáideann AES-128 agus RC4-128 ach an chéad 32 carachtar de phasfhocal. Bíodh an dá phasfhocal difriúil laistigh díobh.</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Tá pasfhocal ag teastáil.</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Ceadaithe</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Ní cheadaítear</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>Tá an doiciméad seo &lt;b&gt;neamhchriptithe&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>Taifeach íseal amháin</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>Cóimeáil leathanach amháin</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;Criptithe&lt;/b&gt; · %1 (%2-giotán)&lt;br&gt;Priontáil: %3 · Cóipeáil: %4 · Athraithe: %5 · Anótáil: %6&lt;br&gt;&lt;i&gt;Nóta: Ní fhorfheidhmíonn Mervin na bratacha ceada seo choíche.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>Sábháil Mar</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>Doiciméid PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>Úsáid pasfhocal úinéara difriúil chun ceadanna a shrianadh.</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>Scríobhtar cóip gan srianta phasfhocal an úinéara (ceadaítear priontáil, cóipeáil agus eagarthóireacht).

Lean ar aghaidh?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Theip ar an oibríocht</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>Tá an focal faire ceart ag teastáil.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>Tá “%1” ann cheana. An bhfuil fonn ort ceann eile a chur ina áit?</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>Tá an ceann scríbe athraithe. Bain triail eile as chun é a athbhreithniú.</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>Níorbh fhéidir an ceann scríbe a sheiceáil. Bain triail eile as nó roghnaigh ainm eile.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>Theip ar an oibríocht.

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>Níorbh fhéidir an fillteán athshlánaithe doiciméad a chruthú.</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%1 á oscailt ó %2. Níl an tiomántán ag freagairt.</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Ag sábháil chuig %1. Níl an tiomántán ag freagairt.</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%1 á léamh ó %2. Níl an tiomántán ag freagairt.</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>Atriail</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>Dún</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>Stop ag fanacht</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>Táthar ag scríobh chuig an gcomhad seo. Bain triail eile as nuair a bheidh an oibríocht críochnaithe.</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>Tá an doiciméad díluchtaithe.</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>Tá an doiciméad fós á luchtú.</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>Níorbh fhéidir an chóip athshlánaithe doiciméid a chosaint.</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>Níorbh fhéidir an doiciméad seo a luchtú.</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>Á Luchtú</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>Cuireadh stop leis an bhfanacht. Fanann an doiciméad faoi ghlas go dtí go bhfreagraíonn an tiomántán.</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>Ag priontáil ar %1. Níl an printéir ag freagairt.</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>Tá %1 millte nó neamhiomlán (%2). Cuir cóip úr de na sonraí teanga ina ionad.</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>ní thosaíonn comhpháirt %1 le comhaireamh unichar</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>dearbhaíonn comhpháirt %1 %2 carachtar unichar ach tá %3 inti</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>tá iontráil folamh unichar ag comhpháirt %1</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>liostaíonn comhpháirt %1 an t-unichar &quot;%2&quot; faoi dhó</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>Ní féidir %1 a léamh: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>tá an comhad róbheag chun ceanntásc a choinneáil</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>tá an ceanntásc teasctha</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>comhaireamh comhpháirte do-chreidte %1 - is dócha nach sonraí teanga Tesseract é seo</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>Tá %1 beart ag teastáil ón tábla fritháireamh ach níl sa chomhad ach %2</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>tá an tábla fritháireamh teasctha</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>Tosaíonn comhpháirt %1 ag %2, taobh amuigh den chomhad %3-beart</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>tosaíonn comhpháirt %1 ag %2, roimh an gcomhpháirt roimhe seo</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>tá fad neamhdhearfach ag comhpháirt %1 %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>ní féidir iarracht a dhéanamh le comhpháirt %1</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>teasctha comhpháirt %1</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Sínis (Simplithe)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Sínis (Traidisiúnta)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>Fraktur Gearmáinise</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>Brath matamaitice / cothromóidí</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>Brath treoshuímh agus córais scríbhneoireachta</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Afracáinis</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Amáiris</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Araibis</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Asaimis</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Asarbaiseáinis</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bealarúisis</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bangla</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tibéidis</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Boisnis</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Briotáinis</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bulgáiris</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Catalóinis</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cebuano</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Seicis</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cherokee</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Corsaicis</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Breatnais</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Danmhairgis</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gearmáinis</translation>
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
        <translation>Gréigis</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Béarla</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Esperanto</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Eastóinis</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bascais</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Faróis</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Peirsis</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tagálaigis</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Fionlainnis</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Fraincis</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Freaslainnis Iartharach</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gaeilge na hAlban</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gaeilge</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gailísis</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sean-Ghréigis</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Gúisearáitis</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Criól Haitian</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Eabhrais</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Hiondúis</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cróitis</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ungáiris</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Airméinis</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ionúitis</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Indinéisis</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Íoslainnis</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Iodáilis</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Iávais</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Seapáinis</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cannadais</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Seoirsis</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Kazakh</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ciméiris</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cirgisis</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cóiréis</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Lao</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Laidin</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Laitvis</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Liotuáinis</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Lucsambuirgis</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Mailéalaimis</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Maraitis</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Macadóinis</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Máltais</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Mongóilis</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Maorais</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Malaeis</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Burmais</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Neipealais</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ollainnis</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Occitan</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Óidé</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Puinseáibis</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Polainnis</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Portaingéilis</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Paistis</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ceatsuais</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Rómáinis</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Rúisis</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sanscrait</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Siolóinis</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Slóvaicis</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Slóivéinis</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sindhi</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Spáinnis</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Albáinis</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Seirbis</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sundais</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Svahaílis</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Sualainnis</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Siriach</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tamailis</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tatairis</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Teileagúis</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Táidsícis</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Téalainnis</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tigrinis</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tonga</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tuircis</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Uyghur</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Úcráinis</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Urdais</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Úisbéicis</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Vítneaimis</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Giúdais</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Iarúibis</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>Téama Chomhéadain</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>Dorcha</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>Geal</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>Lean an córas</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>Fuinneog dhorcha, barraí uirlisí agus dialóga</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>Fuinneog gheal, barraí uirlisí agus dialóga</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>Aistríonn sé idir solas agus dorcha leis an gcóras oibriúcháin</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>Nuashonrú</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>Níorbh fhéidir nuashonruithe a sheiceáil faoi láthair.

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>Níorbh fhéidir freagra an fhreastalaí nuashonruithe a léamh.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Seiceáil le haghaidh nuashonraithe</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Tá tú suas chun dáta.

Is é Mervin PDF %1 an leagan is déanaí.</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>Nuashonrú réidh</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Tá Mervin PDF %1 íoslódáilte.</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>Atosaigh Mervin anois chun an nuashonrú a shuiteáil, nó roghnaigh “Níos déanaí” chun é a shuiteáil an chéad uair eile a thosaíonn tú Mervin.</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>Níos déanaí</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>Anois</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>Nuashonrú ar fáil</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Tá Mervin PDF %1 ar fáil.</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Tá %1 agat.</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>Oscail an leathanach íoslódála</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>Níorbh fhéidir an nuashonrú a shábháil.

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Mervin PDF %1 á íoslódáil…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Cealaigh</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Theip ar íoslódáil an nuashonraithe.

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>Theip ar an nuashonrú íosluchtaithe a sheiceáil sláine agus cuireadh ar ceal é.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>Níorbh fhéidir an nuashonrú a shábháil.</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>Níorbh fhéidir Mervin a dhúnadh chun an nuashonrú a chur i gcrích.

Dún na Socruithe agus na dialóga eile agus fan go gcríochnóidh na hoibríochtaí atá ar siúl. Ansin roghnaigh “Seiceáil le haghaidh nuashonraithe” arís.</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>Níorbh fhéidir an suiteálaí a thosú. Déantar é a shábháil ag:

%1

Rith é chun nuashonrú a chríochnú.</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>Níorbh fhéidir an nuashonrú a shuiteáil. %1

Sábháiltear an AppImage nua ag:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Mervin PDF %1 á shuiteáil…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>Níorbh fhéidir an nuashonrú a shuiteáil.

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>Níl an chóip seo ag rith mar AppImage.</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>Níorbh fhéidir scríobh chuig %1.</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>Níorbh fhéidir %1 a ionadú.</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>Cóipeáil luach</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Scrios tomhas</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>Tarraing líne thar toise aitheanta…</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>Gan scála - Calabraigh (páipéar · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>Scála %1 · %2 · calabraithe</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>Scála %1 · %2 · de láimh</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>Scála %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Taispeáin Mervin</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Scoir Mervin</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>Tá an doiciméad fós luchtaithe</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>Meiteashonraí tomhais neamhbhailí.</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>Meiteashonraí tomhais nach dtacaítear leo.</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>Tá na tomhais rómhór le sábháil.</translation>
    </message>
</context>
</TS>
