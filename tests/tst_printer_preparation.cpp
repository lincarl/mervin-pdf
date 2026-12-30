#include "TestWaits.h"
#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "dialogs/PrintDialog.h"
#include "io/JobContext.h"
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
    QList<std::function<void()>> pending;
    PrinterPreparation::Backend backend{
        [this] {
            ++searches;
            return found;
        },
        [this](const QString &name) {
            prepared.append(name);
            PrinterPreparation::Ready ready;
            ready.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            ready.printer->setOutputFormat(QPrinter::PdfFormat);
            ready.printer->setDocName(name);
            if (!name.isEmpty()) {
                ready.defaultPaper = QPageSize(name == "Office" ? QPageSize::Legal
                    : name == "Home" ? QPageSize::A5 : QPageSize::A3);
                const QPageSize other(name == "Home" ? QPageSize::Letter : QPageSize::A4);
                ready.paper.supported = {other, ready.defaultPaper};
                ready.printer->setPageSize(ready.defaultPaper);
            }
            return ready;
        },
        [this](std::function<void()> work) { pending.append(std::move(work)); }
    };
    PrinterPreparation preparation{backend};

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

    PrintDialog openDialog(FakePrinters &fake)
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
                           }, {}, &fake.preparation);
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

    void nextPrintWhileWaitingForReplacement_data()
    {
        QTest::addColumn<bool>("checking");
        QTest::addColumn<bool>("presented");
        QTest::newRow("inactive before check finishes") << true << false;
        QTest::newRow("inactive after check finishes") << false << false;
        QTest::newRow("question already visible") << false << true;
    }

    void nextPrintWhileWaitingForReplacement()
    {
        QFETCH(bool, checking);
        QFETCH(bool, presented);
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

        WindowManager manager;
        auto backend = PrinterPreparation::system();
        backend.search = [] { return PrinterList{}; };
        backend.run = [](std::function<void()> work) { QTimer::singleShot(0, qApp, std::move(work)); };
        manager.preparePrinters(std::make_unique<PrinterPreparation>(std::move(backend)));
        auto *window = manager.createWindow();
        QVERIFY(testing::openAndWait(*window, source));
        auto *tab = window->findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(testing::openAndWait(*window, other, false, -1, false));
        auto *preparation = manager.printerPreparation();
        QTRY_VERIFY(preparation->list());
        PrinterPreparation::Device next;
        QObject requester;
        const auto requestNext = [&] {
            preparation->request(&requester, {}, [&](auto device) { next = std::move(device); });
        };
        job::testing::holdWhen([output](job::Step step, const QString &path) {
            return step == job::Step::Reading && path == output;
        });
        const auto release = qScopeGuard([] { job::testing::release(); });
        QStringList messages;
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
                if (presented && box->icon() == QMessageBox::Question) {
                    requestNext();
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
        QTRY_VERIFY(tab->isUsable());
        if (!presented && !checking)
            requestNext();
        QTRY_VERIFY(next && next->printer && tab->isUsable());
        QVERIFY(messages.isEmpty());
        QVERIFY(destination.open(QIODevice::ReadOnly));
        if (presented) {
            QCOMPARE(destination.read(5), QByteArray("%PDF-"));
            QVERIFY(manager.printPreferences(source));
        } else {
            QCOMPARE(destination.readAll(), QByteArray("previous"));
            QVERIFY(!manager.printPreferences(source));
            QVERIFY(window->focusTabIfOpen(tab->canonicalPath()));
            QTRY_COMPARE(messages, QStringList{"Could not start the print job."});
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
