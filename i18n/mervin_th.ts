<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="th" sourcelanguage="en">
<context>
    <name>MainWindow</name>
    <message>
        <source>Enter the document password:</source>
        <translation>ป้อนรหัสผ่านเอกสาร:</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) in %1 already exist. Replace them?</source>
        <extracomment>Asked after Split found that some of the files it would write, such as plan-002.pdf, already exist. %n is the number of those files, %1 the folder Split writes to. Nothing has been replaced yet. Yes replaces those files and writes the others; No writes no file.</extracomment>
        <translation>
            <numerusform>มีไฟล์ %n ไฟล์ในโฟลเดอร์ %1 อยู่แล้ว ต้องการแทนที่หรือไม่</numerusform>
        </translation>
    </message>
    <message>
        <source>&quot;%1&quot; changed after Split checked it, so Split stopped without replacing it.</source>
        <extracomment>Split checked each of its files before writing. %1 is the name of one that another program changed, created or removed before Split replaced it. Split left that file as it is and wrote none of the files after it. The files with lower numbers that Split wrote before stay.</extracomment>
        <translation>“%1” เปลี่ยนไปหลังการตรวจสอบ การแยกจึงหยุดโดยไม่แทนที่ไฟล์นี้</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>การดำเนินการล้มเหลว</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>จำเป็นต้องมีรหัสผ่าน</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <translation>การดำเนินการล้มเหลว

%1</translation>
    </message>
    <message>
        <source>Pages (e.g. &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), %2 the page count.</extracomment>
        <translation>หน้า (เช่น &quot;%1&quot;, &quot;1-%2&quot;, &quot;1,3,5-9&quot;):</translation>
    </message>
    <message>
        <source>Done</source>
        <extracomment>Title of the message after a new file was written.</extracomment>
        <translation>เสร็จแล้ว</translation>
    </message>
    <message>
        <source>Saved to:
%1

Open it now?</source>
        <translation>บันทึกไปที่:
%1

เปิดตอนนี้หรือไม่?</translation>
    </message>
    <message>
        <source>&amp;Rotate Pages</source>
        <translation>&amp;หมุนหน้า</translation>
    </message>
    <message>
        <source>&amp;Delete Pages</source>
        <translation>&amp;ลบหน้า</translation>
    </message>
    <message>
        <source>&amp;Extract Pages</source>
        <translation>&amp;แยกหน้า</translation>
    </message>
    <message>
        <source>Split All Pages into One File Each</source>
        <translation>แยกแต่ละหน้าเป็นไฟล์แยกกัน</translation>
    </message>
    <message>
        <source>&amp;Merge PDFs</source>
        <translation>&amp;รวม PDF</translation>
    </message>
    <message>
        <source>&amp;Security</source>
        <extracomment>Menu item that opens the document&apos;s password and permission settings.</extracomment>
        <translation>&amp;ความปลอดภัย</translation>
    </message>
    <message>
        <source>Save as Copy</source>
        <translation>บันทึกเป็นสำเนา</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep the pattern in parentheses.</extracomment>
        <translation>เอกสาร PDF(*.pdf)</translation>
    </message>
    <message>
        <source>Pages sent to the printer may already have printed.</source>
        <extracomment>Warning after stopping a native printer job. Pages already submitted to the printer system may be on paper, even if backend cancellation worked.
----------
Warning after a native print failure. Submitted pages cannot be retracted.</extracomment>
        <translation>หน้าที่ส่งไปยังเครื่องพิมพ์อาจพิมพ์ออกมาแล้ว</translation>
    </message>
    <message>
        <source>Could not finish the print job.</source>
        <extracomment>The printer system rejected completion of the print job. It may have accepted earlier pages.</extracomment>
        <translation>ไม่สามารถดำเนินงานพิมพ์ให้เสร็จได้</translation>
    </message>
    <message>
        <source>The print server did not accept the print job.</source>
        <extracomment>The print server, such as CUPS, refused the print job, as when the user canceled its request for a user name and password or the server did not accept them. The server took no pages.</extracomment>
        <translation>เซิร์ฟเวอร์การพิมพ์ไม่ยอมรับงานพิมพ์</translation>
    </message>
    <message>
        <source>Choose a different file name - use Save edits to write back to the original.</source>
        <extracomment>&quot;Save edits&quot; is a command in the Save menu. Use its translation here.</extracomment>
        <translation>เลือกชื่อไฟล์อื่น - ใช้บันทึกการแก้ไขเพื่อเขียนกลับไปเป็นต้นฉบับ</translation>
    </message>
    <message>
        <source>The destination is open in a tab.</source>
        <translation>ปลายทางเปิดอยู่ในแท็บ</translation>
    </message>
    <message>
        <source>Could not save:
%1</source>
        <translation>ไม่สามารถบันทึกได้:
%1</translation>
    </message>
    <message>
        <source>Password required</source>
        <translation>ต้องใช้รหัสผ่าน</translation>
    </message>
    <message>
        <source>Enter the password for %1.</source>
        <extracomment>%1 is the document&apos;s name. This asks for the password needed to open its contents, not the owner password that guards permission flags.
----------
%1 is the name of the document being opened or resumed. This asks for the password needed to open its contents, not its owner password.</extracomment>
        <translation>ป้อนรหัสผ่านสำหรับ%1</translation>
    </message>
    <message>
        <source>Save</source>
        <extracomment>Toolbar button (verb) that opens a menu of ways to save.</extracomment>
        <translation>บันทึก</translation>
    </message>
    <message>
        <source>Close the other view of this file before saving, or save a copy.</source>
        <translation>ปิดอีกมุมมองหนึ่งของไฟล์นี้ก่อนบันทึกหรือบันทึกสำเนา</translation>
    </message>
    <message>
        <source>File changed</source>
        <translation>ไฟล์ถูกเปลี่ยน</translation>
    </message>
    <message>
        <source>%1 changed on disk since it was opened. Replace it with your edited copy?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>%1มีการเปลี่ยนแปลงบนดิสก์ตั้งแต่ถูกเปิด แทนที่ด้วยสำเนาที่คุณแก้ไขแล้วใช่ไหม</translation>
    </message>
    <message>
        <source>%1
Edited document retained at %2.
%3</source>
        <extracomment>%1 describes the Save or reopening result, %2 is the retained copy, and %3 is a recovery error.</extracomment>
        <translation>%1
เอกสารที่แก้ไขยังคงอยู่ที่%2
%3</translation>
    </message>
    <message>
        <source>Don&apos;t save</source>
        <extracomment>Button in the unsaved-changes question. Closes the document and loses the changes made since it was last saved. The file on disk stays as it is.</extracomment>
        <translation>ไม่บันทึก</translation>
    </message>
    <message numerus="yes">
        <source>Wrote %n file(s) to:
%1</source>
        <extracomment>%1 is the folder the files were written to.</extracomment>
        <translation>
            <numerusform>เขียนไฟล์ %n ไฟล์ไปยัง:
%1</numerusform>
        </translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened. The edited copy remains open.</source>
        <translation>ไฟล์ถูกบันทึกแล้ว แต่ไม่สามารถเปิดใหม่ได้ สำเนาที่แก้ไขแล้วยังคงเปิดอยู่</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <extracomment>Status bar text. %1 is the saved file&apos;s path.</extracomment>
        <translation>บันทึก%1แล้ว</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>การเปลี่ยนแปลงที่ไม่ได้บันทึก</translation>
    </message>
    <message>
        <source>Save changes to %1?</source>
        <extracomment>%1 is the file name.</extracomment>
        <translation>บันทึกการเปลี่ยนแปลงใน%1?</translation>
    </message>
    <message>
        <source>Export with Measurements</source>
        <translation>ส่งออกพร้อมการวัด</translation>
    </message>
    <message>
        <source>There are no measurements to export. Add measurements first.</source>
        <translation>ไม่มีการวัดที่จะส่งออก เพิ่มการวัดก่อน</translation>
    </message>
    <message>
        <source>Export</source>
        <extracomment>Title of messages about exporting with measurements.</extracomment>
        <translation>ส่งออก</translation>
    </message>
    <message>
        <source>Could not export:
%1</source>
        <translation>ไม่สามารถส่งออกได้:
%1</translation>
    </message>
    <message>
        <source>The file was saved, but could not be reopened.</source>
        <extracomment>The original file was replaced successfully, but reading it again failed. The retained edited copy may still be loading for recovery.</extracomment>
        <translation>บันทึกไฟล์แล้ว แต่ไม่สามารถเปิดอีกครั้งได้</translation>
    </message>
    <message>
        <source>Rotate Pages</source>
        <translation>หมุนหน้า</translation>
    </message>
    <message>
        <source>90° clockwise</source>
        <translation>90° ตามเข็มนาฬิกา</translation>
    </message>
    <message>
        <source>90° counter-clockwise</source>
        <translation>90° ทวนเข็มนาฬิกา</translation>
    </message>
    <message>
        <source>Rotation:</source>
        <translation>การหมุน:</translation>
    </message>
    <message>
        <source>Save Rotated Copy</source>
        <translation>บันทึกสำเนาแบบหมุน</translation>
    </message>
    <message>
        <source>Choose Output Folder</source>
        <translation>เลือกโฟลเดอร์เอาท์พุต</translation>
    </message>
    <message>
        <source>Split Pages</source>
        <extracomment>Title of the action that saves each PDF page as a separate file. Split is an action, not an adjective describing pages that have already been split.</extracomment>
        <translation>แยกหน้า</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Title of the print dialog and of messages about printing.
----------
Tooltip of the toolbar&apos;s print button (verb).</extracomment>
        <translation>พิมพ์</translation>
    </message>
    <message>
        <source>Could not prepare the document:
%1</source>
        <translation>ไม่สามารถเตรียมเอกสารได้:
%1</translation>
    </message>
    <message>
        <source>Could not start the print job.</source>
        <translation>ไม่สามารถเริ่มงานพิมพ์ได้</translation>
    </message>
    <message>
        <source>Could not start the next printed page.</source>
        <translation>ไม่สามารถเริ่มพิมพ์หน้าถัดไปได้</translation>
    </message>
    <message>
        <source>Could not render page %1.</source>
        <translation>ไม่สามารถแสดงผลเพจ%1</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Toolbar button left of Open that shows the recently opened files.</extracomment>
        <translation>ล่าสุด</translation>
    </message>
    <message>
        <source>Duplicate to new window</source>
        <translation>ทำซ้ำไปยังหน้าต่างใหม่</translation>
    </message>
    <message>
        <source>Move to new window</source>
        <translation>ย้ายไปที่หน้าต่างใหม่</translation>
    </message>
    <message>
        <source>Close all tabs</source>
        <translation>ปิดแท็บทั้งหมด</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Window title while no document is open. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Open</source>
        <extracomment>Toolbar button (verb): open a PDF file in a new tab.</extracomment>
        <translation>เปิด</translation>
    </message>
    <message>
        <source>Open in New Window</source>
        <translation>เปิดในหน้าต่างใหม่</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>บันทึกการแก้ไข</translation>
    </message>
    <message>
        <source>Save measurements, annotations and filled form fields into this file</source>
        <translation>บันทึกการวัด คำอธิบายประกอบ และฟิลด์แบบฟอร์มที่กรอกลงในไฟล์นี้</translation>
    </message>
    <message>
        <source>Save as copy…</source>
        <translation>บันทึกเป็นสำเนา...</translation>
    </message>
    <message>
        <source>Save the document with its edits to a new file</source>
        <translation>บันทึกเอกสารพร้อมการแก้ไขเป็นไฟล์ใหม่</translation>
    </message>
    <message>
        <source>Export with measurements…</source>
        <translation>ส่งออกด้วยการวัด...</translation>
    </message>
    <message>
        <source>Export a copy with the measurements burned in as non-editable marks</source>
        <translation>ส่งออกสำเนาที่มีการวัดที่เขียนไว้เป็นเครื่องหมายที่ไม่สามารถแก้ไขได้</translation>
    </message>
    <message>
        <source>New &amp;Window</source>
        <translation>&amp;หน้าต่างใหม่</translation>
    </message>
    <message>
        <source>&amp;New Tab</source>
        <translation>&amp;แท็บใหม่</translation>
    </message>
    <message>
        <source>&amp;Close Tab</source>
        <translation>&amp;ปิดแท็บ</translation>
    </message>
    <message>
        <source>Reopen Closed &amp;Tab</source>
        <translation>&amp;เปิดแท็บที่ปิดไว้อีกครั้ง</translation>
    </message>
    <message>
        <source>Next Tab</source>
        <translation>แท็บถัดไป</translation>
    </message>
    <message>
        <source>Previous Tab</source>
        <translation>แท็บก่อนหน้า</translation>
    </message>
    <message>
        <source>Previous</source>
        <extracomment>Toolbar button: go to the previous page.</extracomment>
        <translation>ก่อนหน้า</translation>
    </message>
    <message>
        <source>Next</source>
        <extracomment>Toolbar button: go to the next page.</extracomment>
        <translation>ถัดไป</translation>
    </message>
    <message>
        <source>&amp;Find</source>
        <extracomment>Verb: search the document&apos;s text.</extracomment>
        <translation>&amp;ค้นหา</translation>
    </message>
    <message>
        <source>Find &amp;Next</source>
        <translation>&amp;ค้นหาถัดไป</translation>
    </message>
    <message>
        <source>Find &amp;Previous</source>
        <translation>&amp;ค้นหาก่อนหน้า</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Toolbar button (verb): open the find field over the document.</extracomment>
        <translation>ค้นหา</translation>
    </message>
    <message>
        <source>Find (%1)</source>
        <extracomment>Tooltip of the toolbar&apos;s find button. %1 is its keyboard shortcut, such as Ctrl+F.</extracomment>
        <translation>ค้นหา (%1)</translation>
    </message>
    <message>
        <source>&amp;Copy</source>
        <extracomment>Verb: copy the selected text.</extracomment>
        <translation>&amp;คัดลอก</translation>
    </message>
    <message>
        <source>Select &amp;All</source>
        <translation>&amp;เลือกทั้งหมด</translation>
    </message>
    <message>
        <source>&amp;OCR Selection</source>
        <extracomment>OCR is optical character recognition: turning an image of text into text. This tool recognises the text in a region the user selects.</extracomment>
        <translation>&amp;การเลือก OCR</translation>
    </message>
    <message>
        <source>OCR Selection: drag a region to recognise its text</source>
        <translation>การเลือก OCR: ลากขอบเขตเพื่อจดจำข้อความ</translation>
    </message>
    <message>
        <source>&amp;Measure</source>
        <extracomment>Turns the measuring tool on or off, for distances, paths, areas and angles on the page. Measure is the verb, so use the verb or the word for measuring, not a noun for a step, a unit or a size.</extracomment>
        <translation>&amp;วัด</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Tooltip of the toolbar&apos;s measuring tool button. Use the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>วัด</translation>
    </message>
    <message>
        <source>Fill &amp;Forms</source>
        <translation>&amp;กรอกแบบฟอร์ม</translation>
    </message>
    <message>
        <source>Comme&amp;nt</source>
        <extracomment>Toggles the comment tool, which highlights text and adds sticky-note comments.</extracomment>
        <translation>&amp;ความคิดเห็น</translation>
    </message>
    <message>
        <source>Comment: highlight text and add sticky-note comments</source>
        <translation>ความคิดเห็น: ไฮไลต์ข้อความและเพิ่มความคิดเห็นแบบโน้ต</translation>
    </message>
    <message>
        <source>Zoom In</source>
        <translation>ซูมเข้า</translation>
    </message>
    <message>
        <source>Zoom Out</source>
        <translation>ซูมออก</translation>
    </message>
    <message>
        <source>Fit Page / Fit Width</source>
        <extracomment>Keyboard command that switches between fitting the whole page and the page width to the window.</extracomment>
        <translation>พอดีหน้า / พอดีความกว้าง</translation>
    </message>
    <message>
        <source>Rotate Left</source>
        <translation>หมุนไปทางซ้าย</translation>
    </message>
    <message>
        <source>Rotate Right</source>
        <translation>หมุนไปทางขวา</translation>
    </message>
    <message>
        <source>&amp;Continuous Scroll</source>
        <translation>&amp;เลื่อนต่อเนื่อง</translation>
    </message>
    <message>
        <source>&amp;Single Page Scroll</source>
        <translation>&amp;เลื่อนหน้าเดียว</translation>
    </message>
    <message>
        <source>&amp;Two-Page Spread</source>
        <translation>&amp;สองหน้าคู่กัน</translation>
    </message>
    <message>
        <source>&amp;Full Screen</source>
        <translation>&amp;เต็มหน้าจอ</translation>
    </message>
    <message>
        <source>Always on &amp;Top</source>
        <translation>&amp;อยู่ด้านบนเสมอ</translation>
    </message>
    <message>
        <source>&amp;Settings</source>
        <translation>&amp;การตั้งค่า</translation>
    </message>
    <message>
        <source>&amp;Print</source>
        <extracomment>Verb: print the document.</extracomment>
        <translation>&amp;พิมพ์</translation>
    </message>
    <message>
        <source>Main</source>
        <extracomment>Name of the main toolbar, which screen readers announce.</extracomment>
        <translation>หลัก</translation>
    </message>
    <message>
        <source>Menu</source>
        <extracomment>Tooltip of the toolbar button that opens the main menu.</extracomment>
        <translation>เมนู</translation>
    </message>
    <message>
        <source>Save edits, save a copy, or export with measurements</source>
        <translation>บันทึกการแก้ไข บันทึกสำเนา หรือส่งออกด้วยการวัด</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Toolbar button (noun) that opens a menu of page operations and document security.</extracomment>
        <translation>เอกสาร</translation>
    </message>
    <message>
        <source>Rotate, delete, extract, split or merge pages; document security</source>
        <translation>หมุน ลบ แยก แยกหรือรวมหน้า ความปลอดภัยของเอกสาร</translation>
    </message>
    <message>
        <source>Mervin cannot read this file&apos;s measurements. Measuring is off so that they stay unchanged.</source>
        <extracomment>Shown when the user chooses Measure on a PDF whose saved measurements Mervin cannot read, because they are too large or stored in a form it does not accept. Mervin keeps them unchanged when it saves, so it offers no measuring.</extracomment>
        <translation>Mervin อ่านการวัดของไฟล์นี้ไม่ได้ การวัดจึงปิดอยู่เพื่อให้การวัดเดิมไม่เปลี่ยนแปลง</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Toolbar command that fits the whole page in the window.
----------
Zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>พอดีหน้า</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Toolbar command that fits the page width in the window.
----------
Zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>พอดีความกว้าง</translation>
    </message>
    <message>
        <source>View</source>
        <extracomment>Section heading in the main menu (noun): how the document is shown.</extracomment>
        <translation>ดู</translation>
    </message>
    <message>
        <source>Scroll</source>
        <extracomment>Section heading in the main menu (noun): how the pages scroll, continuously or one page at a time.</extracomment>
        <translation>เลื่อน</translation>
    </message>
    <message>
        <source>Panels</source>
        <extracomment>Section heading in the main menu: the side panels (outline, thumbnails, comments).</extracomment>
        <translation>แผง</translation>
    </message>
    <message>
        <source>Switch to the traditional document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>สลับไปใช้ธีมเอกสารแบบเดิม</translation>
    </message>
    <message>
        <source>Switch to the comfort (dark) document theme</source>
        <extracomment>Traditional and Comfort are the document theme names in Settings &gt; Appearance.</extracomment>
        <translation>สลับไปใช้ธีมเอกสารแบบสบาย (มืด)</translation>
    </message>
    <message>
        <source>Password Required</source>
        <translation>ต้องใช้รหัสผ่าน</translation>
    </message>
    <message>
        <source>Open from URL</source>
        <translation>เปิดจาก URL</translation>
    </message>
    <message>
        <source>Could not create the download folder.</source>
        <translation>ไม่สามารถสร้างโฟลเดอร์ดาวน์โหลดได้</translation>
    </message>
    <message>
        <source>Downloading %1...</source>
        <extracomment>%1 is the name of the file being downloaded.</extracomment>
        <translation>กำลังดาวน์โหลด%1...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>ยกเลิก</translation>
    </message>
    <message>
        <source>Tab closed. The file was deleted.</source>
        <extracomment>Status bar notice after automatic cleanup closes an unedited document tab because its file is confirmed deleted. This action does not delete any file.</extracomment>
        <translation>ปิดแท็บแล้ว ไฟล์ถูกลบไปแล้ว</translation>
    </message>
    <message>
        <source>No recently closed tab to reopen</source>
        <translation>ไม่มีแท็บที่เพิ่งปิดให้เปิดใหม่</translation>
    </message>
    <message>
        <source>%1 - Mervin PDF</source>
        <extracomment>Window title. %1 is the name of the document shown.</extracomment>
        <translation>%1-Mervin PDF</translation>
    </message>
    <message>
        <source>Save Page As</source>
        <extracomment>Context menu item: save the clicked page as a new PDF.</extracomment>
        <translation>บันทึกหน้าเป็น</translation>
    </message>
    <message>
        <source>Outline</source>
        <extracomment>Side panel title: the document&apos;s table of contents (bookmarks).</extracomment>
        <translation>สารบัญ</translation>
    </message>
    <message>
        <source>Thumbnails</source>
        <extracomment>Side panel title: small page previews.</extracomment>
        <translation>ภาพขนาดย่อ</translation>
    </message>
    <message>
        <source>Comments</source>
        <extracomment>Side panel title (noun, plural): the list of the document&apos;s comments.</extracomment>
        <translation>ความคิดเห็น</translation>
    </message>
    <message>
        <source>OCR Selection</source>
        <extracomment>Message box title. OCR is optical character recognition.</extracomment>
        <translation>การเลือก OCR</translation>
    </message>
    <message>
        <source>No OCR language data is installed.

Open the language manager to add a language (e.g. English)?</source>
        <translation>ไม่มีการติดตั้งข้อมูลภาษา OCR

เปิดตัวจัดการภาษาเพื่อเพิ่มภาษา (เช่น อังกฤษ)?</translation>
    </message>
    <message>
        <source>Recognizing…</source>
        <translation>กำลังรู้จำข้อความ…</translation>
    </message>
    <message>
        <source>[OCR failed: %1]</source>
        <extracomment>Shown in place of the recognised text. %1 is the error message.</extracomment>
        <translation>[OCR ล้มเหลว:%1]</translation>
    </message>
    <message>
        <source>%1 remains loaded. %2</source>
        <extracomment>Shown when an inactive document could not be unloaded from memory. %1 is the document name, %2 the reason.</extracomment>
        <translation>%1ยังคงโหลดอยู่%2</translation>
    </message>
</context>
<context>
    <name>MeasureContent</name>
    <message>
        <source>%1 (paper)</source>
        <extracomment>%1 is a measured value with its unit, such as &quot;12.50 mm&quot; (an area adds its perimeter on a second line). The page has no drawing scale, so the value is the size on the paper.</extracomment>
        <translation>%1(กระดาษ)</translation>
    </message>
</context>
<context>
    <name>PageRange</name>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>ป้อนหน้า เช่น 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page number.</source>
        <extracomment>%1 is what the user typed between two commas.</extracomment>
        <translation>&quot;%1&quot; ไม่ใช่หมายเลขหน้าที่ถูกต้อง</translation>
    </message>
    <message>
        <source>Page %1 is out of range (1-%2).</source>
        <extracomment>%1 is the page number typed, %2 the document&apos;s last page.</extracomment>
        <translation>หน้า%1อยู่นอกช่วง (1-%2)</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is not a valid page range.</source>
        <extracomment>%1 is what the user typed between two commas, like &quot;4-x&quot;.</extracomment>
        <translation>&quot;%1&quot; ไม่ใช่ช่วงหน้าที่ถูกต้อง</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is out of range (1-%2).</source>
        <extracomment>%1 is the range typed, like &quot;30-40&quot;, %2 the document&apos;s last page.</extracomment>
        <translation>ช่วง &quot;%1&quot; อยู่นอกช่วง (1-%2)</translation>
    </message>
    <message>
        <source>Range &quot;%1&quot; is backwards - write it as low-high.</source>
        <extracomment>%1 is the range typed, like &quot;12-1&quot;.</extracomment>
        <translation>ช่วง &quot;%1&quot; เรียงกลับด้าน ให้เขียนเลขน้อยก่อนเลขมาก</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Typed in a page range field to mean every page, and a merge row&apos;s default range. One short word without commas or semicolons.</extracomment>
        <translation>ทั้งหมด</translation>
    </message>
</context>
<context>
    <name>PrintDialog</name>
    <message>
        <source>Print</source>
        <extracomment>Dialog title.
----------
Button: starts printing.</extracomment>
        <translation>พิมพ์</translation>
    </message>
    <message>
        <source>Printer</source>
        <translation>เครื่องพิมพ์</translation>
    </message>
    <message>
        <source>%1 (%2)</source>
        <extracomment>A printer in the list: %1 is its name, %2 its description.</extracomment>
        <translation>%1 (%2)</translation>
    </message>
    <message>
        <source>No printers available</source>
        <translation>ไม่มีเครื่องพิมพ์</translation>
    </message>
    <message>
        <source>Name:</source>
        <extracomment>Label of the printer list.</extracomment>
        <translation>ชื่อ:</translation>
    </message>
    <message>
        <source>Paper size:</source>
        <translation>ขนาดกระดาษ:</translation>
    </message>
    <message>
        <source>Print to a PDF file instead</source>
        <translation>พิมพ์เป็นไฟล์ PDF แทน</translation>
    </message>
    <message>
        <source>Orientation</source>
        <translation>แนวกระดาษ</translation>
    </message>
    <message>
        <source>Portrait</source>
        <translation>แนวตั้ง</translation>
    </message>
    <message>
        <source>Landscape</source>
        <translation>แนวนอน</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Group heading over the choice of which pages to print.</extracomment>
        <translation>หน้า</translation>
    </message>
    <message>
        <source>All pages (page 1-%1)</source>
        <extracomment>%1 is the document&apos;s last page.</extracomment>
        <translation>ทุกหน้า (หน้า 1-%1)</translation>
    </message>
    <message>
        <source>All pages (page 1)</source>
        <translation>ทุกหน้า (หน้า 1)</translation>
    </message>
    <message>
        <source>Current page (page %1)</source>
        <extracomment>%1 is the page number shown in the viewer.</extracomment>
        <translation>หน้าปัจจุบัน (หน้า%1)</translation>
    </message>
    <message>
        <source>Pages from</source>
        <extracomment>Radio button followed by a page number field, then &quot;to&quot; and another page number field: &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>หน้าจาก</translation>
    </message>
    <message>
        <source>to</source>
        <extracomment>Between the two page number fields of &quot;Pages from [1] to [12]&quot;.</extracomment>
        <translation>ถึง</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5, 8-10</source>
        <translation>เช่น 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Page layout</source>
        <extracomment>Group for arranging a source PDF page on the physical printed sheet.</extracomment>
        <translation>เค้าโครงหน้า</translation>
    </message>
    <message>
        <source>One per sheet</source>
        <extracomment>Print layout option. Each selected PDF page appears once on its own sheet.</extracomment>
        <translation>หนึ่งหน้าต่อแผ่น</translation>
    </message>
    <message>
        <source>Repeat page</source>
        <extracomment>Print layout option. Repeat each selected PDF page in a grid on its own sheet, rather than arranging different source pages together.</extracomment>
        <translation>พิมพ์หน้าซ้ำ</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>แถว</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>คอลัมน์</translation>
    </message>
    <message>
        <source>As shown</source>
        <extracomment>Repeated-page orientation option. Keep the page&apos;s current viewer rotation.</extracomment>
        <translation>ตามที่แสดง</translation>
    </message>
    <message>
        <source>Page orientation:</source>
        <extracomment>Orientation of each repeated source page, independent of the physical paper orientation.</extracomment>
        <translation>แนวของหน้า:</translation>
    </message>
    <message>
        <source>Options</source>
        <translation>ตัวเลือก</translation>
    </message>
    <message>
        <source>Copies of the complete print job.</source>
        <extracomment>Tooltip for the Copies control, distinct from repetitions within one sheet.</extracomment>
        <translation>จำนวนสำเนาของงานพิมพ์ทั้งหมด</translation>
    </message>
    <message>
        <source>Copies:</source>
        <translation>สำเนา:</translation>
    </message>
    <message>
        <source>Colour</source>
        <extracomment>Colour mode option: print in colour.</extracomment>
        <translation>สี</translation>
    </message>
    <message>
        <source>Grayscale</source>
        <translation>สเกลสีเทา</translation>
    </message>
    <message>
        <source>Black and white</source>
        <translation>ขาวดำ</translation>
    </message>
    <message>
        <source>Colour:</source>
        <translation>สี:</translation>
    </message>
    <message>
        <source>Draft (150 dpi)</source>
        <extracomment>Print quality option. dpi is dots per inch.</extracomment>
        <translation>ร่าง (150 dpi)</translation>
    </message>
    <message>
        <source>Normal (300 dpi)</source>
        <translation>ปกติ (300 dpi)</translation>
    </message>
    <message>
        <source>High (600 dpi)</source>
        <translation>สูง (600 dpi)</translation>
    </message>
    <message>
        <source>Quality:</source>
        <translation>คุณภาพ:</translation>
    </message>
    <message>
        <source>Fit to page</source>
        <translation>พอดีกับหน้า</translation>
    </message>
    <message>
        <source>Actual size</source>
        <translation>ขนาดจริง</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>page selection</comment>
        <extracomment>Page selection option: print the pages typed in the field next to it.</extracomment>
        <translation>กำหนดเอง</translation>
    </message>
    <message>
        <source>Custom</source>
        <comment>scale</comment>
        <extracomment>Scale option: print at the percentage set next to it.</extracomment>
        <translation>กำหนดเอง</translation>
    </message>
    <message>
        <source>Scale:</source>
        <translation>สเกล:</translation>
    </message>
    <message>
        <source>Centered</source>
        <translation>อยู่ตรงกลาง</translation>
    </message>
    <message>
        <source>Centered vertically</source>
        <translation>จัดกึ่งกลางในแนวตั้ง</translation>
    </message>
    <message>
        <source>Centered horizontally</source>
        <translation>จัดกึ่งกลางแนวนอน</translation>
    </message>
    <message>
        <source>Top left</source>
        <translation>บนซ้าย</translation>
    </message>
    <message>
        <source>Alignment:</source>
        <translation>การจัดตำแหน่ง:</translation>
    </message>
    <message>
        <source>Print on both sides</source>
        <translation>พิมพ์ทั้งสองด้าน</translation>
    </message>
    <message>
        <source>Two-sided:</source>
        <translation>สองด้าน:</translation>
    </message>
    <message>
        <source>Preview</source>
        <extracomment>Heading over the print preview.</extracomment>
        <translation>ดูตัวอย่าง</translation>
    </message>
    <message>
        <source>Previous preview page</source>
        <translation>หน้าตัวอย่างก่อนหน้า</translation>
    </message>
    <message>
        <source>Next preview page</source>
        <translation>หน้าตัวอย่างถัดไป</translation>
    </message>
    <message>
        <source>The printer %1 is no longer available.</source>
        <extracomment>Says that a printer no longer exists, for example because it was removed or left the network. %1 is the printer&apos;s name. Shown in the print preview area after Print or the system dialogue button found it gone, when the dialog has already selected another printer, or Print to file when none is left. Also shown in a message after a print job found it gone, when nothing was printed.</extracomment>
        <translation>เครื่องพิมพ์ %1 ไม่พร้อมใช้งานแล้ว</translation>
    </message>
    <message>
        <source>Copies per sheet: %1</source>
        <extracomment>%1 is rows times columns, for example 8. Each source page is repeated this many times on its own sheet. The Copies control separately repeats the whole job.</extracomment>
        <translation>สำเนาต่อแผ่น: %1</translation>
    </message>
    <message>
        <source>Fit to cell</source>
        <extracomment>Scale option. Fit each source page inside one cell of the repeat grid.</extracomment>
        <translation>พอดีกับช่อง</translation>
    </message>
    <message>
        <source>Dashed guides are not printed</source>
        <extracomment>Preview-only dashed boundaries show grid cells and the printable area.</extracomment>
        <translation>เส้นประนำแนวจะไม่ถูกพิมพ์</translation>
    </message>
    <message>
        <source>Dashed line shows the printable area</source>
        <translation>เส้นประแสดงพื้นที่ที่สามารถพิมพ์ได้</translation>
    </message>
    <message>
        <source>Print using system dialogue…</source>
        <translation>พิมพ์โดยใช้กล่องโต้ตอบของระบบ...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>ยกเลิก</translation>
    </message>
    <message>
        <source>Waiting for the print server to give the settings of %1.</source>
        <extracomment>Shown in the print preview area after the user chose a printer, while the print server has not yet given that printer&apos;s settings, such as its paper sizes, which can take a while for a printer on the network or a print server that does not answer. %1 is the printer&apos;s name. Print waits until then.</extracomment>
        <translation>กำลังรอการตั้งค่าของ %1 จากเซิร์ฟเวอร์การพิมพ์</translation>
    </message>
    <message>
        <source>This document has no pages to print.</source>
        <translation>เอกสารนี้ไม่มีหน้าให้พิมพ์</translation>
    </message>
    <message>
        <source>Choose a printer or print to a PDF file.</source>
        <translation>เลือกเครื่องพิมพ์หรือพิมพ์เป็นไฟล์ PDF</translation>
    </message>
    <message>
        <source>Choose a paper size.</source>
        <extracomment>Shown in the print preview when the printer has no usable default and the user must choose a paper size.</extracomment>
        <translation>เลือกขนาดกระดาษ</translation>
    </message>
    <message>
        <source>Loading…</source>
        <extracomment>Placeholder for the paper size while Mervin loads the selected printer’s settings.</extracomment>
        <translation>กำลังโหลด…</translation>
    </message>
    <message>
        <source>This printer does not support the selected paper size.</source>
        <translation>เครื่องพิมพ์นี้ไม่รองรับขนาดกระดาษที่เลือก</translation>
    </message>
    <message>
        <source>Could not apply the printer settings.</source>
        <extracomment>Shown in the print preview when the printer rejects the combination of settings.</extracomment>
        <translation>ใช้การตั้งค่าเครื่องพิมพ์ไม่ได้</translation>
    </message>
    <message>
        <source>The selected paper size cannot use these printer margins.</source>
        <translation>ขนาดกระดาษที่เลือกไม่สามารถใช้ขอบเครื่องพิมพ์เหล่านี้</translation>
    </message>
    <message>
        <source>Could not check the printer list.</source>
        <extracomment>Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.</extracomment>
        <translation>ตรวจสอบ รายการเครื่องพิมพ์ไม่ได้</translation>
    </message>
    <message>
        <source>No pages selected</source>
        <translation>ไม่ได้เลือกหน้า</translation>
    </message>
    <message>
        <source>Page %1 of %2</source>
        <extracomment>Under the preview: %1 is the page shown, %2 the document&apos;s page count.</extracomment>
        <translation>หน้า%1ของ%2</translation>
    </message>
    <message>
        <source>Page %1 · %2 of %3 selected</source>
        <extracomment>Under the preview: %1 is the page shown, which is number %2 of the %3 pages selected for printing.</extracomment>
        <translation>หน้า %1 · ลำดับที่ %2 จาก %3 หน้าที่เลือก</translation>
    </message>
    <message>
        <source>document</source>
        <extracomment>Default file name, without &quot;.pdf&quot;, when the document has none.</extracomment>
        <translation>เอกสาร</translation>
    </message>
    <message>
        <source>Print to file</source>
        <translation>พิมพ์เป็นไฟล์</translation>
    </message>
    <message>
        <source>PDF files (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>ไฟล์ PDF(*.pdf)</translation>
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
        <translation>ขึ้น</translation>
    </message>
    <message>
        <source>Down</source>
        <extracomment>Key name in the keyboard shortcut list: the down arrow key. Write it as the OS documents it. Left unfinished, the English name shows.</extracomment>
        <translation>ลง</translation>
    </message>
</context>
<context>
    <name>SettingsDialog</name>
    <message>
        <source>Open</source>
        <extracomment>Keyboard shortcut list (verb): open a PDF file.</extracomment>
        <translation>เปิด</translation>
    </message>
    <message>
        <source>Save edits</source>
        <translation>บันทึกการแก้ไข</translation>
    </message>
    <message>
        <source>New window</source>
        <extracomment>Keyboard shortcut list (command): open a new window.</extracomment>
        <translation>หน้าต่างใหม่</translation>
    </message>
    <message>
        <source>New tab</source>
        <translation>แท็บใหม่</translation>
    </message>
    <message>
        <source>Close tab</source>
        <translation>ปิดแท็บ</translation>
    </message>
    <message>
        <source>Reopen closed tab</source>
        <translation>เปิดแท็บที่ปิดไว้อีกครั้ง</translation>
    </message>
    <message>
        <source>Cycle tabs</source>
        <extracomment>Keyboard shortcut list: switch to the next or previous tab.</extracomment>
        <translation>สลับแท็บ</translation>
    </message>
    <message>
        <source>Find</source>
        <extracomment>Keyboard shortcut list (verb): search the document&apos;s text.</extracomment>
        <translation>ค้นหา</translation>
    </message>
    <message>
        <source>Find next / previous</source>
        <translation>ค้นหาถัดไป / ก่อนหน้า</translation>
    </message>
    <message>
        <source>Previous / next page</source>
        <translation>หน้าก่อนหน้า / ถัดไป</translation>
    </message>
    <message>
        <source>Zoom in / out</source>
        <translation>ซูมเข้า / ออก</translation>
    </message>
    <message>
        <source>Fit page / width</source>
        <extracomment>Keyboard shortcut list: fit the whole page, or the page width, to the window.</extracomment>
        <translation>ปรับหน้า/ความกว้าง</translation>
    </message>
    <message>
        <source>Toggle fit page / width</source>
        <extracomment>Keyboard shortcut list: switch between fitting the page and the page width.</extracomment>
        <translation>สลับการปรับหน้า/ความกว้างให้พอดี</translation>
    </message>
    <message>
        <source>Rotate left / right</source>
        <translation>หมุนไปทางซ้าย / ขวา</translation>
    </message>
    <message>
        <source>Copy / Select all</source>
        <extracomment>Keyboard shortcut list (verbs): copy the selected text / select all text.</extracomment>
        <translation>คัดลอก / เลือกทั้งหมด</translation>
    </message>
    <message>
        <source>Comment</source>
        <extracomment>Keyboard shortcut list: turn the comment tool on or off.</extracomment>
        <translation>ความคิดเห็น</translation>
    </message>
    <message>
        <source>OCR selection</source>
        <extracomment>Keyboard shortcut list: recognise the text in a selected region. OCR is optical character recognition.</extracomment>
        <translation>การเลือก OCR</translation>
    </message>
    <message>
        <source>Measure</source>
        <extracomment>Keyboard shortcut list: turn the measuring tool on or off. Use the verb or the word for measuring, in the form that reads naturally in this list.</extracomment>
        <translation>วัด</translation>
    </message>
    <message>
        <source>Fill forms</source>
        <extracomment>Keyboard shortcut list and toolbar tooltip: turn the form filling tool on or off.</extracomment>
        <translation>กรอกแบบฟอร์ม</translation>
    </message>
    <message>
        <source>Print</source>
        <extracomment>Keyboard shortcut list (verb): print the document.</extracomment>
        <translation>พิมพ์</translation>
    </message>
    <message>
        <source>Full screen</source>
        <translation>เต็มหน้าจอ</translation>
    </message>
    <message>
        <source>Settings</source>
        <translation>การตั้งค่า</translation>
    </message>
    <message>
        <source>General</source>
        <extracomment>Settings page title: general settings.</extracomment>
        <translation>ทั่วไป</translation>
    </message>
    <message>
        <source>Appearance</source>
        <translation>รูปลักษณ์</translation>
    </message>
    <message>
        <source>Viewing</source>
        <extracomment>Settings page title: how documents are shown (zoom, scrolling).</extracomment>
        <translation>การแสดงเอกสาร</translation>
    </message>
    <message>
        <source>Annotations</source>
        <extracomment>Settings page title: highlights and comments added to documents.</extracomment>
        <translation>คำอธิบายประกอบ</translation>
    </message>
    <message>
        <source>OCR</source>
        <extracomment>Settings page title. OCR is optical character recognition (text from images).</extracomment>
        <translation>โอซีอาร์</translation>
    </message>
    <message>
        <source>Measuring</source>
        <extracomment>Settings page title: the measuring tool.</extracomment>
        <translation>การวัด</translation>
    </message>
    <message>
        <source>Forms</source>
        <extracomment>Settings page title: fillable PDF forms.</extracomment>
        <translation>แบบฟอร์ม</translation>
    </message>
    <message>
        <source>Keyboard shortcuts</source>
        <translation>แป้นพิมพ์ลัด</translation>
    </message>
    <message>
        <source>Update</source>
        <extracomment>Settings page title and the heading of the group on that page (noun, not a command): keeping Mervin up to date, with automatic updates and update checks.</extracomment>
        <translation>การอัปเดต</translation>
    </message>
    <message>
        <source>About</source>
        <translation>เกี่ยวกับ</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Group title: the language of Mervin&apos;s own text.</extracomment>
        <translation>ภาษา</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>ภาษาที่แสดง:</translation>
    </message>
    <message>
        <source>Mervin will restart.</source>
        <translation>Mervinจะรีสตาร์ท</translation>
    </message>
    <message>
        <source>Opening files</source>
        <translation>การเปิดไฟล์</translation>
    </message>
    <message>
        <source>New tab in current window</source>
        <translation>แท็บใหม่ในหน้าต่างปัจจุบัน</translation>
    </message>
    <message>
        <source>New window</source>
        <comment>where a PDF opens</comment>
        <extracomment>Where a PDF opens: in a new window, not a new tab.</extracomment>
        <translation>หน้าต่างใหม่</translation>
    </message>
    <message>
        <source>When opening a PDF:</source>
        <translation>เมื่อเปิด PDF:</translation>
    </message>
    <message>
        <source>Reopen my tabs when Mervin starts</source>
        <translation>เปิดแท็บของฉันอีกครั้งเมื่อMervinเริ่มทำงาน</translation>
    </message>
    <message>
        <source>Memory and tray</source>
        <translation>หน่วยความจำและถาดระบบ</translation>
    </message>
    <message>
        <source>Unload inactive documents after (minutes)</source>
        <extracomment>Label before a field for a number of minutes, followed by a &quot;Never&quot; checkbox.</extracomment>
        <translation>นำเอกสารที่ไม่ได้ใช้งานออกจากหน่วยความจำหลัง (นาที)</translation>
    </message>
    <message>
        <source>Never</source>
        <extracomment>Checkbox after the minutes field: never unload inactive documents.</extracomment>
        <translation>ไม่เคย</translation>
    </message>
    <message>
        <source>Close to tray</source>
        <extracomment>Checkbox: closing the window keeps Mervin running in the system tray instead of quitting.</extracomment>
        <translation>เมื่อปิดให้ย่อไปที่ถาดระบบ</translation>
    </message>
    <message>
        <source>Keep Mervin running when you close the window. Use Quit Mervin from the tray menu to exit.</source>
        <extracomment>Quit Mervin is the tray menu item of that name.</extracomment>
        <translation>ให้ Mervin ทำงานต่อเมื่อปิดหน้าต่าง หากต้องการออก ให้เลือก ออกจาก Mervin ในเมนูถาดระบบ</translation>
    </message>
    <message>
        <source>Recent files</source>
        <translation>ไฟล์ล่าสุด</translation>
    </message>
    <message>
        <source>Recent files shown:</source>
        <extracomment>Label before a number: how many recent files the Recent page lists.</extracomment>
        <translation>ไฟล์ล่าสุดที่แสดง:</translation>
    </message>
    <message>
        <source>Recent history kept:</source>
        <extracomment>Label before a number: how many recent files Mervin remembers.</extracomment>
        <translation>ประวัติล่าสุดถูกเก็บไว้:</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Where the Recent page&apos;s search looks first: in file names.</extracomment>
        <translation>ชื่อ</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Where the Recent page&apos;s search looks first: in the text inside the files.</extracomment>
        <translation>เนื้อหา</translation>
    </message>
    <message>
        <source>All (names, then contents)</source>
        <translation>ทั้งหมด (ชื่อ ตามด้วยเนื้อหา)</translation>
    </message>
    <message>
        <source>Default search:</source>
        <translation>การค้นหาเริ่มต้น:</translation>
    </message>
    <message>
        <source>Keep removed files in list</source>
        <translation>เก็บไฟล์ที่ถูกลบออกในรายการ</translation>
    </message>
    <message>
        <source>Update automatically at start (every 30 days)</source>
        <extracomment>Settings checkbox. At startup, if 30 days have passed since the last completed check, download and install any new release automatically, then restart the app.</extracomment>
        <translation>อัปเดตอัตโนมัติเมื่อเริ่มโปรแกรม (ทุก 30 วัน)</translation>
    </message>
    <message>
        <source>This copy can&apos;t update itself. &quot;Check for update&quot; shows where to get a new version.</source>
        <extracomment>Check for update is the button below.</extracomment>
        <translation>โปรแกรมชุดนี้อัปเดตตัวเองไม่ได้ เลือก “ตรวจสอบการอัปเดต” เพื่อดูว่าจะดาวน์โหลดเวอร์ชันใหม่ได้จากที่ใด</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>ตรวจสอบการอัปเดต</translation>
    </message>
    <message>
        <source>System integration</source>
        <translation>การรวมระบบ</translation>
    </message>
    <message>
        <source>Set as Default PDF App</source>
        <translation>ตั้งเป็นแอป PDF เริ่มต้น</translation>
    </message>
    <message>
        <source>Disabled while running with --profile</source>
        <extracomment>--profile is a command-line option; keep it as it is.</extracomment>
        <translation>ปิดใช้งานขณะรันด้วย--profile</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervinไม่สามารถตั้งค่าตัวเองเป็นโปรแกรมดู PDF เริ่มต้นของคุณได้โดยอัตโนมัติ

เปิดการตั้งค่าระบบของคุณ → แอปพลิเคชันเริ่มต้น (หรือคลิกขวาที่ PDF → เปิดด้วย) และเลือกMervin PDFสำหรับไฟล์ PDF</translation>
    </message>
    <message>
        <source>Microsoft Store manages updates for this app.</source>
        <extracomment>Settings &gt; Update for a Microsoft Store installation. Microsoft Store handles update checks and installation; updates are not disabled.</extracomment>
        <translation>Microsoft Store จัดการการอัปเดตสำหรับแอปนี้</translation>
    </message>
    <message>
        <source>Open Microsoft Store</source>
        <extracomment>Button in Settings &gt; Update for a Microsoft Store installation. Opens the Microsoft Store app&apos;s updates page; does not itself check for updates.</extracomment>
        <translation>เปิด Microsoft Store</translation>
    </message>
    <message>
        <source>Application</source>
        <extracomment>Group title: the look of Mervin&apos;s windows, as opposed to the document pages.</extracomment>
        <translation>แอปพลิเคชัน</translation>
    </message>
    <message>
        <source>Current version: %1</source>
        <extracomment>%1 is the version of the running Mervin PDF app, such as 1.64.10-rc1.</extracomment>
        <translation>เวอร์ชันปัจจุบัน: %1</translation>
    </message>
    <message>
        <source>Choose accent colour</source>
        <translation>เลือกสีเน้น</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): go back to the default accent colour.</extracomment>
        <translation>รีเซ็ต</translation>
    </message>
    <message>
        <source>Accent colour:</source>
        <translation>สีเน้น:</translation>
    </message>
    <message>
        <source>Use the system accent colour</source>
        <translation>ใช้สีเน้นของระบบ</translation>
    </message>
    <message>
        <source>Document</source>
        <extracomment>Group title: how document pages are coloured.</extracomment>
        <translation>เอกสาร</translation>
    </message>
    <message>
        <source>Comfort darkens the page and keeps photos readable.</source>
        <extracomment>Comfort is the name of a document theme above.</extracomment>
        <translation>ธีมความสบายทำให้หน้ามืดลงและคงความชัดเจนของรูปภาพ</translation>
    </message>
    <message>
        <source>Fit Width</source>
        <extracomment>Default zoom choice: scale the page so its width fits the window.</extracomment>
        <translation>พอดีความกว้าง</translation>
    </message>
    <message>
        <source>Fit Page</source>
        <extracomment>Default zoom choice: scale the page so the whole page fits the window.</extracomment>
        <translation>พอดีหน้า</translation>
    </message>
    <message>
        <source>Default zoom:</source>
        <translation>การซูมเริ่มต้น:</translation>
    </message>
    <message>
        <source>Continuous scroll</source>
        <translation>เลื่อนอย่างต่อเนื่อง</translation>
    </message>
    <message>
        <source>Single page</source>
        <translation>หน้าเดียว</translation>
    </message>
    <message>
        <source>Default scrolling:</source>
        <translation>การเลื่อนเริ่มต้น:</translation>
    </message>
    <message>
        <source>Show pages as two-page spreads</source>
        <translation>แสดงหน้าคู่กันทีละสองหน้า</translation>
    </message>
    <message>
        <source>Default highlight colour:</source>
        <translation>สีไฮไลต์เริ่มต้น:</translation>
    </message>
    <message>
        <source>Colour applied to new highlights and comments</source>
        <translation>ใช้สีกับไฮไลต์และความคิดเห็นใหม่</translation>
    </message>
    <message>
        <source>Author name:</source>
        <translation>ชื่อผู้แต่ง:</translation>
    </message>
    <message>
        <source>Default language:</source>
        <extracomment>The language OCR reads text in unless the user picks another.</extracomment>
        <translation>ภาษาเริ่มต้น:</translation>
    </message>
    <message>
        <source>Installed languages</source>
        <translation>ภาษาที่ติดตั้ง</translation>
    </message>
    <message>
        <source>Add Languages...</source>
        <translation>เพิ่มภาษา...</translation>
    </message>
    <message>
        <source>Open Folder</source>
        <extracomment>Button: open the folder that holds the OCR language files.</extracomment>
        <translation>เปิดโฟลเดอร์</translation>
    </message>
    <message>
        <source>Snap to vertices &amp;&amp; edges</source>
        <extracomment>&quot;&amp;&amp;&quot; shows as a single &quot;&amp;&quot;.</extracomment>
        <translation>ยึดจุดกับจุดยอด &amp;&amp; ขอบ</translation>
    </message>
    <message>
        <source>Snap endpoints to the drawing&apos;s lines for precise picks on CAD geometry</source>
        <translation>สแน็ปจุดสิ้นสุดไปที่เส้นของรูปวาดเพื่อการเลือกที่แม่นยำบนเรขาคณิต CAD</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type (noun): a straight distance between two points.</extracomment>
        <translation>ระยะทาง</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type (noun): the length of a line with several segments.</extracomment>
        <translation>เส้นหลายช่วง</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type (noun): the area of a polygon.</extracomment>
        <translation>พื้นที่</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type (noun): the angle between two lines.</extracomment>
        <translation>มุม</translation>
    </message>
    <message>
        <source>Default type:</source>
        <extracomment>The measurement type a new measuring tool starts with.</extracomment>
        <translation>ประเภทเริ่มต้น:</translation>
    </message>
    <message>
        <source>Default unit:</source>
        <translation>หน่วยเริ่มต้น:</translation>
    </message>
    <message>
        <source>Decimal places:</source>
        <translation>ตำแหน่งทศนิยม:</translation>
    </message>
    <message>
        <source>Line width:</source>
        <translation>ความกว้างของเส้น:</translation>
    </message>
    <message>
        <source>Open documents with forms in Fill Forms mode</source>
        <translation>เปิดเอกสารด้วยแบบฟอร์มในโหมดกรอกแบบฟอร์ม</translation>
    </message>
    <message>
        <source>Automatically enter Fill Forms mode when a PDF has fillable fields</source>
        <translation>เข้าสู่โหมดกรอกแบบฟอร์มโดยอัตโนมัติเมื่อ PDF มีช่องกรอกข้อมูล</translation>
    </message>
    <message>
        <source>Highlight fillable form fields</source>
        <translation>เน้นช่องแบบฟอร์มที่กรอกได้</translation>
    </message>
    <message>
        <source>Tint fillable form fields while the Fill Forms tool is active</source>
        <translation>แต้มสีช่องแบบฟอร์มที่กรอกได้ในขณะที่เครื่องมือกรอกแบบฟอร์มทำงานอยู่</translation>
    </message>
    <message>
        <source>Version %1</source>
        <extracomment>%1 is the version number, such as 1.64.13.</extracomment>
        <translation>เวอร์ชัน%1</translation>
    </message>
    <message>
        <source>&lt;p&gt;Mervin PDF is free software under the GNU AGPL v3, with no warranty.&lt;/p&gt;&lt;p&gt;&lt;b&gt;Open-source components&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (dynamically linked; libraries may be replaced).&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 or commercial. Rendering, text, OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0. Security &amp;amp; page operations.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0, and &lt;b&gt;Leptonica&lt;/b&gt;: BSD. Selection OCR.&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. Configuration file.&lt;/li&gt;&lt;li&gt;Bundled by MuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;See &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; for full licence texts.&lt;/p&gt;</source>
        <extracomment>Licence notice. Keep the HTML tags, the component and licence names, and THIRD_PARTY_LICENSES.md as they are.</extracomment>
        <translation>&lt;p&gt;Mervin PDF เป็นซอฟต์แวร์เสรีภายใต้ GNU AGPL v3 โดยไม่มีการรับประกัน&lt;/p&gt;&lt;p&gt;&lt;b&gt;ส่วนประกอบโอเพ่นซอร์ส&lt;/b&gt;&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Qt 6&lt;/b&gt;: GNU LGPL v3 (เชื่อมโยงแบบไดนามิก ไลบรารีอาจถูกแทนที่)&lt;/li&gt;&lt;li&gt;&lt;b&gt;MuPDF&lt;/b&gt; (Artifex): GNU AGPL v3 หรือเชิงพาณิชย์ การเรนเดอร์ ข้อความ OCR&lt;/li&gt;&lt;li&gt;&lt;b&gt;qpdf&lt;/b&gt;: Apache 2.0 ความปลอดภัยและการทำงานของเพจ&lt;/li&gt;&lt;li&gt;&lt;b&gt;Tesseract&lt;/b&gt;: Apache 2.0 และ &lt;b&gt;Leptonica&lt;/b&gt;: BSD. OCR ในพื้นที่ที่เลือก&lt;/li&gt;&lt;li&gt;&lt;b&gt;toml++&lt;/b&gt;: MIT. ไฟล์การตั้งค่า&lt;/li&gt;&lt;li&gt;บันเดิลโดยMuPDF: FreeType, HarfBuzz, libjpeg-turbo, OpenJPEG, jbig2dec (AGPL), zlib&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;ดู &lt;i&gt;THIRD_PARTY_LICENSES.md&lt;/i&gt; สำหรับข้อความสัญญาอนุญาตฉบับเต็ม&lt;/p&gt;</translation>
    </message>
    <message>
        <source>Enter 1 to %1 whole minutes, or check Never.</source>
        <extracomment>%1 is the largest number of minutes allowed. Never is the checkbox of that name.</extracomment>
        <translation>ป้อนจำนวนนาทีเป็นจำนวนเต็มตั้งแต่ 1 ถึง %1 หรือเลือก ไม่เคย</translation>
    </message>
    <message>
        <source>Keep documents loaded, including in the tray.</source>
        <translation>เก็บเอกสารไว้ในหน่วยความจำแม้โปรแกรมอยู่ในถาดระบบ</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the settings.

%1</source>
        <translation>ไม่สามารถบันทึกการตั้งค่าได้

%1</translation>
    </message>
    <message>
        <source>Never checked</source>
        <translation>ไม่เคยตรวจสอบ</translation>
    </message>
    <message>
        <source>Last checked %1</source>
        <extracomment>%1 is the date of the last update check, such as &quot;2 October 2026&quot;.</extracomment>
        <translation>ตรวจสอบล่าสุด%1</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown in the OCR language picker when no language is installed.</extracomment>
        <translation>ไม่มี</translation>
    </message>
    <message>
        <source>OCR needs at least one language</source>
        <translation>OCR ต้องการอย่างน้อยหนึ่งภาษา</translation>
    </message>
    <message>
        <source>Remove %1</source>
        <extracomment>Tooltip of a delete button. %1 is the name of an OCR language, such as Swedish.</extracomment>
        <translation>ลบ%1</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>ไม่มีการติดตั้งภาษา OCR</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>ลบภาษา OCR</translation>
    </message>
    <message>
        <source>Remove %1? You can download it again with Add Languages.</source>
        <extracomment>%1 is the name of an OCR language. Add Languages is the button of that name.</extracomment>
        <translation>ลบ%1ออก ? คุณสามารถดาวน์โหลดได้อีกครั้งด้วยการเพิ่มภาษา</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is the name of an OCR language.</extracomment>
        <translation>ไม่สามารถลบ%1ออกจากโฟลเดอร์ภาษา OCR</translation>
    </message>
</context>
<context>
    <name>UiLanguage</name>
    <message>
        <source>English</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อังกฤษ</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อาหรับ</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อาเซอร์ไบจาน</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เบลารุส</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>บัลแกเรีย</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>บอสเนีย</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>คาตาลัน</translation>
    </message>
    <message>
        <source>Montenegrin</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ภาษามอนเตเนโกร</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เช็ก</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เดนมาร์ก</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เยอรมัน</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>กรีก</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>สเปน</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เอสโตเนีย</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ฟินแลนด์</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ฝรั่งเศส</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ไอริช</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ฮินดี</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โครเอเชีย</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ฮังการี</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อาร์เมเนีย</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อินโดนีเซีย</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ไอซ์แลนด์</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>อิตาลี</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ญี่ปุ่น</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>จอร์เจีย</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>คาซัค</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เกาหลี</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ลักเซมเบิร์ก</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ลิทัวเนีย</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ลัตเวีย</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>มาซิโดเนีย</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>มอลตา</translation>
    </message>
    <message>
        <source>Norwegian Bokmål</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>นอร์เวย์บุคมอล</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ดัตช์</translation>
    </message>
    <message>
        <source>Norwegian Nynorsk</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>นอร์เวย์นีนอสก์</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โปแลนด์</translation>
    </message>
    <message>
        <source>Portuguese, Brazil</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โปรตุเกส (บราซิล)</translation>
    </message>
    <message>
        <source>Portuguese, Portugal</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โปรตุเกส (โปรตุเกส)</translation>
    </message>
    <message>
        <source>Romansh</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โรแมนซ์</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>โรมาเนีย</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>รัสเซีย</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>สโลวัก</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>สโลวีเนีย</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>แอลเบเนีย</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เซอร์เบีย</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>สวีเดน</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ไทย</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ตุรกี</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>ยูเครน</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>เวียดนาม</translation>
    </message>
    <message>
        <source>Chinese, Simplified</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>จีน (ตัวย่อ)</translation>
    </message>
    <message>
        <source>Chinese, Traditional</source>
        <extracomment>Language name. The language picker&apos;s search finds a language by this name too.</extracomment>
        <translation>จีน (ตัวเต็ม)</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPanel</name>
    <message>
        <source>Comment</source>
        <extracomment>Title of the comment tool panel, and its button that drops a sticky-note comment on the page.</extracomment>
        <translation>ความคิดเห็น</translation>
    </message>
    <message>
        <source>Close comment tool</source>
        <translation>ปิดเครื่องมือแสดงความคิดเห็น</translation>
    </message>
    <message>
        <source>Select</source>
        <extracomment>Mode button (a verb). Clicks select text and make no annotation.</extracomment>
        <translation>เลือก</translation>
    </message>
    <message>
        <source>Pointer: select and copy text (no annotation)</source>
        <translation>ตัวชี้: เลือกและคัดลอกข้อความ (ไม่มีคำอธิบายประกอบ)</translation>
    </message>
    <message>
        <source>Click the page to drop a sticky-note comment</source>
        <translation>คลิกที่หน้าเพื่อเพิ่มความคิดเห็นแบบโน้ต</translation>
    </message>
    <message>
        <source>Highlight</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>ไฮไลท์</translation>
    </message>
    <message>
        <source>Highlight the selected text</source>
        <translation>ไฮไลท์ข้อความที่เลือก</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>ขีดเส้นใต้</translation>
    </message>
    <message>
        <source>Underline the selected text</source>
        <translation>ขีดเส้นใต้ข้อความที่เลือก</translation>
    </message>
    <message>
        <source>Strike out</source>
        <extracomment>Markup style button (a verb).</extracomment>
        <translation>ขีดฆ่า</translation>
    </message>
    <message>
        <source>Strike out the selected text</source>
        <translation>ขีดทับข้อความที่เลือก</translation>
    </message>
</context>
<context>
    <name>mervin::AnnotPopup</name>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes the annotation card (verb).</extracomment>
        <translation>ปิด</translation>
    </message>
    <message>
        <source>Add a comment…</source>
        <translation>เพิ่มความคิดเห็น...</translation>
    </message>
    <message>
        <source>Delete annotation</source>
        <translation>ลบคำอธิบายประกอบ</translation>
    </message>
    <message>
        <source>Annotation</source>
        <extracomment>Header of an annotation&apos;s card when the annotation names no author.</extracomment>
        <translation>คำอธิบายประกอบ</translation>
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
        <translation>ปรับเทียบ</translation>
    </message>
    <message>
        <source>Enter the real length of the line you drew to set the drawing scale.</source>
        <translation>ป้อนความยาวจริงของเส้นที่คุณวาดเพื่อกำหนดมาตราส่วนของแบบ</translation>
    </message>
    <message>
        <source>Known length:</source>
        <extracomment>Label before a number field and a unit picker: the real length of the line the user drew.</extracomment>
        <translation>ความยาวที่ทราบ:</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Window title (verb): type the drawing scale as a ratio.</extracomment>
        <translation>ตั้งมาตราส่วน</translation>
    </message>
    <message>
        <source>Set the drawing scale by typing a scale ratio.</source>
        <translation>ตั้งค่ามาตราส่วนการวาดภาพโดยการพิมพ์อัตราส่วนมาตราส่วน</translation>
    </message>
    <message>
        <source>Scale ratio 1 :</source>
        <extracomment>Label directly before a number field N. Together they read as the ratio &quot;1 : N&quot;, such as &quot;Scale ratio 1 : 100&quot; (1 unit on paper is N real units). Keep &quot;1 :&quot; at the end so the number follows it.</extracomment>
        <translation>อัตราส่วนมาตราส่วน 1 :</translation>
    </message>
</context>
<context>
    <name>mervin::CommentsSidebar</name>
    <message>
        <source>Highlight</source>
        <extracomment>Noun naming an annotation kind, highlighted text.</extracomment>
        <translation>ไฮไลท์</translation>
    </message>
    <message>
        <source>Underline</source>
        <extracomment>Noun naming an annotation kind, underlined text.</extracomment>
        <translation>ขีดเส้นใต้</translation>
    </message>
    <message>
        <source>Strike-out</source>
        <extracomment>Noun naming an annotation kind, struck-out text.</extracomment>
        <translation>ขีดฆ่าออก</translation>
    </message>
    <message>
        <source>Note</source>
        <extracomment>Noun naming an annotation kind, a sticky note.</extracomment>
        <translation>หมายเหตุ</translation>
    </message>
    <message>
        <source>Annotation</source>
        <translation>คำอธิบายประกอบ</translation>
    </message>
    <message>
        <source>No annotations yet.

Use the Highlight or Comment tool to add some.</source>
        <extracomment>&quot;Comment&quot; names the toolbar tool for highlights and sticky notes, and &quot;Highlight&quot; a style in it. Use their translations here.</extracomment>
        <translation>ยังไม่มีคำอธิบายประกอบ

ใช้เครื่องมือไฮไลต์หรือแสดงความคิดเห็นเพื่อเพิ่มบางส่วน</translation>
    </message>
    <message>
        <source>p.%1  %2</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment text.</extracomment>
        <translation>หน้า %1  %2</translation>
    </message>
    <message>
        <source>p.%1  %2 · %3</source>
        <extracomment>A row in the comments list. &quot;p.&quot; is short for page. %1 is the page number, %2 the comment&apos;s author, %3 the comment text.</extracomment>
        <translation>หน้า %1  %2 · %3</translation>
    </message>
</context>
<context>
    <name>mervin::Document</name>
    <message>
        <source>Could not write the PDF.</source>
        <translation>ไม่สามารถเขียน PDF ได้</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentOutput</name>
    <message>
        <source>Could not create a temporary document.</source>
        <translation>ไม่สามารถสร้างเอกสารชั่วคราวได้</translation>
    </message>
</context>
<context>
    <name>mervin::DocumentThemePicker</name>
    <message>
        <source>Document theme</source>
        <translation>ธีมเอกสาร</translation>
    </message>
    <message>
        <source>Traditional</source>
        <extracomment>Document theme name: pages as authored, on white paper.</extracomment>
        <translation>แบบดั้งเดิม</translation>
    </message>
    <message>
        <source>Comfort</source>
        <extracomment>Document theme name: dark grey pages that are easy on the eyes, with readable photos.</extracomment>
        <translation>ความสบาย</translation>
    </message>
    <message>
        <source>Inverted</source>
        <extracomment>Document theme name: black pages with all colours inverted.</extracomment>
        <translation>กลับด้าน</translation>
    </message>
    <message>
        <source>White paper, dark text and pictures in their original colours</source>
        <translation>กระดาษสีขาว ข้อความสีเข้ม และรูปภาพในสีดั้งเดิม</translation>
    </message>
    <message>
        <source>Dark grey paper, light text and readable photos</source>
        <translation>กระดาษสีเทาเข้ม ข้อความสว่าง และภาพถ่ายที่อ่านได้</translation>
    </message>
    <message>
        <source>Black paper, light text and inverted picture colours</source>
        <translation>กระดาษสีดำ ข้อความสีอ่อน และสีของภาพกลับด้าน</translation>
    </message>
    <message>
        <source>Follow UI theme</source>
        <extracomment>Document theme choice: dark pages with a dark UI theme, light pages with a light one.</extracomment>
        <translation>ทำตามธีม UI</translation>
    </message>
</context>
<context>
    <name>mervin::ExportMeasureDialog</name>
    <message>
        <source>Export with Measurements</source>
        <translation>ส่งออกพร้อมการวัด</translation>
    </message>
    <message>
        <source>This document contains Mervin PDF measurements.
When you export a copy, the measurements are added to the PDF.
These exported measurements are non-editable.
The exported file is viewable in any PDF viewer.</source>
        <extracomment>One sentence per line. Keep the line breaks.</extracomment>
        <translation>เอกสารนี้มีการวัดMervin PDF
เมื่อคุณส่งออกสำเนา การวัดจะถูกเพิ่มลงใน PDF
การวัดที่ส่งออกเหล่านี้ไม่สามารถแก้ไขได้
ไฟล์ที่ส่งออกสามารถดูได้ในโปรแกรมดู PDF ใดๆ</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractDialog</name>
    <message>
        <source>Delete pages from %1</source>
        <extracomment>Title of the Delete pages window. %1 is the document&apos;s file name, like &quot;report.pdf&quot;. The window writes a new file without the chosen pages.</extracomment>
        <translation>ลบหน้าจาก %1</translation>
    </message>
    <message>
        <source>Extract Pages</source>
        <translation>แยกหน้า</translation>
    </message>
    <message>
        <source>Pages</source>
        <extracomment>Column caption over the page range fields. The next label, &quot;of %1&quot;, follows it in a lighter style and reads &quot;Pages of 31&quot;.</extracomment>
        <translation>หน้า</translation>
    </message>
    <message>
        <source>&amp;Add Range</source>
        <extracomment>Button: adds an empty row below the selected one.</extracomment>
        <translation>&amp;เพิ่มช่วง</translation>
    </message>
    <message>
        <source>Move &amp;Up</source>
        <translation>&amp;เลื่อนขึ้น</translation>
    </message>
    <message>
        <source>Move &amp;Down</source>
        <translation>&amp;เลื่อนลง</translation>
    </message>
    <message>
        <source>&amp;Remove</source>
        <extracomment>Button: removes the selected row.</extracomment>
        <translation>&amp;ลบ</translation>
    </message>
    <message>
        <source>Delete Page</source>
        <extracomment>Context menu item of a page in the Delete pages strip. It marks the page to be left out of the new file.</extracomment>
        <translation>ลบหน้านี้</translation>
    </message>
    <message>
        <source>Keep Page</source>
        <extracomment>Context menu item of a page marked for deletion in the Delete pages strip. It takes the mark away, so the new file keeps the page.</extracomment>
        <translation>เก็บหน้านี้ไว้</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Context menu item of a page in the strip: takes it out of the extract.</extracomment>
        <translation>ลบ</translation>
    </message>
    <message>
        <source>Pass&amp;word:</source>
        <translation>&amp;รหัสผ่าน:</translation>
    </message>
    <message>
        <source>This PDF is encrypted</source>
        <translation>PDF นี้ถูกเข้ารหัส</translation>
    </message>
    <message>
        <source>&amp;Save as:</source>
        <translation>&amp;บันทึกเป็น:</translation>
    </message>
    <message>
        <source>&amp;Browse…</source>
        <translation>&amp;เรียกดู...</translation>
    </message>
    <message>
        <source>&amp;Open when done</source>
        <translation>&amp;เปิดเมื่อเสร็จสิ้น</translation>
    </message>
    <message>
        <source>Delete pages</source>
        <extracomment>Button: writes a new file without the listed pages. The original file keeps every page.</extracomment>
        <translation>ลบหน้า</translation>
    </message>
    <message>
        <source>Extract</source>
        <extracomment>Button: writes the extracted pages to a new file.</extracomment>
        <translation>แยก</translation>
    </message>
    <message>
        <source>e.g. 5-7</source>
        <translation>เช่น 5-7</translation>
    </message>
    <message>
        <source>One page or range, like 5 or 5-7.</source>
        <translation>หนึ่งหน้าหรือช่วง เช่น 5 หรือ 5-7</translation>
    </message>
    <message>
        <source>Show Pages %1</source>
        <extracomment>Context menu item of a tile standing in for hidden pages. %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>แสดงหน้า %1</translation>
    </message>
    <message>
        <source>of %1</source>
        <extracomment>Follows the &quot;Pages&quot; column caption, reading &quot;Pages of 31&quot;. %1 is the source document&apos;s page count.</extracomment>
        <translation>จาก %1</translation>
    </message>
    <message>
        <source>%1 Unsaved changes are not included.</source>
        <extracomment>%1 is the result sentence, like &quot;Result: 4 pages, in the order shown.&quot;</extracomment>
        <translation>%1 การเปลี่ยนแปลงที่ยังไม่ได้บันทึกจะไม่รวมอยู่ด้วย</translation>
    </message>
    <message>
        <source>This PDF cannot be read for deleting pages.</source>
        <extracomment>The viewer shows the document, but qpdf, which writes the new file, cannot read it.</extracomment>
        <translation>PDF นี้ไม่สามารถอ่านเพื่อลบหน้าได้</translation>
    </message>
    <message>
        <source>This PDF cannot be read for extraction.</source>
        <translation>PDF นี้ไม่สามารถอ่านเพื่อแยกออกมาได้</translation>
    </message>
    <message>
        <source>Enter the password for this PDF.</source>
        <translation>ป้อนรหัสผ่านสำหรับ PDF นี้</translation>
    </message>
    <message>
        <source>That password is not correct.</source>
        <translation>รหัสผ่านนั้นไม่ถูกต้อง</translation>
    </message>
    <message>
        <source>Save Edited Copy</source>
        <extracomment>Title of the file picker for the new file Delete pages writes.</extracomment>
        <translation>บันทึกสำเนาที่แก้ไข</translation>
    </message>
    <message>
        <source>Save Extracted Pages</source>
        <translation>บันทึกหน้าที่แยกออกมา</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot;.</extracomment>
        <translation>เอกสาร PDF(*.pdf)</translation>
    </message>
    <message>
        <source>The page count changed. Check the ranges and try again.</source>
        <extracomment>The source file changed its number of pages after the dialog&apos;s initial probe. The user&apos;s ranges remain and need another review.</extracomment>
        <translation>จำนวนหน้าเปลี่ยนไป ตรวจสอบช่วงหน้าแล้วลองอีกครั้ง</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; มีอยู่แล้ว แทนที่มัน?</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Delete pages again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name. &quot;Delete pages&quot; is the button&apos;s text.</extracomment>
        <translation>ไม่สามารถเขียน &quot;%1&quot; ได้ หากไฟล์นี้เปิดอยู่ในโปรแกรมอื่น ให้ปิดไฟล์แล้วกด ลบหน้า อีกครั้ง หรือเลือกชื่ออื่น</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Extract again, or choose another name.</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>ไม่สามารถเขียน &quot;%1&quot; ได้ หากไฟล์นี้เปิดอยู่ในโปรแกรมอื่น ให้ปิดไฟล์แล้วกด แยก อีกครั้ง หรือเลือกชื่ออื่น</translation>
    </message>
</context>
<context>
    <name>mervin::ExtractPlan</name>
    <message>
        <source>Enter a page or range, like 5-7.</source>
        <translation>ป้อนหน้าหรือช่วง เช่น 5-7</translation>
    </message>
    <message>
        <source>Result: 1 page.</source>
        <translation>ผลลัพธ์: 1 หน้า</translation>
    </message>
    <message>
        <source>Add a range of pages to extract.</source>
        <translation>เพิ่มช่วงของหน้าที่จะแยก</translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence saying what is wrong with it.</extracomment>
        <translation>แถว %1: %2</translation>
    </message>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of a page in the extract strip: %1 is its page number.</extracomment>
        <translation>หน้า%1</translation>
    </message>
    <message>
        <source>Page %1 becomes page %2 of the extract.</source>
        <extracomment>%1 is the page number in the source document, %2 its position in the new file.</extracomment>
        <translation>หน้า %1 จะเป็นหน้า %2 ในไฟล์ที่แยกออกมา</translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s), in the order shown.</source>
        <translation>
            <numerusform>ผลลัพธ์: %n หน้า ตามลำดับที่แสดง</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n of %1 page(s) remain (%2).</source>
        <extracomment>Result line of Delete pages, under the page strip. %n is how many pages the new file keeps, %1 the document&apos;s page count, %2 the pages that remain as ranges, like &quot;1, 3-4&quot;. In English the verb follows %n: &quot;1 of 6 pages remains&quot;, &quot;3 of 6 pages remain&quot;.</extracomment>
        <translation>
            <numerusform>ผลลัพธ์: เหลือ %n จาก %1 หน้า (%2)</numerusform>
        </translation>
    </message>
    <message>
        <source>Click the pages to delete, or add a range.</source>
        <extracomment>Delete pages with no rows left. Clicking a page in the strip below marks it for deletion; &quot;add a range&quot; refers to the Add Range button.</extracomment>
        <translation>คลิกหน้าที่จะลบ หรือเพิ่มช่วง</translation>
    </message>
    <message>
        <source>Page %1 will be deleted. Click to keep it.</source>
        <extracomment>Tooltip of a page struck out in the Delete pages strip. %1 is its page number. The original file keeps it; only the new file leaves it out.</extracomment>
        <translation>หน้า %1 จะถูกลบ คลิกเพื่อเก็บไว้</translation>
    </message>
    <message>
        <source>Click to delete page %1.</source>
        <extracomment>Tooltip of a page in the Delete pages strip. %1 is its page number.</extracomment>
        <translation>คลิกเพื่อลบหน้า %1</translation>
    </message>
    <message numerus="yes">
        <source>Pages %1 (%n page(s)). Click to show them.</source>
        <extracomment>Tooltip of a tile standing in for hidden pages: %1 is their range, like &quot;14-30&quot;.</extracomment>
        <translation>
            <numerusform>หน้า %1 (%n หน้า) คลิกเพื่อแสดง</numerusform>
        </translation>
    </message>
    <message>
        <source>Choose where to save the edited copy.</source>
        <extracomment>Delete pages with an empty Save as field. The edited copy is the new file without the deleted pages.</extracomment>
        <translation>เลือกตำแหน่งที่จะบันทึกสำเนาที่แก้ไข</translation>
    </message>
    <message>
        <source>Choose where to save the extracted pages.</source>
        <translation>เลือกตำแหน่งที่จะบันทึกหน้าที่แยกออกมา</translation>
    </message>
    <message>
        <source>That is a folder. Add a file name.</source>
        <translation>นั่นคือโฟลเดอร์ เพิ่มชื่อไฟล์</translation>
    </message>
    <message>
        <source>That folder does not exist.</source>
        <translation>ไม่มีโฟลเดอร์นั้นอยู่</translation>
    </message>
    <message>
        <source>The edited copy cannot replace the document it comes from.</source>
        <extracomment>Delete pages always writes a new file and never changes the original.</extracomment>
        <translation>สำเนาที่แก้ไขไม่สามารถเขียนทับเอกสารต้นฉบับได้</translation>
    </message>
    <message>
        <source>The extract cannot replace the document it comes from.</source>
        <translation>ไฟล์ที่แยกออกมาไม่สามารถเขียนทับเอกสารต้นฉบับได้</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>ไฟล์นั้นเปิดอยู่ในแท็บ เลือกชื่ออื่น</translation>
    </message>
    <message numerus="yes">
        <source>Deleted %n page(s) in a copy saved as %1</source>
        <extracomment>Status bar message after Delete pages wrote its new file. %n is how many pages it left out, %1 the new file&apos;s name. The original is unchanged.</extracomment>
        <translation>
            <numerusform>ลบ %n หน้าในสำเนาที่บันทึกเป็น %1 แล้ว</numerusform>
        </translation>
    </message>
    <message>
        <source>Extracted page %1 to %2</source>
        <extracomment>%1 is the page number, %2 the new file&apos;s name.</extracomment>
        <translation>แยกหน้า %1 ไปยัง %2 แล้ว</translation>
    </message>
    <message numerus="yes">
        <source>Extracted %n page(s) to %1</source>
        <extracomment>%1 is the new file&apos;s name.</extracomment>
        <translation>
            <numerusform>แยก %n หน้าไปยัง %1 แล้ว</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::ExtractStrip</name>
    <message>
        <source>Remove</source>
        <extracomment>Tooltip of the close button on a page in the strip: takes it out of the extract.</extracomment>
        <translation>ลบ</translation>
    </message>
</context>
<context>
    <name>mervin::FileContextMenu</name>
    <message>
        <source>Copy file</source>
        <extracomment>Menu item that puts the file itself on the clipboard, to paste in a file manager.</extracomment>
        <translation>คัดลอกไฟล์</translation>
    </message>
    <message>
        <source>Open folder</source>
        <extracomment>Menu item that shows the folder holding the file.</extracomment>
        <translation>เปิดโฟลเดอร์</translation>
    </message>
    <message>
        <source>Copy file path</source>
        <translation>คัดลอกเส้นทางไฟล์</translation>
    </message>
    <message>
        <source>Copy folder path</source>
        <translation>คัดลอกเส้นทางโฟลเดอร์</translation>
    </message>
    <message>
        <source>Could not copy &quot;%1&quot;: the file no longer exists.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>ไม่สามารถคัดลอก &quot;%1&quot;: ไม่มีไฟล์นี้อีกต่อไป</translation>
    </message>
</context>
<context>
    <name>mervin::FindCard</name>
    <message>
        <source>Find in document</source>
        <translation>ค้นหาในเอกสาร</translation>
    </message>
    <message>
        <source>Previous match (Shift+Enter)</source>
        <extracomment>Go to the previous occurrence of the search text. Match means a search result.</extracomment>
        <translation>ผลการค้นหาก่อนหน้า (Shift+Enter)</translation>
    </message>
    <message>
        <source>Next match (Enter)</source>
        <extracomment>Go to the next occurrence of the search text. Match means a search result.</extracomment>
        <translation>ผลการค้นหาถัดไป (Enter)</translation>
    </message>
    <message>
        <source>Match case</source>
        <extracomment>Search option. Distinguish uppercase and lowercase letters.</extracomment>
        <translation>แยกตัวพิมพ์ใหญ่และเล็ก</translation>
    </message>
    <message>
        <source>Whole word</source>
        <translation>ทั้งคำ</translation>
    </message>
    <message>
        <source>Close (Esc)</source>
        <translation>ปิด (Esc)</translation>
    </message>
    <message>
        <source>No results</source>
        <translation>ไม่มีผลลัพธ์</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Match counter in the find field. %1 is the current match, %2 the number of matches.</extracomment>
        <translation>%1 จาก %2</translation>
    </message>
</context>
<context>
    <name>mervin::FirstRunDialog</name>
    <message>
        <source>Welcome to Mervin PDF</source>
        <translation>ยินดีต้อนรับสู่Mervin PDF</translation>
    </message>
    <message>
        <source>Display language:</source>
        <translation>ภาษาที่แสดง:</translation>
    </message>
    <message>
        <source>Display language</source>
        <extracomment>Accessible name of the picker for the language of Mervin&apos;s own text.</extracomment>
        <translation>ภาษาที่แสดง</translation>
    </message>
    <message>
        <source>Download OCR</source>
        <extracomment>First-run checkbox. Download the best OCR language models for the selected display language and OS language after Continue. OCR means text recognition.</extracomment>
        <translation>ดาวน์โหลด OCR</translation>
    </message>
    <message>
        <source>Make Mervin PDF my default PDF viewer</source>
        <translation>ทำให้Mervin PDFเป็นโปรแกรมอ่าน PDF เริ่มต้นของฉัน</translation>
    </message>
    <message>
        <source>Windows Settings opens so you can confirm.</source>
        <extracomment>Shown under the default PDF viewer checkbox. Windows Settings is the system app.</extracomment>
        <translation>การตั้งค่า Windows จะเปิดขึ้นเพื่อให้คุณยืนยันได้</translation>
    </message>
    <message>
        <source>Continue</source>
        <translation>ดำเนินการต่อ</translation>
    </message>
    <message>
        <source>Mervin couldn&apos;t set itself as your default PDF viewer automatically.

Open your system&apos;s Settings → Default Applications (or right-click a PDF → Open With) and choose Mervin PDF for PDF files.</source>
        <translation>Mervinไม่สามารถตั้งค่าตัวเองเป็นโปรแกรมดู PDF เริ่มต้นของคุณได้โดยอัตโนมัติ

เปิดการตั้งค่าระบบของคุณ → แอปพลิเคชันเริ่มต้น (หรือคลิกขวาที่ PDF → เปิดด้วย) และเลือกMervin PDFสำหรับไฟล์ PDF</translation>
    </message>
</context>
<context>
    <name>mervin::LanguageCombo</name>
    <message>
        <source>Search languages</source>
        <translation>ค้นหาภาษา</translation>
    </message>
    <message>
        <source>Languages</source>
        <extracomment>Accessible name of the list of UI languages below the search field.</extracomment>
        <translation>ภาษา</translation>
    </message>
</context>
<context>
    <name>mervin::ManageLanguagesDialog</name>
    <message>
        <source>Manage OCR Languages</source>
        <translation>จัดการภาษา OCR</translation>
    </message>
    <message>
        <source>Default language</source>
        <extracomment>Label for the OCR language that new OCR selections start with.</extracomment>
        <translation>ภาษาเริ่มต้น</translation>
    </message>
    <message>
        <source>Default OCR language</source>
        <translation>ภาษา OCR เริ่มต้น</translation>
    </message>
    <message>
        <source>Available - best models</source>
        <extracomment>Column heading. The list holds Tesseract&apos;s best-quality OCR models.</extracomment>
        <translation>พร้อมใช้งาน - โมเดลคุณภาพสูงสุด</translation>
    </message>
    <message>
        <source>Search languages or codes</source>
        <translation>ค้นหาภาษาหรือรหัส</translation>
    </message>
    <message>
        <source>Search available OCR languages</source>
        <translation>ค้นหาภาษา OCR ที่มี</translation>
    </message>
    <message>
        <source>Loading best-quality language models...</source>
        <translation>กำลังโหลดโมเดลภาษาคุณภาพดีที่สุด...</translation>
    </message>
    <message>
        <source>Language catalog unavailable</source>
        <translation>แค็ตตาล็อกภาษาไม่พร้อมใช้งาน</translation>
    </message>
    <message>
        <source>Check your connection, then reopen this dialog. %1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>ตรวจสอบการเชื่อมต่อของคุณ จากนั้นเปิดกล่องโต้ตอบนี้อีกครั้ง %1</translation>
    </message>
    <message>
        <source>The language catalog returned an invalid response.</source>
        <translation>แค็ตตาล็อกภาษาส่งคืนการตอบกลับที่ไม่ถูกต้อง</translation>
    </message>
    <message>
        <source>Working...</source>
        <extracomment>Button text while a language downloads or is removed.</extracomment>
        <translation>ทำงาน...</translation>
    </message>
    <message numerus="yes">
        <source>%n best-quality model(s) available</source>
        <extracomment>%n is the number of OCR language models listed.</extracomment>
        <translation>
            <numerusform>มีโมเดลคุณภาพสูงสุด %n โมเดล</numerusform>
        </translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button on an installed OCR language. It deletes the language data.</extracomment>
        <translation>ลบ</translation>
    </message>
    <message>
        <source>No OCR languages installed</source>
        <translation>ไม่มีการติดตั้งภาษา OCR</translation>
    </message>
    <message>
        <source>Installed (%1)</source>
        <extracomment>Column heading. %1 is the number of installed OCR languages.</extracomment>
        <translation>ติดตั้งแล้ว (%1)</translation>
    </message>
    <message>
        <source>%1 total</source>
        <extracomment>%1 is the combined size of the installed OCR languages, such as &quot;48.2 MB&quot;.</extracomment>
        <translation>รวม %1</translation>
    </message>
    <message>
        <source>Add</source>
        <extracomment>Button on an available OCR language. It downloads and installs it.</extracomment>
        <translation>เพิ่ม</translation>
    </message>
    <message>
        <source>No matching languages</source>
        <translation>ไม่มีภาษาที่ตรงกัน</translation>
    </message>
    <message>
        <source>OCR Language Download</source>
        <translation>ดาวน์โหลดภาษา OCR</translation>
    </message>
    <message>
        <source>Could not download %1.

%2</source>
        <extracomment>%1 is an OCR language name, %2 the network error message.</extracomment>
        <translation>ไม่สามารถดาวน์โหลด%1

%2</translation>
    </message>
    <message>
        <source>Could not save %1 in the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>ไม่สามารถบันทึก%1ในโฟลเดอร์ภาษา OCR</translation>
    </message>
    <message>
        <source>The downloaded model is not valid and was removed.

%1</source>
        <extracomment>%1 explains what is wrong with the file.</extracomment>
        <translation>แบบจำลองที่ดาวน์โหลดไม่ถูกต้องและถูกลบออก

%1</translation>
    </message>
    <message>
        <source>Remove OCR Language</source>
        <translation>ลบภาษา OCR</translation>
    </message>
    <message>
        <source>Could not remove %1 from the OCR language folder.</source>
        <extracomment>%1 is an OCR language name.</extracomment>
        <translation>ไม่สามารถลบ%1ออกจากโฟลเดอร์ภาษา OCR</translation>
    </message>
</context>
<context>
    <name>mervin::MeasurePanel</name>
    <message>
        <source>Measure</source>
        <extracomment>Title of the measuring tool&apos;s panel. Use the verb or the word for measuring, in the form that reads naturally as a panel title, not a noun for a step, a unit or a size.</extracomment>
        <translation>การวัด</translation>
    </message>
    <message>
        <source>Close measuring tool</source>
        <translation>ปิดเครื่องมือวัด</translation>
    </message>
    <message>
        <source>Measure - click the page to place points; toggle off to select text</source>
        <extracomment>Tooltip of the panel&apos;s button that turns measuring on. Start with the verb or the word for measuring, in the form that reads naturally in a tooltip.</extracomment>
        <translation>วัด - คลิกที่หน้าเพื่อวางจุด ปิดเพื่อเลือกข้อความ</translation>
    </message>
    <message>
        <source>Distance</source>
        <extracomment>Measurement type button (noun): a straight distance between two points.</extracomment>
        <translation>ระยะทาง</translation>
    </message>
    <message>
        <source>Measure a straight distance</source>
        <translation>วัดระยะทางตรง</translation>
    </message>
    <message>
        <source>Path</source>
        <extracomment>Measurement type button (noun): the length of a line with several segments.</extracomment>
        <translation>เส้นหลายช่วง</translation>
    </message>
    <message>
        <source>Measure a multi-segment length</source>
        <translation>วัดความยาวหลายส่วน</translation>
    </message>
    <message>
        <source>Area</source>
        <extracomment>Measurement type button (noun): the area of a polygon.</extracomment>
        <translation>พื้นที่</translation>
    </message>
    <message>
        <source>Measure a polygon area and perimeter</source>
        <translation>วัดพื้นที่และเส้นรอบรูปของรูปหลายเหลี่ยม</translation>
    </message>
    <message>
        <source>Angle</source>
        <extracomment>Measurement type button (noun): the angle between two lines.</extracomment>
        <translation>มุม</translation>
    </message>
    <message>
        <source>Measure an angle (three points)</source>
        <translation>วัดมุม (สามจุด)</translation>
    </message>
    <message>
        <source>Scale -</source>
        <extracomment>Placeholder until the drawing scale is known. The dash means &quot;no value yet&quot;.</extracomment>
        <translation>มาตราส่วน -</translation>
    </message>
    <message>
        <source>Unit</source>
        <extracomment>Label before a picker of length units (mm, cm, m, in, ft).</extracomment>
        <translation>หน่วย</translation>
    </message>
    <message>
        <source>Decimals</source>
        <extracomment>Label before a number field: how many decimal places measured values show.</extracomment>
        <translation>ทศนิยม</translation>
    </message>
    <message>
        <source>Fewer decimals</source>
        <translation>ทศนิยมน้อยลง</translation>
    </message>
    <message>
        <source>More decimals</source>
        <translation>ทศนิยมเพิ่มเติม</translation>
    </message>
    <message>
        <source>Line width</source>
        <extracomment>Label before a picker of stroke widths for measurement lines.</extracomment>
        <translation>ความกว้างของเส้น</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <extracomment>Button (verb): set the drawing scale by drawing a line of known length.</extracomment>
        <translation>ปรับเทียบ</translation>
    </message>
    <message>
        <source>Set the scale by drawing a line of known length</source>
        <translation>กำหนดมาตราส่วนโดยวาดเส้นที่มีความยาวที่ทราบ</translation>
    </message>
    <message>
        <source>Set Scale</source>
        <extracomment>Button (verb): type the drawing scale as a ratio, such as 1 : 100.</extracomment>
        <translation>ตั้งมาตราส่วน</translation>
    </message>
    <message>
        <source>Set the scale manually by typing a ratio (1 : N)</source>
        <translation>ตั้งค่ามาตราส่วนด้วยตนเองโดยพิมพ์อัตราส่วน (1 : N)</translation>
    </message>
    <message>
        <source>Reset</source>
        <extracomment>Button (verb): drop the scale the user set and use the scale stored in the PDF.</extracomment>
        <translation>รีเซ็ต</translation>
    </message>
    <message>
        <source>Discard the manual calibration and use the scale embedded in the PDF</source>
        <extracomment>Reset button tooltip. Removes the user&apos;s scale override from this page and restores its embedded PDF scale. Does not remove drawn measurements.</extracomment>
        <translation>ล้างการปรับเทียบด้วยตนเองและใช้มาตราส่วนที่ฝังใน PDF</translation>
    </message>
    <message>
        <source>Measurements</source>
        <extracomment>Heading above the list of measurements drawn on the document (noun, plural).</extracomment>
        <translation>การวัด</translation>
    </message>
    <message>
        <source>Clear all measurements</source>
        <translation>ล้างการวัดทั้งหมด</translation>
    </message>
    <message>
        <source>Copy value</source>
        <translation>คัดลอกค่า</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>ลบการวัด</translation>
    </message>
    <message>
        <source>Remove this measurement</source>
        <translation>ลบการวัดนี้</translation>
    </message>
</context>
<context>
    <name>mervin::MergeDialog</name>
    <message>
        <source>Merge PDFs</source>
        <translation>รวม PDF</translation>
    </message>
    <message>
        <source>Files are merged top to bottom, in the order shown.</source>
        <translation>ไฟล์จะถูกรวมจากบนลงล่างตามลำดับที่แสดง</translation>
    </message>
    <message>
        <source>File</source>
        <extracomment>Column caption over the file names.</extracomment>
        <translation>ไฟล์</translation>
    </message>
    <message>
        <source>Pages, in order</source>
        <extracomment>Column caption over the page range fields.</extracomment>
        <translation>หน้าตามลำดับ</translation>
    </message>
    <message>
        <source>Add Files…</source>
        <translation>เพิ่มไฟล์...</translation>
    </message>
    <message>
        <source>Move Up</source>
        <translation>เลื่อนขึ้น</translation>
    </message>
    <message>
        <source>Move Down</source>
        <translation>เลื่อนลง</translation>
    </message>
    <message>
        <source>Duplicate</source>
        <extracomment>Button: adds a copy of the selected row below it.</extracomment>
        <translation>ทำสำเนา</translation>
    </message>
    <message>
        <source>Remove</source>
        <extracomment>Button: removes the selected row from the list.</extracomment>
        <translation>ลบ</translation>
    </message>
    <message>
        <source>The merged file will not be encrypted.</source>
        <extracomment>Shown below the merge result when the files include an encrypted one, with an open password or only permission restrictions, and more than one file is merged. The new PDF then has no password and no permission restrictions.</extracomment>
        <translation>ไฟล์ที่ผสานจะไม่ถูกเข้ารหัส</translation>
    </message>
    <message>
        <source>Save as:</source>
        <translation>บันทึกเป็น:</translation>
    </message>
    <message>
        <source>Choose where to write the merged PDF</source>
        <translation>เลือกตำแหน่งที่จะเขียน PDF ที่ผสาน</translation>
    </message>
    <message>
        <source>Browse…</source>
        <translation>เรียกดู...</translation>
    </message>
    <message>
        <source>Merge</source>
        <extracomment>Button: writes the merged PDF.</extracomment>
        <translation>รวม</translation>
    </message>
    <message>
        <source>The destination changed. Press Merge again to review it.</source>
        <extracomment>The output contents or target changed after this merge was approved. Nothing was replaced. Merge is the action button; pressing it checks the destination and asks before replacing an existing file.</extracomment>
        <translation>ปลายทางเปลี่ยนไปแล้ว กด “รวม” อีกครั้งเพื่อตรวจสอบ</translation>
    </message>
    <message>
        <source>Could not check the destination. Press Merge to try again, or choose another name.</source>
        <extracomment>The destination could not be read to verify replacement consent. Merge remains available to retry. Save as can choose another output. Technical I/O details are shown separately.</extracomment>
        <translation>ตรวจสอบปลายทางไม่ได้ กด “รวม” เพื่อลองอีกครั้ง หรือเลือกชื่ออื่น</translation>
    </message>
    <message>
        <source>The file contains no pages.</source>
        <translation>ไฟล์ไม่มีหน้า</translation>
    </message>
    <message>
        <source>This PDF is encrypted. Open it in Mervin, use Document &gt; Security to save an unlocked copy, then add that copy instead.</source>
        <extracomment>&quot;Document &gt; Security&quot; is the Security item in the Document menu. Use the same translated names as the menu.</extracomment>
        <translation>PDF นี้ถูกเข้ารหัส เปิดในMervinใช้ เอกสาร &gt; ความปลอดภัย เพื่อบันทึกสำเนาที่ปลดล็อค จากนั้นเพิ่มสำเนานั้นแทน</translation>
    </message>
    <message>
        <source>Add PDFs to Merge</source>
        <translation>เพิ่ม PDF ที่จะรวม</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>เอกสาร PDF(*.pdf)</translation>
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
            <numerusform>ไม่สามารถรวมไฟล์เหล่านี้ได้:

%1</numerusform>
        </translation>
    </message>
    <message>
        <source>Save Merged PDF</source>
        <translation>บันทึก PDF ที่รวมเข้าด้วยกัน</translation>
    </message>
    <message>
        <source>e.g. 1-3, 5</source>
        <extracomment>Placeholder of an empty page range field in the merge list.</extracomment>
        <translation>เช่น 1-3, 5</translation>
    </message>
    <message>
        <source>Type a page range in the Pages column, for example 1-3, 5, 8-10 - or %1. Pages are taken in the order you type them.</source>
        <extracomment>%1 is the word for every page (PageRange &quot;All&quot;), which can be typed instead of a range. &quot;The Pages column&quot; is the column captioned &quot;Pages, in order&quot;.</extracomment>
        <translation>พิมพ์ช่วงหน้าในคอลัมน์หน้า เช่น 1-3, 5, 8-10 หรือ %1 หน้าจะถูกรวมตามลำดับที่คุณพิมพ์</translation>
    </message>
    <message>
        <source>Choose where to save the merged PDF.</source>
        <translation>เลือกตำแหน่งที่จะบันทึก PDF ที่ผสาน</translation>
    </message>
    <message>
        <source>That file is open in a tab. Choose another name.</source>
        <translation>ไฟล์นั้นเปิดอยู่ในแท็บ เลือกชื่ออื่น</translation>
    </message>
    <message>
        <source>The merged file cannot replace one of the files being merged. Choose a different name.</source>
        <translation>ไฟล์ที่ผสานไม่สามารถแทนที่ไฟล์ใดไฟล์หนึ่งที่กำลังผสานได้ เลือกชื่ออื่น</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is a file path.</extracomment>
        <translation>&quot;%1&quot; มีอยู่แล้ว แทนที่มัน?</translation>
    </message>
    <message>
        <source>The merge failed on &quot;%1&quot;.</source>
        <extracomment>%1 is the name of the file being merged when it failed.</extracomment>
        <translation>การรวมล้มเหลวใน &quot;%1&quot;</translation>
    </message>
    <message>
        <source>Could not write &quot;%1&quot;. If another program has it open, close it and press Merge again, or choose another name.</source>
        <extracomment>%1 is the merged file&apos;s name.</extracomment>
        <translation>ไม่สามารถเขียน &quot;%1&quot; ได้ หากไฟล์นี้เปิดอยู่ในโปรแกรมอื่น ให้ปิดไฟล์แล้วกด รวม อีกครั้ง หรือเลือกชื่ออื่น</translation>
    </message>
</context>
<context>
    <name>mervin::MergePlan</name>
    <message>
        <source>&quot;%1&quot; is still being read.</source>
        <extracomment>Shown after the row number in Merge&apos;s footer while a background probe reads the PDF. %1 is the file name, for example b.pdf. Merge stays disabled until reading finishes. This is a pending state, not a read failure.</extracomment>
        <translation>ยังอ่าน &quot;%1&quot; อยู่</translation>
    </message>
    <message>
        <source>&quot;%1&quot; is encrypted and cannot be merged.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; ถูกเข้ารหัสและไม่สามารถรวมเข้าด้วยกันได้</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be read.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; ไม่สามารถอ่านได้</translation>
    </message>
    <message>
        <source>&quot;%1&quot; has no pages.</source>
        <extracomment>%1 is a file name.</extracomment>
        <translation>&quot;%1&quot; ไม่มีหน้า</translation>
    </message>
    <message>
        <source>Enter pages like 1-3, 5, 8-10.</source>
        <translation>ป้อนหน้า เช่น 1-3, 5, 8-10</translation>
    </message>
    <message>
        <source>Reading…</source>
        <extracomment>Count column of a Merge input while its background file probe runs. This means reading the PDF&apos;s information, not a page selection.</extracomment>
        <translation>กำลังอ่าน…</translation>
    </message>
    <message>
        <source>Locked</source>
        <extracomment>Count column of a merge row whose file is encrypted.</extracomment>
        <translation>ล็อค</translation>
    </message>
    <message>
        <source>Unreadable</source>
        <extracomment>Count column of a merge row whose file could not be read.</extracomment>
        <translation>ไม่สามารถอ่านได้</translation>
    </message>
    <message>
        <source>%1 of %2</source>
        <extracomment>Count column of a merge row: %1 pages taken of the file&apos;s %2 pages.</extracomment>
        <translation>%1 จาก %2</translation>
    </message>
    <message>
        <source>Add PDFs to merge.</source>
        <translation>เพิ่ม PDF ที่จะรวม</translation>
    </message>
    <message>
        <source>This merge cannot run yet.</source>
        <translation>การผสานนี้ยังไม่สามารถทำงานได้</translation>
    </message>
    <message numerus="yes">
        <source>%n file(s)</source>
        <extracomment>Goes into %1 of &quot;Result: %n page(s) from %1, in the order shown.&quot;, so use the form that fits after &quot;from&quot;.</extracomment>
        <translation>
            <numerusform>%n ไฟล์</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Result: %n page(s) from %1, in the order shown.</source>
        <extracomment>%1 is the number of files, like &quot;4 files&quot;.</extracomment>
        <translation>
            <numerusform>ผลลัพธ์: %n หน้าจาก %1 ตามลำดับที่แสดง</numerusform>
        </translation>
    </message>
    <message>
        <source>Row %1: %2</source>
        <extracomment>%1 is the row number, %2 the sentence describing the pending read or row problem.</extracomment>
        <translation>แถว %1: %2</translation>
    </message>
</context>
<context>
    <name>mervin::OcrPopup</name>
    <message>
        <source>OCR Selection</source>
        <translation>การเลือก OCR</translation>
    </message>
    <message>
        <source>Language</source>
        <extracomment>Label for the OCR language picker.</extracomment>
        <translation>ภาษา</translation>
    </message>
    <message>
        <source>Manage Languages</source>
        <translation>จัดการภาษา</translation>
    </message>
    <message>
        <source>Recognised text will appear here; you can edit it before copying.</source>
        <translation>ข้อความที่อ่านได้จะปรากฏที่นี่ คุณสามารถแก้ไขได้ก่อนคัดลอก</translation>
    </message>
    <message>
        <source>Preserve line breaks</source>
        <translation>รักษาการขึ้นบรรทัดใหม่</translation>
    </message>
    <message>
        <source>Auto-trim</source>
        <extracomment>Check box. Removes spaces and blank lines at the start and end of the text.</extracomment>
        <translation>ตัดแต่งอัตโนมัติ</translation>
    </message>
    <message>
        <source>Copy</source>
        <extracomment>Button. Copies the recognized text to the clipboard.</extracomment>
        <translation>คัดลอก</translation>
    </message>
</context>
<context>
    <name>mervin::OcrService</name>
    <message>
        <source>Invalid OCR request.</source>
        <translation>คำขอ OCR ไม่ถูกต้อง</translation>
    </message>
</context>
<context>
    <name>mervin::OpenPdfDialog</name>
    <message>
        <source>Open PDF</source>
        <translation>เปิด PDF</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>เอกสาร PDF(*.pdf)</translation>
    </message>
    <message>
        <source>All files (*.*)</source>
        <extracomment>File type filter in the Open dialog. Keep the pattern in parentheses as it is.</extracomment>
        <translation>ไฟล์ทั้งหมด(*.*)</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>Two file type filters in the Open dialog, separated by &quot;;;&quot;. Keep the patterns in parentheses and the &quot;;;&quot; as they are.</extracomment>
        <translation>เอกสาร PDF (*.pdf);;ไฟล์ทั้งหมด (*)</translation>
    </message>
    <message>
        <source>File &amp;name or URL:</source>
        <extracomment>Label of the Open dialog&apos;s file name field, which also accepts a web address.</extracomment>
        <translation>&amp;ชื่อไฟล์หรือ URL:</translation>
    </message>
    <message>
        <source>&amp;Look in:</source>
        <extracomment>Label of the folder picker at the top of the Open dialog.</extracomment>
        <translation>&amp;ดูใน:</translation>
    </message>
    <message>
        <source>Files of &amp;type:</source>
        <extracomment>Label of the file type filter at the bottom of the Open dialog.</extracomment>
        <translation>&amp;ไฟล์ประเภท:</translation>
    </message>
</context>
<context>
    <name>mervin::OutlineSidebar</name>
    <message>
        <source>Page %1</source>
        <extracomment>Tooltip of an outline entry. %1 is the page number it leads to.</extracomment>
        <translation>หน้า%1</translation>
    </message>
    <message>
        <source>(no outline)</source>
        <extracomment>Shown in the Outline sidebar when the document has no outline.</extracomment>
        <translation>(ไม่มีโครงร่าง)</translation>
    </message>
</context>
<context>
    <name>mervin::PageOps</name>
    <message>
        <source>Page does not exist.</source>
        <translation>ไม่มีเพจอยู่</translation>
    </message>
    <message>
        <source>Cannot delete every page.</source>
        <translation>ไม่สามารถลบทุกหน้าได้</translation>
    </message>
    <message>
        <source>This operation is not supported for PDF forms with XFA data.</source>
        <extracomment>Error for Extract, Split, Merge or Delete Pages. XFA is the PDF form format, not a filename. The operation writes nothing because changing the pages could lose form data or retain data from removed pages. Keep the format name XFA.</extracomment>
        <translation>ไม่รองรับการดำเนินการนี้สำหรับแบบฟอร์ม PDF ที่มีข้อมูล XFA</translation>
    </message>
    <message>
        <source>Rotation must be a multiple of 90 degrees.</source>
        <translation>การหมุนจะต้องเป็นผลคูณของ 90 องศา</translation>
    </message>
    <message numerus="yes">
        <source>It has %n page(s); page %1 does not exist.</source>
        <extracomment>Merge or extract error, shown below a line that names the file. %n is the file&apos;s page count, %1 the missing page number.</extracomment>
        <translation>
            <numerusform>มีทั้งหมด %n หน้า ไม่มีหน้าที่ %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>mervin::PdfPropertiesPopup</name>
    <message>
        <source>Properties</source>
        <extracomment>Title of a popup that lists the properties of a part or net in a schematic or circuit board drawing, read from the PDF (noun, plural).</extracomment>
        <translation>คุณสมบัติ</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Tooltip of the button that closes this popup (verb).</extracomment>
        <translation>ปิด</translation>
    </message>
    <message>
        <source>Copy property</source>
        <translation>คัดลอกคุณสมบัติ</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPasswordDialog</name>
    <message>
        <source>The print server asks for a user name and password to print on %1.</source>
        <extracomment>Asked when Print sends a job to a printer whose print server, such as CUPS, wants a user name and password first. %1 is the printer&apos;s name. Nothing has printed yet, and Cancel ends the print job.</extracomment>
        <translation>เซิร์ฟเวอร์การพิมพ์ขอชื่อผู้ใช้และรหัสผ่านเพื่อพิมพ์ไปยัง %1</translation>
    </message>
    <message>
        <source>The connection is not encrypted, so others on the network could read the password.</source>
        <extracomment>Shown below the request when the password would go to the print server on another computer without encryption, so someone on the network could read it. The user can still give it.</extracomment>
        <translation>การเชื่อมต่อไม่ได้เข้ารหัส ผู้อื่นในเครือข่ายจึงอาจอ่านรหัสผ่านได้</translation>
    </message>
    <message>
        <source>&amp;User name:</source>
        <extracomment>The account name the print server knows the user by.</extracomment>
        <translation>&amp;ชื่อผู้ใช้:</translation>
    </message>
    <message>
        <source>&amp;Password:</source>
        <translation>&amp;รหัสผ่าน:</translation>
    </message>
    <message>
        <source>The print server did not accept that user name and password.</source>
        <extracomment>Shown below the password field when the print server refused the user name and password given before for this print job.</extracomment>
        <translation>เซิร์ฟเวอร์การพิมพ์ไม่ยอมรับชื่อผู้ใช้และรหัสผ่านนั้น</translation>
    </message>
</context>
<context>
    <name>mervin::PrintPreviewWidget</name>
    <message>
        <source>Print preview</source>
        <translation>ตัวอย่างก่อนพิมพ์</translation>
    </message>
    <message>
        <source>Could not render this page.</source>
        <translation>ไม่สามารถแสดงผลหน้านี้ได้</translation>
    </message>
    <message>
        <source>No page to preview.</source>
        <translation>ไม่มีหน้าให้ดูตัวอย่าง</translation>
    </message>
    <message>
        <source>Loading preview…</source>
        <translation>กำลังโหลดตัวอย่าง...</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfService</name>
    <message>
        <source>A password is required to open this document.</source>
        <translation>ต้องใช้รหัสผ่านเพื่อเปิดเอกสารนี้</translation>
    </message>
    <message>
        <source>None</source>
        <extracomment>Shown as the encryption algorithm when there is none.</extracomment>
        <translation>ไม่มี</translation>
    </message>
    <message>
        <source>Unknown</source>
        <extracomment>Shown as the encryption algorithm when qpdf cannot identify it.</extracomment>
        <translation>ไม่ทราบ</translation>
    </message>
    <message>
        <source>A password contains characters that AES-128 and RC4-128 cannot use. Choose AES-256.</source>
        <extracomment>Shown in the security dialog or after an encryption failure. AES-128 and RC4-128 PDFs store passwords in PDFDocEncoding. It has ASCII, Western European letters such as é and ü, and common symbols, but not, for example, Polish ą or Greek, Cyrillic or Chinese characters. AES-256 accepts every character. Keep the algorithm names as they are.</extracomment>
        <translation>รหัสผ่านมีอักขระที่ AES-128 และ RC4-128 ใช้ไม่ได้ เลือก AES-256</translation>
    </message>
</context>
<context>
    <name>mervin::QpdfWorker</name>
    <message>
        <source>PDF processing stopped or exceeded a safety limit. Try a smaller document.</source>
        <extracomment>Visible failure reason for PDF security, page or measurement operations. The isolated PDF worker could not start safely, stopped unexpectedly, or exceeded its memory, time, request or output limit. This is not a diagnosis that the PDF is damaged. Suggest processing a smaller document.</extracomment>
        <translation>การประมวลผล PDF หยุดลงหรือเกินขีดจำกัดความปลอดภัย ลองใช้เอกสารที่เล็กลง</translation>
    </message>
</context>
<context>
    <name>mervin::RecentFilesPanel</name>
    <message>
        <source>Stop</source>
        <extracomment>Button that stops the search inside the documents.</extracomment>
        <translation>หยุด</translation>
    </message>
    <message>
        <source>Open in new window</source>
        <translation>เปิดในหน้าต่างใหม่</translation>
    </message>
    <message>
        <source>Clear missing files</source>
        <translation>ล้างไฟล์ที่หายไป</translation>
    </message>
    <message>
        <source>Searching…</source>
        <translation>กำลังค้นหา...</translation>
    </message>
    <message>
        <source>Searching file %1 of %2</source>
        <extracomment>%1 is the file being read, %2 how many files the search reads.</extracomment>
        <translation>กำลังค้นหาในไฟล์ %1 จาก %2</translation>
    </message>
    <message>
        <source>Stopped</source>
        <extracomment>The search inside the documents was stopped before it finished.</extracomment>
        <translation>หยุดแล้ว</translation>
    </message>
    <message>
        <source>Favourites</source>
        <extracomment>Caption above the starred files in the Recent list.</extracomment>
        <translation>รายการโปรด</translation>
    </message>
    <message>
        <source>Recent</source>
        <extracomment>Caption above the files that are not starred in the Recent list.</extracomment>
        <translation>ล่าสุด</translation>
    </message>
    <message>
        <source>No recent files yet</source>
        <translation>ยังไม่มีไฟล์ล่าสุด</translation>
    </message>
    <message>
        <source>No file names contain &quot;%1&quot;</source>
        <translation>ไม่มีชื่อไฟล์ที่มี &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No documents contain &quot;%1&quot;</source>
        <translation>ไม่มีเอกสารที่มี &quot;%1&quot;</translation>
    </message>
    <message>
        <source>No file names or documents contain &quot;%1&quot;</source>
        <translation>ไม่มีชื่อไฟล์หรือเอกสารที่มี &quot;%1&quot;</translation>
    </message>
    <message>
        <source>%1 starred, %2 recent</source>
        <extracomment>Status bar summary of the Recent list. %1 is the number of starred files, %2 the number of other recent files. If the words must agree with the numbers, a form such as &quot;Starred: %1, recent: %2&quot; works.</extracomment>
        <translation>ติดดาว: %1, ล่าสุด: %2</translation>
    </message>
    <message>
        <source>%1 · %2</source>
        <extracomment>Joins two details in a row of the Recent list, such as when the file was opened and the date (&quot;3 days ago · 03/10/2026&quot;), or its page count and size.</extracomment>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <source>Today</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>วันนี้</translation>
    </message>
    <message>
        <source>Yesterday</source>
        <extracomment>When a recent file was last opened.</extracomment>
        <translation>เมื่อวานนี้</translation>
    </message>
    <message numerus="yes">
        <source>%n day(s) ago</source>
        <extracomment>When a recent file was last opened. Used from 2 days on.</extracomment>
        <translation>
            <numerusform>%n วันที่แล้ว</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n page(s)</source>
        <translation>
            <numerusform>%n หน้า</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Stopped, %n file(s) found</source>
        <translation>
            <numerusform>หยุดแล้ว พบ %n ไฟล์</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>%n file(s) found</source>
        <translation>
            <numerusform>พบ %n ไฟล์</numerusform>
        </translation>
    </message>
    <message>
        <source>%1
Match on page %2</source>
        <extracomment>Tooltip of a file found by the content search. %1 is the file&apos;s path, %2 the page with the first match.</extracomment>
        <translation>%1
ตรงกับหน้า%2</translation>
    </message>
    <message>
        <source>%1
This file is no longer on disk.</source>
        <extracomment>Tooltip of a recent file that was moved or deleted. %1 is its path.</extracomment>
        <translation>%1
ไฟล์นี้ไม่ได้อยู่ในดิสก์อีกต่อไป</translation>
    </message>
    <message numerus="yes">
        <source>%n result(s)</source>
        <translation>
            <numerusform>%n ผลลัพธ์</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>Your last %n opened document(s)</source>
        <extracomment>Status bar summary of the Recent list.</extracomment>
        <translation>
            <numerusform>เอกสาร %n ฉบับล่าสุดที่คุณเปิด</numerusform>
        </translation>
    </message>
    <message>
        <source>File not found</source>
        <translation>ไม่พบไฟล์</translation>
    </message>
    <message>
        <source>&quot;%1&quot; could not be found.</source>
        <extracomment>%1 is the file&apos;s path.</extracomment>
        <translation>ไม่พบ &quot;%1&quot;</translation>
    </message>
    <message>
        <source>It may have been moved, renamed, or deleted.</source>
        <translation>อาจถูกย้าย เปลี่ยนชื่อ หรือลบไปแล้ว</translation>
    </message>
    <message>
        <source>Locate</source>
        <extracomment>Button that opens a file dialog to find where the missing file is now.</extracomment>
        <translation>ค้นหา</translation>
    </message>
    <message>
        <source>Remove from history</source>
        <translation>ลบออกจากประวัติ</translation>
    </message>
    <message>
        <source>Locate &quot;%1&quot;</source>
        <extracomment>Title of the file dialog. %1 is the missing file&apos;s name.</extracomment>
        <translation>ค้นหา &quot;%1&quot;</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf);;All files (*)</source>
        <extracomment>File type filter. Keep the patterns in parentheses and the &quot;;;&quot;.</extracomment>
        <translation>เอกสาร PDF (*.pdf);;ไฟล์ทั้งหมด (*)</translation>
    </message>
</context>
<context>
    <name>mervin::RecentSearchField</name>
    <message>
        <source>Clear</source>
        <extracomment>Tooltip of the button that empties the search field.</extracomment>
        <translation>ล้าง</translation>
    </message>
    <message>
        <source>Names</source>
        <extracomment>Search scope toggle that searches the file names.</extracomment>
        <translation>ชื่อ</translation>
    </message>
    <message>
        <source>Search file names</source>
        <translation>ค้นหาชื่อไฟล์</translation>
    </message>
    <message>
        <source>Contents</source>
        <extracomment>Search scope toggle that searches the text inside the documents.</extracomment>
        <translation>เนื้อหา</translation>
    </message>
    <message>
        <source>Search inside documents</source>
        <translation>ค้นหาภายในเอกสาร</translation>
    </message>
    <message>
        <source>All</source>
        <extracomment>Search scope toggle that searches file names, then inside the documents.</extracomment>
        <translation>ทั้งหมด</translation>
    </message>
    <message>
        <source>Search file names, then inside documents</source>
        <translation>ค้นหาชื่อไฟล์ จากนั้นค้นหาภายในเอกสาร</translation>
    </message>
    <message>
        <source>Search names and contents</source>
        <translation>ค้นหาชื่อและเนื้อหา</translation>
    </message>
</context>
<context>
    <name>mervin::RenderEngine</name>
    <message>
        <source>Could not allocate a document context.</source>
        <translation>ไม่สามารถจัดสรรบริบทของเอกสารได้</translation>
    </message>
    <message>
        <source>Could not read the document.</source>
        <extracomment>Shown when the complete source file cannot be read. A partially read file is not opened, even if the PDF reader could repair it.</extracomment>
        <translation>ไม่สามารถอ่านเอกสารได้</translation>
    </message>
    <message>
        <source>The file was not found.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. The reader could not find the source file or one of the folders leading to it.</extracomment>
        <translation>ไม่พบไฟล์</translation>
    </message>
    <message>
        <source>The file is damaged.</source>
        <extracomment>Reason in a failed document&apos;s placeholder. Its data has an unrecoverable format error, rather than a drive or password error.</extracomment>
        <translation>ไฟล์เสียหาย</translation>
    </message>
    <message>
        <source>This document is password-protected.</source>
        <translation>เอกสารนี้มีการป้องกันด้วยรหัสผ่าน</translation>
    </message>
    <message>
        <source>The password was not accepted.</source>
        <extracomment>Reason in a failed document&apos;s placeholder after its supplied open password was rejected. Retry can ask for another password.</extracomment>
        <translation>รหัสผ่านไม่ได้รับการยอมรับ</translation>
    </message>
</context>
<context>
    <name>mervin::RowList</name>
    <message>
        <source>Count</source>
        <extracomment>Column caption: how many pages the row contributes.</extracomment>
        <translation>จำนวน</translation>
    </message>
    <message>
        <source>Output</source>
        <extracomment>Column caption: where the row&apos;s pages land in the new file, like &quot;13-16&quot;.</extracomment>
        <translation>เอาท์พุต</translation>
    </message>
    <message>
        <source>Drag to reorder</source>
        <translation>ลากเพื่อเรียงลำดับใหม่</translation>
    </message>
    <message>
        <source>Remove this row</source>
        <translation>ลบแถวนี้</translation>
    </message>
</context>
<context>
    <name>mervin::SaveCheck</name>
    <message>
        <source>Checking the folder…</source>
        <extracomment>Shown under Save as while the app checks the folder the file would be saved in. On a network drive this can take a while; the button that saves stays disabled until the check is done.</extracomment>
        <translation>กำลังตรวจสอบโฟลเดอร์...</translation>
    </message>
</context>
<context>
    <name>mervin::SecurityDialog</name>
    <message>
        <source>Document Security</source>
        <translation>ความปลอดภัยของเอกสาร</translation>
    </message>
    <message>
        <source>Current security</source>
        <translation>ความปลอดภัยในปัจจุบัน</translation>
    </message>
    <message>
        <source>Encrypt / set password</source>
        <translation>เข้ารหัส / ตั้งรหัสผ่าน</translation>
    </message>
    <message>
        <source>leave empty for no open password</source>
        <extracomment>Placeholder in the open-password field. An empty value means the saved PDF can be opened without entering a password.</extracomment>
        <translation>เว้นว่างเพื่อเปิดโดยไม่ใช้รหัสผ่าน</translation>
    </message>
    <message>
        <source>defaults to the open password</source>
        <extracomment>Placeholder in the owner-password field while every permission below is allowed. If empty, the open password also becomes the owner password. The user can enter a different one.</extracomment>
        <translation>หากเว้นว่าง จะใช้รหัสผ่านเปิดเอกสาร</translation>
    </message>
    <message>
        <source>defaults to a random password</source>
        <extracomment>Placeholder in the owner-password field while a permission below is not allowed. If empty, Mervin protects the permission settings with a random owner password that nobody is told. The user can enter one instead.</extracomment>
        <translation>หากเว้นว่าง จะใช้รหัสผ่านแบบสุ่ม</translation>
    </message>
    <message>
        <source>AES-256 (recommended)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-256(แนะนำ)</translation>
    </message>
    <message>
        <source>AES-128</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>AES-128</translation>
    </message>
    <message>
        <source>RC4-128 (weak)</source>
        <extracomment>Encryption algorithm choice. Keep the algorithm name as it is.</extracomment>
        <translation>RC4-128(อ่อน)</translation>
    </message>
    <message>
        <source>Allow printing</source>
        <translation>อนุญาตให้พิมพ์</translation>
    </message>
    <message>
        <source>Allow copying text</source>
        <translation>อนุญาตให้คัดลอกข้อความ</translation>
    </message>
    <message>
        <source>Allow modifying</source>
        <translation>อนุญาตให้แก้ไข</translation>
    </message>
    <message>
        <source>Allow annotating</source>
        <translation>อนุญาตให้ใส่คำอธิบายประกอบ</translation>
    </message>
    <message>
        <source>Open password</source>
        <extracomment>The password needed to open the document.</extracomment>
        <translation>รหัสผ่านเปิดเอกสาร</translation>
    </message>
    <message>
        <source>Owner password</source>
        <extracomment>The password that guards the permission settings below.</extracomment>
        <translation>รหัสผ่านตั้งค่าสิทธิ์</translation>
    </message>
    <message>
        <source>Algorithm</source>
        <extracomment>Label for the encryption algorithm picker.</extracomment>
        <translation>อัลกอริทึม</translation>
    </message>
    <message>
        <source>Encrypt and Save As</source>
        <translation>เข้ารหัสและบันทึกเป็น</translation>
    </message>
    <message>
        <source>Remove encryption</source>
        <translation>ลบการเข้ารหัส</translation>
    </message>
    <message>
        <source>Remove Password (Save Decrypted Copy)</source>
        <translation>ลบรหัสผ่าน (บันทึกสำเนาที่ถอดรหัส)</translation>
    </message>
    <message>
        <source>Strip Owner Restrictions</source>
        <translation>ล้างข้อจำกัดสิทธิ์</translation>
    </message>
    <message>
        <source>&lt;b&gt;Could not read security information.&lt;/b&gt;&lt;br&gt;%1</source>
        <extracomment>%1 is the reason.</extracomment>
        <translation>&lt;b&gt;ไม่สามารถอ่านข้อมูลความปลอดภัยได้&lt;/b&gt;&lt;br&gt;%1</translation>
    </message>
    <message>
        <source>AES-256 uses only the first 127 bytes of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 127 bytes, while a permission is not allowed and AES-256 is chosen. Anyone with the open password could then lift the restrictions. A byte is a unit of stored text. Letters without accents, digits and common punctuation take one byte each, accented letters two, and most other scripts three or four. Keep the algorithm name and the number.</extracomment>
        <translation>AES-256 ใช้เพียง 127 ไบต์แรกของรหัสผ่าน ทำให้รหัสผ่านทั้งสองต่างกันภายในช่วงนี้</translation>
    </message>
    <message>
        <source>AES-128 and RC4-128 use only the first 32 characters of a password. Make the two passwords differ within them.</source>
        <extracomment>Shown below the owner-password field when it differs from the open password only after their first 32 characters, while a permission is not allowed and AES-128 or RC4-128 is chosen. Anyone with the open password could then lift the restrictions. Keep the algorithm names and the number.</extracomment>
        <translation>AES-128 และ RC4-128 ใช้เพียง 32 อักขระแรกของรหัสผ่าน ทำให้รหัสผ่านทั้งสองต่างกันภายในช่วงนี้</translation>
    </message>
    <message>
        <source>A password is required.</source>
        <translation>จำเป็นต้องมีรหัสผ่าน</translation>
    </message>
    <message>
        <source>Allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>อนุญาต</translation>
    </message>
    <message>
        <source>Not allowed</source>
        <extracomment>Permission state, fills %3 to %6 of the encryption summary.</extracomment>
        <translation>ไม่อนุญาต</translation>
    </message>
    <message>
        <source>This document is &lt;b&gt;not encrypted&lt;/b&gt;.</source>
        <translation>เอกสารนี้&lt;b&gt;ไม่ได้เข้ารหัส&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Low resolution only</source>
        <extracomment>Printing state, fills %3 of the encryption summary. The PDF allows printing, but only in low resolution, possibly of degraded quality.</extracomment>
        <translation>ความละเอียดต่ำเท่านั้น</translation>
    </message>
    <message>
        <source>Page assembly only</source>
        <extracomment>Modifying state, fills %5 of the encryption summary. The PDF allows only page assembly, such as inserting, rotating or deleting pages, and no other changes to its content.</extracomment>
        <translation>การประกอบหน้าเท่านั้น</translation>
    </message>
    <message>
        <source>&lt;b&gt;Encrypted&lt;/b&gt; · %1 (%2-bit)&lt;br&gt;Printing: %3 · Copying: %4 · Modifying: %5 · Annotating: %6&lt;br&gt;&lt;i&gt;Note: Mervin never enforces these permission flags.&lt;/i&gt;</source>
        <extracomment>%1 is the encryption algorithm, such as AES-256. %2 is the key length in bits. %3 is Allowed, Low resolution only or Not allowed. %5 is Allowed, Page assembly only or Not allowed. %4 and %6 are Allowed or Not allowed.</extracomment>
        <translation>&lt;b&gt;เข้ารหัสแล้ว&lt;/b&gt; · %1 (%2-บิต)&lt;br&gt;การพิมพ์: %3 · การทำสำเนา: %4 · การแก้ไข: %5 · การใส่คำอธิบายประกอบ: %6&lt;br&gt;&lt;i&gt;หมายเหตุ: Mervinจะไม่บังคับใช้แฟล็กการอนุญาตเหล่านี้&lt;/i&gt;</translation>
    </message>
    <message>
        <source>Save As</source>
        <translation>บันทึกเป็น</translation>
    </message>
    <message>
        <source>PDF documents (*.pdf)</source>
        <extracomment>File type filter. Keep &quot;(*.pdf)&quot; as it is.</extracomment>
        <translation>เอกสาร PDF(*.pdf)</translation>
    </message>
    <message>
        <source>Use a different owner password to restrict permissions.</source>
        <extracomment>Shown below the owner-password field when it is the same as the open password while a permission is not allowed. Anyone with the open password could then lift the restrictions. An empty owner field is also accepted.</extracomment>
        <translation>ใช้รหัสผ่านตั้งค่าสิทธิ์อื่นเพื่อจำกัดสิทธิ์</translation>
    </message>
    <message>
        <source>This writes a copy with all owner-password restrictions removed (printing, copying, and editing become permitted).

Continue?</source>
        <translation>นี่เป็นการเขียนสำเนาโดยลบข้อจำกัดรหัสผ่านเจ้าของทั้งหมดออก (อนุญาตให้พิมพ์ คัดลอก และแก้ไขได้)

ทำต่อไหม?</translation>
    </message>
    <message>
        <source>Operation failed</source>
        <translation>การดำเนินการล้มเหลว</translation>
    </message>
    <message>
        <source>The correct password is required.</source>
        <translation>ต้องใช้รหัสผ่านที่ถูกต้อง</translation>
    </message>
    <message>
        <source>&quot;%1&quot; already exists. Replace it?</source>
        <extracomment>%1 is the destination filename for a Security action or Print to file (PDF or printer output). Yes approves replacing only the version checked in the background. Nothing has been replaced yet. A changed file will require another decision.</extracomment>
        <translation>มี “%1” อยู่แล้ว ต้องการแทนที่หรือไม่</translation>
    </message>
    <message>
        <source>The destination changed. Try again to review it.</source>
        <extracomment>The destination file or its contents changed during a Security action or Print to file. Nothing was replaced. Try again means repeating the action to check the destination and confirm any replacement.</extracomment>
        <translation>ปลายทางเปลี่ยนไปแล้ว ลองอีกครั้งเพื่อตรวจสอบ</translation>
    </message>
    <message>
        <source>Could not check the destination. Try again or choose another name.</source>
        <extracomment>Nothing was replaced. Security reopens with the same choices. Print to file ends without reopening the dialog. The user must start Print again to retry or choose another output filename.</extracomment>
        <translation>ตรวจสอบปลายทางไม่ได้ ลองอีกครั้งหรือเลือกชื่ออื่น</translation>
    </message>
    <message>
        <source>The operation failed.

%1</source>
        <extracomment>%1 is the reason the security copy could not be written.</extracomment>
        <translation>การดำเนินการล้มเหลว

%1</translation>
    </message>
</context>
<context>
    <name>mervin::TabPage</name>
    <message>
        <source>Could not create the document recovery folder.</source>
        <translation>ไม่สามารถสร้างโฟลเดอร์การกู้คืนเอกสารได้</translation>
    </message>
    <message>
        <source>Opening %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in place of the page when the drive has not answered for a few seconds while the document loads. Below it is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>กำลังเปิด %1 จาก %2 ไดรฟ์ไม่ตอบสนอง</translation>
    </message>
    <message>
        <source>Saving to %1. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages or Split writes its files, or reads a file in the folder it writes to. On its right is the Stop waiting button. %1 is the folder (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>กำลังบันทึกไปที่ %1 ไดรฟ์ไม่ตอบสนอง</translation>
    </message>
    <message>
        <source>Reading %1 from %2. The drive is not answering.</source>
        <extracomment>Shown in a bar over the document when the drive has not answered for a few seconds while a tool such as Rotate Pages reads a file. On its right is the Stop waiting button. %1 is the file name (plan.pdf), %2 the folder it is read from (/nas/docs, or a network share folder on Windows).</extracomment>
        <translation>กำลังอ่าน %1 จาก %2 ไดรฟ์ไม่ตอบสนอง</translation>
    </message>
    <message>
        <source>Retry</source>
        <extracomment>Button that tries to load the document again.</extracomment>
        <translation>ลองอีกครั้ง</translation>
    </message>
    <message>
        <source>Close</source>
        <extracomment>Button beside Retry that closes this document tab through the normal close flow.</extracomment>
        <translation>ปิด</translation>
    </message>
    <message>
        <source>Stop waiting</source>
        <extracomment>Button beside a notice that the drive is not answering. Under the notice of a document that loads, it gives up the load and leaves the document unloaded. In the bar over a document that a tool works on, it gives up the tool&apos;s work. A stopped job that still uses the document keeps it unavailable until it releases it.</extracomment>
        <translation>หยุดรอ</translation>
    </message>
    <message>
        <source>This file is being written. Try again when the operation finishes.</source>
        <extracomment>Reason when opening a page-tool output is refused until the tool finishes writing it. This is an active write reservation, not a password or permission.</extracomment>
        <translation>กำลังเขียนไฟล์นี้ ลองอีกครั้งเมื่อการดำเนินการเสร็จสิ้น</translation>
    </message>
    <message>
        <source>Document is unloaded.</source>
        <translation>ยกเลิกการโหลดเอกสารแล้ว</translation>
    </message>
    <message>
        <source>The document is still loading.</source>
        <translation>เอกสารยังคงโหลดอยู่</translation>
    </message>
    <message>
        <source>Could not protect the document recovery copy.</source>
        <translation>ไม่สามารถป้องกันสำเนาการกู้คืนเอกสารได้</translation>
    </message>
    <message>
        <source>Could not load this document.</source>
        <translation>ไม่สามารถโหลดเอกสารนี้ได้</translation>
    </message>
    <message>
        <source>Loading</source>
        <extracomment>Shown in place of the page while the document loads.</extracomment>
        <translation>กำลังโหลด</translation>
    </message>
    <message>
        <source>Stopped waiting. The document stays locked until the drive answers.</source>
        <extracomment>A stopped job still holds the shown document while a file call finishes. Locked means unavailable for viewing or editing, not password protection or file permissions. The tab becomes usable when the job releases it.</extracomment>
        <translation>หยุดรอแล้ว เอกสารยังใช้งานไม่ได้จนกว่าไดรฟ์จะตอบสนอง</translation>
    </message>
    <message>
        <source>Printing to %1. The printer is not answering.</source>
        <extracomment>A print job has waited for the printer system without progress. %1 is the printer name, such as Office Laser. Stop waiting leaves the blocked printer call on a worker and prevents further pages from being submitted.</extracomment>
        <translation>กำลังพิมพ์ไปยัง %1 เครื่องพิมพ์ไม่ตอบสนอง</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataFile</name>
    <message>
        <source>%1 is damaged or incomplete (%2). Replace it with a fresh copy of the language data.</source>
        <extracomment>%1 is a language data file name such as swe.traineddata. %2 is a technical detail, one of the lower-case messages in this context.</extracomment>
        <translation>%1เสียหายหรือไม่สมบูรณ์ (%2) แทนที่ด้วยสำเนาข้อมูลภาษาใหม่</translation>
    </message>
    <message>
        <source>component %1 does not start with a unichar count</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number. A unichar is one character entry in Tesseract&apos;s character list.</extracomment>
        <translation>ส่วนประกอบ%1ไม่ได้เริ่มต้นด้วยการนับแบบยูนิชาร์</translation>
    </message>
    <message>
        <source>component %1 declares %2 unichars but holds %3</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 and %3 are counts.</extracomment>
        <translation>ส่วนประกอบ%1ประกาศ%2unichars แต่เก็บ%3ไว้</translation>
    </message>
    <message>
        <source>component %1 has an empty unichar entry</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>ส่วนประกอบ%1มีรายการ Unichar ว่างเปล่า</translation>
    </message>
    <message>
        <source>component %1 lists the unichar &quot;%2&quot; twice</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 the repeated character.</extracomment>
        <translation>ส่วนประกอบ%1แสดงรายการ unichar &quot;%2&quot; สองครั้ง</translation>
    </message>
    <message>
        <source>Cannot read %1: %2</source>
        <extracomment>%1 is a language data file name, %2 the system&apos;s reason.</extracomment>
        <translation>ไม่สามารถอ่าน %1: %2</translation>
    </message>
    <message>
        <source>file is too small to hold a header</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ไฟล์เล็กเกินกว่าจะเก็บส่วนหัวได้</translation>
    </message>
    <message>
        <source>header is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ส่วนหัวถูกตัดทอน</translation>
    </message>
    <message>
        <source>implausible component count %1 - this is probably not Tesseract language data</source>
        <extracomment>Detail for the damaged language data message. %1 is a number.</extracomment>
        <translation>จำนวนส่วนประกอบที่ไม่น่าเชื่อ%1- นี่อาจไม่ใช่ข้อมูลภาษาTesseract</translation>
    </message>
    <message>
        <source>offset table needs %1 bytes but the file is only %2</source>
        <extracomment>Detail for the damaged language data message. %1 and %2 are byte counts.</extracomment>
        <translation>ตารางออฟเซ็ตต้องการ %1 ไบต์ แต่ไฟล์มีเพียง %2 ไบต์</translation>
    </message>
    <message>
        <source>offset table is truncated</source>
        <extracomment>Detail for the damaged language data message.</extracomment>
        <translation>ตารางออฟเซ็ตถูกตัดทอน</translation>
    </message>
    <message>
        <source>component %1 starts at %2, outside the %3-byte file</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset, %3 the file size in bytes.</extracomment>
        <translation>ส่วนประกอบ %1 เริ่มต้นที่ %2 ซึ่งอยู่นอกไฟล์ขนาด %3 ไบต์</translation>
    </message>
    <message>
        <source>component %1 starts at %2, before the previous component</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a byte offset.</extracomment>
        <translation>ส่วนประกอบ%1เริ่มต้นที่%2ก่อนส่วนประกอบก่อนหน้า</translation>
    </message>
    <message>
        <source>component %1 has a non-positive length %2</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number, %2 a length in bytes.</extracomment>
        <translation>ส่วนประกอบ%1มีความยาวไม่เป็นบวก%2</translation>
    </message>
    <message>
        <source>cannot seek to component %1</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>ไม่สามารถเลื่อนไปยังตำแหน่งของส่วนประกอบ %1</translation>
    </message>
    <message>
        <source>component %1 is truncated</source>
        <extracomment>Detail for the damaged language data message. %1 is a component number.</extracomment>
        <translation>ส่วนประกอบ%1ถูกตัดทอน</translation>
    </message>
</context>
<context>
    <name>mervin::TessdataManager</name>
    <message>
        <source>Chinese (Simplified)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>จีน (ตัวย่อ)</translation>
    </message>
    <message>
        <source>Chinese (Traditional)</source>
        <extracomment>OCR language model name.</extracomment>
        <translation>จีน (ตัวเต็ม)</translation>
    </message>
    <message>
        <source>German Fraktur</source>
        <extracomment>OCR language model name. Fraktur is the German blackletter typeface.</extracomment>
        <translation>ภาษาเยอรมัน Fraktur</translation>
    </message>
    <message>
        <source>Math / equation detection</source>
        <extracomment>OCR model name. The model finds math formulas instead of reading a language.</extracomment>
        <translation>การตรวจจับคณิตศาสตร์ / สมการ</translation>
    </message>
    <message>
        <source>Orientation and script detection</source>
        <extracomment>OCR model name. The model finds page orientation and writing system instead of reading a language.</extracomment>
        <translation>ตรวจหาทิศทางและระบบอักษร</translation>
    </message>
    <message>
        <source>Afrikaans</source>
        <extracomment>OCR language name.</extracomment>
        <translation>แอฟริกานส์</translation>
    </message>
    <message>
        <source>Amharic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อัมฮารา</translation>
    </message>
    <message>
        <source>Arabic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อาหรับ</translation>
    </message>
    <message>
        <source>Assamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อัสสัม</translation>
    </message>
    <message>
        <source>Azerbaijani</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อาเซอร์ไบจาน</translation>
    </message>
    <message>
        <source>Belarusian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เบลารุส</translation>
    </message>
    <message>
        <source>Bangla</source>
        <extracomment>OCR language name.</extracomment>
        <translation>บังกลา</translation>
    </message>
    <message>
        <source>Tibetan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ทิเบต</translation>
    </message>
    <message>
        <source>Bosnian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>บอสเนีย</translation>
    </message>
    <message>
        <source>Breton</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เบรตัน</translation>
    </message>
    <message>
        <source>Bulgarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>บัลแกเรีย</translation>
    </message>
    <message>
        <source>Catalan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>คาตาลัน</translation>
    </message>
    <message>
        <source>Cebuano</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เซบู</translation>
    </message>
    <message>
        <source>Czech</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เช็ก</translation>
    </message>
    <message>
        <source>Cherokee</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เชอโรกี</translation>
    </message>
    <message>
        <source>Corsican</source>
        <extracomment>OCR language name.</extracomment>
        <translation>คอร์ซิกา</translation>
    </message>
    <message>
        <source>Welsh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เวลส์</translation>
    </message>
    <message>
        <source>Danish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เดนมาร์ก</translation>
    </message>
    <message>
        <source>German</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เยอรมัน</translation>
    </message>
    <message>
        <source>Divehi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ธิเวหิ</translation>
    </message>
    <message>
        <source>Dzongkha</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ซองคา</translation>
    </message>
    <message>
        <source>Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>กรีก</translation>
    </message>
    <message>
        <source>English</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อังกฤษ</translation>
    </message>
    <message>
        <source>Esperanto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เอสเปรันโต</translation>
    </message>
    <message>
        <source>Estonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เอสโตเนีย</translation>
    </message>
    <message>
        <source>Basque</source>
        <extracomment>OCR language name.</extracomment>
        <translation>บาสก์</translation>
    </message>
    <message>
        <source>Faroese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>แฟโร</translation>
    </message>
    <message>
        <source>Persian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เปอร์เซีย</translation>
    </message>
    <message>
        <source>Filipino</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฟิลิปปินส์</translation>
    </message>
    <message>
        <source>Finnish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฟินแลนด์</translation>
    </message>
    <message>
        <source>French</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฝรั่งเศส</translation>
    </message>
    <message>
        <source>Western Frisian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฟริเซียนตะวันตก</translation>
    </message>
    <message>
        <source>Scottish Gaelic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เกลิกสกอต</translation>
    </message>
    <message>
        <source>Irish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ไอริช</translation>
    </message>
    <message>
        <source>Galician</source>
        <extracomment>OCR language name.</extracomment>
        <translation>กาลิเซีย</translation>
    </message>
    <message>
        <source>Ancient Greek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>กรีกโบราณ</translation>
    </message>
    <message>
        <source>Gujarati</source>
        <extracomment>OCR language name.</extracomment>
        <translation>คุชราต</translation>
    </message>
    <message>
        <source>Haitian Creole</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เฮติครีโอล</translation>
    </message>
    <message>
        <source>Hebrew</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฮิบรู</translation>
    </message>
    <message>
        <source>Hindi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฮินดี</translation>
    </message>
    <message>
        <source>Croatian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โครเอเชีย</translation>
    </message>
    <message>
        <source>Hungarian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ฮังการี</translation>
    </message>
    <message>
        <source>Armenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อาร์เมเนีย</translation>
    </message>
    <message>
        <source>Inuktitut</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อินุกติตุต</translation>
    </message>
    <message>
        <source>Indonesian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อินโดนีเซีย</translation>
    </message>
    <message>
        <source>Icelandic</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ไอซ์แลนด์</translation>
    </message>
    <message>
        <source>Italian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อิตาลี</translation>
    </message>
    <message>
        <source>Javanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ชวา</translation>
    </message>
    <message>
        <source>Japanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ญี่ปุ่น</translation>
    </message>
    <message>
        <source>Kannada</source>
        <extracomment>OCR language name.</extracomment>
        <translation>กันนาดา</translation>
    </message>
    <message>
        <source>Georgian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>จอร์เจีย</translation>
    </message>
    <message>
        <source>Kazakh</source>
        <extracomment>OCR language name.</extracomment>
        <translation>คาซัค</translation>
    </message>
    <message>
        <source>Khmer</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เขมร</translation>
    </message>
    <message>
        <source>Kyrgyz</source>
        <extracomment>OCR language name.</extracomment>
        <translation>คีร์กีซ</translation>
    </message>
    <message>
        <source>Korean</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เกาหลี</translation>
    </message>
    <message>
        <source>Lao</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ลาว</translation>
    </message>
    <message>
        <source>Latin</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ละติน</translation>
    </message>
    <message>
        <source>Latvian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ลัตเวีย</translation>
    </message>
    <message>
        <source>Lithuanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ลิทัวเนีย</translation>
    </message>
    <message>
        <source>Luxembourgish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ลักเซมเบิร์ก</translation>
    </message>
    <message>
        <source>Malayalam</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มาลายาลัม</translation>
    </message>
    <message>
        <source>Marathi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มราฐี</translation>
    </message>
    <message>
        <source>Macedonian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มาซิโดเนีย</translation>
    </message>
    <message>
        <source>Maltese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มอลตา</translation>
    </message>
    <message>
        <source>Mongolian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มองโกเลีย</translation>
    </message>
    <message>
        <source>Māori</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เมารี</translation>
    </message>
    <message>
        <source>Malay</source>
        <extracomment>OCR language name.</extracomment>
        <translation>มาเลย์</translation>
    </message>
    <message>
        <source>Burmese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>พม่า</translation>
    </message>
    <message>
        <source>Nepali</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เนปาล</translation>
    </message>
    <message>
        <source>Dutch</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ดัตช์</translation>
    </message>
    <message>
        <source>Occitan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อ็อกซิตัน</translation>
    </message>
    <message>
        <source>Odia</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โอดิยา</translation>
    </message>
    <message>
        <source>Punjabi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ปัญจาบ</translation>
    </message>
    <message>
        <source>Polish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โปแลนด์</translation>
    </message>
    <message>
        <source>Portuguese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โปรตุเกส</translation>
    </message>
    <message>
        <source>Pashto</source>
        <extracomment>OCR language name.</extracomment>
        <translation>พัชโต</translation>
    </message>
    <message>
        <source>Quechua</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เคชวา</translation>
    </message>
    <message>
        <source>Romanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โรมาเนีย</translation>
    </message>
    <message>
        <source>Russian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>รัสเซีย</translation>
    </message>
    <message>
        <source>Sanskrit</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สันสกฤต</translation>
    </message>
    <message>
        <source>Sinhala</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สิงหล</translation>
    </message>
    <message>
        <source>Slovak</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สโลวัก</translation>
    </message>
    <message>
        <source>Slovenian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สโลวีเนีย</translation>
    </message>
    <message>
        <source>Sindhi</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สินธิ</translation>
    </message>
    <message>
        <source>Spanish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สเปน</translation>
    </message>
    <message>
        <source>Albanian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>แอลเบเนีย</translation>
    </message>
    <message>
        <source>Serbian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เซอร์เบีย</translation>
    </message>
    <message>
        <source>Sundanese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ซุนดา</translation>
    </message>
    <message>
        <source>Swahili</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สวาฮีลี</translation>
    </message>
    <message>
        <source>Swedish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>สวีเดน</translation>
    </message>
    <message>
        <source>Syriac</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ซีเรีย</translation>
    </message>
    <message>
        <source>Tamil</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ทมิฬ</translation>
    </message>
    <message>
        <source>Tatar</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ตาตาร์</translation>
    </message>
    <message>
        <source>Telugu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เตลูกู</translation>
    </message>
    <message>
        <source>Tajik</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ทาจิก</translation>
    </message>
    <message>
        <source>Thai</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ไทย</translation>
    </message>
    <message>
        <source>Tigrinya</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ติกริญญา</translation>
    </message>
    <message>
        <source>Tongan</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ตองกา</translation>
    </message>
    <message>
        <source>Turkish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ตุรกี</translation>
    </message>
    <message>
        <source>Uyghur</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อุยกูร์</translation>
    </message>
    <message>
        <source>Ukrainian</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ยูเครน</translation>
    </message>
    <message>
        <source>Urdu</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อูรดู</translation>
    </message>
    <message>
        <source>Uzbek</source>
        <extracomment>OCR language name.</extracomment>
        <translation>อุซเบก</translation>
    </message>
    <message>
        <source>Vietnamese</source>
        <extracomment>OCR language name.</extracomment>
        <translation>เวียดนาม</translation>
    </message>
    <message>
        <source>Yiddish</source>
        <extracomment>OCR language name.</extracomment>
        <translation>ยิดดิช</translation>
    </message>
    <message>
        <source>Yoruba</source>
        <extracomment>OCR language name.</extracomment>
        <translation>โยรูบา</translation>
    </message>
</context>
<context>
    <name>mervin::UiThemePicker</name>
    <message>
        <source>UI theme</source>
        <translation>ธีม UI</translation>
    </message>
    <message>
        <source>Dark</source>
        <extracomment>UI theme name: dark windows.</extracomment>
        <translation>มืด</translation>
    </message>
    <message>
        <source>Light</source>
        <extracomment>UI theme name: light windows.</extracomment>
        <translation>สว่าง</translation>
    </message>
    <message>
        <source>Follow system</source>
        <extracomment>UI theme choice: dark or light as the operating system is set.</extracomment>
        <translation>ตามระบบ</translation>
    </message>
    <message>
        <source>Dark window, toolbars and dialogs</source>
        <translation>หน้าต่างมืด แถบเครื่องมือ และกล่องโต้ตอบ</translation>
    </message>
    <message>
        <source>Light window, toolbars and dialogs</source>
        <translation>หน้าต่าง แถบเครื่องมือ และกล่องโต้ตอบสีสว่าง</translation>
    </message>
    <message>
        <source>Switches between light and dark with the operating system</source>
        <translation>สลับระหว่างความสว่างและความมืดด้วยระบบปฏิบัติการ</translation>
    </message>
</context>
<context>
    <name>mervin::Updater</name>
    <message>
        <source>Update</source>
        <extracomment>Window title (noun): the software update.</extracomment>
        <translation>อัปเดต</translation>
    </message>
    <message>
        <source>Couldn&apos;t check for updates right now.

%1</source>
        <extracomment>%1 says why, such as a network error message.</extracomment>
        <translation>ไม่สามารถตรวจสอบการอัปเดตได้ในขณะนี้

%1</translation>
    </message>
    <message>
        <source>The update server&apos;s answer couldn&apos;t be read.</source>
        <extracomment>Shown below &quot;Couldn&apos;t check for updates right now.&quot; when the update server&apos;s answer was not release information, such as a web page from a network filter.</extracomment>
        <translation>ไม่สามารถอ่านการตอบกลับจากเซิร์ฟเวอร์อัปเดตได้</translation>
    </message>
    <message>
        <source>Check for update</source>
        <translation>ตรวจสอบการอัปเดต</translation>
    </message>
    <message>
        <source>You&apos;re up to date.

Mervin PDF %1 is the latest version.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>โปรแกรมเป็นเวอร์ชันล่าสุดแล้ว

Mervin PDF %1 เป็นเวอร์ชันล่าสุด</translation>
    </message>
    <message>
        <source>Update ready</source>
        <translation>การอัปเดตพร้อมแล้ว</translation>
    </message>
    <message>
        <source>Mervin PDF %1 has been downloaded.</source>
        <extracomment>%1 is the version number of the downloaded update.</extracomment>
        <translation>ดาวน์โหลด Mervin PDF %1 แล้ว</translation>
    </message>
    <message>
        <source>Restart now to install the update, or choose Later to install it the next time you start Mervin.</source>
        <extracomment>Shown after an automatic update downloads. Later keeps the download and installs it on the next app launch. Now installs and requests a restart; save prompts can still postpone restarting. Later and Now are button labels.</extracomment>
        <translation>เริ่ม Mervin ใหม่ตอนนี้เพื่อติดตั้งการอัปเดต หรือเลือก “ภายหลัง” เพื่อติดตั้งเมื่อคุณเริ่ม Mervin ครั้งถัดไป</translation>
    </message>
    <message>
        <source>Later</source>
        <extracomment>Defers installing the downloaded update until the next app launch.</extracomment>
        <translation>ภายหลัง</translation>
    </message>
    <message>
        <source>Now</source>
        <extracomment>Installs the downloaded update and restarts the application now.</extracomment>
        <translation>ตอนนี้</translation>
    </message>
    <message>
        <source>Update Available</source>
        <translation>มีการอัปเดตแล้ว</translation>
    </message>
    <message>
        <source>Mervin PDF %1 is available.</source>
        <extracomment>%1 is the version number of the new release.</extracomment>
        <translation>Mervin PDF %1 พร้อมให้ดาวน์โหลดแล้ว</translation>
    </message>
    <message>
        <source>You have %1.</source>
        <extracomment>%1 is the version number of this copy.</extracomment>
        <translation>คุณมี%1</translation>
    </message>
    <message>
        <source>Open Download Page</source>
        <translation>เปิดหน้าดาวน์โหลด</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.

%1</source>
        <extracomment>%1 is the file error message.</extracomment>
        <translation>ไม่สามารถบันทึกการอัปเดตได้

%1</translation>
    </message>
    <message>
        <source>Downloading Mervin PDF %1…</source>
        <extracomment>%1 is the version number being downloaded.</extracomment>
        <translation>กำลังดาวน์โหลดMervin PDF%1…</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>ยกเลิก</translation>
    </message>
    <message>
        <source>The update download failed.

%1</source>
        <extracomment>%1 is the network error message.</extracomment>
        <translation>การดาวน์โหลดอัพเดตล้มเหลว

%1</translation>
    </message>
    <message>
        <source>The downloaded update failed its integrity check and was discarded.</source>
        <translation>การอัปเดตที่ดาวน์โหลดไม่ผ่านการตรวจสอบความสมบูรณ์และถูกละทิ้ง</translation>
    </message>
    <message>
        <source>Couldn&apos;t save the update.</source>
        <translation>ไม่สามารถบันทึกการอัปเดตได้</translation>
    </message>
    <message>
        <source>Couldn&apos;t close Mervin to complete the update.

Close Settings and other dialogs and wait for running operations to finish. Then choose &quot;Check for update&quot; again.</source>
        <extracomment>Shown over the Settings window after Check for update downloaded an update, when Mervin could not close to install it or to restart into it, because an operation such as saving a file was still running or another dialog was open. A save chosen in the save prompt only starts once Settings closes, so the user closes Settings first. The download is kept. Settings is that window&apos;s title, and Check for update is its button in Settings &gt; Update; use their translations.</extracomment>
        <translation>ไม่สามารถปิด Mervin เพื่อทำการอัปเดตให้เสร็จสิ้นได้

ปิดการตั้งค่าและกล่องโต้ตอบอื่น แล้วรอให้การดำเนินการที่กำลังทำงานอยู่เสร็จสิ้น จากนั้นเลือก “ตรวจสอบการอัปเดต” อีกครั้ง</translation>
    </message>
    <message>
        <source>Couldn&apos;t start the installer. It is saved at:

%1

Run it to finish updating.</source>
        <extracomment>%1 is the path of the downloaded installer.</extracomment>
        <translation>ไม่สามารถเริ่มตัวติดตั้งได้ มันถูกบันทึกไว้ที่:

%1

เรียกใช้เพื่ออัปเดตให้เสร็จสิ้น</translation>
    </message>
    <message>
        <source>Couldn&apos;t install the update. %1

The new AppImage is saved at:

%2</source>
        <extracomment>%1 is the reason, %2 the path of the downloaded AppImage file.</extracomment>
        <translation>ไม่สามารถติดตั้งการอัปเดตได้ %1

AppImageใหม่ถูกบันทึกไว้ที่:

%2</translation>
    </message>
    <message>
        <source>Installing Mervin PDF %1…</source>
        <extracomment>%1 is the version number being installed.</extracomment>
        <translation>กำลังติดตั้งMervin PDF%1…</translation>
    </message>
    <message>
        <source>The update could not be installed.

%1</source>
        <extracomment>%1 is the package manager&apos;s error output.</extracomment>
        <translation>ไม่สามารถติดตั้งการอัปเดตได้

%1</translation>
    </message>
    <message>
        <source>This copy is not running as an AppImage.</source>
        <extracomment>AppImage is a Linux package format; keep the name as it is.</extracomment>
        <translation>สำเนานี้ไม่ได้ทำงานเป็นAppImage</translation>
    </message>
    <message>
        <source>Couldn&apos;t write to %1.</source>
        <extracomment>%1 is a folder path.</extracomment>
        <translation>ไม่สามารถเขียนไปยัง%1</translation>
    </message>
    <message>
        <source>Couldn&apos;t replace %1.</source>
        <extracomment>%1 is the path of the running AppImage file.</extracomment>
        <translation>ไม่สามารถแทนที่%1ได้</translation>
    </message>
</context>
<context>
    <name>mervin::ViewerWidget</name>
    <message>
        <source>Copy value</source>
        <translation>คัดลอกค่า</translation>
    </message>
    <message>
        <source>Delete measurement</source>
        <translation>ลบการวัด</translation>
    </message>
    <message>
        <source>Draw a line over a known dimension…</source>
        <extracomment>Prompt while calibrating: the user draws a line over a dimension whose real length they know, then types that length.</extracomment>
        <translation>ลากเส้นเหนือมิติที่รู้จัก...</translation>
    </message>
    <message>
        <source>No scale - Calibrate (paper · %1)</source>
        <extracomment>Shown when the page has no drawing scale. %1 is the unit symbol, such as mm. Values are measured on the paper until the user calibrates.</extracomment>
        <translation>ไม่มีมาตราส่วน - ปรับเทียบ (กระดาษ · %1)</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · calibrated</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user set the scale by drawing a line of known length.</extracomment>
        <translation>มาตราส่วน %1 · %2 · ปรับเทียบแล้ว</translation>
    </message>
    <message>
        <source>Scale %1 · %2 · manual</source>
        <extracomment>%1 is the drawing scale, such as 1:100. %2 is the unit symbol, such as mm. The user typed the scale.</extracomment>
        <translation>มาตราส่วน %1 · %2 · ตั้งด้วยตนเอง</translation>
    </message>
    <message>
        <source>Scale %1 · %2</source>
        <extracomment>%1 is the drawing scale, such as 1:100, read from the PDF. %2 is the unit symbol, such as mm.</extracomment>
        <translation>มาตราส่วน %1 · %2</translation>
    </message>
</context>
<context>
    <name>mervin::WindowManager</name>
    <message>
        <source>Show Mervin</source>
        <extracomment>Tray icon menu item: show the windows hidden in the tray.</extracomment>
        <translation>แสดงMervin</translation>
    </message>
    <message>
        <source>Quit Mervin</source>
        <extracomment>Tray icon menu item: close every window and exit.</extracomment>
        <translation>ออกจาก Mervin</translation>
    </message>
    <message>
        <source>Mervin PDF</source>
        <extracomment>Tooltip of the tray icon. The product name.</extracomment>
        <translation>Mervin PDF</translation>
    </message>
    <message>
        <source>Document remains loaded</source>
        <extracomment>Title of a tray notification: an inactive document could not be unloaded from memory.</extracomment>
        <translation>เอกสารยังคงโหลดอยู่</translation>
    </message>
</context>
<context>
    <name>mervin::measurementPages</name>
    <message>
        <source>Invalid measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or too large to read.</extracomment>
        <translation>ข้อมูลเมตาการวัดไม่ถูกต้อง</translation>
    </message>
    <message>
        <source>Unsupported measurement metadata.</source>
        <extracomment>Page operation error. The measurements Mervin saved in this PDF are damaged or come from a newer version.</extracomment>
        <translation>ข้อมูลเมตาการวัดที่ไม่รองรับ</translation>
    </message>
    <message>
        <source>The measurements are too large to save.</source>
        <extracomment>Reason a save, copy or page operation fails without writing anything. The measurements Mervin would store in the PDF pass the 16 MiB it reads back, as can happen when merging files that carry many measurements.</extracomment>
        <translation>การวัดมีขนาดใหญ่เกินกว่าจะบันทึกได้</translation>
    </message>
</context>
</TS>
