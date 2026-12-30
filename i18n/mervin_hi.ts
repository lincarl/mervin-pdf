<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="hi" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>दस्तावेज़ पासवर्ड दर्ज करें:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>%1 में पहले से मौजूद फ़ाइलों की संख्या: %n। क्या उन्हें बदलना है?</numerusform>
            <numerusform>%1 में पहले से मौजूद फ़ाइलों की संख्या: %n। क्या उन्हें बदलना है?</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>“%1” जाँच के बाद बदल गई, इसलिए विभाजन उसे प्रतिस्थापित किए बिना रुक गया।</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>ऑपरेशन विफल रहा</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>एक पासवर्ड आवश्यक है।</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>ऑपरेशन विफल हो गया।

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>पेज (उदाहरण के लिए &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>हो गया</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>यहां सहेजा गया:
%1

इसे अभी खोलें?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;पन्ने घुमाएँ</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;पेज हटाएं</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;पन्ने निकालें</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>हर पृष्ठ को अलग फ़ाइल में बाँटें</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;पीडीएफ़ मर्ज करें</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;सुरक्षा</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>कॉपी के रूप में सहेजें</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>पीडीएफ दस्तावेज़(*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>प्रिंटर को भेजे गए पृष्ठ शायद पहले ही प्रिंट हो चुके हों।</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>प्रिंट कार्य पूरा नहीं किया जा सका।</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>प्रिंट सर्वर ने मुद्रण कार्य स्वीकार नहीं किया।</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>एक अलग फ़ाइल नाम चुनें - मूल पर वापस लिखने के लिए संपादन सहेजें का उपयोग करें।</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>गंतव्य एक टैब में खुला है।</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>सहेजा नहीं जा सका:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>पासवर्ड आवश्यक है</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>%1 के लिए पासवर्ड दर्ज करें।</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>सहेजें</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>सहेजने से पहले इस फ़ाइल का दूसरा दृश्य बंद करें, या एक प्रति सहेजें।</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>फ़ाइल बदल गई</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 खुलने के बाद से डिस्क पर बदल गया। इसे अपनी संपादित प्रति से बदलें?</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
संपादित दस्तावेज़ %2 पर रखा गया है।
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>न सहेजें</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>यहाँ लिखी गई फ़ाइलों की संख्या: %n
%1</numerusform>
            <numerusform>यहाँ लिखी गई फ़ाइलों की संख्या: %n
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>फ़ाइल सहेजी गई थी, लेकिन दोबारा नहीं खोली जा सकी। संपादित प्रति खुली रहती है.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>सहेजा गया %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>सहेजे न गए परिवर्तन</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 में परिवर्तन सहेजें?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>माप के साथ निर्यात करें</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>निर्यात के लिए कोई माप नहीं है। पहले माप जोड़ें.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>निर्यात</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>निर्यात नहीं किया जा सका:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>फ़ाइल सहेजी गई, लेकिन उसे फिर से नहीं खोला जा सका।</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>पन्ने घुमाएँ</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° दक्षिणावर्त</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° वामावर्त</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>रोटेशन:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>रोटेटिड कॉपी सेव करें</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>आउटपुट फ़ोल्डर चुनें</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>पृष्ठ विभाजित करें</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>प्रिंट करें</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>दस्तावेज़ तैयार नहीं किया जा सका:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>मुद्रण कार्य प्रारंभ नहीं हो सका।</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>अगला मुद्रित पृष्ठ प्रारंभ नहीं हो सका।</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>पृष्ठ %1 प्रस्तुत नहीं किया जा सका।</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>हाल का</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>नई विंडो पर डुप्लिकेट</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>नई विंडो में ले जाएँ</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>सभी टैब बंद करें</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>खोलें</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>नई विंडो में खोलें</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>संपादन सहेजें</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>माप, एनोटेशन और भरे हुए फॉर्म फ़ील्ड को इस फ़ाइल में सहेजें</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>कॉपी के रूप में सहेजें...</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>दस्तावेज़ को उसके संपादनों के साथ एक नई फ़ाइल में सहेजें</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>माप के साथ निर्यात करें…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>मापों को न बदले जा सकने वाले निशानों के रूप में जोड़कर एक प्रति निर्यात करें</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;नई विंडो</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;नया टैब</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;टैब बंद करें</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;बंद टैब को फिर से खोलें</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>अगला टैब</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>पिछला टैब</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>पिछला</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>अगला</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;खोजें</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;अगला खोजें</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;पिछला खोजें</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>खोजें</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>खोजें (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;कॉपी करें</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;सभी का चयन करें</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;ओसीआर चयन</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>ओसीआर चयन: किसी क्षेत्र के टेक्स्ट को पहचानने के लिए उसे खींचें</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;मापें</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>मापें</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;फॉर्म भरें</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;टिप्पणी करें</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>टिप्पणी: टेक्स्ट को हाइलाइट करें और स्टिकी-नोट टिप्पणियाँ जोड़ें</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>ज़ूम इन करें</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>ज़ूम आउट करें</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>पृष्ठ के अनुसार / चौड़ाई के अनुसार</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>बाएँ घुमाएँ</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>दाएं घुमाएं</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;सतत स्क्रॉल</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;सिंगल पेज स्क्रॉल</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;दो पृष्ठ साथ-साथ</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;पूर्ण स्क्रीन</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;हमेशा शीर्ष पर</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;सेटिंग्स</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;प्रिंट करें</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>मुख्य</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>मेनू</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>संपादन सहेजें, एक प्रति सहेजें, या माप के साथ निर्यात करें</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>दस्तावेज़</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>पृष्ठों को घुमाएँ, हटाएँ, निकालें, विभाजित करें या मर्ज करें; दस्तावेज़ सुरक्षा</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin इस फ़ाइल के माप नहीं पढ़ सकता। माप बंद है ताकि वे अपरिवर्तित रहें।</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>पृष्ठ के अनुसार</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>चौड़ाई के अनुसार</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>देखें</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>स्क्रॉल करें</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>पैनल</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>पारंपरिक दस्तावेज़ थीम पर स्विच करें</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>कम्फर्ट (डार्क) दस्तावेज़ थीम पर स्विच करें</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>पासवर्ड आवश्यक है</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>यूआरएल से खोलें</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>डाउनलोड फ़ोल्डर नहीं बनाया जा सका।</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>डाउनलोड हो रहा है %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>टैब बंद कर दिया गया। फ़ाइल हटा दी गई है।</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>हाल ही में बंद किया गया कोई टैब दोबारा खोलने के लिए नहीं है</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1-Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>पृष्ठ को इस रूप में सहेजें</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>विषय-सूची</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>थंबनेल</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>टिप्पणियाँ</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>ओसीआर चयन</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>कोई ओसीआर भाषा डेटा स्थापित नहीं है।

कोई भाषा (जैसे अंग्रेजी) जोड़ने के लिए भाषा प्रबंधक खोलें?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>पाठ पहचाना जा रहा है…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[ओसीआर विफल:%1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1 लोड रहता है। %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1(पेपर)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>1-3, 5, 8-10 जैसे पेज दर्ज करें।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>&quot;%1&quot; एक वैध पृष्ठ संख्या नहीं है।</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>पृष्ठ %1 सीमा से बाहर है (1-%2)।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>&quot;%1&quot; एक वैध पृष्ठ श्रेणी नहीं है।</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>रेंज &quot;%1&quot; सीमा से बाहर है (1-%2)।</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>सीमा &quot;%1&quot; उलटी है। पहले छोटी संख्या, फिर बड़ी संख्या लिखें।</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>सभी</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>प्रिंट करें</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>प्रिंटर</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>कोई प्रिंटर उपलब्ध नहीं है</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>नाम:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>कागज़ का आकार:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>इसके बजाय एक पीडीएफ फाइल पर प्रिंट करें</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>अभिमुखीकरण</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>खड़ा</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>आड़ा</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>पेज</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>सभी पेज (पेज 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>सभी पेज (पेज 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>वर्तमान पृष्ठ (पेज %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>पन्ने</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>से</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>उदा. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>पेज लेआउट</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>प्रति शीट एक पेज</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>पेज दोहराएँ</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>पंक्तियाँ</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>स्तंभ</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>जैसा दिखाया गया है</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>पेज का अभिमुखीकरण:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>विकल्प</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>पूरे प्रिंट कार्य की प्रतियाँ।</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>प्रतियां:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>रंग</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>ग्रेस्केल</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>काला और सफेद</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>रंग:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>ड्राफ्ट (150 डीपीआई)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>सामान्य (300 डीपीआई)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>उच्च (600 डीपीआई)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>गुणवत्ता:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>पेज पर फ़िट करें</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>वास्तविक आकार</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>कस्टम</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>कस्टम</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>स्केल:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>केन्द्रित</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>लंबवत केन्द्रित</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>क्षैतिज रूप से केन्द्रित</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>ऊपर बाएँ</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>संरेखण:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>दोनों तरफ प्रिंट करें</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>दो तरफा:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>पूर्वावलोकन</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>पिछला पूर्वावलोकन पृष्ठ</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>अगला पूर्वावलोकन पृष्ठ</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>प्रिंटर %1 अब उपलब्ध नहीं है।</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>प्रति शीट प्रतियाँ: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>सेल में फ़िट करें</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>टूटी मार्गदर्शक रेखाएँ प्रिंट नहीं होतीं</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>टूटी रेखा मुद्रण योग्य क्षेत्र दिखाती है</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>सिस्टम संवाद का उपयोग करके प्रिंट करें…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>प्रिंट सर्वर से %1 की सेटिंग्स मिलने की प्रतीक्षा की जा रही है।</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>इस दस्तावेज़ में मुद्रित करने के लिए कोई पृष्ठ नहीं है।</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>एक प्रिंटर चुनें या पीडीएफ फ़ाइल में प्रिंट करें।</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>कागज़ का आकार चुनें।</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>लोड हो रहा है…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>यह प्रिंटर चयनित कागज आकार का समर्थन नहीं करता है।</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>प्रिंटर की सेटिंग्स लागू नहीं की जा सकीं।</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>चयनित कागज का आकार इन प्रिंटर मार्जिन का उपयोग नहीं कर सकता।</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>प्रिंटर की सूची की जाँच नहीं हो सकी।</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>कोई पृष्ठ चयनित नहीं</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>%2 का पेज %1</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>पृष्ठ %1 · चुने हुए %3 पृष्ठों में क्रमांक %2</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>दस्तावेज़</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>फ़ाइल में प्रिंट करें</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>पीडीएफ फाइलें(*.pdf)</translation>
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
        <translation>ऊपर</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>नीचे</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>खोलें</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>संपादन सहेजें</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>नई विंडो</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>नया टैब</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>टैब बंद करें</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>बंद टैब को फिर से खोलें</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>टैब के बीच जाएँ</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>खोजें</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>अगला/पिछला खोजें</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>पिछला/अगला पृष्ठ</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>ज़ूम इन/आउट करें</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>फ़िट पृष्ठ/चौड़ाई</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>फ़िट पृष्ठ/चौड़ाई टॉगल करें</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>बाएँ/दाएँ घुमाएँ</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>कॉपी करें / सभी का चयन करें</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>टिप्पणी करें</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>ओसीआर चयन</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>मापें</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>फॉर्म भरें</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>प्रिंट करें</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>पूर्ण स्क्रीन</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>सेटिंग्स</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>सामान्य</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>दिखावट</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>दस्तावेज़ दृश्य</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>टिप्पणियाँ</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>ओसीआर</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>मापना</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>प्रपत्र</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>कीबोर्ड शॉर्टकट</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>अद्यतन</translation>
    </message>
    <message>
        <source>About</source>
        <translation>परिचय</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>भाषा</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>प्रदर्शन भाषा:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Mervin पुनः आरंभ होगा।</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>फ़ाइलें खोलना</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>वर्तमान विंडो में नया टैब</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>नई विंडो</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>पीडीएफ खोलते समय:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Mervin प्रारंभ होने पर मेरे टैब दोबारा खोलें</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>मेमोरी और सिस्टम ट्रे</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>निष्क्रिय दस्तावेज़ मेमोरी से हटाने का समय (मिनट)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>कभी नहीं</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>बंद करने पर सिस्टम ट्रे में रखें</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>विंडो बंद करने पर Mervin चलता रहेगा। बंद करने के लिए सिस्टम ट्रे मेनू में Mervin से बाहर निकलें चुनें।</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>हाल की फ़ाइलें</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>हाल की फ़ाइलें दिखाई गईं:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>हाल का इतिहास रखा गया:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>नाम</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>सामग्री</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>सभी (नाम, फिर सामग्री)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>डिफ़ॉल्ट खोज:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>हटाई गई फ़ाइलों को सूची में रखें</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>शुरू होने पर अपने आप अपडेट करें (हर 30 दिन)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>यह प्रति अपने आप अपडेट नहीं हो सकती। “अपडेट की जाँच करें” बटन से पता चलता है कि नया संस्करण कहाँ से डाउनलोड करें।</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>अपडेट की जाँच करें</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>सिस्टम एकीकरण</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>डिफ़ॉल्ट पीडीएफ ऐप के रूप में सेट करें</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>--profile के साथ चलते समय अक्षम</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin स्वयं को आपके डिफ़ॉल्ट पीडीएफ व्यूअर के रूप में स्वचालित रूप से सेट नहीं कर सका।

अपने सिस्टम की सेटिंग्स खोलें → डिफ़ॉल्ट एप्लिकेशन (या पीडीएफ → ओपन विथ पर राइट-क्लिक करें) और पीडीएफ फाइलों के लिए Mervin PDF चुनें।</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Microsoft Store इस ऐप के अद्यतन प्रबंधित करता है।</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Microsoft Store खोलें</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>ऐप</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>वर्तमान संस्करण: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>प्रमुख रंग चुनें</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>रीसेट करें</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>प्रमुख रंग:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>सिस्टम एक्सेंट रंग का उपयोग करें</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>दस्तावेज़</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>आराम पृष्ठ को काला कर देता है और फ़ोटो को पढ़ने योग्य रखता है।</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>चौड़ाई के अनुसार</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>पृष्ठ के अनुसार</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>डिफ़ॉल्ट ज़ूम:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>सतत स्क्रॉल</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>एकल पृष्ठ</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>डिफ़ॉल्ट स्क्रॉलिंग:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>दो पृष्ठ साथ-साथ दिखाएँ</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>डिफ़ॉल्ट हाइलाइट रंग:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>नई हाइलाइट्स और टिप्पणियों पर रंग लागू किया गया</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>लेखक का नाम:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>डिफ़ॉल्ट भाषा:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>स्थापित भाषाएँ</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>भाषाएँ जोड़ें...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>फ़ोल्डर खोलें</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>शीर्षों &amp;&amp; किनारों से संरेखित करें</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>सीएडी ज्यामिति पर सटीक चयन के लिए ड्राइंग की रेखाओं पर अंतिम बिंदुओं को स्नैप करें</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>दूरी</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>बहुखंड रेखा</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>क्षेत्रफल</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>कोण</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>डिफ़ॉल्ट प्रकार:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>डिफ़ॉल्ट इकाई:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>दशमलव स्थान:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>लाइन की चौड़ाई:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>फॉर्म भरें मोड में फॉर्म के साथ दस्तावेज़ खोलें</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>जब पीडीएफ में भरने योग्य फ़ील्ड हों तो स्वचालित रूप से फॉर्म भरें मोड में प्रवेश करें</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>भरने योग्य फॉर्म फ़ील्ड को हाइलाइट करें</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>जब फ़ॉर्म भरें उपकरण सक्रिय हो तो भरने योग्य फ़ॉर्म फ़ील्ड्स को टिंट करें</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>संस्करण %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF, GNU AGPL v3 के अंतर्गत मुक्त सॉफ़्टवेयर है, बिना किसी वारंटी के।&lt;/p&gt;&lt;p&gt;&lt;b&gt;ओपन-सोर्स घटक&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (गतिशील रूप से जुड़ा हुआ; लाइब्रेरी को बदला जा सकता है)।&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 या वाणिज्यिक लाइसेंस। रेंडरिंग, पाठ, OCR।&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0। सुरक्षा और पेज संचालन.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, और &lt;b&gt;Leptonica&lt;/b&gt;: BSD. चयनित क्षेत्र का OCR।&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. कॉन्फ़िगरेशन फ़ाइल।&lt;/li&gt;&lt;li&gt;MuPDF द्वारा बंडल: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib।&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;पूर्ण लाइसेंस पाठ के लिए &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; देखें।&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>1 से %1 पूरे मिनट दर्ज करें, या कभी नहीं चेक करें।</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>सिस्टम ट्रे में रहने पर भी दस्तावेज़ मेमोरी में रखें।</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>सेटिंग्स सहेजी नहीं जा सकीं।

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>कभी जाँच नहीं की गई</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>अंतिम बार %1 की जाँच की गई</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>कोई नहीं</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>ओसीआर को कम से कम एक भाषा की आवश्यकता है</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>%1 हटाएं</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>कोई ओसीआर भाषा स्थापित नहीं है</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>ओसीआर भाषा हटाएं</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>%1 हटाएं? आप भाषाएँ जोड़ें के साथ इसे दोबारा डाउनलोड कर सकते हैं।</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>OCR भाषा फ़ोल्डर से %1 को हटाया नहीं जा सका।</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>अंग्रेज़ी</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>अरबी</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>अज़रबैजानी</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>बेलारूसी</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>बुल्गारियाई</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>बोस्नियाई</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>कातालान</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>मोंटेनेग्रिन</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>चेक</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>डेनिश</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>जर्मन</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>यूनानी</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>स्पेनिश</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>एस्टोनियाई</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>फ़िनिश</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>फ़्रेंच</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>आयरिश</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>हिन्दी</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>क्रोएशियाई</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>हंगेरियाई</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>आर्मेनियाई</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>इंडोनेशियाई</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>आइसलैंडिक</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>इतालवी</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>जापानी</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>जॉर्जियाई</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>कज़ाख़</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>कोरियाई</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>लग्ज़मबर्गी</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>लिथुआनियाई</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>लातवियाई</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>मकदूनियाई</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>माल्टीज़</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>नॉर्वेजियाई बोकमाल</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>डच</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>नॉर्वेजियाई नॉयनॉर्स्क</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>पोलिश</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>पुर्तगाली (ब्राज़ील)</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>पुर्तगाली (पुर्तगाल)</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>रोमान्श</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>रोमानियाई</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>रूसी</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>स्लोवाक</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>स्लोवेनियाई</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>अल्बानियाई</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>सर्बियाई</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>स्वीडिश</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>थाई</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>तुर्की</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>यूक्रेनियाई</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>वियतनामी</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>चीनी (सरलीकृत)</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>चीनी (पारंपरिक)</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>टिप्पणी करें</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>टिप्पणी टूल बंद करें</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>चयन करें</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>पॉइंटर: टेक्स्ट चुनें और कॉपी करें (कोई एनोटेशन नहीं)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>स्टिकी-नोट टिप्पणी छोड़ने के लिए पृष्ठ पर क्लिक करें</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>हाइलाइट करें</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>चयनित टेक्स्ट को हाइलाइट करें</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>रेखांकित करें</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>चयनित पाठ को रेखांकित करें</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>काटें</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>चयनित पाठ पर काटने की रेखा लगाएँ</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>बंद करें</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>एक टिप्पणी जोड़ें...</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>एनोटेशन हटाएं</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>एनोटेशन</translation>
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
        <translation>अंशांकन करें</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>ड्राइंग स्केल सेट करने के लिए आपके द्वारा खींची गई रेखा की वास्तविक लंबाई दर्ज करें।</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>ज्ञात लंबाई:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>पैमाना सेट करें</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>स्केल अनुपात टाइप करके ड्राइंग स्केल सेट करें।</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>पैमाने का अनुपात 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>हाइलाइट</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>रेखांकन</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>स्ट्राइकथ्रू</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>नोट</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>एनोटेशन</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>अभी तक कोई टिप्पणी नहीं।

कुछ जोड़ने के लिए हाइलाइट या टिप्पणी टूल का उपयोग करें।</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>पृ. %1  %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>पृ. %1  %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>पीडीएफ नहीं लिख सका।</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>कोई अस्थायी दस्तावेज़ नहीं बनाया जा सका।</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>दस्तावेज़ थीम</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>पारंपरिक</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>आराम</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>उलटा</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>सफ़ेद कागज़, गहरा पाठ और चित्र अपने मूल रंगों में</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>गहरे भूरे रंग का कागज, हल्का पाठ और पढ़ने योग्य तस्वीरें</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>काला कागज, हल्का पाठ और उल्टे चित्र रंग</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>यूआई थीम का पालन करें</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>माप के साथ निर्यात करें</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>इस दस्तावेज़ में Mervin PDF माप शामिल हैं।
जब आप एक प्रति निर्यात करते हैं, तो माप पीडीएफ में जोड़ दिए जाते हैं।
ये निर्यातित माप गैर-संपादन योग्य हैं।
निर्यात की गई फ़ाइल किसी भी पीडीएफ व्यूअर में देखी जा सकती है।</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>%1 से पेज हटाएं</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>पन्ने निकालें</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>पेज</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;रेंज जोड़ें</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;ऊपर जाएँ</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;नीचे जाएँ</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;हटाएं</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>पेज हटाएं</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>पेज रखें</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>हटाएं</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;पासवर्ड:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>यह पीडीएफ एन्क्रिप्टेड है</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;इस रूप में सहेजें:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;ब्राउज़ करें…</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;पूरा होने पर खोलें</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>पेज हटाएं</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>निकालें</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>उदा. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>एक पृष्ठ या श्रेणी, जैसे 5 या 5-7।</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>पेज %1 दिखाएँ</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>कुल %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 सहेजे न गए परिवर्तन शामिल नहीं हैं।</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>इस पीडीएफ को पेज हटाने के लिए पढ़ा नहीं जा सकता।</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>इस पीडीएफ को निकालने के लिए पढ़ा नहीं जा सकता।</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>इस पीडीएफ के लिए पासवर्ड दर्ज करें।</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>वह पासवर्ड सही नहीं है।</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>संपादित प्रति सहेजें</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>निकाले गए पेज सहेजें</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>पीडीएफ दस्तावेज़(*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>पृष्ठों की संख्या बदल गई है। पृष्ठ सीमाएँ जाँचें और फिर से कोशिश करें।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; पहले से मौजूद है। इसे बदलें?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>&quot;%1&quot; नहीं लिखा जा सका। यदि फ़ाइल किसी अन्य प्रोग्राम में खुली है, तो उसे बंद करके फिर से &quot;पेज हटाएं&quot; दबाएँ, या कोई दूसरा नाम चुनें।</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>&quot;%1&quot; नहीं लिखा जा सका। यदि फ़ाइल किसी अन्य प्रोग्राम में खुली है, तो उसे बंद करके फिर से निकालें दबाएँ, या कोई दूसरा नाम चुनें।</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>एक पृष्ठ या श्रेणी दर्ज करें, जैसे 5-7।</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>परिणाम: 1 पृष्ठ।</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>निकालने के लिए पृष्ठों की एक श्रृंखला जोड़ें।</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>पंक्ति %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>पेज %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>पृष्ठ %1 निकाली गई फ़ाइल का पृष्ठ %2 बन जाएगा।</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>परिणाम: %n पृष्ठ, दिखाए गए क्रम में।</numerusform>
            <numerusform>परिणाम: %n पृष्ठ, दिखाए गए क्रम में।</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>परिणाम: %1 में से %n पृष्ठ बचा है (%2)।</numerusform>
            <numerusform>परिणाम: %1 में से %n पृष्ठ बचे हैं (%2)।</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>हटाने के लिए पृष्ठों पर क्लिक करें, या रेंज जोड़ें।</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>पृष्ठ %1 हटा दिया जाएगा। इसे रखने के लिए क्लिक करें।</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>पृष्ठ %1 हटाने के लिए क्लिक करें।</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>पृष्ठ %1 (कुल %n पृष्ठ)। दिखाने के लिए क्लिक करें।</numerusform>
            <numerusform>पृष्ठ %1 (कुल %n पृष्ठ)। दिखाने के लिए क्लिक करें।</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>चुनें कि संपादित प्रति को कहां सहेजना है।</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>चुनें कि निकाले गए पृष्ठों को कहां सहेजना है।</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>वह एक फ़ोल्डर है। एक फ़ाइल नाम जोड़ें.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>वह फ़ोल्डर मौजूद नहीं है।</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>संपादित प्रति मूल दस्तावेज़ को प्रतिस्थापित नहीं कर सकती।</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>निकाली गई फ़ाइल मूल दस्तावेज़ को प्रतिस्थापित नहीं कर सकती।</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>वह फ़ाइल एक टैब में खुली है। दूसरा नाम चुनें.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>%1 के रूप में सहेजी गई प्रति में %n पृष्ठ हटाया गया</numerusform>
            <numerusform>%1 के रूप में सहेजी गई प्रति में %n पृष्ठ हटाए गए</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>पृष्ठ %1 को %2 में निकाला गया</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>%n पृष्ठ %1 में निकाले गए</numerusform>
            <numerusform>%n पृष्ठ %1 में निकाले गए</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>हटाएं</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>फ़ाइल कॉपी करें</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>फ़ोल्डर खोलें</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>फ़ाइल पथ की प्रतिलिपि बनाएँ</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>फ़ोल्डर पथ की प्रतिलिपि बनाएँ</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>&quot;%1&quot; की प्रतिलिपि नहीं बनाई जा सकी: फ़ाइल अब मौजूद नहीं है।</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>दस्तावेज़ में खोजें</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>पिछला मिलान (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>अगला मिलान (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>बड़े और छोटे अक्षरों में भेद करें</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>पूरा शब्द</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>बंद करें (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>कोई परिणाम नहीं</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%2 में से %1</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Mervin PDF में आपका स्वागत है</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>प्रदर्शन भाषा:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>प्रदर्शन भाषा</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>ओसीआर डाउनलोड करें</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Mervin PDF को मेरा डिफ़ॉल्ट पीडीएफ व्यूअर बनाएं</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>विंडोज़ सेटिंग्स खुलती हैं ताकि आप पुष्टि कर सकें।</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>जारी रखें</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervin स्वयं को आपके डिफ़ॉल्ट पीडीएफ व्यूअर के रूप में स्वचालित रूप से सेट नहीं कर सका।

अपने सिस्टम की सेटिंग्स खोलें → डिफ़ॉल्ट एप्लिकेशन (या पीडीएफ → ओपन विथ पर राइट-क्लिक करें) और पीडीएफ फाइलों के लिए Mervin PDF चुनें।</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>भाषाएँ खोजें</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>भाषाएँ</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>ओसीआर भाषाएँ प्रबंधित करें</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>डिफ़ॉल्ट भाषा</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>डिफ़ॉल्ट ओसीआर भाषा</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>उपलब्ध - सर्वोत्तम मॉडल</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>भाषाएं या कोड खोजें</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>उपलब्ध ओसीआर भाषाएं खोजें</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>सर्वोत्तम गुणवत्ता वाले भाषा मॉडल लोड हो रहे हैं...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>भाषा सूची अनुपलब्ध है</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>अपना कनेक्शन जांचें, फिर इस संवाद को फिर से खोलें। %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>भाषा कैटलॉग ने एक अमान्य प्रतिक्रिया दी।</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>काम जारी है...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>सर्वोत्तम गुणवत्ता वाले उपलब्ध मॉडल: %n</numerusform>
            <numerusform>सर्वोत्तम गुणवत्ता वाले उपलब्ध मॉडल: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>हटाएं</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>कोई ओसीआर भाषा स्थापित नहीं है</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>स्थापित (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>कुल %1</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>जोड़ें</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>कोई मेल खाती भाषा नहीं</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>ओसीआर भाषा डाउनलोड</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>%1 डाउनलोड नहीं हो सका।

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>OCR भाषा फ़ोल्डर में %1 को सहेजा नहीं जा सका।</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>डाउनलोड किया गया मॉडल मान्य नहीं है और हटा दिया गया है।

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>ओसीआर भाषा हटाएं</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>OCR भाषा फ़ोल्डर से %1 को हटाया नहीं जा सका।</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>मापन</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>मापने का उपकरण बंद करें</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>मापन - अंक रखने के लिए पृष्ठ पर क्लिक करें; पाठ का चयन करने के लिए टॉगल बंद करें</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>दूरी</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>सीधी दूरी नापें</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>बहुखंड रेखा</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>एक बहु-खंड लंबाई मापें</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>क्षेत्रफल</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>बहुभुज क्षेत्र और परिधि को मापें</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>कोण</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>एक कोण मापें (तीन बिंदु)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>पैमाना -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>यूनिट</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>दशमलव स्थान</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>दशमलव स्थान घटाएँ</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>दशमलव स्थान बढ़ाएँ</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>लाइन की चौड़ाई</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>अंशांकन करें</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>ज्ञात लंबाई की एक रेखा खींचकर पैमाना सेट करें</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>पैमाना सेट करें</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>अनुपात (1 : N) दर्ज करके पैमाना स्वयं सेट करें</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>रीसेट करें</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>हाथ से किया गया अंशांकन हटाएँ और PDF में सहेजे गए पैमाने का उपयोग करें</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>माप</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>सभी माप साफ़ करें</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>मान कॉपी करें</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>माप हटाएं</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>इस माप को हटा दें</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>पीडीएफ़ मर्ज करें</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>फ़ाइलें दिखाए गए क्रम में ऊपर से नीचे तक मर्ज की गई हैं।</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>फ़ाइल</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>पन्ने, क्रम से</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>फ़ाइलें जोड़ें…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>ऊपर बढ़ें</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>नीचे जाएँ</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>प्रतिलिपि बनाएँ</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>हटाएं</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>मर्ज की गई फ़ाइल एन्क्रिप्टेड नहीं होगी।</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>इस रूप में सहेजें:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>चुनें कि मर्ज की गई पीडीएफ को कहां लिखना है</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>ब्राउज़ करें…</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>मर्ज करें</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>गंतव्य बदल गया है। इसकी समीक्षा के लिए फिर से “मर्ज करें” दबाएँ।</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>गंतव्य की जाँच नहीं हो सकी। फिर से कोशिश करने के लिए “मर्ज करें” दबाएँ या दूसरा नाम चुनें।</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>फ़ाइल में कोई पेज नहीं है।</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>यह पीडीएफ एन्क्रिप्टेड है। इसे Mervin में खोलें, अनलॉक की गई कॉपी को सहेजने के लिए दस्तावेज़ &gt; सुरक्षा का उपयोग करें, फिर इसके बजाय उस कॉपी को जोड़ें।</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>मर्ज करने के लिए पीडीएफ जोड़ें</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>पीडीएफ दस्तावेज़(*.pdf)</translation>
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
            <numerusform>इन फ़ाइलों को मर्ज नहीं किया जा सकता:

%1</numerusform>
            <numerusform>इन फ़ाइलों को मर्ज नहीं किया जा सकता:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>मर्ज की गई पीडीएफ को सेव करें</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>उदा. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>पेज कॉलम में एक पेज रेंज टाइप करें, उदाहरण के लिए 1-3, 5, 8-10 - या %1। पेज उसी क्रम में लिए जाते हैं जिस क्रम में आप उन्हें टाइप करते हैं।</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>चुनें कि मर्ज की गई पीडीएफ को कहां सहेजना है।</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>वह फ़ाइल एक टैब में खुली है। दूसरा नाम चुनें.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>मर्ज की गई फ़ाइल मर्ज की जा रही फ़ाइलों में से किसी एक को प्रतिस्थापित नहीं कर सकती। कोई भिन्न नाम चुनें.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; पहले से मौजूद है। इसे बदलें?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>&quot;%1&quot; पर मर्ज विफल हो गया।</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>&quot;%1&quot; नहीं लिखा जा सका। यदि फ़ाइल किसी अन्य प्रोग्राम में खुली है, तो उसे बंद करके फिर से मर्ज करें दबाएँ, या कोई दूसरा नाम चुनें।</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>&quot;%1&quot; अभी भी पढ़ा जा रहा है।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; एन्क्रिप्टेड है और इसे मर्ज नहीं किया जा सकता।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; पढ़ा नहीं जा सका।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; में कोई पेज नहीं है।</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>1-3, 5, 8-10 जैसे पेज दर्ज करें।</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>पढ़ा जा रहा है…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>बंद है</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>अपठनीय</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%2 में से %1</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>मर्ज करने के लिए पीडीएफ़ जोड़ें।</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>यह मर्ज अभी नहीं चल सकता।</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n फ़ाइल</numerusform>
            <numerusform>%n फ़ाइलें</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>परिणाम: %1 से %n पृष्ठ, दिखाए गए क्रम में।</numerusform>
            <numerusform>परिणाम: %1 से %n पृष्ठ, दिखाए गए क्रम में।</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>पंक्ति %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>ओसीआर चयन</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>भाषा</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>भाषाएँ प्रबंधित करें</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>पहचाना गया पाठ यहाँ दिखाई देगा; कॉपी करने से पहले आप इसे संपादित कर सकते हैं।</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>लाइन ब्रेक को सुरक्षित रखें</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>ऑटो-ट्रिम</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>कॉपी करें</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>अमान्य ओसीआर अनुरोध।</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>पीडीएफ खोलें</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>पीडीएफ दस्तावेज़(*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>सभी फ़ाइलें(*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>पीडीएफ दस्तावेज़ (*.pdf);;सभी फ़ाइलें (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;फ़ाइल का नाम या यूआरएल:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;इसमें देखें:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;प्रकार की फ़ाइलें:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>पेज %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(कोई विषय-सूची नहीं)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>पेज मौजूद नहीं है।</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>सभी पृष्ठ नहीं हटाए जा सकते।</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>XFA डेटा वाले PDF फ़ॉर्म के लिए यह कार्रवाई समर्थित नहीं है।</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>रोटेशन 90 डिग्री का गुणज होना चाहिए।</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>इसमें %n पृष्ठ हैं; पृष्ठ %1 मौजूद नहीं है।</numerusform>
            <numerusform>इसमें %n पृष्ठ हैं; पृष्ठ %1 मौजूद नहीं है।</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>गुण</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>बंद करें</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>गुण कॉपी करें</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>प्रिंट सर्वर %1 पर प्रिंट करने के लिए उपयोगकर्ता नाम और पासवर्ड माँग रहा है।</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>कनेक्शन एन्क्रिप्टेड नहीं है, इसलिए नेटवर्क पर दूसरे लोग पासवर्ड पढ़ सकते हैं।</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;उपयोगकर्ता नाम:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;पासवर्ड:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>प्रिंट सर्वर ने वह उपयोगकर्ता नाम और पासवर्ड स्वीकार नहीं किया।</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>प्रिंट पूर्वावलोकन</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>इस पृष्ठ को प्रस्तुत नहीं किया जा सका।</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>पूर्वावलोकन के लिए कोई पृष्ठ नहीं।</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>पूर्वावलोकन लोड हो रहा है...</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>इस दस्तावेज़ को खोलने के लिए एक पासवर्ड की आवश्यकता है।</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>कोई नहीं</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>अज्ञात</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>किसी पासवर्ड में ऐसे वर्ण हैं जिन्हें AES-128 और RC4-128 उपयोग नहीं कर सकते। AES-256 चुनें।</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>PDF प्रोसेसिंग रुक गई या सुरक्षा सीमा पार हो गई। कोई छोटा दस्तावेज़ आज़माएँ।</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>रुकें</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>नई विंडो में खोलें</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>गुम फ़ाइलें साफ़ करें</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>खोजा जा रहा है...</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>%2 में से फ़ाइल %1 में खोज जारी है</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>रुक गया</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>पसंदीदा</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>हाल का</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>अभी तक कोई हालिया फ़ाइल नहीं</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>किसी फ़ाइल नाम में &quot;%1&quot; शामिल नहीं है</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>किसी दस्तावेज़ में &quot;%1&quot; शामिल नहीं है</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>किसी फ़ाइल नाम या दस्तावेज़ में &quot;%1&quot; शामिल नहीं है</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>तारांकित: %1, हाल की: %2</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>आज</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>कल</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n दिन पहले</numerusform>
            <numerusform>%n दिन पहले</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n पृष्ठ</numerusform>
            <numerusform>%n पृष्ठ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>रोक दिया गया, मिली फ़ाइलें: %n</numerusform>
            <numerusform>रोक दिया गया, मिली फ़ाइलें: %n</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>मिली फ़ाइलें: %n</numerusform>
            <numerusform>मिली फ़ाइलें: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
पृष्ठ %2 पर मिलान मिला</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
यह फ़ाइल अब डिस्क पर नहीं है।</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n परिणाम</numerusform>
            <numerusform>%n परिणाम</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>आपके सबसे हाल में खोले गए दस्तावेज़: %n</numerusform>
            <numerusform>आपके सबसे हाल में खोले गए दस्तावेज़: %n</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>फ़ाइल नहीं मिली</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>&quot;%1&quot; नहीं मिल सका।</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>हो सकता है कि इसे स्थानांतरित कर दिया गया हो, इसका नाम बदल दिया गया हो या हटा दिया गया हो।</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>पता लगाएँ</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>इतिहास से हटाएँ</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>&quot;%1&quot; का पता लगाएं</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>पीडीएफ दस्तावेज़ (*.pdf);;सभी फ़ाइलें (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>साफ़ करें</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>नाम</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>फ़ाइल नाम खोजें</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>सामग्री</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>दस्तावेज़ों के अंदर खोजें</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>सभी</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>फ़ाइल नाम खोजें, फिर दस्तावेज़ों के अंदर</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>नाम और सामग्री खोजें</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>दस्तावेज़ संदर्भ आवंटित नहीं किया जा सका।</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>दस्तावेज़ पढ़ा नहीं जा सका।</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>फ़ाइल नहीं मिली।</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>फ़ाइल क्षतिग्रस्त है।</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>यह दस्तावेज़ पासवर्ड से सुरक्षित है।</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>पासवर्ड स्वीकार नहीं किया गया।</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>गिनती</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>आउटपुट</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>पुन: व्यवस्थित करने के लिए खींचें</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>इस पंक्ति को हटा दें</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>फ़ोल्डर की जाँच हो रही है…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>दस्तावेज़ सुरक्षा</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>वर्तमान सुरक्षा</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>एन्क्रिप्ट/पासवर्ड सेट करें</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>बिना पासवर्ड खोलने के लिए खाली छोड़ें</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>डिफ़ॉल्ट रूप से खोलने वाला पासवर्ड</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>डिफ़ॉल्ट रूप से कोई यादृच्छिक पासवर्ड</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256(अनुशंसित)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128(कमजोर)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>मुद्रण की अनुमति दें</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>टेक्स्ट कॉपी करने की अनुमति दें</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>संशोधन की अनुमति दें</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>टिप्पणी करने की अनुमति दें</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>खोलने का पासवर्ड</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>अनुमतियों का पासवर्ड</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>एल्गोरिथम</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>एन्क्रिप्ट करें और इस रूप में सहेजें</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>एन्क्रिप्शन हटाएँ</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>पासवर्ड हटाएं (डिक्रिप्टेड कॉपी सहेजें)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>अनुमति प्रतिबंध हटाएँ</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;सुरक्षा जानकारी नहीं पढ़ सका।&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256 पासवर्ड के केवल पहले 127 बाइट उपयोग करता है। दोनों पासवर्ड इन्हीं के भीतर अलग रखें।</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128 और RC4-128 पासवर्ड के केवल पहले 32 वर्ण उपयोग करते हैं। दोनों पासवर्ड इन्हीं के भीतर अलग रखें।</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>एक पासवर्ड आवश्यक है।</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>अनुमति है</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>अनुमति नहीं है</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>यह दस्तावेज़ &lt;b&gt;एन्क्रिप्टेड नहीं है&lt;/b&gt;।</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>केवल कम रिज़ॉल्यूशन में</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>केवल पृष्ठ संयोजन</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;एन्क्रिप्टेड&lt;/b&gt; · %1 (%2-बिट)&lt;br&gt;मुद्रण: %3 · प्रतिलिपि बनाना: %4 · संशोधन करना: %5 · टिप्पणी करना: %6&lt;br&gt;&lt;i&gt;नोट: Mervin कभी भी इन अनुमति ध्वजों को लागू नहीं करता है।&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>इस रूप में सहेजें</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>पीडीएफ दस्तावेज़(*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>अनुमतियाँ प्रतिबंधित करने के लिए अनुमतियों का अलग पासवर्ड इस्तेमाल करें।</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>यह सभी स्वामी-पासवर्ड प्रतिबंधों को हटाकर एक प्रति लिखता है (मुद्रण, प्रतिलिपि और संपादन की अनुमति हो जाती है)।

जारी रखें?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>ऑपरेशन विफल रहा</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>सही पासवर्ड आवश्यक है।</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>“%1” पहले से मौजूद है। क्या इसे बदलना है?</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>गंतव्य बदल गया है। इसकी समीक्षा के लिए फिर से कोशिश करें।</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>गंतव्य की जाँच नहीं हो सकी। फिर से कोशिश करें या दूसरा नाम चुनें।</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>ऑपरेशन विफल हो गया।

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>दस्तावेज़ पुनर्प्राप्ति फ़ोल्डर नहीं बनाया जा सका।</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%2 से %1 खोला जा रहा है। ड्राइव से कोई जवाब नहीं मिल रहा है।</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%1 में सहेजा जा रहा है। ड्राइव से कोई जवाब नहीं मिल रहा है।</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%2 से %1 पढ़ा जा रहा है। ड्राइव से कोई जवाब नहीं मिल रहा है।</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>पुनः प्रयास करें</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>बंद करें</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>प्रतीक्षा बंद करें</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>इस फ़ाइल में लिखा जा रहा है। प्रक्रिया पूरी होने के बाद फिर कोशिश करें।</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>दस्तावेज़ मेमोरी से हटा दिया गया है।</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>दस्तावेज़ अभी भी लोड हो रहा है।</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>दस्तावेज़ पुनर्प्राप्ति प्रतिलिपि की सुरक्षा नहीं की जा सकी।</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>इस दस्तावेज़ को लोड नहीं किया जा सका।</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>लोड हो रहा है</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>प्रतीक्षा बंद कर दी गई है। ड्राइव से जवाब आने तक दस्तावेज़ का इस्तेमाल नहीं किया जा सकता।</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>%1 पर प्रिंट हो रहा है। प्रिंटर जवाब नहीं दे रहा है।</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1 क्षतिग्रस्त या अधूरा है (%2)। इसे भाषा डेटा की एक नई प्रति से बदलें।</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>घटक %1 यूनिचार गिनती से शुरू नहीं होता है</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>घटक %1 में %2 यूनिचार घोषित हैं, लेकिन केवल %3 हैं</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>घटक %1 में एक खाली यूनिचर प्रविष्टि है</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>घटक %1 यूनिचर &quot;%2&quot; को दो बार सूचीबद्ध करता है</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>%1 नहीं पढ़ा जा सकता: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>हेडर रखने के लिए फ़ाइल बहुत छोटी है</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>हेडर छोटा कर दिया गया है</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>अविश्वसनीय घटक गणना %1- यह संभवतः Tesseract भाषा डेटा नहीं है</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>ऑफसेट तालिका को %1 बाइट्स की आवश्यकता है लेकिन फ़ाइल केवल %2 है</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ऑफसेट तालिका को छोटा कर दिया गया है</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>घटक %1,%3-बाइट फ़ाइल के बाहर,%2 से शुरू होता है</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>घटक %1 पिछले घटक से पहले,%2 से शुरू होता है</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>घटक %1 की एक गैर-सकारात्मक लंबाई %2 है</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>घटक %1 की स्थिति पर नहीं जा सकते</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>घटक %1 को छोटा कर दिया गया है</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>चीनी (सरलीकृत)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>चीनी (पारंपरिक)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>जर्मन फ़्रैक्टूर</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>गणित/समीकरण का पता लगाना</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>दिशा और लिपि की पहचान</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अफ़्रीकी</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अम्हेरी</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अरबी</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>असमिया</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अज़रबैजानी</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बेलारूसी</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बंगाली</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तिब्बती</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बोस्नियाई</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ब्रेटन</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बुल्गारियाई</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>कातालान</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सिबुआनो</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>चेक</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>चेरोकी</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>कोर्सीकन</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>वेल्श</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>डेनिश</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>जर्मन</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>दिवेही</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ज़ोन्गखा</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>यूनानी</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अंग्रेज़ी</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>एस्पेरेंतो</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>एस्टोनियाई</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बास्क</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>फ़ैरोइज़</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>फ़ारसी</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>फ़िलिपीनो</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>फ़िनिश</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>फ़्रेंच</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>पश्चिमी फ़्रिसियाई</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्कॉटिश गाएलिक</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>आयरिश</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>गैलिशियन</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>प्राचीन यूनानी</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>गुजराती</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>हैतियाई</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>हिब्रू</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>हिन्दी</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>क्रोएशियाई</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>हंगेरियाई</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>आर्मेनियाई</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>इनुक्टिटुट</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>इंडोनेशियाई</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>आइसलैंडिक</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>इतालवी</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>जावानीज़</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>जापानी</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>कन्नड़</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>जॉर्जियाई</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>कज़ाख़</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>खमेर</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>किर्गीज़</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>कोरियाई</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>लाओ</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>लैटिन</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>लातवियाई</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>लिथुआनियाई</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>लग्ज़मबर्गी</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>मलयालम</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>मराठी</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>मकदूनियाई</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>माल्टीज़</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>मंगोलियाई</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>माओरी</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>मलय</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>बर्मीज़</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>नेपाली</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>डच</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ओसीटान</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ओड़िया</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>पंजाबी</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>पोलिश</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>पुर्तगाली</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>पश्तो</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>क्वेचुआ</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>रोमानियाई</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>रूसी</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>संस्कृत</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सिंहली</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्लोवाक</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्लोवेनियाई</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सिंधी</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्पेनिश</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>अल्बानियाई</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सर्बियाई</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सुंडानी</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्वाहिली</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>स्वीडिश</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>सिरिएक</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तमिल</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तातार</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तेलुगू</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ताजिक</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>थाई</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तिग्रीन्या</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>टोंगन</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>तुर्की</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>उइगर</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>यूक्रेनियाई</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>उर्दू</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>उज़्बेक</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>वियतनामी</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>यहूदी</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>योरूबा</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>यूआई थीम</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>गहरा</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>हल्का</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>सिस्टम के अनुसार</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>डार्क विंडो, टूलबार और संवाद</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>लाइट विंडो, टूलबार और संवाद</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>ऑपरेटिंग सिस्टम के साथ प्रकाश और अंधेरे के बीच स्विच करता है</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>अद्यतन</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>अभी अपडेट की जांच नहीं की जा सकी।

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>अपडेट सर्वर का उत्तर पढ़ा नहीं जा सका।</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>अपडेट की जाँच करें</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>आप अपडेट हैं।

Mervin PDF %1 नवीनतम संस्करण है।</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>अपडेट तैयार है</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Mervin PDF %1 डाउनलोड हो गया है।</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>अपडेट इंस्टॉल करने के लिए अभी Mervin को फिर से शुरू करें, या अगली बार Mervin शुरू करने पर इसे इंस्टॉल करने के लिए “बाद में” चुनें।</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>बाद में</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>अभी</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>अपडेट उपलब्ध है</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 उपलब्ध है।</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>आपके पास %1 है।</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>डाउनलोड पेज खोलें</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>अद्यतन सहेजा नहीं जा सका।

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>डाउनलोड हो रहा है Mervin PDF %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>रद्द करें</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>अद्यतन डाउनलोड विफल रहा।

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>डाउनलोड किया गया अपडेट अपनी अखंडता जांच में विफल रहा और खारिज कर दिया गया।</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>अद्यतन सहेजा नहीं जा सका।</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>अपडेट पूरा करने के लिए Mervin बंद नहीं किया जा सका।

सेटिंग्स और अन्य संवाद बंद करें और चल रही प्रक्रियाओं के पूरा होने की प्रतीक्षा करें। फिर दोबारा “अपडेट की जाँच करें” चुनें।</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>इंस्टॉलर प्रारंभ नहीं हो सका। इसे यहां सहेजा गया है:

%1

अद्यतनीकरण समाप्त करने के लिए इसे चलाएँ।</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>अद्यतन स्थापित नहीं किया जा सका। %1

नया AppImage यहां सहेजा गया है:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Mervin PDF %1 इंस्टॉल किया जा रहा है…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>अद्यतन स्थापित नहीं किया जा सका।

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>यह प्रति AppImage के रूप में नहीं चल रही है।</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>%1 को नहीं लिख सका।</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>%1 को प्रतिस्थापित नहीं किया जा सका।</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>मान कॉपी करें</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>माप हटाएं</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>किसी ज्ञात आयाम पर एक रेखा खींचें...</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>पैमाना नहीं - अंशांकन करें (कागज़ · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>पैमाना %1 · %2 · अंशांकित</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>पैमाना %1 · %2 · हाथ से सेट</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>पैमाना %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Mervin दिखाएँ</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Mervin से बाहर निकलें</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>दस्तावेज़ लोड रहता है</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>अमान्य माप मेटाडेटा।</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>असमर्थित माप मेटाडेटा।</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>माप सहेजने के लिए बहुत बड़े हैं।</translation>
    </message>
</context>
</TS>
