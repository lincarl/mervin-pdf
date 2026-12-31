#include "TestWaits.h"
#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "dialogs/PrintDialog.h"
#include "io/JobContext.h"
#include "print/PrintPreviewWidget.h"
#include "print/PrinterPreparation.h"
#include "render/Document.h"
#include "render/RenderEngine.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScopeGuard>
#include <QSpinBox>
#include <QTemporaryDir>
#include <QTimer>
#include <QtTest>

#include <functional>
#include <memory>
#include <optional>
#include <utility>

using namespace mervin;
using printing::PrinterList;
using printing::PrinterPreparation;

namespace {

struct FakePrinters
{
    std::optional<PrinterList> found = PrinterList{
        {{"Home", {}, std::nullopt}, {"Office", {}, std::nullopt}, {"Lab", {}, std::nullopt}},
        "Office"};
    int searches = 0;
    QStringList prepared;
    QString unavailable;
    QPageSize::PageSizeId officePaper = QPageSize::Legal;
    QList<QPageSize> extraOfficeForms;
    int officeCopies = 3;
    std::function<bool()> settingsChanged;
    std::function<PrinterPreparation::Ready()> createPdf;
    QList<std::function<void()>> pending;
    PrinterPreparation::Backend backend{
        [this] {
            ++searches;
            return found;
        },
        [this](const QString &name) {
            prepared.append(name);
            PrinterPreparation::Ready ready;
            if (!name.isEmpty() && name == unavailable)
                return ready;
            ready.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            ready.printer->setOutputFormat(QPrinter::PdfFormat);
            ready.printer->setDocName(name);
            if (!name.isEmpty()) {
                ready.settingsChanged = settingsChanged;
                ready.printer->setCopyCount(name == "Office" ? officeCopies : 5);
                ready.printer->setColorMode(QPrinter::GrayScale);
                ready.defaultPaper = QPageSize(name == "Office" ? officePaper
                    : name == "Home" ? QPageSize::A5 : QPageSize::A3);
                const QPageSize other(name == "Home" ? QPageSize::Letter : QPageSize::A4);
                ready.paper.supported = {other, ready.defaultPaper};
                if (name == "Office")
                    ready.paper.supported.append(extraOfficeForms);
                if (name == "Lab")
                    ready.paper.supported.append(QPageSize(QPageSize::A6));
                ready.printer->setPageSize(ready.defaultPaper);
            }
            return ready;
        },
        [this](std::function<void()> work) { pending.append(std::move(work)); },
        createPdf
    };
    PrinterPreparation preparation{backend};

    static PrinterPreparation::Ready directPdf()
    {
        PrinterPreparation::Ready pdf;
        pdf.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
        pdf.printer->setOutputFormat(QPrinter::PdfFormat);
        pdf.printer->setPageSize(QPageSize(QPageSize::A4));
        return pdf;
    }

    bool runNext(bool deliver = true)
    {
        QCoreApplication::sendPostedEvents(nullptr, QEvent::MetaCall);
        if (pending.isEmpty())
            return false;
        pending.takeFirst()();
        if (deliver)
            QCoreApplication::sendPostedEvents(nullptr, QEvent::MetaCall);
        return true;
    }

    bool postPreparation(const QString &name)
    {
        for (int i = 0; i < 16 && runNext(false); ++i) {
            if (prepared.contains(name))
                return true;
        }
        return false;
    }

    void finish()
    {
        for (int i = 0; i < 16; ++i) {
            if (!runNext())
                return;
        }
        QFAIL("Printer preparation kept scheduling more work");
    }

    bool start()
    {
        preparation.start();
        return runNext() && preparation.list().has_value();
    }
};

}

class TstPrinterPreparation : public QObject
{
    Q_OBJECT

    RenderEngine engine_;
    std::unique_ptr<Document> document_;

    PrintDialog openDialog(FakePrinters &fake,
                           std::optional<printing::Preferences> saved = std::nullopt)
    {
        return PrintDialog(nullptr, &engine_, document_.get(), 0, QPageLayout::Portrait, 1,
                           "properties", nullptr, {}, *fake.preparation.list(),
                           [&fake](const QPrinter &printer, const QString &name) {
                               return printer.docName() == name && name != fake.unavailable;
                           },
                           [](QPrinter &, const QString &) { QFAIL("Synchronous printer switch"); },
                           [](const QString &) {
                               QTest::qFail("Synchronous printer lookup", __FILE__, __LINE__);
                               return QPrinterInfo();
                           }, {}, &fake.preparation, std::move(saved));
    }

private slots:
    void initTestCase()
    {
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
        document_ = engine_.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(document_);
    }

    void cachedPaperIsReadyWhileTheDestinationIsChecked()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        QCOMPARE(fake.prepared, QStringList{"Office"});

        auto dialog = openDialog(fake);
        dialog.show();
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
        QVERIFY(paper && print && system);
        QCOMPARE(fake.searches, 1);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        QVERIFY(!dialog.preferences().printToFile);
        QVERIFY(paper->isEnabled());
        QCOMPARE(paper->count(), 2);
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Legal);
        QVERIFY(!print->isEnabled() && !system->isEnabled());
        QTest::keyClick(paper, paper->currentIndex() == 0 ? Qt::Key_End : Qt::Key_Home);
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
        QVERIFY(!print->isEnabled());
        fake.found->defaultName = QStringLiteral("Lab");

        fake.finish();
        QTRY_VERIFY(print->isEnabled() && system->isEnabled());
        QVERIFY(!dialog.preferences().printToFile);
        print->click();
        QCOMPARE(dialog.result(), int(QDialog::Accepted));
        const auto device = dialog.takeDevice();
        QVERIFY(device && device->printer);
        QCOMPARE(device->printer->docName(), QStringLiteral("Office"));
        QCOMPARE(device->printer->pageLayout().pageSize().id(), QPageSize::A4);
    }

    void changedSettingsRefreshTheSamePrinter_data()
    {
        QTest::addColumn<bool>("preparing");
        QTest::addColumn<bool>("alwaysDirty");
        QTest::newRow("change while idle") << false << false;
        QTest::newRow("change during preparation") << true << false;
        QTest::newRow("driver always reports changes") << false << true;
    }

    void changedSettingsRefreshTheSamePrinter()
    {
        QFETCH(bool, preparing);
        QFETCH(bool, alwaysDirty);
        FakePrinters fake;
        if (alwaysDirty)
            fake.settingsChanged = [] { return true; };
        QVERIFY(fake.start());
        if (preparing)
            QVERIFY(fake.postPreparation(QStringLiteral("Office")));
        else
            fake.finish();
        QCOMPARE(fake.prepared, QStringList{"Office"});
        fake.officePaper = QPageSize::Letter;
        fake.officeCopies = 7;
        if (!alwaysDirty)
            fake.preparation.settingsChanged();

        auto dialog = openDialog(fake);
        dialog.show();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(print);
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        const auto selected = dialog.preferences();
        QCOMPARE(selected.printerName, QStringLiteral("Office"));
        QCOMPARE(selected.paperKey, QPageSize(QPageSize::Letter).key());
        QCOMPARE(selected.copies, 7);
        QCOMPARE(fake.prepared, (QStringList{"Office", "Office"}));
    }

    void changedSettingsLeaveTheCurrentJobAlone()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(print);
        QTRY_VERIFY(print->isEnabled());
        print->click();
        QCOMPARE(dialog.result(), int(QDialog::Accepted));
        auto job = dialog.takeDevice();
        QVERIFY(job && job->printer);

        fake.officePaper = QPageSize::Letter;
        fake.officeCopies = 7;
        fake.preparation.settingsChanged();
        fake.finish();
        QVERIFY(job->printer);
        QCOMPARE(job->printer->pageLayout().pageSize().id(), QPageSize::Legal);
        QCOMPARE(job->printer->copyCount(), 3);
        job.reset();
        fake.finish();

        auto next = openDialog(fake);
        next.show();
        fake.finish();
        QCOMPARE(next.preferences().paperKey, QPageSize(QPageSize::Letter).key());
        QCOMPARE(next.preferences().copies, 7);
    }

    void firstPrinterSuppliesOnlyUneditedDefaults_data()
    {
        using printing::ColourMode;
        using printing::PageSelection;
        QTest::addColumn<QString>("control");
        QTest::addColumn<Qt::Key>("key");
        QTest::addColumn<QString>("printer");
        QTest::addColumn<PageSelection>("pages");
        QTest::addColumn<int>("copies");
        QTest::addColumn<ColourMode>("colour");
        QTest::newRow("current page") << "printCurrentPage" << Qt::Key_Space
            << "Office" << PageSelection::Current << 3 << ColourMode::Grayscale;
        QTest::newRow("another printer") << "printPrinter" << Qt::Key_Home
            << "Home" << PageSelection::All << 5 << ColourMode::Grayscale;
        QTest::newRow("edited copies") << "printCopies" << Qt::Key_Up
            << "Office" << PageSelection::All << 2 << ColourMode::Grayscale;
        QTest::newRow("edited colour") << "printColour" << Qt::Key_End
            << "Office" << PageSelection::All << 3 << ColourMode::BlackAndWhite;
    }

    void firstPrinterSuppliesOnlyUneditedDefaults()
    {
        QFETCH(QString, control);
        QFETCH(Qt::Key, key);
        QFETCH(QString, printer);
        QFETCH(printing::PageSelection, pages);
        QFETCH(int, copies);
        QFETCH(printing::ColourMode, colour);
        FakePrinters fake;
        QVERIFY(fake.start());
        auto dialog = openDialog(fake);
        dialog.show();
        auto *choice = dialog.findChild<QWidget *>(control);
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(choice && choice->isEnabled() && print && !print->isEnabled());
        QTest::keyClick(choice, key);
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        const auto selected = dialog.preferences();
        QCOMPARE(selected.printerName, printer);
        QCOMPARE(selected.pageSelection, pages);
        QCOMPARE(selected.copies, copies);
        QCOMPARE(selected.settings.colourMode, colour);
    }

    void switchingReadyPrintersKeepsOnlyChosenOptions_data()
    {
        using printing::ColourMode;
        QTest::addColumn<bool>("restore");
        QTest::addColumn<bool>("edit");
        QTest::addColumn<int>("expectedCopies");
        QTest::addColumn<ColourMode>("expectedColour");
        QTest::newRow("printer defaults") << false << false << 5 << ColourMode::Grayscale;
        QTest::newRow("saved choices") << true << false << 7 << ColourMode::Colour;
        QTest::newRow("explicit edits") << false << true << 4 << ColourMode::BlackAndWhite;
    }

    void switchingReadyPrintersKeepsOnlyChosenOptions()
    {
        QFETCH(bool, restore);
        QFETCH(bool, edit);
        QFETCH(int, expectedCopies);
        QFETCH(printing::ColourMode, expectedColour);
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        std::optional<printing::Preferences> saved;
        if (restore) {
            saved.emplace().setDestination("Office", false, QPageSize(QPageSize::Legal));
            saved->copies = 7;
        }
        auto dialog = openDialog(fake, saved);
        dialog.show();
        fake.finish();
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(printers && print);
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        QCOMPARE(dialog.preferences().copies, restore ? 7 : 3);
        if (edit) {
            auto *copies = dialog.findChild<QSpinBox *>("printCopies");
            auto *colour = dialog.findChild<QComboBox *>("printColour");
            QVERIFY(copies && colour);
            copies->setValue(4);
            QTest::keyClick(colour, Qt::Key_End);
        }
        QTest::keyClick(printers, Qt::Key_Home);
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        const auto selected = dialog.preferences();
        QCOMPARE(selected.printerName, QStringLiteral("Home"));
        QCOMPARE(selected.paperKey, QPageSize(QPageSize::A5).key());
        QCOMPARE(selected.copies, expectedCopies);
        QCOMPARE(selected.settings.colourMode, expectedColour);
    }

    void togglingPdfWhilePreparingKeepsNativeDefaults()
    {
        FakePrinters fake{.createPdf = FakePrinters::directPdf};
        QVERIFY(fake.start());
        auto dialog = openDialog(fake);
        dialog.show();
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(toFile && print);
        toFile->click();
        QVERIFY(dialog.preferences().printToFile);
        QCOMPARE(dialog.preferences().paperKey, QPageSize(QPageSize::A4).key());
        QVERIFY(fake.prepared.isEmpty());
        toFile->click();
        QVERIFY(!print->isEnabled());
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        const auto selected = dialog.preferences();
        QVERIFY(!selected.printToFile);
        QCOMPARE(selected.printerName, QStringLiteral("Office"));
        QCOMPARE(selected.paperKey, QPageSize(QPageSize::Legal).key());
        QCOMPARE(selected.copies, 3);
        QCOMPARE(selected.settings.colourMode, printing::ColourMode::Grayscale);
    }

    void returningFromPdfWhilePreparingKeepsTheChosenPaper_data()
    {
        QTest::addColumn<bool>("chooseLetter");
        QTest::addColumn<bool>("systemDialogue");
        QTest::newRow("saved borderless form") << false << false;
        QTest::newRow("new PDF paper choice") << true << false;
        QTest::newRow("system dialogue from PDF") << false << true;
    }

    void returningFromPdfWhilePreparingKeepsTheChosenPaper()
    {
        QFETCH(bool, chooseLetter);
        QFETCH(bool, systemDialogue);
        const QPageSize borderless(QSizeF(210, 297), QPageSize::Millimeter,
                                   QStringLiteral("A4 borderless"), QPageSize::ExactMatch);
        const QPageSize letter(QPageSize::Letter);
        FakePrinters fake{.createPdf = FakePrinters::directPdf};
        fake.extraOfficeForms = {borderless, letter};
        QVERIFY(fake.start());
        printing::Preferences saved;
        saved.setDestination("Office", false, borderless);
        auto dialog = openDialog(fake, saved);
        dialog.show();
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(paper && toFile && print);
        QVERIFY(!toFile->isChecked() && !paper->isEnabled());
        toFile->click();
        QVERIFY(toFile->isChecked() && paper->isEnabled());
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
        if (systemDialogue) {
            QVERIFY(!fake.pending.isEmpty());
            auto prepare = fake.pending.takeFirst();
            fake.finish();
            auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
            QVERIFY(system && system->isEnabled());
            system->click();
            prepare();
            fake.finish();
            const auto handoff = dialog.systemHandoff();
            QVERIFY(handoff);
            QCOMPARE(handoff->paper.name(), borderless.name());
            return;
        }
        if (chooseLetter) {
            paper->setCurrentIndex(paper->findData(QVariant::fromValue(letter)));
            QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
        }
        toFile->click();
        QVERIFY(!toFile->isChecked() && !print->isEnabled());
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        QCOMPARE(dialog.preferences().paperName, chooseLetter ? letter.name() : borderless.name());
    }

    void savedPdfWaitsForNativePrinterOnlyOnSystemRequest()
    {
        FakePrinters fake{.createPdf = FakePrinters::directPdf};
        QVERIFY(fake.start());
        fake.finish();
        PrinterPreparation::Device active;
        QObject requester;
        QVERIFY(fake.preparation.request(&requester, "Office",
                                        [&](auto device) { active = std::move(device); }));
        QVERIFY(active && active->printer);
        QSignalSpy waiting(&fake.preparation, &PrinterPreparation::dialogWaiting);
        printing::Preferences saved;
        saved.setDestination("Office", true, QPageSize(QPageSize::Letter));
        saved.copies = 7;
        auto dialog = openDialog(fake, saved);
        dialog.show();
        fake.finish();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
        QVERIFY(print && system);
        QTRY_VERIFY(print->isEnabled() && system->isEnabled());
        QVERIFY(dialog.preferences().printToFile);
        QCOMPARE(dialog.preferences().paperKey, QPageSize(QPageSize::Letter).key());
        QCOMPARE(waiting.size(), 0);

        system->click();
        QCOMPARE(waiting.size(), 1);
        QVERIFY(!print->isEnabled() && !system->isEnabled());
        active.reset();
        fake.finish();
        QVERIFY(dialog.useSystemDialog());
        const auto device = dialog.takeDevice();
        QVERIFY(device && device->printer);
        QCOMPARE(device->printer->docName(), QStringLiteral("Office"));
        QCOMPARE(device->printer->pageLayout().pageSize().id(), QPageSize::Legal);
        QCOMPARE(device->printer->copyCount(), 7);
    }

    void pdfKeepsUnselectedPrinterPaperSizes()
    {
        FakePrinters fake;
        fake.found->defaultName = QStringLiteral("Lab");
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(paper && toFile && print);
        QTRY_VERIFY(print->isEnabled());
        const auto a6 = QVariant::fromValue(QPageSize(QPageSize::A6));
        QVERIFY(paper->findData(a6) >= 0);
        paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A4))));
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);

        toFile->click();
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QVERIFY(dialog.preferences().printToFile);
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
        QVERIFY(paper->findData(a6) >= 0);
    }

    void correctedPagesShowLoadingUntilPrinterIsReady()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        auto dialog = openDialog(fake);
        dialog.show();
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        auto *pages = dialog.findChild<QLineEdit *>("printPages");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(preview && pages && print);
        QCOMPARE(preview->message(), QStringLiteral("Loading…"));
        QTest::keyClicks(pages, QStringLiteral("0"));
        QVERIFY(preview->message().contains(QStringLiteral("Page 0 is out of range")));
        pages->selectAll();
        QTest::keyClicks(pages, QStringLiteral("1"));
        QTRY_COMPARE(preview->message(), QStringLiteral("Loading…"));
        QVERIFY(!print->isEnabled());
        fake.finish();
        QTRY_VERIFY(print->isEnabled() && preview->isReady());
    }

    void recheckRecoversTheDefaultAfterStartupPreparationFails()
    {
        FakePrinters fake;
        fake.unavailable = QStringLiteral("Office");
        QVERIFY(fake.start());
        fake.finish();
        QCOMPARE(fake.prepared, QStringList{"Office"});
        fake.unavailable.clear();
        auto dialog = openDialog(fake);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        dialog.show();
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(preview && print);
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(fake.prepared.count(QStringLiteral("Office")), 2);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        QVERIFY(!dialog.preferences().printToFile);
        QVERIFY(!preview->message().contains(QStringLiteral("no longer available")));
        QTRY_VERIFY(preview->isReady());
    }

    void pdfDoesNotWaitForTheNativePrinter_data()
    {
        QTest::addColumn<bool>("printing");
        QTest::newRow("preparation pending") << false;
        QTest::newRow("printer in use") << true;
    }

    void pdfDoesNotWaitForTheNativePrinter()
    {
        QFETCH(bool, printing);
        const auto createPdf = PrinterPreparation::system().createPdf;
        int resolution = 0;
        FakePrinters fake{.createPdf = [&] {
            PrinterPreparation::Ready pdf;
            if (createPdf) {
                pdf = createPdf();
            } else {
                pdf.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
                pdf.printer->setOutputFormat(QPrinter::PdfFormat);
            }
            if (pdf.printer && pdf.printer->isValid()
                && pdf.printer->outputFormat() == QPrinter::PdfFormat)
                resolution = pdf.printer->resolution();
            return pdf;
        }};
        QVERIFY(fake.start());
        std::function<void()> prepare;
        PrinterPreparation::Device job;
        QObject requester;
        if (printing) {
            fake.finish();
            QVERIFY(fake.preparation.request(&requester, "Office",
                                            [&](auto device) { job = std::move(device); }));
            QVERIFY(job && job->printer);
        } else {
            QVERIFY(!fake.pending.isEmpty());
            prepare = fake.pending.takeFirst();
        }

        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        QVERIFY(toFile && print && preview);
        QVERIFY(!print->isEnabled());
        toFile->click();
        QVERIFY(resolution >= 600);
        QTRY_VERIFY(print->isEnabled() && preview->isReady());
        QVERIFY(dialog.preferences().printToFile);
        const auto paper = dialog.preferences().paperKey;

        if (prepare)
            prepare();
        job.reset();
        fake.finish();
        QVERIFY(print->isEnabled() && preview->isReady());
        QVERIFY(dialog.preferences().printToFile);
        QCOMPARE(dialog.preferences().paperKey, paper);
    }

    void chosenPaperSurvivesSwitchingBackBeforePdfIsReady()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        auto dialog = openDialog(fake);
        dialog.show();
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(printers && paper && toFile && print);
        printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A5);
        QTest::keyClick(paper, paper->currentIndex() == 0 ? Qt::Key_End : Qt::Key_Home);
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);

        toFile->click();
        QVERIFY(fake.postPreparation(QString()));
        QVERIFY(toFile->isChecked() && !paper->isEnabled() && !print->isEnabled());
        toFile->click();
        QVERIFY(!toFile->isChecked() && !print->isEnabled());
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QVERIFY(!dialog.preferences().printToFile);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Home"));
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
        print->click();
        QCOMPARE(dialog.result(), int(QDialog::Accepted));
        const auto device = dialog.takeDevice();
        QVERIFY(device && device->printer);
        QCOMPARE(device->printer->docName(), QStringLiteral("Home"));
        QCOMPARE(device->printer->pageLayout().pageSize().id(), QPageSize::Letter);
    }

    void savedPaperWaitsForItsPrinterAfterTheFirstList_data()
    {
        QTest::addColumn<QPageSize>("savedPaper");
        QTest::addColumn<QPageSize>("expected");
        QTest::newRow("supported") << QPageSize(QPageSize::Letter) << QPageSize(QPageSize::Letter);
        QTest::newRow("missing uses Home default")
            << QPageSize(QPageSize::Legal) << QPageSize(QPageSize::A5);
    }

    void savedPaperWaitsForItsPrinterAfterTheFirstList()
    {
        QFETCH(QPageSize, savedPaper);
        QFETCH(QPageSize, expected);
        FakePrinters fake;
        QSignalSpy listed(&fake.preparation, &PrinterPreparation::listed);
        fake.preparation.start();
        QVERIFY(!fake.preparation.list());
        QVERIFY(fake.runNext());
        QCOMPARE(listed.size(), 1);
        QVERIFY(fake.preparation.list());
        QVERIFY(fake.prepared.isEmpty());

        auto dialog = openDialog(fake);
        auto saved = dialog.preferences();
        saved.printerName = QStringLiteral("Home");
        saved.printToFile = false;
        saved.paperKey = savedPaper.key();
        saved.paperPoints = savedPaper.size(QPageSize::Point);
        saved.copies = 3;
        dialog.restorePreferences(saved);
        dialog.show();
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *copies = dialog.findChild<QSpinBox *>("printCopies");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(paper && copies && print);
        QCOMPARE(copies->value(), 3);
        copies->setValue(4);
        QVERIFY(fake.runNext());
        QCOMPARE(fake.prepared, QStringList{"Office"});
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Home"));
        QVERIFY(!paper->isEnabled() && !print->isEnabled());

        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Home"));
        QCOMPARE(paper->currentData().value<QPageSize>().id(), expected.id());
        QCOMPARE(copies->value(), 4);
    }

    void latePaperCannotReplaceTheLatestChoice()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(printers && paper && print);
        QTRY_VERIFY(print->isEnabled());
        printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
        QCOMPARE(paper->currentText(), QStringLiteral("Loading…"));
        QVERIFY(!paper->isEnabled() && !print->isEnabled());
        QVERIFY(fake.postPreparation(QStringLiteral("Home")));
        printers->setCurrentIndex(printers->findData(QStringLiteral("Lab")));
        QCoreApplication::sendPostedEvents(nullptr, QEvent::MetaCall);
        QCOMPARE(paper->currentText(), QStringLiteral("Loading…"));
        QVERIFY(!paper->isEnabled() && !print->isEnabled());

        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Lab"));
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A3);
    }

    void untouchedDialogFollowsWindowsDefault_data()
    {
        QTest::addColumn<bool>("noPrinters");
        QTest::addColumn<bool>("removeOffice");
        QTest::newRow("default changed") << false << false;
        QTest::newRow("old printer removed") << false << true;
        QTest::newRow("PDF only") << true << true;
    }

    void untouchedDialogFollowsWindowsDefault()
    {
        QFETCH(bool, noPrinters);
        QFETCH(bool, removeOffice);
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        QVERIFY(print && toFile);
        if (noPrinters)
            fake.found = PrinterList{};
        else {
            if (removeOffice)
                fake.found->printers.removeAt(1);
            fake.found->defaultName = QStringLiteral("Lab");
        }
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QVERIFY(dialog.isVisible());
        QCOMPARE(toFile->isChecked(), noPrinters);
        QCOMPARE(toFile->isEnabled(), !noPrinters);
        const QString expected = noPrinters ? QString() : QStringLiteral("Lab");
        QCOMPARE(dialog.preferences().printerName, expected);
        QVERIFY(fake.prepared.contains(expected));
        if (!noPrinters)
            QCOMPARE(dialog.preferences().paperKey, QPageSize(QPageSize::A3).key());
    }

    void printRefusesAChangedDestination()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(print);
        QTRY_VERIFY(print->isEnabled());
        QVERIFY(!dialog.preferences().printToFile);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        fake.unavailable = QStringLiteral("Office");
        print->click();
        fake.finish();
        QVERIFY(dialog.isVisible());
        QCOMPARE(dialog.result(), int(QDialog::Rejected));
        QVERIFY(dialog.preferences().printerName != QStringLiteral("Office"));
    }

    void failedRecheckKeepsOnlyPdfPrintable()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        QVERIFY(print && system && toFile);
        fake.found.reset();
        fake.finish();
        QVERIFY(!print->isEnabled() && !system->isEnabled());
        toFile->click();
        fake.finish();
        QTRY_VERIFY(print->isEnabled());
        QVERIFY(toFile->isChecked() && !system->isEnabled());
        QVERIFY(fake.prepared.contains(QString()));
    }

    void cancelledPreparationCannotTakeOverTheNextDialog()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        auto dialog = openDialog(fake);
        dialog.show();
        fake.finish();
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *cancel = dialog.findChild<QPushButton *>("printCancel");
        QVERIFY(printers && cancel);
        printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
        QVERIFY(fake.postPreparation(QStringLiteral("Home")));
        cancel->click();
        QVERIFY(!dialog.isVisible());

        auto next = openDialog(fake);
        next.show();
        fake.finish();
        auto *print = next.findChild<QPushButton *>("printConfirm");
        QVERIFY(print);
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(next.preferences().printerName, QStringLiteral("Office"));
        QCOMPARE(next.preferences().paperKey, QPageSize(QPageSize::Legal).key());
    }

    void nextDialogWaitsForDeviceDestruction()
    {
        FakePrinters fake;
        QVERIFY(fake.start());
        fake.finish();
        PrinterPreparation::Device first, second;
        QObject one, two;
        QVERIFY(fake.preparation.request(&one, "Office", [&](auto device) { first = std::move(device); }));
        QVERIFY(first && first->printer);
        QVERIFY(!fake.preparation.request(&two, "Home", [&](auto device) { second = std::move(device); }));
        QVERIFY(!fake.runNext());
        first.reset();
        QVERIFY(fake.runNext());
        QCOMPARE(fake.prepared, QStringList{"Office"});
        QVERIFY(!second);
        QVERIFY(fake.runNext());
        QVERIFY(second && second->printer);
        QCOMPARE(second->printer->docName(), QStringLiteral("Home"));
    }

    void shutdownSchedulesPrinterCleanupBeforeDelivery()
    {
        FakePrinters fake;
        const auto cleanup = qScopeGuard([&fake] { fake.finish(); });
        {
            PrinterPreparation preparation(fake.backend);
            preparation.start();
            QVERIFY(fake.runNext());
            QVERIFY(fake.runNext(false));
            QCOMPARE(fake.prepared, QStringList{"Office"});
            QVERIFY(fake.pending.isEmpty());
        }
        QCOMPARE(fake.pending.size(), 1);
    }

    void nextPrintWhileWaitingForReplacement_data()
    {
        QTest::addColumn<bool>("checking");
        QTest::addColumn<bool>("presented");
        QTest::addColumn<bool>("independentPdf");
        QTest::newRow("inactive before check finishes") << true << false << false;
        QTest::newRow("inactive after check finishes") << false << false << false;
        QTest::newRow("question already visible") << false << true << false;
        QTest::newRow("independent PDF while a printer waits") << false << false << true;
    }

    void nextPrintWhileWaitingForReplacement()
    {
        QFETCH(bool, checking);
        QFETCH(bool, presented);
        QFETCH(bool, independentPdf);
        QTemporaryDir files;
        QVERIFY(files.isValid());
        ConfigPaths::setOverrideDir(files.path());
        const auto restoreProfile = qScopeGuard([] { ConfigPaths::setOverrideDir({}); });
        const QString source = files.filePath("source.pdf");
        const QString other = files.filePath("other.pdf");
        const QString output = files.filePath("report.pdf");
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), source));
        QVERIFY(QFile::copy(source, other));
        QFile destination(output);
        QVERIFY(destination.open(QIODevice::WriteOnly));
        QCOMPARE(destination.write("previous"), 8);
        destination.close();

        FakePrinters fake;
        WindowManager manager;
        auto backend = PrinterPreparation::system();
        backend.search = [] { return PrinterList{}; };
        if (independentPdf) {
            backend.prepare = fake.backend.prepare;
            backend.createPdf = [&fake] { return fake.backend.prepare({}); };
        } else {
            backend.createPdf = {};
        }
        backend.run = [](std::function<void()> work) { QTimer::singleShot(0, qApp, std::move(work)); };
        manager.preparePrinters(std::make_unique<PrinterPreparation>(std::move(backend)));
        auto *window = manager.createWindow();
        QVERIFY(testing::openAndWait(*window, source));
        auto *tab = window->findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(testing::openAndWait(*window, other, false, -1, false));
        auto *preparation = manager.printerPreparation();
        QTRY_VERIFY(preparation->list());
        PrinterPreparation::Device active, next;
        if (independentPdf) {
            preparation->request(window, "Office", [&](auto device) { active = std::move(device); });
            QTRY_VERIFY(active && active->printer);
        }
        QObject requester;
        const auto requestNext = [&] {
            const QString name = independentPdf ? QStringLiteral("Home") : QString();
            preparation->request(&requester, name, [&](auto device) { next = std::move(device); });
        };
        job::testing::holdWhen([output](job::Step step, const QString &path) {
            return step == job::Step::Reading && path == output;
        });
        const auto release = qScopeGuard([] { job::testing::release(); });
        QStringList messages;
        QString replacementQuestion;
        QDeadlineTimer deadline(20000);
        QTimer driver;
        bool submitted = false;
        connect(&driver, &QTimer::timeout, window, [&] {
            auto *modal = qobject_cast<QDialog *>(QApplication::activeModalWidget());
            if (!modal)
                return;
            if (deadline.hasExpired()) {
                modal->reject();
            } else if (auto *box = qobject_cast<QMessageBox *>(modal)) {
                if (independentPdf && box->icon() == QMessageBox::Question) {
                    replacementQuestion = box->text();
                    box->button(QMessageBox::No)->click();
                } else if (presented && box->icon() == QMessageBox::Question) {
                    requestNext();
                    job::testing::holdWhen([](job::Step step, const QString &) {
                        return step == job::Step::Printing;
                    });
                    box->button(QMessageBox::Yes)->click();
                } else {
                    messages.append(box->text());
                    box->reject();
                }
            } else if (auto *picker = qobject_cast<QFileDialog *>(modal)) {
                auto *name = picker->findChild<QLineEdit *>("fileNameEdit");
                if (!name || submitted) {
                    picker->reject();
                    return;
                }
                name->setText(QDir::toNativeSeparators(output));
                QMetaObject::invokeMethod(picker, "accept");
                submitted = picker->result() == QDialog::Accepted;
            } else if (auto *print = modal->findChild<QPushButton *>("printConfirm");
                       print && print->isEnabled()) {
                QTimer::singleShot(0, print, &QPushButton::click);
            }
        });
        driver.start(10);
        QVERIFY(QMetaObject::invokeMethod(window, "printDocument"));
        QVERIFY(submitted);
        QTRY_COMPARE(job::testing::held(), 1);
        if (!presented)
            QVERIFY(window->focusTabIfOpen(QFileInfo(other).canonicalFilePath()));
        if (checking)
            requestNext();
        QVERIFY(!next);
        job::testing::release();
        if (presented) {
            QTRY_VERIFY(next && next->printer && job::testing::held() == 1);
            job::testing::release();
        }
        QTRY_VERIFY(tab->isUsable());
        if (!presented && !checking)
            requestNext();
        if (independentPdf) {
            QVERIFY(!next);
            active.reset();
        }
        QTRY_VERIFY(next && next->printer && tab->isUsable());
        QVERIFY(messages.isEmpty());
        QVERIFY(destination.open(QIODevice::ReadOnly));
        if (presented) {
            QCOMPARE(destination.read(5), QByteArray("%PDF-"));
            QVERIFY(manager.printPreferences(source));
        } else {
            QCOMPARE(destination.readAll(), QByteArray("previous"));
            QVERIFY(!manager.printPreferences(source));
            destination.close();
            QVERIFY(replacementQuestion.isEmpty());
            QVERIFY(window->focusTabIfOpen(tab->canonicalPath()));
            if (independentPdf) {
                QTRY_VERIFY(!replacementQuestion.isEmpty() || !messages.isEmpty());
                QVERIFY2(messages.isEmpty(), qPrintable(messages.join('\n')));
                QVERIFY(replacementQuestion.contains(QStringLiteral("report.pdf")));
                QVERIFY(destination.open(QIODevice::ReadOnly));
                QCOMPARE(destination.readAll(), QByteArray("previous"));
                QVERIFY(!manager.printPreferences(source));
            } else {
                QTRY_COMPARE(messages, QStringList{"Could not start the print job."});
            }
        }
    }

    void firstWindowPreparesTheFirstPrinterWithoutADefault()
    {
        QTemporaryDir profile;
        QVERIFY(profile.isValid());
        ConfigPaths::setOverrideDir(profile.path());
        const auto restoreProfile = qScopeGuard([] { ConfigPaths::setOverrideDir({}); });
        Settings settings;
        settings.autoUpdate = false;
        settings.closeToTray = false;
        QVERIFY(settings.save());

        FakePrinters fake;
        fake.found->defaultName.clear();
        WindowManager manager;
        manager.preparePrinters(std::make_unique<PrinterPreparation>(fake.backend));
        QCoreApplication::processEvents();
        fake.finish();
        QCOMPARE(fake.searches, 0);

        manager.createWindow();
        QCoreApplication::processEvents();
        fake.finish();
        QCOMPARE(fake.prepared, QStringList{"Home"});
        manager.createWindow();
        QCoreApplication::processEvents();
        fake.finish();
        QCOMPARE(fake.searches, 1);
    }
};

QTEST_MAIN(TstPrinterPreparation)
#include "tst_printer_preparation.moc"
