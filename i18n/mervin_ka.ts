<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ka" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>შეიყვანეთ დოკუმენტის პაროლი:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>%1 საქაღალდეში უკვე არსებობს %n ფაილი. გსურთ ჩანაცვლება?</numerusform>
            <numerusform>%1 საქაღალდეში უკვე არსებობს %n ფაილი. გსურთ ჩანაცვლება?</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>„%1“ შეიცვალა შემოწმების შემდეგ, ამიტომ გაყოფა შეჩერდა მისი ჩანაცვლების გარეშე.</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>ოპერაცია ჩაიშალა</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>საჭიროა პაროლი.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>ოპერაცია ჩაიშალა.

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>გვერდები (მაგ. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>შესრულებულია</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>შენახულია:
%1

გახსენი ახლა?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;გვერდების როტაცია</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;გვერდების წაშლა</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;ამონაწერი გვერდები</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>შეინახეთ ყველა გვერდი ცალკე ფაილად</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;PDF-ების შერწყმა</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;უსაფრთხოება</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>ასლის სახით შენახვა</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>პრინტერზე გაგზავნილი გვერდები შესაძლოა უკვე დაბეჭდილია.</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>ბეჭდვის დავალების დასრულება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>ბეჭდვის სერვერმა ბეჭდვის სამუშაო არ მიიღო.</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>აირჩიეთ ფაილის სხვა სახელი - გამოიყენეთ რედაქტირების შენახვა ორიგინალში დასაბრუნებლად.</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>დანიშნულების ადგილი ღიაა ჩანართში.</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>შენახვა ვერ მოხერხდა:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>საჭიროა პაროლი</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>შეიყვანეთ %1-ის პაროლი.</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>შენახვა</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>დახურეთ ამ ფაილის სხვა ხედი შენახვამდე, ან შეინახეთ ასლი.</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>ფაილი შეიცვალა</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1 შეიცვალა დისკზე მისი გახსნის შემდეგ. შეცვალოთ იგი თქვენი რედაქტირებული ასლით?</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
რედაქტირებული დოკუმენტი შენახულია %2-ზე.
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>შენახვის გარეშე</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>%n ფაილი მივწერე:
%1</numerusform>
            <numerusform>%n ფაილი მივწერე:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>ფაილი შენახული იყო, მაგრამ ხელახლა გახსნა ვერ მოხერხდა. რედაქტირებული ასლი ღია რჩება.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>შენახულია %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>შენახული ცვლილებები</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>გსურთ ცვლილებების შენახვა %1-ში?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>ექსპორტი გაზომვებით</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>არ არსებობს გაზომვები ექსპორტისთვის. ჯერ დაამატეთ გაზომვები.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>ექსპორტი</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>ექსპორტი ვერ მოხერხდა:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>ფაილი შეინახა, მაგრამ მისი ხელახლა გახსნა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>გვერდების როტაცია</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° საათის ისრის მიმართულებით</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° საათის ისრის საწინააღმდეგოდ</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>როტაცია:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>როტაციული ასლის შენახვა</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>აირჩიეთ გამომავალი საქაღალდე</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>გვერდების გაყოფა</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>ბეჭდვა</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>დოკუმენტის მომზადება ვერ მოხერხდა:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>ბეჭდვის სამუშაოს დაწყება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>შემდეგი დაბეჭდილი გვერდის დაწყება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>ვერ მოხერხდა გვერდის %1 რენდირება.</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>ბოლო</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>დუბლიკატი ახალ ფანჯარაში</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>ახალ ფანჯარაში გადატანა</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>დახურეთ ყველა ჩანართი</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>გახსნა</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>გახსენით ახალ ფანჯარაში</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>რედაქტირების შენახვა</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>შეინახეთ გაზომვები, ანოტაციები და შევსებული ფორმის ველები ამ ფაილში</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>ასლის სახით შენახვა…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>შეინახეთ დოკუმენტი მისი რედაქტირებით ახალ ფაილში</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>ექსპორტი გაზომვებით…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>ასლის ექსპორტი გაზომვებით ჩაწერილი, როგორც არარედაქტირებადი ნიშნები</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;ახალი ფანჯარა</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;ახალი ჩანართი</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;ჩანართის დახურვა</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;ხელახლა გახსენით დახურული ჩანართი</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>შემდეგი ჩანართი</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>წინა ჩანართი</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>წინა</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>შემდეგი</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;იპოვე</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;იპოვეთ შემდეგი</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;იპოვე წინა</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>იპოვე</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>პოვნა (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;კოპირება</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;აირჩიეთ ყველა</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;OCR შერჩევა</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>OCR შერჩევა: გადაიტანეთ რეგიონი მისი ტექსტის ამოსაცნობად</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;გაზომე</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>გაზომე</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;შეავსეთ ფორმები</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;კომენტარი</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>კომენტარი: მონიშნეთ ტექსტი და დაამატეთ მნიშვნელოვანი კომენტარები</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>მასშტაბირება</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>მასშტაბირება</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>მთელი გვერდი / სიგანე</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>შეტრიალეთ მარცხნივ</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>როტაცია მარჯვნივ</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;უწყვეტი გადახვევა</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;ერთი გვერდის გადახვევა</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;ორგვერდიანი გავრცელება</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;სრული ეკრანი</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;ყოველთვის თავზე</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;პარამეტრები</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;ბეჭდვა</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>მთავარი</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>მენიუ</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>შეინახეთ რედაქტირება, შეინახეთ ასლი ან ექსპორტი გაზომვებით</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>დოკუმენტი</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>გვერდების როტაცია, წაშლა, ამონაწერი, გაყოფა ან გაერთიანება; დოკუმენტის უსაფრთხოება</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin ვერ კითხულობს ამ ფაილის გაზომვებს. გაზომვა გამორთულია, რომ ისინი უცვლელი დარჩეს.</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>გვერდის მორგება</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>სიგანეზე მორგება</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>ხედი</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>გადახვევა</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>პანელები</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>გადაერთეთ დოკუმენტის ტრადიციულ თემაზე</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>გადაერთეთ კომფორტის (მუქ) დოკუმენტის თემაზე</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>საჭიროა პაროლი</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>გახსენით URL-დან</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>ჩამოტვირთვის საქაღალდის შექმნა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>%1-ის ჩამოტვირთვა...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>გაუქმება</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>ჩანართი დაიხურა. ფაილი წაიშალა.</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>არ არის ახლახან დახურული ჩანართი ხელახლა გასახსნელად</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>გვერდის შენახვა როგორც</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>სარჩევი</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>ესკიზები</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>კომენტარები</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>OCR შერჩევა</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>OCR ენის მონაცემები არ არის დაინსტალირებული.

გახსენით ენის მენეჯერი ენის დასამატებლად (მაგ. ინგლისური)?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>აღიარება…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[OCR ვერ მოხერხდა: %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1 რჩება ჩატვირთული. %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (ქაღალდი)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>შეიყვანეთ გვერდები, როგორიცაა 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>&quot;%1&quot; არ არის სწორი გვერდის ნომერი.</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>გვერდი %1 სცილდება დიაპაზონს (1-%2).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>&quot;%1&quot; არ არის სწორი გვერდის დიაპაზონი.</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>დიაპაზონი &quot;%1&quot; სცილდება დიაპაზონს (1-%2).</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>დიაპაზონი &quot;%1&quot; არის უკან - ჩაწერეთ როგორც დაბალი-მაღალი.</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>ყველა</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>ბეჭდვა</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>პრინტერი</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>არ არის ხელმისაწვდომი პრინტერები</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>სახელი:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>ქაღალდის ზომა:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>ამის ნაცვლად, დაბეჭდეთ PDF ფაილში</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>ორიენტაცია</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>ვერტიკალური</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>ჰორიზონტალური</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>გვერდები</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>ყველა გვერდი (გვერდი 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>ყველა გვერდი (გვერდი 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>მიმდინარე გვერდი (გვერდი %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>გვერდები</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>მდე</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>მაგ. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>გვერდის განლაგება</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>ერთი გვერდი ფურცელზე</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>გვერდის გამეორება</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>რიგები</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>სვეტები</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>როგორც ნაჩვენებია</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>გვერდის ორიენტაცია:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>ოფციები</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>მთლიანი ბეჭდვის დავალების ასლები.</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>ასლები:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>ფერი</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>რუხი ფერის</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>შავი და თეთრი</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>ფერი:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>მონახაზი (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>ნორმალური (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>მაღალი (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>ხარისხი:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>მოერგოს გვერდზე</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>რეალური ზომა</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>მორგებული პარამეტრები</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>მორგებული პარამეტრები</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>მასშტაბი:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>ცენტრირებული</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>ცენტრში ვერტიკალურად</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>ცენტრიდან ჰორიზონტალურად</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>ზედა მარცხენა</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>გასწორება:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>დაბეჭდეთ ორივე მხრიდან</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>ორმხრივი:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>გადახედვა</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>წინა გადახედვის გვერდი</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>შემდეგი გადახედვის გვერდი</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>პრინტერი %1 აღარ არის ხელმისაწვდომი.</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>ასლები ფურცელზე: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>უჯრაზე მორგება</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>წყვეტილი დამხმარე ხაზები არ იბეჭდება</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>წყვეტილი ხაზი აჩვენებს დასაბეჭდად ადგილს</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>ბეჭდვა სისტემის დიალოგის გამოყენებით…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>გაუქმება</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>ველოდებით, სანამ ბეჭდვის სერვერი %1-ის პარამეტრებს გადმოსცემს.</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>ამ დოკუმენტს დასაბეჭდი გვერდები არ აქვს.</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>აირჩიეთ პრინტერი ან დაბეჭდეთ PDF ფაილში.</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>აირჩიეთ ქაღალდის ზომა.</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>იტვირთება…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>ეს პრინტერი არ უჭერს მხარს არჩეულ ქაღალდის ზომას.</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>პრინტერის პარამეტრების გამოყენება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>არჩეული ქაღალდის ზომა ვერ გამოიყენებს პრინტერის ამ მინდვრებს.</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>პრინტერების სიის შემოწმება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>არ არის არჩეული გვერდები</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>გვერდი %1 %2-დან</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>გვერდი %1 · არჩეულია %2 %3-დან</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>დოკუმენტი</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>ფაილში დაბეჭდვა</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF ფაილები (*.pdf)</translation>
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
        <translation>ზემოთ</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>ქვემოთ</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>გახსნა</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>რედაქტირების შენახვა</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>ახალი ფანჯარა</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>ახალი ჩანართი</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>ჩანართის დახურვა</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>ხელახლა გახსენით დახურული ჩანართი</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>ჩანართებს შორის გადართვა</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>იპოვე</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>იპოვნეთ შემდეგი / წინა</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>წინა / შემდეგი გვერდი</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>მასშტაბირება/დაპატარავება</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>გვერდის/სიგანის მორგება</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>მორგებული გვერდის/სიგანის გადართვა</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>შეტრიალეთ მარცხნივ/მარჯვნივ</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>დააკოპირეთ / აირჩიეთ ყველა</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>კომენტარი</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>OCR შერჩევა</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>გაზომე</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>შეავსეთ ფორმები</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>ბეჭდვა</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>სრული ეკრანი</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>პარამეტრები</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>ზოგადი</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>გარეგნობა</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>დათვალიერება</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>ანოტაციები</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>გაზომვა</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>ფორმები</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>კლავიატურის მალსახმობები</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>განახლება</translation>
    </message>
    <message>
        <source>About</source>
        <translation>პროგრამის შესახებ</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>ენა</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>ჩვენების ენა:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>მერვინი განაახლებს.</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>ფაილების გახსნა</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>ახალი ჩანართი მიმდინარე ფანჯარაში</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>ახალი ფანჯარა</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>PDF-ის გახსნისას:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>ხელახლა გახსენი ჩემი ჩანართები, როდესაც მერვინი დაიწყება</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>მეხსიერება და უჯრა</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>განტვირთეთ არააქტიური დოკუმენტები მეხსიერებიდან (წუთების შემდეგ)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>არასოდეს</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>სისტემურ არეში ჩაკეცვა</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>ფანჯრის დახურვის შემდეგ Mervin მუშაობას აგრძელებს. გასასვლელად სისტემური არის მენიუში აირჩიეთ Mervin-იდან გასვლა.</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>ბოლო ფაილები</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>ნაჩვენებია ბოლო ფაილები:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>ბოლო ისტორია ინახება:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>სახელები</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>შინაარსი</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>ყველა (სახელები, შემდეგ შინაარსი)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>ნაგულისხმევი ძებნა:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>შეინახეთ წაშლილი ფაილები სიაში</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>ავტომატური განახლება გაშვებისას (ყოველ 30 დღეში)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>ეს ასლი თავისით ვერ განახლდება. ღილაკი „განახლების ძიება“ გაჩვენებთ, საიდან შეგიძლიათ ახალი ვერსიის ჩამოტვირთვა.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>განახლების ძიება</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>სისტემური ინტეგრაცია</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>დააყენეთ ნაგულისხმევი PDF აპლიკაცია</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>გამორთულია --profile-ით გაშვებისას</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>მერვინმა ავტომატურად ვერ დააყენა საკუთარი თავი PDF-ის ნაგულისხმევ მაყურებლად.

გახსენით თქვენი სისტემის პარამეტრები → ნაგულისხმევი აპლიკაციები (ან დააწკაპუნეთ მარჯვენა ღილაკით PDF-ზე → გახსენით) და აირჩიეთ Mervin PDF PDF ფაილებისთვის.</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>ამ აპის განახლებებს Microsoft Store მართავს.</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Microsoft Store-ის გახსნა</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>პროგრამა</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>მიმდინარე ვერსია: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>აირჩიეთ აქცენტის ფერი</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>გადატვირთვა</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>აქცენტის ფერი:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>გამოიყენეთ სისტემის აქცენტის ფერი</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>დოკუმენტი</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>კომფორტი აბნელებს გვერდს და ინარჩუნებს ფოტოების წაკითხვას.</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>სიგანეზე მორგება</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>გვერდის მორგება</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>ნაგულისხმევი მასშტაბირება:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>უწყვეტი გადახვევა</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>ერთი გვერდი</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>ნაგულისხმევი გადახვევა:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>აჩვენეთ გვერდები ორგვერდიან გავრცელებად</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>მონიშვნის ნაგულისხმევი ფერი:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>ფერი გამოიყენება ახალ მომენტებსა და კომენტარებზე</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>ავტორის სახელი:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>ნაგულისხმევი ენა:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>დაინსტალირებული ენები</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>ენების დამატება...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>გახსენით საქაღალდე</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>მიბმა წვეროებზე &amp;&amp; კიდეებზე</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>მიამაგრეთ ბოლო წერტილები ნახაზის ხაზებზე CAD გეომეტრიის ზუსტი არჩევისთვის</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>მანძილი</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>პოლილაინის სიგრძე</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>ფართობი</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>კუთხე</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>ნაგულისხმევი ტიპი:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>ნაგულისხმევი ერთეული:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>ათწილადი ადგილები:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>ხაზის სიგანე:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>გახსენით დოკუმენტები ფორმებით შევსების რეჟიმში</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>ავტომატურად შედით ფორმების შევსების რეჟიმში, როდესაც PDF-ს აქვს შევსებადი ველები</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>მონიშნეთ შევსებული ფორმის ველები</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>ფორმების შევსების ხელსაწყოს მუშაობისას შესავსები ველების შეფერვა</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>ვერსია %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF თავისუფალი პროგრამაა GNU AGPL v3 ლიცენზიით, გარანტიის გარეშე.&lt;/p&gt;&lt;p&gt;&lt;b&gt;ღია კოდის კომპონენტები&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (დინამიურად დაკავშირებული; ბიბლიოთეკები შეიძლება შეიცვალოს).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 ან კომერციული. რენდერი, ტექსტი, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. უსაფრთხოება და გვერდის ოპერაციები.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0 და &lt;b&gt;Leptonica&lt;/b&gt;: BSD. შერჩევა OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. კონფიგურაციის ფაილი.&lt;/li&gt;&lt;li&gt;შეფუთულია MuPDF-ით: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;იხ &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; სრული ლიცენზიის ტექსტებისთვის.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>შეიყვანეთ 1-დან %1-მდე მთელი წუთი, ან შეამოწმეთ არასოდეს.</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>დოკუმენტების მეხსიერებაში დატოვება სისტემურ არეში მუშაობისასაც.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>პარამეტრების შენახვა ვერ მოხერხდა.

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>არასოდეს შემოწმებულა</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>ბოლოს შემოწმებული %1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>არცერთი</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>OCR სჭირდება მინიმუმ ერთი ენა</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>ამოიღეთ %1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>OCR ენები არ არის დაინსტალირებული</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>წაშალეთ OCR ენა</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>ამოიღოთ %1? შეგიძლიათ ისევ ჩამოტვირთოთ ენების დამატება.</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>%1 ვერ წაიშალა OCR ენის საქაღალდიდან.</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ინგლისური</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>არაბული</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>აზერბაიჯანული</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ბელორუსული</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ბულგარული</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ბოსნიელი</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>კატალონიური</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>მონტენეგროელი</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ჩეხური</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>დანიური</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>გერმანული</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ბერძენი</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ესპანური</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ესტონური</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ფინური</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ფრანგული</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ირლანდიელი</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ჰინდი</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ხორვატული</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>უნგრული</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>სომხური</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ინდონეზიური</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ისლანდიური</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>იტალიური</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>იაპონური</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ქართული</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ყაზახური</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>კორეული</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ლუქსემბურგული</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ლიტვური</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ლატვიური</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>მაკედონელი</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>მალტური</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ნორვეგიული ბოკმალი</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ჰოლანდიური</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ნორვეგიული ნინორსკი</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>პოლონური</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>პორტუგალიელი, ბრაზილია</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>პორტუგალიური, პორტუგალია</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>რომანში</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>რუმინული</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>რუსული</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>სლოვაკური</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>სლოვენური</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ალბანური</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>სერბული</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>შვედური</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ტაილანდური</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>თურქული</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>უკრაინული</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ვიეტნამური</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ჩინური, გამარტივებული</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ჩინური, ტრადიციული</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>კომენტარი</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>კომენტარების ხელსაწყოს დახურვა</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>აირჩიეთ</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>მაჩვენებელი: აირჩიეთ და დააკოპირეთ ტექსტი (ანოტაციის გარეშე)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>დააწკაპუნეთ გვერდზე წებოვანი კომენტარის დასაწერად</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>მონიშნეთ</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>მონიშნეთ არჩეული ტექსტი</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>ხაზი გაუსვით</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>ხაზი გაუსვით შერჩეულ ტექსტს</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>გადახაზვა</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>მონიშნული ტექსტის გადახაზვა</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>დახურვა</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>დაამატეთ კომენტარი…</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>ანოტაციის წაშლა</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>ანოტაცია</translation>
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
        <translation>დაკალიბრება</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>შეიყვანეთ თქვენ მიერ დახატული ხაზის რეალური სიგრძე ნახაზის მასშტაბის დასაყენებლად.</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>ცნობილი სიგრძე:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>მასშტაბის დაყენება</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>დააყენეთ ნახაზის მასშტაბი მასშტაბის თანაფარდობის აკრეფით.</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>მასშტაბი 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>მონიშნეთ</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>ხაზი გაუსვით</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>გადახაზვა</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>შენიშვნა</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>ანოტაცია</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>ჯერ არ არის ანოტაციები.

გამოიყენეთ მონიშვნის ან კომენტარის ხელსაწყოების დასამატებლად.</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>გვ.%1 %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>გვ.%1 %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>PDF-ის დაწერა ვერ მოხერხდა.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>დროებითი დოკუმენტის შექმნა ვერ მოხერხდა.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>დოკუმენტის თემა</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>ტრადიციული</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>კომფორტი</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>შებრუნებული</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>თეთრი ქაღალდი, მუქი ტექსტი და სურათები თავდაპირველ ფერებში</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>მუქი ნაცრისფერი ქაღალდი, ღია ტექსტი და წასაკითხი ფოტოები</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>შავი ქაღალდი, მსუბუქი ტექსტი და სურათის შებრუნებული ფერები</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>მიჰყევით UI თემას</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>ექსპორტი გაზომვებით</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>ეს დოკუმენტი შეიცავს მერვინის PDF გაზომვებს.
ასლის ექსპორტის დროს, გაზომვები ემატება PDF-ს.
ეს ექსპორტირებული გაზომვები არ არის რედაქტირებადი.
ექსპორტირებული ფაილის ნახვა შესაძლებელია ნებისმიერ PDF მაყურებელში.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>გვერდების წაშლა %1-დან</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>ამონაწერი გვერდები</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>გვერდები</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;დიაპაზონის დამატება</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;გადაადგილება ზემოთ</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;გადაადგილება ქვემოთ</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;ამოღება</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>გვერდის წაშლა</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>გვერდის დატოვება</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>ამოღება</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;პაროლი:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>ეს PDF დაშიფრულია</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;შენახვა როგორც:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;დათვალიერება…</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;გახსენით, როდესაც დასრულდება</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>გვერდების წაშლა</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>ამოღება</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>მაგ. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>ერთი გვერდი ან დიაპაზონი, როგორიცაა 5 ან 5-7.</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>გვერდების %1 ჩვენება</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>%1-დან</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 შენახული ცვლილებები არ შედის.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>ამ PDF-ის წაკითხვა გვერდების წასაშლელად შეუძლებელია.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>ამ PDF-ის წაკითხვა შეუძლებელია ამოსაღებად.</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>შეიყვანეთ პაროლი ამ PDF-ისთვის.</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>ეს პაროლი არ არის სწორი.</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>რედაქტირებული ასლის შენახვა</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>ამოღებული გვერდების შენახვა</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>გვერდების რაოდენობა შეიცვალა. შეამოწმეთ დიაპაზონები და სცადეთ ხელახლა.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; უკვე არსებობს. ჩანაცვლება?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>ვერ ჩაიწერა „%1“. თუ ფაილი სხვა პროგრამაშია გახსნილი, დახურეთ და ხელახლა დააჭირეთ ღილაკს „გვერდების წაშლა“, ან აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>ვერ ჩაიწერა „%1“. თუ ფაილი სხვა პროგრამაშია გახსნილი, დახურეთ და ხელახლა დააჭირეთ ამოღებას, ან აირჩიეთ სხვა სახელი.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>შეიყვანეთ გვერდი ან დიაპაზონი, როგორიცაა 5-7.</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>შედეგი: 1 გვერდი.</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>დაამატეთ გვერდების დიაპაზონი ამოსაღებად.</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>მწკრივი %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>გვერდი %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>გვერდი %1 ხდება ამონაწერის %2 გვერდი.</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>შედეგი: %n გვერდი, ნაჩვენები თანმიმდევრობით.</numerusform>
            <numerusform>შედეგი: %n გვერდი, ნაჩვენები თანმიმდევრობით.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>შედეგი: %1 გვერდიდან რჩება %n (%2).</numerusform>
            <numerusform>შედეგი: %1 გვერდიდან რჩება %n (%2).</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>დააწკაპუნეთ წასაშლელ გვერდებზე ან დაამატეთ დიაპაზონი.</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>გვერდი %1 წაიშლება. დააწკაპუნეთ მის დასატოვებლად.</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>დააწკაპუნეთ, რომ წაშალოთ გვერდი %1.</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>გვერდები %1 (%n გვერდი). დააწკაპუნეთ მათ საჩვენებლად.</numerusform>
            <numerusform>გვერდები %1 (%n გვერდი). დააწკაპუნეთ მათ საჩვენებლად.</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>აირჩიეთ სად შეინახოთ რედაქტირებული ასლი.</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>აირჩიეთ სად შეინახოთ ამოღებული გვერდები.</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>ეს არის საქაღალდე. დაამატეთ ფაილის სახელი.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>ეს საქაღალდე არ არსებობს.</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>რედაქტირებული ასლი ვერ შეცვლის დოკუმენტს, საიდანაც ის მოდის.</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>ამონაწერი ვერ შეცვლის დოკუმენტს, საიდანაც ის მოდის.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>ეს ფაილი ღიაა ჩანართში. აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>წაიშალა %n გვერდი ასლში, რომელიც შენახულია როგორც %1</numerusform>
            <numerusform>წაიშალა %n გვერდი ასლში, რომელიც შენახულია როგორც %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>გვერდი %1 ამოღებულია ფაილში %2</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>ამოღებულია %n გვერდი %1-ზე</numerusform>
            <numerusform>ამოღებულია %n გვერდი %1-ზე</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>ამოღება</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>დააკოპირეთ ფაილი</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>გახსენით საქაღალდე</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>დააკოპირეთ ფაილის გზა</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>დააკოპირეთ საქაღალდის გზა</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>&quot;%1&quot;-ის კოპირება ვერ მოხერხდა: ფაილი აღარ არსებობს.</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>მოძებნეთ დოკუმენტში</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>წინა დამთხვევა (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>შემდეგი დამთხვევა (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>ასოების რეგისტრის გათვალისწინება</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>მთელი სიტყვა</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>დახურვა (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>არანაირი შედეგი</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 %2-დან</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>კეთილი იყოს თქვენი მობრძანება Mervin PDF-ში</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>ჩვენების ენა:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>ჩვენების ენა</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>OCR-ის ჩამოტვირთვა</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>გახადე Mervin PDF ჩემი ნაგულისხმევი PDF მაყურებელი</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>დასადასტურებლად გაიხსნება Windows-ის პარამეტრები.</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>განაგრძეთ</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>მერვინმა ავტომატურად ვერ დააყენა საკუთარი თავი PDF-ის ნაგულისხმევ მაყურებლად.

გახსენით თქვენი სისტემის პარამეტრები → ნაგულისხმევი აპლიკაციები (ან დააწკაპუნეთ მარჯვენა ღილაკით PDF-ზე → გახსენით) და აირჩიეთ Mervin PDF PDF ფაილებისთვის.</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>ენების ძიება</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>ენები</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>მართეთ OCR ენები</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>ნაგულისხმევი ენა</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>ნაგულისხმევი OCR ენა</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>ხელმისაწვდომია - საუკეთესო მოდელები</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>მოძებნეთ ენები ან კოდები</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>მოძებნეთ ხელმისაწვდომი OCR ენები</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>საუკეთესო ხარისხის ენების მოდელების ჩატვირთვა...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>ენის კატალოგი მიუწვდომელია</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>შეამოწმეთ თქვენი კავშირი და ხელახლა გახსენით ეს დიალოგი. %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>ენის კატალოგმა დააბრუნა არასწორი პასუხი.</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>მუშაობს...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>ხელმისაწვდომია %n საუკეთესო ხარისხის მოდელი</numerusform>
            <numerusform>ხელმისაწვდომია %n საუკეთესო ხარისხის მოდელი</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>ამოღება</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>OCR ენები არ არის დაინსტალირებული</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>დაინსტალირებულია (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>%1 სულ</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>დამატება</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>შესატყვისი ენები არ არის</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>OCR ენის ჩამოტვირთვა</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>%1 ვერ ჩამოიტვირთა.

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>%1-ის შენახვა ვერ მოხერხდა OCR ენის საქაღალდეში.</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>ჩამოტვირთული მოდელი არასწორია და წაიშალა.

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>წაშალეთ OCR ენა</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>%1 ვერ წაიშალა OCR ენის საქაღალდიდან.</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>გაზომე</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>დახურეთ საზომი ხელსაწყო</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>გაზომვა - დააწკაპუნეთ გვერდზე ქულების დასაყენებლად; გამორთეთ ტექსტის ასარჩევად</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>მანძილი</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>გაზომეთ სწორი მანძილი</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>პოლილაინის სიგრძე</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>გაზომეთ მრავალ სეგმენტის სიგრძე</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>ფართობი</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>გაზომეთ მრავალკუთხედის ფართობი და პერიმეტრი</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>კუთხე</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>გაზომეთ კუთხე (სამი წერტილი)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>მასშტაბი -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>ერთეული</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>ათწილადები</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>ნაკლები ათწილადი</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>მეტი ათწილადი</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>ხაზის სიგანე</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>დაკალიბრება</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>დააყენეთ მასშტაბი ცნობილი სიგრძის ხაზის დახატვით</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>მასშტაბის დაყენება</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>დააყენეთ მასშტაბი ხელით თანაფარდობის აკრეფით (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>მასშტაბის აღდგენა</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>გააუქმეთ ხელით კალიბრაცია და გამოიყენეთ PDF-ში ჩასმული მასშტაბი</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>გაზომვები</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>გაასუფთავეთ ყველა გაზომვა</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>მნიშვნელობის კოპირება</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>გაზომვის წაშლა</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>ამოიღეთ ეს გაზომვა</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>PDF-ების შერწყმა</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>ფაილები გაერთიანებულია ზემოდან ქვევით, ნაჩვენები თანმიმდევრობით.</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>ფაილი</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>გვერდები, თანმიმდევრობით</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>ფაილების დამატება…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>გადაადგილება ზემოთ</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>გადაადგილება ქვემოთ</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>დუბლიკატი</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>ამოღება</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>გაერთიანებული ფაილი არ იქნება დაშიფრული.</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>შენახვა როგორც:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>აირჩიეთ სად ჩაწეროთ გაერთიანებული PDF</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>დათვალიერება…</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>შერწყმა</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>დანიშნულების ადგილი შეიცვალა. მის შესამოწმებლად კვლავ დააჭირეთ „შერწყმა“-ს.</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>დანიშნულების ადგილის შემოწმება ვერ მოხერხდა. ხელახლა საცდელად დააჭირეთ „შერწყმა“-ს ან აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>ფაილი არ შეიცავს გვერდებს.</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>ეს PDF დაშიფრულია. გახსენით Mervin-ში, აირჩიეთ დოკუმენტი &gt; უსაფრთხოება განბლოკილი ასლის შესანახად და დაამატეთ ის ასლი.</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>დაამატეთ PDF ფაილები შერწყმაში</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf)</translation>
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
            <numerusform>ამ ფაილების გაერთიანება შეუძლებელია:

%1</numerusform>
            <numerusform>ამ ფაილების გაერთიანება შეუძლებელია:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>შეინახეთ გაერთიანებული PDF</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>მაგ. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>ჩაწერეთ გვერდის დიაპაზონი გვერდების სვეტში, მაგალითად 1-3, 5, 8-10 - ან %1. გვერდები აღებულია თქვენი აკრეფის თანმიმდევრობით.</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>აირჩიეთ სად შეინახოთ გაერთიანებული PDF.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>ეს ფაილი ღიაა ჩანართში. აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>გაერთიანებული ფაილი ვერ შეცვლის ერთ-ერთ გაერთიანებულ ფაილს. აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; უკვე არსებობს. ჩანაცვლება?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>„%1“-ზე შერწყმა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>„%1“-ის დაწერა ვერ მოხერხდა. თუ სხვა პროგრამას აქვს გახსნილი, დახურეთ და კვლავ დააჭირეთ შერწყმა, ან აირჩიეთ სხვა სახელი.</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>&quot;%1&quot; ჯერ კიდევ იკითხება.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>„%1“ დაშიფრულია და მისი გაერთიანება შეუძლებელია.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; ვერ წაიკითხა.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot;-ს არ აქვს გვერდები.</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>შეიყვანეთ გვერდები, როგორიცაა 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>იკითხება…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>ჩაკეტილი</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>წაუკითხავი</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 %2-დან</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>დაამატეთ PDF ფაილები შერწყმის მიზნით.</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>ამ შერწყმის გაშვება ჯერ შეუძლებელია.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n ფაილი</numerusform>
            <numerusform>%n ფაილი</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>შედეგი: %n გვერდი %1-დან, ნაჩვენები თანმიმდევრობით.</numerusform>
            <numerusform>შედეგი: %n გვერდი %1-დან, ნაჩვენები თანმიმდევრობით.</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>მწკრივი %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>OCR შერჩევა</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>ენა</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>ენების მართვა</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>აღიარებული ტექსტი გამოჩნდება აქ; შეგიძლიათ დაარედაქტიროთ კოპირებამდე.</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>ხაზების რღვევის შენარჩუნება</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>კიდურა გამოტოვებების მოცილება</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>კოპირება</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>არასწორი OCR მოთხოვნა.</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>გახსენით PDF</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>ყველა ფაილი (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf);;ყველა ფაილი (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;ფაილის სახელი ან URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;შეხედე:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;ტიპის ფაილები:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>გვერდი %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(სარჩევი არ არის)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>გვერდი არ არსებობს.</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>ყველა გვერდის წაშლა შეუძლებელია.</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>ეს ოპერაცია არ არის მხარდაჭერილი XFA მონაცემების შემცველი PDF ფორმებისთვის.</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>როტაცია უნდა იყოს 90 გრადუსის ჯერადი.</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>აქვს %n გვერდი; გვერდი %1 არ არსებობს.</numerusform>
            <numerusform>აქვს %n გვერდი; გვერდი %1 არ არსებობს.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>თვისებები</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>დახურვა</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>თვისების კოპირება</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>ბეჭდვის სერვერი %1 პრინტერზე დასაბეჭდად მომხმარებლის სახელსა და პაროლს ითხოვს.</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>კავშირი არ არის დაშიფრული, ამიტომ ქსელში სხვებს შეუძლიათ პაროლის წაკითხვა.</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;მომხმარებლის სახელი:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;პაროლი:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>ბეჭდვის სერვერმა ეს მომხმარებლის სახელი და პაროლი არ მიიღო.</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>ბეჭდვის გადახედვა</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>ამ გვერდის რენდირება ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>გვერდი არ არის გადასახედი.</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>გადახედვის ჩატვირთვა…</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>ამ დოკუმენტის გასახსნელად საჭიროა პაროლი.</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>არცერთი</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>უცნობი</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>პაროლი შეიცავს სიმბოლოებს, რომლებსაც AES-128 და RC4-128 ვერ იყენებს. აირჩიეთ AES-256.</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>PDF-ის დამუშავება შეწყდა ან უსაფრთხოების ლიმიტს გადააჭარბა. სცადეთ უფრო მცირე დოკუმენტი.</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>გაჩერდი</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>გახსენით ახალ ფანჯარაში</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>დაკარგული ფაილების გასუფთავება</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>ძიება…</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>ფაილი %1 %2-ის ძიება</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>გაჩერდა</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>რჩეულები</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>ბოლო</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>ბოლო ფაილები ჯერ არ არის</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>ფაილის სახელები არ შეიცავს &quot;%1&quot;-ს</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>არცერთი დოკუმენტი არ შეიცავს &quot;%1&quot;-ს</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>ფაილის სახელები ან დოკუმენტები არ შეიცავს &quot;%1&quot;-ს</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>%1 ვარსკვლავით, %2 ბოლო</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>დღეს</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>გუშინ</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n დღის წინ</numerusform>
            <numerusform>%n დღის წინ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n გვერდი</numerusform>
            <numerusform>%n გვერდი</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>შეჩერდა, მოიძებნა %n ფაილი</numerusform>
            <numerusform>შეჩერდა, მოიძებნა %n ფაილი</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>ნაპოვნია %n ფაილი</numerusform>
            <numerusform>ნაპოვნია %n ფაილი</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
მატჩი %2 გვერდზე</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
ეს ფაილი აღარ არის დისკზე.</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n შედეგი</numerusform>
            <numerusform>%n შედეგი</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>თქვენი ბოლო %n გახსნილი დოკუმენტი</numerusform>
            <numerusform>თქვენი ბოლო %n გახსნილი დოკუმენტი</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>ფაილი ვერ მოიძებნა</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>&quot;%1&quot; ვერ მოიძებნა.</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>ის შეიძლება გადატანილი იყოს, გადაერქვა ან წაიშალა.</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>იპოვნეთ</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>ისტორიიდან ამოღება</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>იპოვნეთ „%1“</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf);;ყველა ფაილი (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>გასუფთავება</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>სახელები</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>მოძებნეთ ფაილების სახელები</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>შინაარსი</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>მოძებნეთ დოკუმენტები შიგნით</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>ყველა</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>მოძებნეთ ფაილების სახელები, შემდეგ დოკუმენტების შიგნით</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>მოძებნეთ სახელები და შინაარსი</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>დოკუმენტის კონტექსტის გამოყოფა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>დოკუმენტის წაკითხვა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>ფაილი ვერ მოიძებნა.</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>ფაილი დაზიანებულია.</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>ეს დოკუმენტი დაცულია პაროლით.</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>პაროლი არ იქნა მიღებული.</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>გვერდების რაოდენობა</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>გამომავალი გვერდები</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>გადაიტანეთ ხელახლა შეკვეთისთვის</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>ამოიღეთ ეს რიგი</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>საქაღალდის შემოწმება…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>დოკუმენტის უსაფრთხოება</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>მიმდინარე უსაფრთხოება</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>პაროლის დაშიფვრა/დაყენება</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>დატოვეთ ცარიელი, რომ გახსნათ პაროლის გარეშე</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>თუ ცარიელია, გამოიყენება გახსნის პაროლი</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>თუ ცარიელია, გამოიყენება შემთხვევითი პაროლი</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (რეკომენდირებულია)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (სუსტი)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>დაბეჭდვის დაშვება</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>ტექსტის კოპირების დაშვება</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>მოდიფიცირების დაშვება</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>ანოტაციის დაშვება</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>გახსნის პაროლი</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>უფლებების პაროლი</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>ალგორითმი</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>დაშიფვრა და შენახვა როგორც</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>ამოიღეთ დაშიფვრა</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>პაროლის წაშლა (გაშიფრული ასლის შენახვა)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>წაშალეთ დოკუმენტის ნებართვის შეზღუდვები</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;უსაფრთხოების ინფორმაციის წაკითხვა ვერ მოხერხდა.&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256 პაროლის მხოლოდ პირველ 127 ბაიტს იყენებს. ორი პაროლი ამ ფარგლებში უნდა განსხვავდებოდეს.</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128 და RC4-128 პაროლის მხოლოდ პირველ 32 სიმბოლოს იყენებს. ორი პაროლი ამ ფარგლებში უნდა განსხვავდებოდეს.</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>საჭიროა პაროლი.</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>ნებადართულია</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>დაუშვებელია</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>ეს დოკუმენტი &lt;b&gt;არ არის დაშიფრული&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>მხოლოდ დაბალი გარჩევადობით</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>მხოლოდ გვერდების აწყობა</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;დაშიფრულია&lt;/b&gt; · %1 (%2-ბიტი)&lt;br&gt;ბეჭდვა: %3 · კოპირება: %4 · მოდიფიკაცია: %5 · ანოტაცია: %6&lt;br&gt;&lt;i&gt;შენიშვნა: Mervin არასდროს აიძულებს ამ უფლებების შეზღუდვების დაცვას.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>შენახვა როგორც</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>PDF დოკუმენტები (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>უფლებების შესაზღუდად გამოიყენეთ უფლებების სხვა პაროლი.</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>ეს წერს ასლს მფლობელის პაროლის ყველა შეზღუდვის გარეშე (დაბეჭდვა, კოპირება და რედაქტირება ნებადართულია).

გაგრძელება?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>ოპერაცია ჩაიშალა</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>საჭიროა სწორი პაროლი.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>„%1“ უკვე არსებობს. გსურთ მისი ჩანაცვლება?</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>დანიშნულების ადგილი შეიცვალა. მის შესამოწმებლად ხელახლა სცადეთ.</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>დანიშნულების ადგილის შემოწმება ვერ მოხერხდა. ხელახლა სცადეთ ან აირჩიეთ სხვა სახელი.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>ოპერაცია ჩაიშალა.

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>დოკუმენტის აღდგენის საქაღალდის შექმნა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%1 იხსნება საქაღალდიდან %2. დისკი არ პასუხობს.</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>ინახება საქაღალდეში %1. დისკი არ პასუხობს.</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>%1 იკითხება საქაღალდიდან %2. დისკი არ პასუხობს.</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>ხელახლა სცადეთ</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>დახურვა</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>ლოდინის შეწყვეტა</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>ამ ფაილში ჩაწერა მიმდინარეობს. სცადეთ ხელახლა ოპერაციის დასრულების შემდეგ.</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>დოკუმენტი ამოღებულია მეხსიერებიდან.</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>დოკუმენტი ჯერ კიდევ იტვირთება.</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>დოკუმენტის აღდგენის ასლის დაცვა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>ამ დოკუმენტის ჩატვირთვა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>იტვირთება</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>ლოდინი შეწყდა. დოკუმენტი დაბლოკილი რჩება, სანამ დისკი არ უპასუხებს.</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>ბეჭდვა %1 პრინტერზე. პრინტერი არ პასუხობს.</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1 დაზიანებულია ან არასრულია (%2). შეცვალეთ იგი ენის მონაცემების ახალი ასლით.</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>კომპონენტი %1 არ იწყება unichar ნომრით</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>კომპონენტი %1 აცხადებს %2 unichars-ს, მაგრამ ინახავს %3</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>%1 კომპონენტს აქვს ცარიელი unichar ჩანაწერი</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>კომპონენტი %1 ორჯერ ჩამოთვლის unichar &quot;%2&quot;.</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>ვერ წაიკითხავს %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ფაილი ძალიან პატარაა სათაურის შესანახად</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>სათაური შეკვეცილია</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>კომპონენტების დაუჯერებელი რაოდენობა %1 - ეს ალბათ არ არის Tesseract ენის მონაცემები</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>ოფსეტური ცხრილი საჭიროებს %1 ბაიტს, მაგრამ ფაილი არის მხოლოდ %2</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ოფსეტური ცხრილი შეკვეცილია</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>კომპონენტი %1 იწყება %2-დან, %3-ბაიტი ფაილის გარეთ</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>კომპონენტი %1 იწყება %2-დან, წინა კომპონენტამდე</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>%1 კომპონენტს აქვს არადადებითი სიგრძე %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>%1 კომპონენტის ძიება შეუძლებელია</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>კომპონენტი %1 შეკვეცილია</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>ჩინური (გამარტივებული)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>ჩინური (ტრადიციული)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>გერმანული ფრაქტური</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>მათემატიკა/განტოლების გამოვლენა</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>გვერდის ორიენტაციისა და დამწერლობის ამოცნობა</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>აფრიკაანსი</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ამჰარული</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>არაბული</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ასამური</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>აზერბაიჯანული</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბელორუსული</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბანგლა</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტიბეტური</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბოსნიელი</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბრეტონული</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბულგარული</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>კატალონიური</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სებუანო</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ჩეხური</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ჩეროკი</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>კორსიკული</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>უელსური</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>დანიური</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>გერმანული</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>დივეჰი</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ძონგხა</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბერძენი</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ინგლისური</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ესპერანტო</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ესტონური</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბასკური</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ფარერული</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სპარსული</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ფილიპინელი</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ფინური</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ფრანგული</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>დასავლეთფრიზიული</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>შოტლანდიური გალური</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ირლანდიელი</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>გალისიური</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ძველი ბერძნული</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>გუჯარათი</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ჰაიტური კრეოლური</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ებრაული</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ჰინდი</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ხორვატული</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>უნგრული</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სომხური</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ინუკტიტუტი</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ინდონეზიური</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ისლანდიური</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>იტალიური</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>იავური</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>იაპონური</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>კანადა</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ქართული</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ყაზახური</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ქმერული</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ყირგიზული</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>კორეული</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ლაოსი</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ლათინური</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ლატვიური</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ლიტვური</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ლუქსემბურგული</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მალაიალამური</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მარათჰი</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მაკედონელი</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მალტური</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მონღოლური</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მაორი</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>მალაიზია</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ბირმული</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ნეპალური</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ჰოლანდიური</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ოქსიტანური</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ოდია</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>პენჯაბური</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>პოლონური</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>პორტუგალიური</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>პუშტუ</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>კეჩუა</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>რუმინული</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>რუსული</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სანსკრიტი</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სინჰალური</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სლოვაკური</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სლოვენური</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სინდი</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ესპანური</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ალბანური</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სერბული</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სუნდური</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სუაჰილი</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>შვედური</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>სირიული</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტამილური</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>თათრული</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტელუგუ</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტაჯიკური</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტაილანდური</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტიგრინია</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ტონგანის</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>თურქული</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>უიღური</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>უკრაინული</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ურდუ</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>უზბეკური</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ვიეტნამური</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>იდიში</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>იორუბა</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>UI თემა</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>ბნელი</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>ღია</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>მიჰყევით სისტემას</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>მუქი ფანჯარა, ხელსაწყოების ზოლები და დიალოგები</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>მსუბუქი ფანჯარა, ხელსაწყოების ზოლები და დიალოგები</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>ოპერაციული სისტემით იცვლება სინათლესა და სიბნელეს შორის</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>განახლება</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>ამჟამად განახლებების შემოწმება ვერ მოხერხდა.

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>განახლების სერვერის პასუხის წაკითხვა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>განახლების ძიება</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>განახლებული ხარ.

Mervin PDF %1 არის უახლესი ვერსია.</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>განახლება მზადაა</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Mervin PDF %1 ჩამოტვირთულია.</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>განახლების დასაინსტალირებლად გადატვირთეთ Mervin ახლა, ან აირჩიეთ „მოგვიანებით“, რათა განახლება Mervin-ის შემდეგი გაშვებისას დაინსტალირდეს.</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>მოგვიანებით</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>ახლა</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>განახლება ხელმისაწვდომია</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 ხელმისაწვდომია.</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>თქვენ გაქვთ %1.</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>გახსენით ჩამოტვირთვის გვერდი</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>განახლების შენახვა ვერ მოხერხდა.

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Mervin PDF %1 ჩამოტვირთვა…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>გაუქმება</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>განახლების ჩამოტვირთვა ვერ მოხერხდა.

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>ჩამოტვირთული განახლება ვერ მოხერხდა მისი მთლიანობის შემოწმება და გაუქმდა.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>განახლების შენახვა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>განახლების დასასრულებლად Mervin-ის დახურვა ვერ მოხერხდა.

დახურეთ პარამეტრები და სხვა დიალოგები და დაელოდეთ მიმდინარე ოპერაციების დასრულებას. შემდეგ ხელახლა აირჩიეთ „განახლების ძიება“.</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>ინსტალერის გაშვება ვერ მოხერხდა. ის შენახულია შემდეგ მისამართზე:

%1

გაუშვით განახლების დასასრულებლად.</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>განახლების დაყენება ვერ მოხერხდა. %1

ახალი AppImage შენახულია:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Mervin PDF %1 ინსტალაცია…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>განახლების დაყენება ვერ მოხერხდა.

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>ეს ასლი არ მუშაობს როგორც AppImage.</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>%1-ზე ჩაწერა ვერ მოხერხდა.</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>%1-ის ჩანაცვლება ვერ მოხერხდა.</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>მნიშვნელობის კოპირება</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>გაზომვის წაშლა</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>დახაზეთ ხაზი ცნობილი სიგრძის გასწვრივ…</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>ნახატის მასშტაბი არ არის - დაკალიბრება (ქაღალდი · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>ნახაზის მასშტაბი %1 · %2 · დაკალიბრებული</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>მასშტაბი %1 · %2 · ხელით</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>მასშტაბი %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Mervin-ის ჩვენება</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Mervin-იდან გასვლა</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>დოკუმენტი ჩატვირთული რჩება</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>არასწორი გაზომვის მეტამონაცემები.</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>მხარდაუჭერელი გაზომვის მეტამონაცემები.</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>გაზომვები შესანახად ზედმეტად დიდია.</translation>
    </message>
</context>
</TS>
