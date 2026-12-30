<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="el" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>Εισαγάγετε τον κωδικό πρόσβασης του εγγράφου:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>%n αρχείο στον φάκελο %1 υπάρχει ήδη. Να αντικατασταθεί;</numerusform>
            <numerusform>%n αρχεία στον φάκελο %1 υπάρχουν ήδη. Να αντικατασταθούν;</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>Το «%1» άλλαξε μετά τον έλεγχο, οπότε η διαίρεση σταμάτησε χωρίς να το αντικαταστήσει.</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Η λειτουργία απέτυχε</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Απαιτείται κωδικός πρόσβασης.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>Η επέμβαση απέτυχε.

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>Σελίδες (π.χ. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>Έγινε</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>Αποθηκεύτηκε σε:
%1

Να το ανοίξω τώρα;</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;Περιστροφή σελίδων</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;Διαγραφή Σελίδων</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;Εξαγωγή σελίδων</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>Αποθηκεύστε κάθε σελίδα ως ξεχωριστό αρχείο</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;Συγχώνευση αρχείων PDF</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;Ασφάλεια</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>Αποθήκευση ως αντίγραφο</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>έγγραφα PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>Οι σελίδες που στάλθηκαν στον εκτυπωτή μπορεί να έχουν ήδη εκτυπωθεί.</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>Δεν ήταν δυνατή η ολοκλήρωση της εργασίας εκτύπωσης.</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>Ο διακομιστής εκτύπωσης δεν αποδέχτηκε την εργασία εκτύπωσης.</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>Επιλέξτε διαφορετικό όνομα αρχείου - χρησιμοποιήστε την Αποθήκευση επεξεργασιών για να επιστρέψετε στο πρωτότυπο.</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>Ο προορισμός είναι ανοιχτός σε μια καρτέλα.</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>Δεν ήταν δυνατή η αποθήκευση:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>Απαιτείται κωδικός πρόσβασης</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>Εισαγάγετε τον κωδικό πρόσβασης για το %1.</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>Αποθήκευση</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>Κλείστε την άλλη προβολή αυτού του αρχείου πριν από την αποθήκευση ή αποθηκεύστε ένα αντίγραφο.</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>Το αρχείο άλλαξε</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Το %1 άλλαξε στο δίσκο από τότε που άνοιξε. Να το αντικαταστήσετε με το επεξεργασμένο σας αντίγραφο;</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
Το επεξεργασμένο έγγραφο διατηρείται στο %2.
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>Χωρίς αποθήκευση</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>Αποθηκεύτηκε %n αρχείο στο:
%1</numerusform>
            <numerusform>Αποθηκεύτηκαν %n αρχεία στο:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>Το αρχείο αποθηκεύτηκε, αλλά δεν ήταν δυνατό να ανοίξει ξανά. Το επεξεργασμένο αντίγραφο παραμένει ανοιχτό.</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>Αποθηκεύτηκε %1</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>Μη αποθηκευμένες αλλαγές</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>Αποθήκευση αλλαγών στο %1;</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>Εξαγωγή με Μετρήσεις</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>Δεν υπάρχουν μετρήσεις για εξαγωγή. Προσθέστε πρώτα μετρήσεις.</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>Εξαγωγή</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>Δεν ήταν δυνατή η εξαγωγή:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>Το αρχείο αποθηκεύτηκε, αλλά δεν ήταν δυνατό να ανοίξει ξανά.</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>Περιστροφή σελίδων</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° δεξιόστροφα</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° αριστερόστροφα</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>Περιστροφή:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>Αποθήκευση περιστρεφόμενου αντιγράφου</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>Επιλέξτε Φάκελος εξόδου</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>Διαίρεση σελίδων</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>Εκτύπωση</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>Δεν ήταν δυνατή η προετοιμασία του εγγράφου:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>Δεν ήταν δυνατή η έναρξη της εργασίας εκτύπωσης.</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>Δεν ήταν δυνατή η έναρξη της επόμενης εκτυπωμένης σελίδας.</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>Δεν ήταν δυνατή η απόδοση της σελίδας %1.</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>Πρόσφατα</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>Διπλότυπο σε νέο παράθυρο</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>Μετακίνηση σε νέο παράθυρο</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>Κλείστε όλες τις καρτέλες</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>Άνοιγμα</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>Άνοιγμα σε Νέο Παράθυρο</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Αποθήκευση αλλαγών</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>Αποθηκεύστε μετρήσεις, σχολιασμούς και συμπληρωμένα πεδία φόρμας σε αυτό το αρχείο</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>Αποθήκευση ως αντίγραφο…</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>Αποθηκεύστε το έγγραφο με τις επεξεργασίες του σε ένα νέο αρχείο</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>Εξαγωγή με μετρήσεις…</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>Εξαγάγετε ένα αντίγραφο με τις μετρήσεις εγγεγραμμένες ως μη επεξεργάσιμα σημάδια</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;Νέο παράθυρο</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;Νέα καρτέλα</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;Κλείσιμο καρτέλας</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;Ανοίξτε ξανά την κλειστή καρτέλα</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>Επόμενη καρτέλα</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>Προηγούμενη καρτέλα</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>Προηγούμενο</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>Επόμενο</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;Βρείτε</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;Εύρεση επόμενου</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;Εύρεση Προηγούμενου</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>Βρείτε</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>Εύρεση (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;Αντιγραφή</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;Επιλέξτε Όλα</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;Επιλογή OCR</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>Επιλογή OCR: σύρετε μια περιοχή για να αναγνωρίσετε το κείμενό της</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;Μέτρηση</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Μέτρηση</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;Συμπληρώστε φόρμες</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;Σχόλιο</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>Σχόλιο: επισήμανση κειμένου και προσθήκη σχολίων με αυτοκόλλητες σημειώσεις</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>Μεγέθυνση</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>Σμίκρυνση</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>Προσαρμογή σελίδας / πλάτους</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>Περιστροφή αριστερά</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>Περιστροφή Δεξιά</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;Συνεχής κύλιση</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;Κύλιση μιας σελίδας</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;Διάδοση σε δύο σελίδες</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;Πλήρης οθόνη</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;Πάντα στην κορυφή</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;Ρυθμίσεις</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;Εκτύπωση</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>Κύρια</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>Μενού</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>Αποθηκεύστε επεξεργασίες, αποθηκεύστε ένα αντίγραφο ή εξάγετε με μετρήσεις</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>Έγγραφο</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>Περιστροφή, διαγραφή, εξαγωγή, διαίρεση ή συγχώνευση σελίδων. ασφάλεια εγγράφων</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Το Mervin δεν μπορεί να διαβάσει τις μετρήσεις αυτού του αρχείου. Η μέτρηση είναι απενεργοποιημένη ώστε να μείνουν αμετάβλητες.</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Προσαρμογή σελίδας</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Προσαρμογή πλάτους</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>Προβολή</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>Κύλιση</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>Πάνελ</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Μετάβαση στο παραδοσιακό θέμα του εγγράφου</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>Μετάβαση στο θέμα εγγράφου Άνεση (σκούρο)</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>Απαιτείται κωδικός πρόσβασης</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>Άνοιγμα από τη διεύθυνση URL</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>Δεν ήταν δυνατή η δημιουργία του φακέλου λήψης.</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>Λήψη %1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ακύρωση</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>Η καρτέλα έκλεισε. Το αρχείο διαγράφηκε.</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>Καμία καρτέλα που έκλεισε πρόσφατα για να ανοίξει ξανά</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1 - Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>Αποθήκευση σελίδας ως</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>Πίνακας περιεχομένων</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>Μικρογραφίες</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>Σχόλια</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>Επιλογή OCR</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>Δεν έχουν εγκατασταθεί δεδομένα γλώσσας OCR.

Ανοίξτε τη διαχείριση γλώσσας για να προσθέσετε μια γλώσσα (π.χ. Αγγλικά);</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>Αναγνωρίζοντας…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[Αποτυχία OCR: %1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>Το %1 παραμένει φορτωμένο. %2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1 (χαρτί)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Εισαγάγετε σελίδες όπως 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>Το &quot;%1&quot; δεν είναι έγκυρος αριθμός σελίδας.</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>Η σελίδα %1 είναι εκτός εύρους (1-%2).</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>Το &quot;%1&quot; δεν είναι έγκυρο εύρος σελίδων.</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>Το εύρος &quot;%1&quot; είναι εκτός εύρους (1-%2).</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>Το εύρος &quot;%1&quot; είναι προς τα πίσω - γράψτε το ως χαμηλό-υψηλό.</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>Όλα</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>Εκτύπωση</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>Εκτυπωτής</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>Δεν υπάρχουν διαθέσιμοι εκτυπωτές</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>Όνομα:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>Μέγεθος χαρτιού:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>Αντ&apos; αυτού, εκτυπώστε σε αρχείο PDF</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>Προσανατολισμός</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>Κατακόρυφος</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>Οριζόντιος</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>Σελίδες</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>Όλες οι σελίδες (σελίδα 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>Όλες οι σελίδες (σελίδα 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>Τρέχουσα σελίδα (σελίδα %1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>Σελίδες από</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>έως</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>π.χ. 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>Διάταξη σελίδας</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>Μία ανά φύλλο</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>Επανάληψη σελίδας</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>Γραμμές</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>Στήλες</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>Όπως εμφανίζεται</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>Προσανατολισμός σελίδας:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>Επιλογές</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>Αντίγραφα ολόκληρης της εργασίας εκτύπωσης.</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>Αντίγραφα:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>Χρώμα</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>Κλίμακα του γκρι</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>Μαύρο και άσπρο</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>Χρώμα:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>Πρόχειρο (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>Κανονικό (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>Υψηλό (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>Ποιότητα:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>Προσαρμογή στη σελίδα</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>Πραγματικό μέγεθος</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>Προσαρμοσμένες ρυθμίσεις</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>Προσαρμοσμένες ρυθμίσεις</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>Κλίμακα:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>Κέντρο</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>Στο κέντρο κάθετα</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>Οριζόντια στο κέντρο</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>Επάνω αριστερά</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>Ευθυγράμμιση:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>Εκτύπωση και στις δύο πλευρές</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>Διπλής όψης:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>Προεπισκόπηση</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>Προηγούμενη σελίδα προεπισκόπησης</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>Επόμενη σελίδα προεπισκόπησης</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>Ο εκτυπωτής %1 δεν είναι πλέον διαθέσιμος.</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>Αντίγραφα ανά φύλλο: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>Προσαρμογή στο κελί</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>Οι διακεκομμένες γραμμές οδηγών δεν εκτυπώνονται</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>Η διακεκομμένη γραμμή δείχνει την εκτυπώσιμη περιοχή</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>Εκτύπωση με χρήση διαλόγου συστήματος…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ακύρωση</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>Αναμονή για τις ρυθμίσεις του %1 από τον διακομιστή εκτύπωσης.</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>Αυτό το έγγραφο δεν έχει σελίδες προς εκτύπωση.</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>Επιλέξτε έναν εκτυπωτή ή εκτυπώστε σε αρχείο PDF.</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>Επιλέξτε μέγεθος χαρτιού.</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>Φόρτωση…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>Αυτός ο εκτυπωτής δεν υποστηρίζει το επιλεγμένο μέγεθος χαρτιού.</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>Δεν ήταν δυνατή η εφαρμογή των ρυθμίσεων του εκτυπωτή.</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>Το επιλεγμένο μέγεθος χαρτιού δεν μπορεί να χρησιμοποιήσει αυτά τα περιθώρια του εκτυπωτή.</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>Δεν ήταν δυνατός ο έλεγχος της λίστας εκτυπωτών.</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>Δεν επιλέχθηκαν σελίδες</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>Σελίδα %1 από %2</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>Επιλέχτηκε η σελίδα %1 · %2 από %3</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>έγγραφο</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>Εκτύπωση σε αρχείο</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>αρχεία PDF (*.pdf)</translation>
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
        <translation>Πάνω</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>Κάτω</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>Άνοιγμα</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>Αποθήκευση αλλαγών</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>Νέο παράθυρο</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>Νέα καρτέλα</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>Κλείσιμο καρτέλας</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>Ανοίξτε ξανά την κλειστή καρτέλα</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>Εναλλαγή καρτελών</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>Βρείτε</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>Εύρεση επόμενου / προηγούμενου</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>Προηγούμενη / επόμενη σελίδα</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>Μεγέθυνση / σμίκρυνση</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>Προσαρμογή σελίδας / πλάτους</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>Εναλλαγή προσαρμογής σελίδας / πλάτους</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>Περιστροφή αριστερά / δεξιά</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>Αντιγραφή / Επιλογή όλων</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>Σχόλιο</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>Επιλογή OCR</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>Μέτρηση</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>Συμπληρώστε φόρμες</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>Εκτύπωση</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>Πλήρης οθόνη</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>Ρυθμίσεις</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>Γενικά</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>Εμφάνιση</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>Προβολή</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>Σχολιασμοί</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>OCR</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>Μέτρηση</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>Έντυπα</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>Συντομεύσεις πληκτρολογίου</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>Ενημέρωση</translation>
    </message>
    <message>
        <source>About</source>
        <translation>Σχετικά</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>Γλώσσα</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Γλώσσα εμφάνισης:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Ο Mervin θα επανεκκινήσει.</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>Άνοιγμα αρχείων</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>Νέα καρτέλα στο τρέχον παράθυρο</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>Νέο παράθυρο</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>Όταν ανοίγετε ένα PDF:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>Ανοίξτε ξανά τις καρτέλες μου όταν ξεκινήσει ο Mervin</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>Μνήμη και δίσκος</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>Ξεφόρτωση ανενεργών εγγράφων από τη μνήμη μετά από (λεπτά)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>Ποτέ</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>Κλείσιμο στην περιοχή ειδοποιήσεων</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>Το Mervin συνεχίζει να λειτουργεί όταν κλείνετε το παράθυρο. Για έξοδο επιλέξτε Έξοδος από Mervin από το μενού της περιοχής ειδοποιήσεων.</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>Πρόσφατα αρχεία</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>Εμφανίζονται πρόσφατα αρχεία:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>Τηρείται πρόσφατο ιστορικό:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>Ονόματα</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>Περιεχόμενα</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>Όλα (ονόματα, μετά περιεχόμενο)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>Προεπιλεγμένη αναζήτηση:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>Διατηρήστε τα αφαιρεμένα αρχεία στη λίστα</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>Αυτόματη ενημέρωση κατά την εκκίνηση (κάθε 30 ημέρες)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>Αυτό το αντίγραφο δεν μπορεί να ενημερωθεί από μόνο του. Το κουμπί «Έλεγχος για ενημέρωση» δείχνει από πού μπορείτε να κατεβάσετε μια νέα έκδοση.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Έλεγχος για ενημέρωση</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>Ενοποίηση συστήματος</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>Ορισμός ως προεπιλεγμένη εφαρμογή PDF</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>Απενεργοποιήθηκε κατά την εκτέλεση με --profile</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Ο Mervin δεν μπόρεσε να οριστεί αυτόματα ως το προεπιλεγμένο πρόγραμμα προβολής PDF.

Ανοίξτε τις Ρυθμίσεις του συστήματός σας → Προεπιλεγμένες εφαρμογές (ή κάντε δεξί κλικ σε ένα PDF → Άνοιγμα με) και επιλέξτε Mervin PDF για αρχεία PDF.</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Το Microsoft Store διαχειρίζεται τις ενημερώσεις αυτής της εφαρμογής.</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>Άνοιγμα του Microsoft Store</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>Εφαρμογή</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>Τρέχουσα έκδοση: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>Επιλέξτε χρώμα έμφασης</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>Επαναφορά</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>Χρώμα έμφασης:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>Χρησιμοποιήστε το χρώμα προφοράς συστήματος</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>Έγγραφο</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>Η άνεση σκουραίνει τη σελίδα και διατηρεί τις φωτογραφίες ευανάγνωστες.</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>Προσαρμογή πλάτους</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>Προσαρμογή σελίδας</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>Προεπιλεγμένο ζουμ:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>Συνεχής κύλιση</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>Μονοσελίδα</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>Προεπιλεγμένη κύλιση:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>Εμφάνιση σελίδων ως εξάπλωση δύο σελίδων</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>Προεπιλεγμένο χρώμα επισήμανσης:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>Το χρώμα εφαρμόζεται σε νέες επισημάνσεις και σχόλια</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>Όνομα συγγραφέα:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>Προεπιλεγμένη γλώσσα:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>Εγκατεστημένες γλώσσες</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>Προσθήκη γλωσσών...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>Άνοιγμα φακέλου</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>Προσκόλληση σε κορυφές &amp;&amp; ακμές</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>Προσαρμόστε τα τελικά σημεία στις γραμμές του σχεδίου για ακριβείς επιλογές στη γεωμετρία CAD</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>Απόσταση</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>Μήκος πολυγραμμής</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>Εμβαδόν</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>Γωνία</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>Προεπιλεγμένος τύπος:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>Προεπιλεγμένη μονάδα:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>Δεκαδικά μέρη:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>Πλάτος γραμμής:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>Ανοίξτε έγγραφα με φόρμες στη λειτουργία Συμπλήρωσης φορμών</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>Αυτόματη είσοδος στη λειτουργία Συμπλήρωσης φορμών όταν ένα PDF έχει πεδία με δυνατότητα συμπλήρωσης</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>Επισημάνετε τα πεδία φόρμας με δυνατότητα συμπλήρωσης</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>Χρωματίστε τα πεδία φόρμας με δυνατότητα συμπλήρωσης ενώ είναι ενεργό το εργαλείο Συμπλήρωσης φορμών</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>Έκδοση %1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Το Mervin PDF είναι ελεύθερο λογισμικό με άδεια GNU AGPL v3, χωρίς εγγύηση.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Στοιχεία ανοιχτού κώδικα&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (δυναμικά συνδεδεμένο, οι βιβλιοθήκες μπορούν να αντικατασταθούν).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 ή εμπορικό. Απόδοση, κείμενο, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Ασφάλεια και λειτουργίες σελίδας.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0 και &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Επιλογή OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Αρχείο διαμόρφωσης.&lt;/li&gt;&lt;li&gt;Πακέτο από MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Βλ &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; για πλήρη κείμενα άδειας.&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>Εισαγάγετε 1 έως %1 ολόκληρα λεπτά ή επιλέξτε Ποτέ.</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>Διατήρηση των εγγράφων στη μνήμη, ακόμα και στην περιοχή ειδοποιήσεων.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>Δεν ήταν δυνατή η αποθήκευση των ρυθμίσεων.

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>Δεν ελέγχθηκε ποτέ</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>Τελευταίος έλεγχος %1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>Κανένα</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>Το OCR χρειάζεται τουλάχιστον μία γλώσσα</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>Αφαίρεση %1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Δεν έχουν εγκατασταθεί γλώσσες OCR</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Κατάργηση γλώσσας OCR</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>Κατάργηση %1; Μπορείτε να το κατεβάσετε ξανά με την προσθήκη γλωσσών.</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>Δεν ήταν δυνατή η αφαίρεση του %1 από το φάκελο της γλώσσας OCR.</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Αγγλικά</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>αραβικά</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Αζερμπαϊτζάν</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Λευκορωσική</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>βουλγαρική</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Βόσνιος</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>καταλανικά</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Μαυροβούνιο</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Τσέχικα</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Δανέζικα</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Γερμανός</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Έλληνας</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ισπανικά</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Εσθονικά</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>φινλανδικά</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Γαλλικά</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ιρλανδός</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Χίντι</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>κροατικά</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ουγγρικός</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Αρμένιος</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ινδονησιακά</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ισλανδικά</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ιταλική</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ιαπωνικά</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Γεωργιανή</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Καζακστάν</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>κορεάτικα</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Λουξεμβουργιανό</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Λιθουανικά</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>λετονική</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Μακεδονική</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Μαλτέζος</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Νορβηγικό Μποκμάλ</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ολλανδικά</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Νορβηγική Νυνόρσκ</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Πολωνικά</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Πορτογαλικά, Βραζιλία</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Πορτογαλικά, Πορτογαλία</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Romansh</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ρουμάνικα</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ρωσική</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Σλοβάκος</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Σλοβενική</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Αλβανός</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Σερβικά</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Σουηδική</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ταϊλανδός</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Τουρκικά</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Ουκρανός</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Βιετναμέζικο</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Κινέζικα, Απλοποιημένα</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>Κινέζικα, παραδοσιακά</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>Σχόλιο</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>Κλείσιμο εργαλείου σχολίων</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>Επιλέξτε</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>Δείκτης: επιλέξτε και αντιγράψτε κείμενο (χωρίς σχολιασμό)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>Κάντε κλικ στη σελίδα για να στείλετε ένα σχόλιο με αυτοκόλλητη σημείωση</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Επισήμανση</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>Επισημάνετε το επιλεγμένο κείμενο</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Υπογράμμιση</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>Υπογραμμίστε το επιλεγμένο κείμενο</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>Διαγραφή με γραμμή</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>Διαγράμμιση του επιλεγμένου κειμένου</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>Κλείσιμο</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>Προσθέστε ένα σχόλιο…</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>Διαγραφή σχολιασμού</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>Σχολιασμός</translation>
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
        <translation>Βαθμονόμηση</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>Εισαγάγετε το πραγματικό μήκος της γραμμής που σχεδιάσατε για να ορίσετε την κλίμακα σχεδίασης.</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>Γνωστό μήκος:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>Ορισμός κλίμακας</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>Ρυθμίστε την κλίμακα σχεδίασης πληκτρολογώντας μια αναλογία κλίμακας.</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>Κλίμακα 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>Επισήμανση</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>Υπογράμμιση</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>Διαγραφή με γραμμή</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>Σημείωση</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>Σχολιασμός</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>Δεν υπάρχουν ακόμη σχολιασμοί.

Χρησιμοποιήστε το εργαλείο επισήμανσης ή σχολίου για να προσθέσετε μερικά.</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>σ.%1 %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>σ.%1 %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>Δεν ήταν δυνατή η εγγραφή του PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>Δεν ήταν δυνατή η δημιουργία ενός προσωρινού εγγράφου.</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>Θέμα εγγράφου</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>Παραδοσιακό</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>Άνεση</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>Αντεστραμμένο</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>Λευκό χαρτί, σκούρο κείμενο και εικόνες στα αρχικά τους χρώματα</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>Σκούρο γκρι χαρτί, ανοιχτό κείμενο και ευανάγνωστες φωτογραφίες</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>Μαύρο χαρτί, ανοιχτόχρωμο κείμενο και ανεστραμμένα χρώματα εικόνας</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>Ακολουθήστε το θέμα διεπαφής χρήστη</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>Εξαγωγή με Μετρήσεις</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>Αυτό το έγγραφο περιέχει μετρήσεις PDF Mervin.
Όταν εξάγετε ένα αντίγραφο, οι μετρήσεις προστίθενται στο PDF.
Αυτές οι εξαγόμενες μετρήσεις δεν είναι επεξεργάσιμες.
Το εξαγόμενο αρχείο είναι ορατό σε οποιοδήποτε πρόγραμμα προβολής PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>Διαγραφή σελίδων από το %1</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>Εξαγωγή σελίδων</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>Σελίδες</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;Προσθήκη εύρους</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;Μετακίνηση προς τα επάνω</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;Μετακίνηση προς τα κάτω</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;Αφαίρεση</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>Διαγραφή σελίδας</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>Διατήρηση σελίδας</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>Αφαίρεση</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;Κωδικός πρόσβασης:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>Αυτό το PDF είναι κρυπτογραφημένο</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;Αποθήκευση ως:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;Περιήγηση…</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;Ανοίξτε όταν τελειώσετε</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>Διαγραφή σελίδων</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>Εξαγωγή</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>π.χ. 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>Μία σελίδα ή εύρος, όπως 5 ή 5-7.</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>Εμφάνιση σελίδων %1</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>από %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 Οι μη αποθηκευμένες αλλαγές δεν περιλαμβάνονται.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>Αυτό το PDF δεν μπορεί να διαβαστεί για διαγραφή σελίδων.</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>Αυτό το PDF δεν μπορεί να διαβαστεί για εξαγωγή.</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>Εισαγάγετε τον κωδικό πρόσβασης για αυτό το PDF.</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>Αυτός ο κωδικός πρόσβασης δεν είναι σωστός.</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>Αποθήκευση επεξεργασμένου αντιγράφου</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>Αποθήκευση σελίδων που έχουν εξαχθεί</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>έγγραφα PDF (*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>Ο αριθμός των σελίδων άλλαξε. Ελέγξτε τα εύρη και δοκιμάστε ξανά.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>Το &quot;%1&quot; υπάρχει ήδη. Αντικατάσταση;</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>Δεν ήταν δυνατή η εγγραφή του &quot;%1&quot;. Εάν κάποιο άλλο πρόγραμμα το έχει ανοιχτό, κλείστε το και πατήστε ξανά «Διαγραφή σελίδων» ή επιλέξτε άλλο όνομα.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>Δεν ήταν δυνατή η εγγραφή του &quot;%1&quot;. Εάν κάποιο άλλο πρόγραμμα το έχει ανοιχτό, κλείστε το και πατήστε ξανά Εξαγωγή ή επιλέξτε άλλο όνομα.</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>Εισαγάγετε μια σελίδα ή ένα εύρος, όπως 5-7.</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>Αποτέλεσμα: 1 σελίδα.</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>Προσθέστε μια σειρά σελίδων για εξαγωγή.</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>Σειρά %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>Σελίδα %1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>Η σελίδα %1 γίνεται σελίδα %2 του αποσπάσματος.</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>Αποτέλεσμα: %n σελίδα, με τη σειρά που φαίνεται.</numerusform>
            <numerusform>Αποτέλεσμα: %n σελίδες, με τη σειρά που φαίνεται.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>Αποτέλεσμα: απομένει %n από τις %1 σελίδες (%2).</numerusform>
            <numerusform>Αποτέλεσμα: απομένουν %n από τις %1 σελίδες (%2).</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>Κάντε κλικ στις σελίδες προς διαγραφή ή προσθέστε ένα εύρος.</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>Η σελίδα %1 θα διαγραφεί. Κάντε κλικ για να τη διατηρήσετε.</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>Κάντε κλικ για να διαγράψετε τη σελίδα %1.</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>Σελίδες %1 (%n σελίδα). Κάντε κλικ για να τα εμφανίσετε.</numerusform>
            <numerusform>Σελίδες %1 (%n σελίδες). Κάντε κλικ για να τα εμφανίσετε.</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>Επιλέξτε πού θα αποθηκεύσετε το επεξεργασμένο αντίγραφο.</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>Επιλέξτε πού θα αποθηκεύσετε τις εξαγόμενες σελίδες.</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>Αυτός είναι ένας φάκελος. Προσθέστε ένα όνομα αρχείου.</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>Αυτός ο φάκελος δεν υπάρχει.</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>Το επεξεργασμένο αντίγραφο δεν μπορεί να αντικαταστήσει το έγγραφο από το οποίο προέρχεται.</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>Το απόσπασμα δεν μπορεί να αντικαταστήσει το έγγραφο από το οποίο προέρχεται.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Αυτό το αρχείο είναι ανοιχτό σε μια καρτέλα. Επιλέξτε άλλο όνομα.</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>Διαγράφηκε %n σελίδα σε αντίγραφο που αποθηκεύτηκε ως %1</numerusform>
            <numerusform>Διαγράφηκαν %n σελίδες σε αντίγραφο που αποθηκεύτηκε ως %1</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>Η σελίδα %1 εξήχθη στο %2</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>Έγινε εξαγωγή %n σελίδας στο %1</numerusform>
            <numerusform>Έγινε εξαγωγή %n σελίδων στο %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>Αφαίρεση</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>Αντιγραφή αρχείου</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>Άνοιγμα φακέλου</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>Αντιγραφή διαδρομής αρχείου</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>Αντιγραφή διαδρομής φακέλου</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Δεν ήταν δυνατή η αντιγραφή του &quot;%1&quot;: το αρχείο δεν υπάρχει πλέον.</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>Εύρεση στο έγγραφο</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>Προηγούμενο ταίριασμα (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>Επόμενο ταίριασμα (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>Διάκριση πεζών-κεφαλαίων</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>Ολόκληρη λέξη</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>Κλείσιμο (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>Κανένα αποτέλεσμα</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 από %2</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>Καλώς ορίσατε στο Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>Γλώσσα εμφάνισης:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>Γλώσσα εμφάνισης</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>Λήψη OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>Ορίστε το Mervin PDF ως προεπιλεγμένο πρόγραμμα προβολής PDF</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>Ανοίγουν οι Ρυθμίσεις των Windows για να μπορείτε να επιβεβαιώσετε.</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>Συνέχεια</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Ο Mervin δεν μπόρεσε να οριστεί αυτόματα ως το προεπιλεγμένο πρόγραμμα προβολής PDF.

Ανοίξτε τις Ρυθμίσεις του συστήματός σας → Προεπιλεγμένες εφαρμογές (ή κάντε δεξί κλικ σε ένα PDF → Άνοιγμα με) και επιλέξτε Mervin PDF για αρχεία PDF.</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>Αναζήτηση γλωσσών</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>Γλώσσες</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>Διαχείριση γλωσσών OCR</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>Προεπιλεγμένη γλώσσα</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>Προεπιλεγμένη γλώσσα OCR</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>Διαθέσιμα - καλύτερα μοντέλα</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>Αναζήτηση γλωσσών ή κωδικών</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>Αναζήτηση διαθέσιμων γλωσσών OCR</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>Φόρτωση μοντέλων γλώσσας καλύτερης ποιότητας...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>Ο κατάλογος γλωσσών δεν είναι διαθέσιμος</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Ελέγξτε τη σύνδεσή σας και, στη συνέχεια, ανοίξτε ξανά αυτό το παράθυρο διαλόγου. %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>Ο κατάλογος γλώσσας επέστρεψε μια μη έγκυρη απάντηση.</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>Εργασία...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>%n διαθέσιμο μοντέλο καλύτερης ποιότητας</numerusform>
            <numerusform>%n διαθέσιμα μοντέλα καλύτερης ποιότητας</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>Αφαίρεση</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>Δεν έχουν εγκατασταθεί γλώσσες OCR</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>Εγκατεστημένο (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>%1 σύνολο</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>Προσθήκη</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>Δεν υπάρχουν αντίστοιχες γλώσσες</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>Λήψη γλώσσας OCR</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>Δεν ήταν δυνατή η λήψη του %1.

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Δεν ήταν δυνατή η αποθήκευση του %1 στο φάκελο γλώσσας OCR.</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>Το μοντέλο που λήφθηκε δεν είναι έγκυρο και καταργήθηκε.

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>Κατάργηση γλώσσας OCR</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>Δεν ήταν δυνατή η αφαίρεση του %1 από το φάκελο της γλώσσας OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>Μέτρηση</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>Κλείστε το εργαλείο μέτρησης</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>Μέτρηση - κάντε κλικ στη σελίδα για να τοποθετήσετε πόντους. απενεργοποιήστε για να επιλέξετε κείμενο</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>Απόσταση</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>Μετρήστε μια ευθεία απόσταση</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>Μήκος πολυγραμμής</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>Μετρήστε ένα μήκος πολλών τμημάτων</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>Εμβαδόν</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>Μετρήστε εμβαδόν πολυγώνου και περίμετρο</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>Γωνία</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>Μετρήστε μια γωνία (τρία σημεία)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>Κλίμακα -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>Μονάδα</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>Δεκαδικά</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>Λιγότερα δεκαδικά</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>Περισσότερα δεκαδικά</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>Πλάτος γραμμής</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>Βαθμονόμηση</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>Ρυθμίστε την κλίμακα σχεδιάζοντας μια γραμμή γνωστού μήκους</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>Ορισμός κλίμακας</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>Ρυθμίστε την κλίμακα χειροκίνητα πληκτρολογώντας μια αναλογία (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>Επαναφορά κλίμακας</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>Κατάργηση χειροκίνητης βαθμονόμησης και επαναφορά της κλίμακας του PDF</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>Μετρήσεις</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>Διαγράψτε όλες τις μετρήσεις</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>Αντιγραφή τιμής</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Διαγραφή μέτρησης</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>Αφαιρέστε αυτή τη μέτρηση</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>Συγχώνευση αρχείων PDF</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>Τα αρχεία συγχωνεύονται από πάνω προς τα κάτω, με τη σειρά που φαίνεται.</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>Αρχείο</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>Σελίδες, με τη σειρά</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>Προσθήκη αρχείων…</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>Μετακίνηση προς τα επάνω</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>Μετακίνηση προς τα κάτω</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>Διπλότυπο</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>Αφαίρεση</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>Το συγχωνευμένο αρχείο δεν θα είναι κρυπτογραφημένο.</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>Αποθήκευση ως:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>Επιλέξτε πού θα γράψετε το συγχωνευμένο PDF</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>Περιήγηση…</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>Συγχώνευση</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>Ο προορισμός άλλαξε. Πατήστε ξανά «Συγχώνευση» για να τον ελέγξετε.</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>Δεν ήταν δυνατός ο έλεγχος του προορισμού. Πατήστε «Συγχώνευση» για νέα προσπάθεια ή επιλέξτε άλλο όνομα.</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>Το αρχείο δεν περιέχει σελίδες.</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>Αυτό το PDF είναι κρυπτογραφημένο. Ανοίξτε το στο Mervin και χρησιμοποιήστε Έγγραφο &gt; Ασφάλεια για να αποθηκεύσετε ένα ξεκλείδωτο αντίγραφο. Έπειτα προσθέστε εκείνο το αντίγραφο.</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>Προσθήκη αρχείων PDF στη συγχώνευση</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>έγγραφα PDF (*.pdf)</translation>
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
            <numerusform>Δεν είναι δυνατή η συγχώνευση αυτών των αρχείων:

%1</numerusform>
            <numerusform>Δεν είναι δυνατή η συγχώνευση αυτών των αρχείων:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>Αποθήκευση συγχωνευμένου PDF</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>π.χ. 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>Πληκτρολογήστε μια περιοχή σελίδων στη στήλη Σελίδες, για παράδειγμα 1-3, 5, 8-10 - ή %1. Οι σελίδες λαμβάνονται με τη σειρά που τις πληκτρολογείτε.</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>Επιλέξτε πού θα αποθηκεύσετε το συγχωνευμένο PDF.</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>Αυτό το αρχείο είναι ανοιχτό σε μια καρτέλα. Επιλέξτε άλλο όνομα.</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>Το συγχωνευμένο αρχείο δεν μπορεί να αντικαταστήσει ένα από τα αρχεία που συγχωνεύονται. Επιλέξτε διαφορετικό όνομα.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>Το &quot;%1&quot; υπάρχει ήδη. Αντικατάσταση;</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>Η συγχώνευση απέτυχε στο &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>Δεν ήταν δυνατή η εγγραφή του &quot;%1&quot;. Εάν κάποιο άλλο πρόγραμμα το έχει ανοιχτό, κλείστε το και πατήστε ξανά Συγχώνευση ή επιλέξτε άλλο όνομα.</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>Συνεχίζεται η ανάγνωση του &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Το &quot;%1&quot; είναι κρυπτογραφημένο και δεν μπορεί να συγχωνευθεί.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Δεν ήταν δυνατή η ανάγνωση του &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>Το &quot;%1&quot; δεν έχει σελίδες.</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>Εισαγάγετε σελίδες όπως 1-3, 5, 8-10.</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>Ανάγνωση…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>Κλειδωμένο</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>Αδιάβαστο</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 από %2</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>Προσθέστε αρχεία PDF για συγχώνευση.</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>Αυτή η συγχώνευση δεν μπορεί να εκτελεστεί ακόμα.</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n αρχείο</numerusform>
            <numerusform>%n αρχεία</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>Αποτέλεσμα: %n σελίδα από το %1, με τη σειρά που φαίνεται.</numerusform>
            <numerusform>Αποτέλεσμα: %n σελίδες από το %1, με τη σειρά που φαίνεται.</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>Σειρά %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>Επιλογή OCR</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>Γλώσσα</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>Διαχείριση γλωσσών</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>Το αναγνωρισμένο κείμενο θα εμφανιστεί εδώ. μπορείτε να το επεξεργαστείτε πριν το αντιγράψετε.</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>Διατήρηση σπασίματος γραμμής</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>Αφαίρεση κενών στα άκρα</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>Αντιγραφή</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>Μη έγκυρο αίτημα OCR.</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>Ανοίξτε το PDF</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>έγγραφα PDF (*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>Όλα τα αρχεία (*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>έγγραφα PDF (*.pdf);;Όλα τα αρχεία (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;Όνομα αρχείου ή διεύθυνση URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;Κοιτάξτε σε:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;Αρχεία τύπου:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>Σελίδα %1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(χωρίς πίνακα περιεχομένων)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>Η σελίδα δεν υπάρχει.</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>Δεν μπορείτε να διαγράψετε όλες τις σελίδες.</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>Αυτή η λειτουργία δεν υποστηρίζεται για φόρμες PDF με δεδομένα XFA.</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>Η περιστροφή πρέπει να είναι πολλαπλάσιο των 90 μοιρών.</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>Έχει %n σελίδα· η σελίδα %1 δεν υπάρχει.</numerusform>
            <numerusform>Έχει %n σελίδες· η σελίδα %1 δεν υπάρχει.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>Ιδιότητες</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>Κλείσιμο</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>Αντιγραφή ιδιότητας</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>Ο διακομιστής εκτύπωσης ζητά όνομα χρήστη και κωδικό πρόσβασης για εκτύπωση στον %1.</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>Η σύνδεση δεν είναι κρυπτογραφημένη, οπότε άλλοι στο δίκτυο θα μπορούσαν να διαβάσουν τον κωδικό πρόσβασης.</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>Ό&amp;νομα χρήστη:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;Κωδικός πρόσβασης:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>Ο διακομιστής εκτύπωσης δεν αποδέχτηκε αυτό το όνομα χρήστη και τον κωδικό πρόσβασης.</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>Προεπισκόπηση εκτύπωσης</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>Δεν ήταν δυνατή η απόδοση αυτής της σελίδας.</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>Δεν υπάρχει σελίδα για προεπισκόπηση.</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>Φόρτωση προεπισκόπησης…</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>Απαιτείται κωδικός πρόσβασης για το άνοιγμα αυτού του εγγράφου.</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>Κανένα</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>Άγνωστο</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>Ένας κωδικός περιέχει χαρακτήρες που δεν υποστηρίζουν τα AES-128 και RC4-128. Επιλέξτε AES-256.</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>Η επεξεργασία PDF σταμάτησε ή υπερέβη ένα όριο ασφαλείας. Δοκιμάστε ένα μικρότερο έγγραφο.</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>Σταμάτα</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>Άνοιγμα σε νέο παράθυρο</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>Εκκαθάριση αρχείων που λείπουν</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>Αναζήτηση…</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>Αναζήτηση αρχείου %1 από %2</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>Σταμάτησε</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>Αγαπημένα</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>Πρόσφατα</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>Δεν υπάρχουν ακόμη πρόσφατα αρχεία</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>Κανένα όνομα αρχείου δεν περιέχει &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>Κανένα έγγραφο δεν περιέχει &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>Κανένα όνομα αρχείου ή έγγραφο δεν περιέχει &quot;%1&quot;</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>%1 με αστέρι, %2 πρόσφατο</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Σήμερα</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>Χθες</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n ημέρα πριν</numerusform>
            <numerusform>πριν %n μέρες</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n σελίδα</numerusform>
            <numerusform>%n σελίδες</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>Σταμάτησε, βρέθηκε %n αρχείο</numerusform>
            <numerusform>Σταμάτησε, βρέθηκαν %n αρχεία</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>Βρέθηκε %n αρχείο</numerusform>
            <numerusform>Βρέθηκαν %n αρχεία</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
Ταίριασμα στη σελίδα %2</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
Αυτό το αρχείο δεν είναι πλέον στο δίσκο.</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n αποτέλεσμα</numerusform>
            <numerusform>%n αποτελέσματα</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>Το τελευταίο %n ανοιχτό έγγραφό σας</numerusform>
            <numerusform>Τα τελευταία %n ανοιχτά έγγραφά σας</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>Το αρχείο δεν βρέθηκε</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>Δεν ήταν δυνατή η εύρεση του &quot;%1&quot;.</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>Μπορεί να έχει μετακινηθεί, μετονομαστεί ή διαγραφεί.</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>Εντοπίστε</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>Αφαίρεση από το ιστορικό</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>Εντοπίστε &quot;%1&quot;</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>έγγραφα PDF (*.pdf);;Όλα τα αρχεία (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>Εκκαθάριση</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>Ονόματα</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>Αναζήτηση ονομάτων αρχείων</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>Περιεχόμενα</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>Αναζήτηση εντός εγγράφων</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>Όλα</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>Αναζήτηση ονομάτων αρχείων και, στη συνέχεια, εντός εγγράφων</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>Αναζήτηση ονομάτων και περιεχομένων</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>Δεν ήταν δυνατή η εκχώρηση ενός περιβάλλοντος εγγράφου.</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>Δεν ήταν δυνατή η ανάγνωση του εγγράφου.</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>Το αρχείο δεν βρέθηκε.</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>Το αρχείο είναι κατεστραμμένο.</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>Αυτό το έγγραφο προστατεύεται με κωδικό πρόσβασης.</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>Ο κωδικός πρόσβασης δεν έγινε δεκτός.</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>Αριθμός σελίδων</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>Σελίδες εξόδου</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>Σύρετε για αναδιάταξη</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>Καταργήστε αυτήν τη σειρά</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>Έλεγχος φακέλου…</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>Ασφάλεια Εγγράφων</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>Τρέχουσα ασφάλεια</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>Κρυπτογράφηση / ορισμός κωδικού πρόσβασης</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>αφήστε κενό για να ανοίξει χωρίς κωδικό πρόσβασης</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>αν μείνει κενό, χρησιμοποιείται ο κωδικός ανοίγματος</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>αν μείνει κενό, χρησιμοποιείται τυχαίος κωδικός</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256 (συνιστάται)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128 (ασθενές)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>Να επιτρέπεται η εκτύπωση</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>Να επιτρέπεται η αντιγραφή κειμένου</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>Να επιτρέπεται η τροποποίηση</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>Να επιτρέπεται ο σχολιασμός</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>Κωδικός ανοίγματος</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>Κωδικός δικαιωμάτων</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>Αλγόριθμος</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>Κρυπτογράφηση και αποθήκευση ως</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>Κατάργηση κρυπτογράφησης</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>Αφαίρεση κωδικού πρόσβασης (Αποθήκευση αποκρυπτογραφημένου αντιγράφου)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>Καταργήστε τους περιορισμούς αδειών εγγράφων</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;Δεν ήταν δυνατή η ανάγνωση των πληροφοριών ασφαλείας.&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>Το AES-256 χρησιμοποιεί μόνο τα πρώτα 127 byte ενός κωδικού. Κάντε τους δύο κωδικούς να διαφέρουν μέσα σε αυτά.</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>Τα AES-128 και RC4-128 χρησιμοποιούν μόνο τους πρώτους 32 χαρακτήρες ενός κωδικού. Κάντε τους δύο κωδικούς να διαφέρουν μέσα σε αυτούς.</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>Απαιτείται κωδικός πρόσβασης.</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Επιτρέπεται</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>Δεν επιτρέπεται</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>Αυτό το έγγραφο &lt;b&gt;δεν είναι κρυπτογραφημένο&lt;/b&gt;.</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>Μόνο σε χαμηλή ανάλυση</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>Μόνο συναρμολόγηση σελίδων</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;Κρυπτογραφημένο&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Εκτύπωση: %3 · Αντιγραφή: %4 · Τροποποίηση: %5 · Σχολιασμός: %6&lt;br&gt;&lt;i&gt;Σημείωση: Το Mervin δεν επιβάλλει ποτέ αυτούς τους περιορισμούς δικαιωμάτων.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>Αποθήκευση ως</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>έγγραφα PDF (*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>Χρησιμοποιήστε διαφορετικό κωδικό δικαιωμάτων για να περιορίσετε τα δικαιώματα.</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>Αυτό γράφει ένα αντίγραφο με όλους τους περιορισμούς του κωδικού πρόσβασης κατόχου που έχουν αφαιρεθεί (η εκτύπωση, η αντιγραφή και η επεξεργασία επιτρέπονται).

Συνεχίζω;</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>Η λειτουργία απέτυχε</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>Απαιτείται ο σωστός κωδικός πρόσβασης.</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>Το «%1» υπάρχει ήδη. Να αντικατασταθεί;</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>Ο προορισμός άλλαξε. Προσπαθήστε ξανά για να τον ελέγξετε.</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>Δεν ήταν δυνατός ο έλεγχος του προορισμού. Προσπαθήστε ξανά ή επιλέξτε άλλο όνομα.</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>Η επέμβαση απέτυχε.

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>Δεν ήταν δυνατή η δημιουργία του φακέλου ανάκτησης εγγράφων.</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Άνοιγμα του %1 από %2. Η μονάδα δίσκου δεν αποκρίνεται.</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Αποθήκευση σε %1. Η μονάδα δίσκου δεν αποκρίνεται.</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>Ανάγνωση του %1 από %2. Η μονάδα δίσκου δεν αποκρίνεται.</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>Επανάληψη</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>Κλείσιμο</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>Διακοπή αναμονής</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>Γίνεται εγγραφή σε αυτό το αρχείο. Δοκιμάστε ξανά όταν ολοκληρωθεί η εργασία.</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>Το έγγραφο έχει αφαιρεθεί από τη μνήμη.</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>Το έγγραφο εξακολουθεί να φορτώνεται.</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>Δεν ήταν δυνατή η προστασία του αντιγράφου ανάκτησης εγγράφου.</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>Δεν ήταν δυνατή η φόρτωση αυτού του εγγράφου.</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>Φόρτωση</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>Η αναμονή διακόπηκε. Το έγγραφο παραμένει κλειδωμένο μέχρι να αποκριθεί η μονάδα δίσκου.</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>Εκτύπωση στον %1. Ο εκτυπωτής δεν αποκρίνεται.</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>Το %1 είναι κατεστραμμένο ή ελλιπές (%2). Αντικαταστήστε το με ένα νέο αντίγραφο των δεδομένων γλώσσας.</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>Το στοιχείο %1 δεν ξεκινά με πλήθος unichar</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>Το στοιχείο %1 δηλώνει %2 unichars αλλά διατηρεί το %3</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>Το στοιχείο %1 έχει μια κενή καταχώρηση unichar</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>Το στοιχείο %1 παραθέτει το unichar &quot;%2&quot; δύο φορές</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>Δεν είναι δυνατή η ανάγνωση του %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>Το αρχείο είναι πολύ μικρό για να κρατήσει μια κεφαλίδα</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>η κεφαλίδα είναι περικομμένη</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>απίθανο πλήθος στοιχείων %1 - μάλλον δεν πρόκειται για δεδομένα γλώσσας Tesseract</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>Ο πίνακας μετατόπισης χρειάζεται %1 byte αλλά το αρχείο είναι μόνο %2</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>Ο πίνακας όφσετ είναι περικομμένος</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>Το στοιχείο %1 ξεκινά στο %2, έξω από το αρχείο %3-byte</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>Το στοιχείο %1 ξεκινά στο %2, πριν από το προηγούμενο στοιχείο</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>Το συστατικό %1 έχει μη θετικό μήκος %2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>δεν είναι δυνατή η αναζήτηση στο στοιχείο %1</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>Το συστατικό %1 είναι περικομμένο</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Κινεζικά (Απλοποιημένα)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>Κινέζικα (Παραδοσιακά)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>Γερμανικός Fraktur</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>Ανίχνευση μαθηματικών / εξισώσεων</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>Ανίχνευση προσανατολισμού σελίδας και σύστημα γραφής</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αφρικάανς</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αμαρικά</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>αραβικά</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ασαμέζοι</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αζερμπαϊτζάν</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Λευκορωσική</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Bangla</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Θιβετιανός</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Βόσνιος</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Breton</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>βουλγαρική</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>καταλανικά</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Cebuano</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τσέχικα</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τσερόκι</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Κορσικανός</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ουαλίας</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Δανέζικα</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γερμανός</translation>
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
        <translation>Έλληνας</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αγγλικά</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Εσπεράντο</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Εσθονικά</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Βάσκος</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Φερόε</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>περσικά</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Φιλιππινέζος</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>φινλανδικά</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γαλλικά</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Δυτικό Φριζ</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σκωτσέζικη Γαελική</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ιρλανδός</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γαλικιανός</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αρχαία Ελληνικά</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γκουτζαράτι</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Κρεολική Αϊτής</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Εβραϊκά</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Χίντι</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>κροατικά</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ουγγρικός</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αρμένιος</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Inuktitut</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ινδονησιακά</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ισλανδικά</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ιταλική</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ιάβας</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ιαπωνικά</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Κανάντα</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γεωργιανή</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Καζακστάν</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Χμερ</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Κιργιζικά</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>κορεάτικα</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Λάος</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>λατινικά</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>λετονική</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Λιθουανικά</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Λουξεμβουργιανό</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μαλαγιαλάμ</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μαράθι</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μακεδονική</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μαλτέζος</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μογγολικά</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μαορί</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Μαλαισίας</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Βιρμανός</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Νεπάλ</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ολλανδικά</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Οξιτανικός</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Οδία</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Παντζάμπι</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Πολωνικά</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Πορτογαλικά</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Πάστο</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Κέτσουα</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ρουμάνικα</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ρωσική</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>σανσκριτικά</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σινχαλά</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σλοβάκος</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σλοβενική</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σίντι</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ισπανικά</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Αλβανός</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σερβικά</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σουνδανή</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σουαχίλι</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Σουηδική</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Συριακό</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ταμίλ</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τατάρ</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τελούγκου</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τατζικιστάν</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ταϊλανδός</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Tigrinya</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τόνγκα</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Τουρκικά</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ουιγούρης</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ουκρανός</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ουρντού</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Ουζμπεκιστάν</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Βιετναμέζικο</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γίντις</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>Γιορούμπα</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>Θέμα διεπαφής χρήστη</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>Σκοτεινό</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>Φωτεινό</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>Ακολουθήστε το σύστημα</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>Σκοτεινό παράθυρο, γραμμές εργαλείων και διάλογοι</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>Φωτεινό παράθυρο, γραμμές εργαλείων και παράθυρα διαλόγου</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>Εναλλάσσεται μεταξύ φωτεινού και σκοτεινού με το λειτουργικό σύστημα</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>Ενημέρωση</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>Δεν ήταν δυνατός ο έλεγχος για ενημερώσεις αυτήν τη στιγμή.

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>Δεν ήταν δυνατή η ανάγνωση της απάντησης του διακομιστή ενημερώσεων.</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>Έλεγχος για ενημέρωση</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Είσαι ενημερωμένος.

Το Mervin PDF %1 είναι η πιο πρόσφατη έκδοση.</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>Η ενημέρωση είναι έτοιμη</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>Έγινε λήψη του Mervin PDF %1.</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>Επανεκκινήστε το Mervin τώρα για να εγκαταστήσετε την ενημέρωση ή επιλέξτε «Αργότερα» για να εγκατασταθεί την επόμενη φορά που θα ξεκινήσετε το Mervin.</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>Αργότερα</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>Τώρα</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>Διαθέσιμη ενημέρωση</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Το Mervin PDF %1 είναι διαθέσιμο.</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>Έχετε %1.</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>Ανοίξτε τη σελίδα λήψης</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>Δεν ήταν δυνατή η αποθήκευση της ενημέρωσης.

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>Λήψη του Mervin PDF %1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>Ακύρωση</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>Η λήψη της ενημέρωσης απέτυχε.

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>Η ληφθείσα ενημέρωση απέτυχε στον έλεγχο ακεραιότητάς της και απορρίφθηκε.</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>Δεν ήταν δυνατή η αποθήκευση της ενημέρωσης.</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>Δεν ήταν δυνατό το κλείσιμο του Mervin για την ολοκλήρωση της ενημέρωσης.

Κλείστε τις Ρυθμίσεις και τους άλλους διαλόγους και περιμένετε να ολοκληρωθούν οι εργασίες που εκτελούνται. Στη συνέχεια, επιλέξτε ξανά «Έλεγχος για ενημέρωση».</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>Δεν ήταν δυνατή η εκκίνηση του προγράμματος εγκατάστασης. Αποθηκεύεται στη διεύθυνση:

%1

Εκτελέστε το για να ολοκληρώσετε την ενημέρωση.</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>Δεν ήταν δυνατή η εγκατάσταση της ενημέρωσης. %1

Η νέα AppImage αποθηκεύεται στη διεύθυνση:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>Εγκατάσταση του Mervin PDF %1…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>Δεν ήταν δυνατή η εγκατάσταση της ενημέρωσης.

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>Αυτό το αντίγραφο δεν εκτελείται ως AppImage.</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>Δεν ήταν δυνατή η εγγραφή στο %1.</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>Δεν ήταν δυνατή η αντικατάσταση του %1.</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>Αντιγραφή τιμής</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>Διαγραφή μέτρησης</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>Σχεδιάστε μια γραμμή πάνω από μια γνωστή διάσταση…</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>Χωρίς κλίμακα σχεδίασης - Βαθμονόμηση (χαρτί · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>Κλίμακα σχεδίασης %1 · %2 · βαθμονομημένη</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>Κλίμακα %1 · %2 · χειροκίνητη</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>Κλίμακα %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>Εμφάνιση Mervin</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>Έξοδος από Mervin</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>Το έγγραφο παραμένει φορτωμένο</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>Μη έγκυρα μεταδεδομένα μέτρησης.</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>Μη υποστηριζόμενα μεταδεδομένα μέτρησης.</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>Οι μετρήσεις είναι πολύ μεγάλες για να αποθηκευτούν.</translation>
    </message>
</context>
</TS>
