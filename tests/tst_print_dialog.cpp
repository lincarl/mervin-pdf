#include "dialogs/PrintDialog.h"
#include "dialogs/PrintPasswordDialog.h"
#include "print/PrintPreviewWidget.h"
#include "print/PrintServer.h"
#include "print/PrinterPreparation.h"
#include "render/Document.h"
#include "render/RenderEngine.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QAbstractItemView>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QInputMethodEvent>
#include <QJsonDocument>
#include <QLabel>
#include <QLineEdit>
#include <QPaintEngine>
#include <QPainter>
#include <QPdfWriter>
#include <QPrinter>
#include <QPrintDialog>
#include <QPrintEngine>
#include <QPrinterInfo>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSignalSpy>
#include <QSpinBox>
#include <QTemporaryDir>
#include <QTimer>
#include <QUuid>
#include <QtTest>

#include <algorithm>
#include <cmath>
#include <future>
#include <memory>
#include <thread>
#include <vector>

using namespace mervin;

Q_DECLARE_METATYPE(PrintDialog::PaperCapabilities)

namespace {

// Uses Qt's PDF geometry and supplies the duplex property ignored by PDF output.
class RecordingPrintEngine : public QPrintEngine
{
public:
    explicit RecordingPrintEngine(QPrintEngine *base) : base_(base) {}
    QList<PrintEnginePropertyKey> layoutWrites;
    int jobWrites = 0;
    bool hasHardwareMargins = false;
    bool updatesMarginsOnRotation = false;
    bool rejectLayout = false;
    bool missingDefaultPaper = false;
    bool rejectDuplex = false;
    bool ignoreDuplex = false;
    bool duplexChangesMargins = false;

    void setProperty(PrintEnginePropertyKey key, const QVariant &value) override
    {
        if (key == PPK_QPageSize || key == PPK_Orientation || key == PPK_QPageLayout)
            layoutWrites.append(key);
        if (key == PPK_QPageLayout && rejectLayout)
            return;
        if (key == PPK_CopyCount || key == PPK_ColorMode || key == PPK_Duplex)
            ++jobWrites;
        if (key == PPK_Duplex) {
            if (ignoreDuplex && value.toInt() != QPrinter::DuplexNone)
                return;
            duplex_ = value;
            if (rejectDuplex && duplex_.toInt() != QPrinter::DuplexNone)
                failedReset_ = true;
            if (duplexChangesMargins) {
                auto layout = base_->property(PPK_QPageLayout).value<QPageLayout>();
                layout.setMinimumMargins(duplexMinimum());
                base_->setProperty(PPK_QPageLayout, QVariant::fromValue(layout));
            }
        } else {
            if (key == PPK_QPageSize && failedReset_) {
                if (duplex_.toInt() != QPrinter::DuplexNone)
                    return;
                failedReset_ = false;
            }
            base_->setProperty(key, value);
        }
    }
    QVariant property(PrintEnginePropertyKey key) const override
    {
        if (key == PPK_QPageLayout && failedReset_)
            return QVariant::fromValue(QPageLayout());
        if (key == PPK_QPageLayout && duplexChangesMargins) {
            auto layout = base_->property(key).value<QPageLayout>();
            layout.setMinimumMargins(duplexMinimum());
            return QVariant::fromValue(layout);
        }
        if (key == PPK_QPageLayout && missingDefaultPaper && !layoutWrites.contains(PPK_QPageSize)) {
            QPageLayout unresolved;
            unresolved.setOrientation(QPageLayout::Landscape);
            return QVariant::fromValue(unresolved);
        }
        if (key == PPK_QPageLayout && hasHardwareMargins) {
            auto layout = base_->property(key).value<QPageLayout>();
            const bool rotated = updatesMarginsOnRotation
                && layout.orientation() == QPageLayout::Landscape;
            layout.setMinimumMargins(rotated ? QMarginsF(2, 1, 2, 1) : QMarginsF(1, 1, 1, 1));
            return QVariant::fromValue(layout);
        }
        return key == PPK_Duplex ? duplex_ : base_->property(key);
    }
    bool newPage() override { return base_->newPage(); }
    bool abort() override { return base_->abort(); }
    int metric(QPaintDevice::PaintDeviceMetric metric) const override { return base_->metric(metric); }
    QPrinter::PrinterState printerState() const override { return base_->printerState(); }

private:
    QMarginsF duplexMinimum() const
    {
        return duplex_.toInt() == QPrinter::DuplexNone ? QMarginsF(1, 1, 1, 1)
                                                      : QMarginsF(42, 1, 42, 1);
    }

    QPrintEngine *base_;
    QVariant duplex_ = int(QPrinter::DuplexNone);
    bool failedReset_ = false;
};

// Exercises the Windows setting order with the recording engine.
class WindowsPaintEngine : public QPaintEngine
{
public:
    Type type() const override { return Windows; }
    bool begin(QPaintDevice *) override { return false; }
    bool end() override { return false; }
    void updateState(const QPaintEngineState &) override {}
    void drawPixmap(const QRectF &, const QPixmap &, const QRectF &) override {}
};

// The caller owns both supplied engines and keeps them alive through printer destruction.
class EnginePrinter : public QPrinter
{
public:
    EnginePrinter(QPrintEngine *print, QPaintEngine *paint)
    {
        setOutputFormat(QPrinter::PdfFormat);
        setEngines(print, paint);
    }
};

QColor centreColour(PrintPreviewWidget *preview)
{
    const QImage image = preview->grab().toImage();
    return image.pixelColor(image.width() / 2, image.height() / 2);
}

QRect matchingBounds(const QImage &image, bool paper)
{
    QRect bounds;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            const bool match = paper ? pixel.red() > 250 && pixel.green() > 250 && pixel.blue() > 250
                                     : pixel.red() > 180 && pixel.green() < 80 && pixel.blue() < 80;
            if (match)
                bounds |= QRect(x, y, 1, 1);
        }
    }
    return bounds;
}

// Where the preview should draw the fixture's red region, the left 75 x 160 points of a
// page, for a page whose top-left corner is at `origin` on the sheet, in points, and
// that prints at `scale` times its size. `paper` is the sheet's bounds in the preview.
QRectF expectedRed(const QRect &paper, const QPageLayout &layout, const QPointF &origin,
                   double scale)
{
    const double perPoint = paper.width() / layout.fullRect(QPageLayout::Point).width();
    return {QPointF(paper.topLeft()) + origin * perPoint, QSizeF(75, 160) * scale * perPoint};
}

// Whether the preview draws the red region within two pixels of `expected` on every
// edge. Wait for the whole rectangle, never one edge or one dimension of it. A later
// render of an unchanged placement can move one edge by a pixel, and the dialog can
// apply several changed settings in one refresh. `found` describes the bounds drawn.
bool redPlacedAt(PrintPreviewWidget *preview, const QRectF &expected, QString *found)
{
    const QRect bounds = matchingBounds(preview->grab().toImage(), false);
    *found = QStringLiteral("red drawn at %1,%2 %3 x %4, expected %5,%6 %7 x %8")
                 .arg(bounds.left()).arg(bounds.top()).arg(bounds.width()).arg(bounds.height())
                 .arg(expected.left(), 0, 'f', 1).arg(expected.top(), 0, 'f', 1)
                 .arg(expected.width(), 0, 'f', 1).arg(expected.height(), 0, 'f', 1);
    return !bounds.isEmpty() && std::abs(bounds.left() - expected.left()) <= 2
           && std::abs(bounds.top() - expected.top()) <= 2
           && std::abs(bounds.left() + bounds.width() - expected.right()) <= 2
           && std::abs(bounds.top() + bounds.height() - expected.bottom()) <= 2;
}

// Writes a one-page PDF with a complete cross-reference table and returns its path.
QString writePagePdf(const QTemporaryDir &dir, const QString &name, const QByteArray &page,
                     const QByteArray &content)
{
    const QList<QByteArray> objects{
        "<< /Type /Catalog /Pages 2 0 R >>",
        "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        "<< /Type /Page /Parent 2 0 R " + page + " /Contents 4 0 R >>",
        "<< /Length " + QByteArray::number(content.size()) + " >>\nstream\n" + content
            + "\nendstream",
    };
    QByteArray pdf = "%PDF-1.7\n";
    QByteArray xref = "0000000000 65535 f \n";
    for (qsizetype i = 0; i < objects.size(); ++i) {
        xref += QByteArray::number(pdf.size()).rightJustified(10, '0') + " 00000 n \n";
        pdf += QByteArray::number(i + 1) + " 0 obj\n" + objects[i] + "\nendobj\n";
    }
    const QByteArray start = QByteArray::number(pdf.size());
    const QByteArray size = QByteArray::number(objects.size() + 1);
    pdf += "xref\n0 " + size + "\n" + xref + "trailer\n<< /Size " + size
           + " /Root 1 0 R >>\nstartxref\n" + start + "\n%%EOF\n";
    const QString path = dir.filePath(name);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(pdf) != pdf.size())
        return {};
    return path;
}

void configurePrinter(QPrinter &printer)
{
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(18, 24, 30, 36), QPageLayout::Point);
}

// Observes retirement of the preview's queued and active render jobs after delivery.
bool previewRenderRetired(const RenderEngine &engine, const QSignalSpy &results)
{
    if (results.isEmpty())
        return false;
    const auto result = results.constLast().constFirst().value<RenderResult>();
    return RenderEngine::testing::pendingRequests(engine, result.requester) == 0;
}

printing::Printers namedPrinters(const QStringList &names)
{
    printing::Printers printers;
    for (const QString &name : names)
        printers.append({name, QString(), QPrinterInfo()});
    return printers;
}

printing::PrinterList listOf(const QStringList &names, const QString &defaultName = {})
{
    return {namedPrinters(names), defaultName};
}

// Test printers do not exist, so QPrinter cannot be on them.
bool onAnyPrinter(const QPrinter &, const QString &)
{
    return true;
}

QStringList listedPrinters(const QComboBox &combo)
{
    QStringList names;
    for (int i = 0; i < combo.count(); ++i)
        names.append(combo.itemData(i).toString());
    return names;
}

QList<QPageSize::PageSizeId> paperIds(const QComboBox &combo)
{
    QList<QPageSize::PageSizeId> ids;
    for (int i = 0; i < combo.count(); ++i)
        ids.append(combo.itemData(i).value<QPageSize>().id());
    std::ranges::sort(ids);
    return ids;
}

// Counts the paints a widget receives.
class PaintCounter : public QObject
{
public:
    explicit PaintCounter(QWidget *widget) { widget->installEventFilter(this); }
    int paints = 0;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::Paint)
            ++paints;
        return QObject::eventFilter(watched, event);
    }
};

// Each printer offers A4 and its own second paper size, so the paper list shows which
// printer is selected.
PrintDialog::PaperQuery onePaperEach()
{
    return [](const QString &name) {
        if (name == QStringLiteral("Office"))
            return PrintDialog::PaperCapabilities{{QPageSize(QPageSize::A4)}, false, {}, {}};
        const QPageSize::PageSizeId id = name == QStringLiteral("Home") ? QPageSize::Letter
            : name == QStringLiteral("Lab") ? QPageSize::Legal : QPageSize::A5;
        return PrintDialog::PaperCapabilities{{QPageSize(QPageSize::A4), QPageSize(id)}, false,
                                              {}, {}};
    };
}

// Choices saved for printing to Home on Letter paper, which only Home offers.
printing::Preferences savedForHome(PrintDialog &dialog)
{
    auto saved = dialog.preferences();
    saved.printerName = QStringLiteral("Home");
    saved.printToFile = false;
    saved.paperKey = QPageSize(QPageSize::Letter).key();
    saved.paperPoints = QPageSize(QPageSize::Letter).size(QPageSize::Point);
    saved.copies = 3;
    return saved;
}

// The test printers do not exist, so unless a test supplies its own, Qt's switch and
// lookups behave as without them and never ask the host's print server about one.
class TestPrintDialog : public PrintDialog
{
public:
    TestPrintDialog(QPrinter *printer, RenderEngine *engine, Document *document, int rotation,
                    QPageLayout::Orientation initialOrientation, int currentPage,
                    const QString &suggestedFileName, QWidget *parent = nullptr,
                    PaperQuery paperQuery = {},
                    std::optional<printing::PrinterList> printers = std::nullopt,
                    PrinterCheck printerCheck = {}, PrinterSwitch printerSwitch = {},
                    PrinterLookup printerLookup = {}, PrinterPreparer preparer = {})
        : PrintDialog(printer, engine, document, rotation, initialOrientation, currentPage,
                      suggestedFileName, parent, std::move(paperQuery), std::move(printers),
                      std::move(printerCheck),
                      printerSwitch ? std::move(printerSwitch) : PrinterSwitch(switchWithoutPrinters),
                      printerLookup ? std::move(printerLookup)
                                    : PrinterLookup([](const QString &) { return QPrinterInfo(); }),
                      std::move(preparer))
    {
    }

private:
    // As QPrinter::setPrinterName(), which leaves the QPrinter as it is for a printer it
    // cannot find.
    static void switchWithoutPrinters(QPrinter &printer, const QString &name)
    {
        if (name.isEmpty())
            printer.setOutputFormat(QPrinter::PdfFormat);
    }
};

// Prepares the QPrinters of chosen printers when the test answers, as a print server that
// answers late would. Its QPrinters print on the printer `on` names for them, since test
// printers do not exist.
class FakePreparer
{
public:
    QStringList requested;
    QHash<const QPrinter *, QString> on;
    int destroyed = 0;

    ~FakePreparer()
    {
        for (std::thread &thread : askers_)
            thread.join();
    }

    PrintDialog::PrinterPreparer preparer()
    {
        PrintDialog::PrinterPreparer preparer;
        preparer.start = [this](const QString &name, std::optional<QPrinterInfo>, QPointer<QObject>,
                                printing::PasswordAnswer answer,
                                std::function<void(std::shared_ptr<PrintDialog::Preparation>)> done) {
            requested.append(name);
            pending_.append({name, std::move(answer), std::move(done)});
        };
        return preparer;
    }

    // From another thread, as the preparation would, the print server asks for a password
    // while `name`'s QPrinter is prepared. The answer arrives in the future returned.
    std::future<std::optional<printing::Credentials>> askPassword(const QString &name)
    {
        const auto request = std::ranges::find(pending_, name, &Pending::name);
        Q_ASSERT(request != pending_.end());
        auto answer = request->answer;
        auto promise = std::make_shared<std::promise<std::optional<printing::Credentials>>>();
        auto future = promise->get_future();
        askers_.emplace_back([answer, promise] {
            promise->set_value(answer({QStringLiteral("print-user"), false, false}));
        });
        return future;
    }

    PrintDialog::PrinterCheck check()
    {
        return [this](const QPrinter &printer, const QString &name) { return on.value(&printer) == name; };
    }

    // Answers the oldest request for `name`, with a QPrinter on it when it was found.
    void answer(const QString &name, bool found = true)
    {
        const auto request = std::ranges::find(pending_, name, &Pending::name);
        QVERIFY(request != pending_.end());
        const Pending answered = *request;
        pending_.erase(request);
        auto result = std::make_shared<PrintDialog::Preparation>();
        if (found)
            result->printer = make(name);
        answered.done(std::move(result));
    }

    qsizetype pending() const { return pending_.size(); }

    std::unique_ptr<QPrinter> make(const QString &name)
    {
        auto printer = std::make_unique<Tracked>(*this);
        configurePrinter(*printer);
        on.insert(printer.get(), name);
        return printer;
    }

private:
    struct Tracked : QPrinter
    {
        explicit Tracked(FakePreparer &owner) : owner(owner) {}
        ~Tracked() override
        {
            owner.on.remove(this);
            ++owner.destroyed;
        }
        FakePreparer &owner;
    };
    struct Pending
    {
        QString name;
        printing::PasswordAnswer answer;
        std::function<void(std::shared_ptr<PrintDialog::Preparation>)> done;
    };
    QList<Pending> pending_;
    std::vector<std::thread> askers_;
};

} // namespace

class TstPrintDialog : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void defaultsAndLiveSettings();
    void automaticScaleFollowsPreviewGeometry();
    void repeatPageControlsAndIndependentOrientation();
    void preferencesRestoreAllChoices();
    void preferencesFallBackForUnavailablePrinterAndPaper();
    void unavailablePaperUsesSafeFallback_data();
    void unavailablePaperUsesSafeFallback();
    void systemHandoffRestoresMarginsAfterPaperChoice();
    void customPaperKeepsMetricDimensions_data();
    void customPaperKeepsMetricDimensions();
    void preferencesHandleChangedPageCounts();
    void previewOnlyWritesChangedPrinterSettings_data();
    void previewOnlyWritesChangedPrinterSettings();
    void duplexChangesRespectPreferredMargins_data();
    void duplexChangesRespectPreferredMargins();
    void rejectedDuplexCanBeUndone();
    void ignoredDuplexUsesSingleSided_data();
    void ignoredDuplexUsesSingleSided();
    void ignoredDuplexAfterPaperChoice_data();
    void ignoredDuplexAfterPaperChoice();
    void duplexChoiceSurvivesSingleSidedPrinter();
    void preparingTheSamePrinterAgainRetriesSavedDuplex();
    void systemHandoffRejectsFailedReset();
    void windowsDefaultPaperInitializesDriver_data();
    void windowsDefaultPaperInitializesDriver();
    void missingDefaultPaperUsesSupportedFallback_data();
    void missingDefaultPaperUsesSupportedFallback();
    void switchWithoutDefaultSelectsOnlyLabel();
    void printerChangesSelectDefaultPaper();
    void printerPaperAliasesReuseEntries();
    void paperAliasesPreserveFirstAndDefaultForms();
    void legacyA4IgnoresUnrelatedLandscapeStock();
    void nativePaperCapabilities_data();
    void nativePaperCapabilities();
    void nativePaperSwitchAndPdfFallback();
    void systemHandoffKeepsSelectedPrinterDefault_data();
    void systemHandoffKeepsSelectedPrinterDefault();
    void systemHandoffFromSavedPdfUsesPrinterDefault_data();
    void systemHandoffFromSavedPdfUsesPrinterDefault();
    void systemHandoffRestoresPreferences_data();
    void systemHandoffRestoresPreferences();
    void systemPaperRememberedForReprint_data();
    void systemPaperRememberedForReprint();
    void systemHandoffRestoresRejectedLayout_data();
    void systemHandoffRestoresRejectedLayout();
    void restoredDuplexReachesPrinter();
    void customOrderValidationAndStaleResults();
    void sheetAlwaysFitsAfterResizeAndOrientation();
    void settingsChangesRenderAtOnceAndCoalesceBursts();
    void typedPageSelectionsWaitForAPause();
    void blackAndWhitePreviewConvertsOnce();
    void previewReportsAnUnrenderablePage();
    void previewPredictsAPrintRefusal();
    void previewShowsTheVisiblePartOfALargePage();
    void cancellingSaveKeepsDialogOpen();
    void staleSamePagePreviewCannotReplaceNewGeneration();
    void foundPrintersJoinAndLeaveWithoutChangingTheSelection();
    void removedSelectedPrinterSwitchesLikeAManualChoice();
    void foundPrintersKeepTheDialogSize();
    void firstSearchRestoresAMissingSavedPrinter();
    void firstInputEndsTheFirstSearchExceptions_data();
    void firstInputEndsTheFirstSearchExceptions();
    void changedChoicesKeepTheirPrinterWhenTheSavedOneReturns();
    void laterSearchesKeepTheSelectionWhenTheSavedPrinterReturns();
    void savedPrintToFileReturnsWithItsPrinter();
    void changedDefaultPrinterKeepsTheSelection();
    void firstSearchReplacesARemovedPrinterWithItsPaper();
    void identicalSearchChangesNothing();
    void dialogOpensOnTheListDefault();
    void printRefusesAPrinterTheQPrinterIsNotOn();
    void printSkipsEveryGonePrinter();
    void printerQtCannotSwitchToIsAskedAboutOnce();
    void secondPrintRightAfterASwitchIsIgnored();
    void searchesWaitWhilePrintersAreChosen();
    void systemDialogueOpensOnTheReplacementPrinter();
    void systemDialogueWithNoPrinterLeftSaysSo();
    void firstSearchAppliesPrinterDefaultsAtOnce();
    void firstSearchShowsWhatAFreshListWouldShow();
    void searchesWaitWhilePrintIsCarriedOut();
    void newPrinterDetailsRefreshPaperSizes();
    void listsWithoutDetailsKeepTheSelectedPaperSizes();
    void savedChoicesUseTheListsDetails();
    void chosenPrinterIsPreparedWhileTheDialogWorks();
    void quickPreparationShowsNoWaitingNotice();
    void preparationForAnotherPrinterChangesNothing();
    void closedDialogDropsALatePreparation();
    void preparationAsksForThePasswordOverTheDialog();
    void passwordRequestsEndWithTheirPrinter();
    void typingAPasswordIsNoInputInThePrintDialog();
    void passwordRequestClosesWhenItsPrinterLeaves();
    void printToFileWhileAPrinterIsPreparedAsksNobodyHere();
    void printWaitsForAGonePrinterToBeAskedAgain();
    void restoredPrinterWaitsForItsPaper();
    void firstSearchWaitsForThePrinterItShows();
    void printerWithDroppedDetailsIsPreparedAgain();
    void stepsThatWaitedRunWhenTheWaitEndsOtherwise();
    void printPressedWhileTheSystemDialogueWaitsChangesNothing();
    void firstSearchRestoresSavedChoicesWhenItsPrinterIsGone();

private:
    QTemporaryDir files_;
    QString sourcePath_;
};

void TstPrintDialog::initTestCase()
{
    QVERIFY(files_.isValid());
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    // Use the same pinned Latin font as the translation layout suite on both
    // platforms. MERVIN_TEST_FONT names a font in the shared test-font directory.
    const QString fontPath = qEnvironmentVariable("MERVIN_TEST_FONT");
    if (!fontPath.isEmpty()) {
        const QString latinPath = QFileInfo(fontPath).absoluteDir().filePath(
            QStringLiteral("NotoSans-Regular.ttf"));
        QVERIFY2(QFontDatabase::addApplicationFont(latinPath) >= 0,
                 qPrintable(QStringLiteral("Could not load %1. Run scripts/fetch-test-font.py.")
                                .arg(latinPath)));
    }
    QVERIFY2(QFontDatabase::families().contains(QStringLiteral("Noto Sans")),
             "Noto Sans is required. Set MERVIN_TEST_FONT after running scripts/fetch-test-font.py.");
    QApplication::setFont(QFont(QStringLiteral("Noto Sans"), 10));
    sourcePath_ = files_.filePath("coloured-pages.pdf");
    QPdfWriter writer(sourcePath_);
    writer.setResolution(72);
    writer.setPageSize(QPageSize(QSizeF(100, 160), QPageSize::Point));
    writer.setPageMargins(QMarginsF());
    QPainter painter(&writer);
    QVERIFY(painter.isActive());
    const QColor colours[] = {QColor(220, 20, 20), QColor(20, 170, 20), QColor(20, 20, 220)};
    for (int page = 0; page < 3; ++page) {
        if (page)
            QVERIFY(writer.newPage());
        painter.fillRect(QRectF(0, 0, 75, 160), colours[page]);
    }
    QVERIFY(painter.end());
}

void TstPrintDialog::defaultsAndLiveSettings()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 2, "coloured");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *alignment = dialog.findChild<QComboBox *>("printAlignment");
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    auto *scale = dialog.findChild<QComboBox *>("printScale");
    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
    QVERIFY(preview && alignment && colour && scale && percent);
    QCOMPARE(alignment->count(), 4);
    QCOMPARE(alignment->itemText(0), QStringLiteral("Centered"));
    QCOMPARE(alignment->itemText(1), QStringLiteral("Centered vertically"));
    QCOMPARE(alignment->itemText(2), QStringLiteral("Centered horizontally"));
    QCOMPARE(alignment->itemText(3), QStringLiteral("Top left"));
    QCOMPARE(alignment->currentIndex(), 0);
    QCOMPARE(scale->currentIndex(), 0);
    QCOMPARE(colour->count(), 3);
    QCOMPARE(colour->itemText(2), QStringLiteral("Black and white"));
    QTRY_VERIFY(preview->isReady());
    QVERIFY(centreColour(preview).red() > 180);

    colour->setCurrentIndex(1);
    QTRY_COMPARE(centreColour(preview).red(), centreColour(preview).green());
    const QColor gray = centreColour(preview);
    QCOMPARE(gray.red(), gray.green());
    QCOMPARE(gray.green(), gray.blue());
    QVERIFY(gray.red() > 0 && gray.red() < 255);
    colour->setCurrentIndex(2);
    QTRY_COMPARE(centreColour(preview), QColor(Qt::black));
    colour->setCurrentIndex(0);

    QTRY_VERIFY(centreColour(preview).red() > 180);

    // Each placement is checked against where the settings put the 100 x 160 pt page.
    const QPageLayout layout = printer.pageLayout();
    const QRectF printable = layout.paintRect(QPageLayout::Point);
    const QRect paper = matchingBounds(preview->grab().toImage(), true);
    QVERIFY(!paper.isEmpty());
    const double fit = std::min(printable.width() / 100, printable.height() / 160);
    QVERIFY(fit * 100 > 400);
    QVERIFY(!percent->isEnabled());
    QCOMPARE(percent->value(), qRound(fit * 100));
    const auto centred = [&printable](double scale) {
        return printable.center() - QPointF(50, 80) * scale;
    };
    QString found;
    QTRY_VERIFY2(redPlacedAt(preview, expectedRed(paper, layout, centred(fit), fit), &found),
                 qPrintable(found));
    scale->setCurrentIndex(1);
    QVERIFY(!percent->isEnabled());
    QTRY_COMPARE(percent->value(), 100);
    QTRY_VERIFY2(redPlacedAt(preview, expectedRed(paper, layout, centred(1), 1), &found),
                 qPrintable(found));
    // Top left moves both edges and keeps the size.
    alignment->setCurrentIndex(3);
    QTRY_VERIFY2(redPlacedAt(preview, expectedRed(paper, layout, printable.topLeft(), 1), &found),
                 qPrintable(found));
    scale->setCurrentIndex(2);
    QVERIFY(percent->isEnabled());
    QCOMPARE(percent->minimum(), 10);
    QCOMPARE(percent->maximum(), 400);
    QCOMPARE(percent->value(), 100);
    percent->setValue(50);
    QTRY_VERIFY2(
        redPlacedAt(preview, expectedRed(paper, layout, printable.topLeft(), 0.5), &found),
        qPrintable(found));
    QCOMPARE(dialog.printSettings().scalePercent, 50);

    scale->setCurrentIndex(0);
    QVERIFY(!percent->isEnabled());
    QTRY_COMPARE(percent->value(), qRound(fit * 100));
    QCOMPARE(dialog.printSettings().scalePercent, 50);
    scale->setCurrentIndex(1);
    QTRY_COMPARE(percent->value(), 100);
    scale->setCurrentIndex(2);
    QVERIFY(percent->isEnabled());
    QCOMPARE(percent->minimum(), 10);
    QCOMPARE(percent->maximum(), 400);
    QCOMPARE(percent->value(), 50);
    QTRY_VERIFY2(
        redPlacedAt(preview, expectedRed(paper, layout, printable.topLeft(), 0.5), &found),
        qPrintable(found));
}

// Automatic percentages describe the selected page on paper, independent of widget size.
void TstPrintDialog::automaticScaleFollowsPreviewGeometry()
{
    const QList<QSizeF> pageSizes{QSizeF(200, 400), QSizeF(12000, 6000)};
    const QString path = files_.filePath(QStringLiteral("mixed-page-sizes.pdf"));
    {
        QPdfWriter writer(path);
        writer.setResolution(72);
        writer.setPageSize(QPageSize(pageSizes.first(), QPageSize::Point));
        writer.setPageMargins(QMarginsF());
        QPainter painter(&writer);
        QVERIFY(painter.isActive());
        painter.fillRect(QRectF(QPointF(), pageSizes.first()), Qt::red);
        writer.setPageSize(QPageSize(pageSizes.last(), QPageSize::Point));
        QVERIFY(writer.newPage());
        painter.fillRect(QRectF(QPointF(), pageSizes.last()), Qt::blue);
        QVERIFY(painter.end());
    }
    RenderEngine engine;
    auto document = engine.openDocument(path);
    QVERIFY(document);
    QCOMPARE(document->pageCount(), 2);
    QCOMPARE(document->pageSize(0), pageSizes.first());
    QCOMPARE(document->pageSize(1), pageSizes.last());
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "mixed");
    dialog.show();
    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
    auto *next = dialog.findChild<QPushButton *>("printNextPage");
    auto *previous = dialog.findChild<QPushButton *>("printPreviousPage");
    auto *landscape = dialog.findChild<QRadioButton *>("printLandscape");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *customPages = dialog.findChild<QRadioButton *>("printCustomPages");
    auto *pages = dialog.findChild<QLineEdit *>("printPages");
    auto *confirm = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(percent && next && previous && landscape && paper && customPages && pages && confirm);
    const auto fitPercent = [](const QPageLayout &layout, const QSizeF &page) {
        const QRectF printable = layout.paintRect(QPageLayout::Point);
        return qRound(100 * std::min(printable.width() / page.width(),
                                    printable.height() / page.height()));
    };
    QVERIFY(!percent->isEnabled());
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.first()));
    next->click();
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.last()));
    QVERIFY(percent->value() > 0 && percent->value() < 10);
    previous->click();
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.first()));

    landscape->setChecked(true);
    QTRY_COMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.first()));
    int a3 = -1;
    for (int i = 0; i < paper->count(); ++i) {
        if (paper->itemData(i).value<QPageSize>().id() == QPageSize::A3)
            a3 = i;
    }
    QVERIFY(a3 >= 0);
    paper->setCurrentIndex(a3);
    QTRY_COMPARE(printer.pageLayout().pageSize().id(), QPageSize::A3);
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.first()));
    const int beforeResize = percent->value();
    dialog.resize(dialog.width() + 120, dialog.height() + 80);
    QCoreApplication::processEvents();
    QCOMPARE(percent->value(), beforeResize);

    customPages->setChecked(true);
    pages->setText(QStringLiteral("2,1"));
    QTRY_VERIFY(confirm->isEnabled());
    QCOMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.last()));
    next->click();
    QTRY_COMPARE(percent->value(), fitPercent(printer.pageLayout(), pageSizes.first()));

    QPrinter rotatedPrinter;
    configurePrinter(rotatedPrinter);
    TestPrintDialog rotated(&rotatedPrinter, &engine, document.get(), 90,
                        QPageLayout::Portrait, 1, "rotated");
    rotated.show();
    auto *rotatedPercent = rotated.findChild<QSpinBox *>("printScalePercent");
    QVERIFY(rotatedPercent);
    QTRY_COMPARE(rotatedPercent->value(),
                 fitPercent(rotatedPrinter.pageLayout(), pageSizes.first().transposed()));
    QVERIFY(rotatedPercent->value()
            != fitPercent(rotatedPrinter.pageLayout(), pageSizes.first()));
}

// Repeat controls use cell geometry and rotate content independently of the paper.
void TstPrintDialog::repeatPageControlsAndIndependentOrientation()
{
    using namespace mervin::printing;
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "repeat");
    auto *layout = dialog.findChild<QComboBox *>("printPageLayout");
    auto *rows = dialog.findChild<QSpinBox *>("printRows");
    auto *columns = dialog.findChild<QSpinBox *>("printColumns");
    auto *orientation = dialog.findChild<QComboBox *>("printPageOrientation");
    auto *scale = dialog.findChild<QComboBox *>("printScale");
    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
    auto *summary = dialog.findChild<QLabel *>("printRepeatCount");
    auto *confirm = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(layout && rows && columns && orientation && scale && percent && summary && confirm);
    dialog.show();
    QCOMPARE(dialog.printSettings().layoutMode, PageLayoutMode::Single);
    QVERIFY(!rows->isVisible());
    layout->setCurrentIndex(layout->findData(int(PageLayoutMode::Repeat)));
    QVERIFY(rows->isVisible() && columns->isVisible() && orientation->isVisible());
    QCOMPARE(rows->value(), 2);
    QCOMPARE(columns->value(), 4);
    QCOMPARE(summary->text(), QStringLiteral("Copies per sheet: 8"));
    QCOMPARE(scale->currentText(), QStringLiteral("Fit to cell"));
    QVERIFY(!percent->isEnabled());
    orientation->setCurrentIndex(orientation->findData(int(PageOrientation::Landscape)));
    QTRY_VERIFY(confirm->isEnabled());
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Portrait);
    const auto expected = [&](int rowCount, int columnCount, QSizeF page) {
        const QRectF printable = printer.pageLayout().paintRect(QPageLayout::Point);
        return qRound(100 * qMin(printable.width() / columnCount / page.width(),
                                 printable.height() / rowCount / page.height()));
    };
    const QSizeF source = document->pageSize(0);
    QVERIFY(source.width() < source.height());
    QTRY_COMPARE(percent->value(), expected(2, 4, source.transposed()));
    rows->setValue(3);
    columns->setValue(2);
    QTRY_COMPARE(percent->value(), expected(3, 2, source.transposed()));
    QCOMPARE(summary->text(), QStringLiteral("Copies per sheet: 6"));
    dialog.findChild<QRadioButton *>("printLandscape")->setChecked(true);
    orientation->setCurrentIndex(orientation->findData(int(PageOrientation::Portrait)));
    QTRY_VERIFY(confirm->isEnabled());
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QTRY_COMPARE(percent->value(), expected(3, 2, source));
    layout->setCurrentIndex(layout->findData(int(PageLayoutMode::Single)));
    QVERIFY(!rows->isVisible());
    QCOMPARE(scale->currentText(), QStringLiteral("Fit to page"));
    QTRY_COMPARE(percent->value(), expected(1, 1, source));
    layout->setCurrentIndex(layout->findData(int(PageLayoutMode::Repeat)));
    QCOMPARE(rows->value(), 3);
    QCOMPARE(columns->value(), 2);
    QCOMPARE(dialog.printSettings().pageOrientation, PageOrientation::Portrait);
}

// Restores the controls and printer settings, including the custom value hidden by Fit.
void TstPrintDialog::preferencesRestoreAllChoices()
{
    using namespace mervin::printing;
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog source(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "source");
    const auto combo = [&source](const char *name, int value) {
        auto *control = source.findChild<QComboBox *>(name);
        QVERIFY(control);
        const int index = control->findData(value);
        QVERIFY(index >= 0);
        control->setCurrentIndex(index);
    };
    auto *paper = source.findChild<QComboBox *>("printPaperSize");
    auto *scale = source.findChild<QComboBox *>("printScale");
    auto *percent = source.findChild<QSpinBox *>("printScalePercent");
    auto *twoSided = source.findChild<QCheckBox *>("printTwoSided");
    auto *confirm = source.findChild<QPushButton *>("printConfirm");
    QVERIFY(paper && scale && percent && twoSided && confirm);
    const QPageSize a3(QPageSize::A3);
    const int a3Index = paper->findData(QVariant::fromValue(a3));
    QVERIFY(a3Index >= 0);
    paper->setCurrentIndex(a3Index);
    source.findChild<QRadioButton *>("printLandscape")->setChecked(true);
    source.findChild<QSpinBox *>("printCopies")->setValue(3);
    source.findChild<QRadioButton *>("printPageRange")->setChecked(true);
    source.findChild<QSpinBox *>("printFromPage")->setValue(2);
    source.findChild<QSpinBox *>("printToPage")->setValue(3);
    source.findChild<QLineEdit *>("printPages")->setText(QStringLiteral("3,1,3"));
    combo("printColour", static_cast<int>(ColourMode::BlackAndWhite));
    combo("printQuality", 150);
    combo("printAlignment", static_cast<int>(Alignment::TopLeft));
    combo("printPageLayout", static_cast<int>(PageLayoutMode::Repeat));
    source.findChild<QSpinBox *>("printRows")->setValue(3);
    source.findChild<QSpinBox *>("printColumns")->setValue(2);
    combo("printPageOrientation", static_cast<int>(PageOrientation::Landscape));
    scale->setCurrentIndex(scale->findData(static_cast<int>(ScaleMode::Custom)));
    percent->setValue(67);
    scale->setCurrentIndex(scale->findData(static_cast<int>(ScaleMode::FitToPage)));
    twoSided->setChecked(true);
    QVERIFY(!twoSided->isEnabled());
    QTRY_VERIFY(confirm->isEnabled());
    const Preferences saved = source.preferences();
    QCOMPARE(saved.paperKey, a3.key());
    QCOMPARE(saved.paperPoints, a3.size(QPageSize::Point));
    QCOMPARE(saved.orientation, QPageLayout::Landscape);
    QCOMPARE(saved.copies, 3);
    QCOMPARE(saved.pageSelection, PageSelection::Range);
    QCOMPARE(saved.fromPage, 2);
    QCOMPARE(saved.toPage, 3);
    QCOMPARE(saved.customPages, QStringLiteral("3,1,3"));
    QCOMPARE(saved.settings.scaleMode, ScaleMode::FitToPage);
    QCOMPARE(saved.settings.scalePercent, 67);
    QCOMPARE(saved.settings.colourMode, ColourMode::BlackAndWhite);
    QCOMPARE(saved.settings.qualityDpi, 150);
    QCOMPARE(saved.settings.alignment, Alignment::TopLeft);
    QCOMPARE(saved.settings.layoutMode, PageLayoutMode::Repeat);
    QCOMPARE(saved.settings.rows, 3);
    QCOMPARE(saved.settings.columns, 2);
    QCOMPARE(saved.settings.pageOrientation, PageOrientation::Landscape);
    QVERIFY(saved.printToFile);
    QCOMPARE(saved.duplex, DuplexMode::LongSide);

    QPrinter restoredPrinter;
    configurePrinter(restoredPrinter);
    TestPrintDialog restored(&restoredPrinter, &engine, document.get(), 0,
                         QPageLayout::Portrait, 2, "restored");
    restored.restorePreferences(saved);
    QVERIFY(restored.preferences() == saved);
    QCOMPARE(restoredPrinter.outputFormat(), QPrinter::PdfFormat);
    QCOMPARE(restoredPrinter.pageLayout().pageSize().id(), QPageSize::A3);
    QCOMPARE(restoredPrinter.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(restoredPrinter.copyCount(), 3);
    QCOMPARE(restoredPrinter.colorMode(), QPrinter::GrayScale);
    auto *restoredPercent = restored.findChild<QSpinBox *>("printScalePercent");
    auto *restoredScale = restored.findChild<QComboBox *>("printScale");
    auto *restoredTwoSided = restored.findChild<QCheckBox *>("printTwoSided");
    auto *pageLabel = restored.findChild<QLabel *>("printPageLabel");
    QVERIFY(restoredPercent && restoredScale && restoredTwoSided && pageLabel);
    QVERIFY(!restoredPercent->isEnabled());
    QVERIFY(restoredPercent->value() != 67);
    QVERIFY(restoredTwoSided->isChecked());
    QVERIFY(!restoredTwoSided->isEnabled());
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 2 · 1 of 2 selected"));
    restoredScale->setCurrentIndex(restoredScale->findData(static_cast<int>(ScaleMode::Custom)));
    QVERIFY(restoredPercent->isEnabled());
    QCOMPARE(restoredPercent->value(), 67);

    Preferences selection = saved;
    selection.pageSelection = PageSelection::Custom;
    restored.restorePreferences(selection);
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 3 · 1 of 3 selected"));
    restored.findChild<QPushButton *>("printNextPage")->click();
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 1 · 2 of 3 selected"));
    selection.pageSelection = PageSelection::Current;
    restored.restorePreferences(selection);
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 2 · 1 of 1 selected"));
}

// Saved device choices use available stock, retaining exact native keys when still supported.
void TstPrintDialog::preferencesFallBackForUnavailablePrinterAndPaper()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize stock(QSizeF(510, 737), QPageSize::Point,
                          QStringLiteral("Driver stock"), QPageSize::ExactMatch);
    const QPageSize letter(QPageSize::Letter);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        "fallback", nullptr, [stock, letter](const QString &) {
            return PrintDialog::PaperCapabilities{{stock, letter}, false, {}, {}};
        });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *confirm = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && toFile && confirm);
    {
        const QSignalBlocker blocker(printers);
        printers->clear();
        printers->addItem(QStringLiteral("Available printer"), QStringLiteral("available"));
        printers->setItemData(0, QVariant::fromValue(letter), Qt::UserRole + 1);
    }
    auto saved = dialog.preferences();
    saved.printerName = QStringLiteral("missing-printer-for-restore-test");
    saved.printToFile = false;
    saved.paperKey = QPageSize(QPageSize::A3).key();
    saved.paperPoints = QPageSize(QPageSize::A3).size(QPageSize::Point);
    dialog.restorePreferences(saved);
    QCOMPARE(printers->count(), 1);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("available"));
    QVERIFY(!toFile->isChecked());
    QCOMPARE(paper->currentData().value<QPageSize>(), letter);

    printers->setItemData(0, QVariant::fromValue(QPageSize()), Qt::UserRole + 1);
    dialog.restorePreferences(saved);
    QCOMPARE(paper->currentIndex(), -1);
    QVERIFY(!confirm->isEnabled());
    saved.paperKey = stock.key();
    saved.paperPoints = stock.size(QPageSize::Point);
    dialog.restorePreferences(saved);
    QCOMPARE(paper->currentData().value<QPageSize>(), stock);

    {
        const QSignalBlocker blocker(printers);
        printers->clear();
        printers->addItem(QStringLiteral("No printers available"));
    }
    dialog.restorePreferences(saved);
    QVERIFY(toFile->isChecked());
    QVERIFY(!printers->isEnabled());
    QCOMPARE(printer.outputFormat(), QPrinter::PdfFormat);
    QCOMPARE(printer.pageLayout().pageSize().size(QPageSize::Point), saved.paperPoints);
    QVERIFY(confirm->isEnabled());
}

void TstPrintDialog::unavailablePaperUsesSafeFallback_data()
{
    QTest::addColumn<bool>("refresh");
    QTest::addColumn<bool>("offersA4");
    QTest::newRow("restore with A4") << false << true;
    QTest::newRow("restore needs a choice") << false << false;
    QTest::newRow("refresh with A4") << true << true;
    QTest::newRow("refresh needs a choice") << true << false;
}

void TstPrintDialog::unavailablePaperUsesSafeFallback()
{
    QFETCH(bool, refresh);
    QFETCH(bool, offersA4);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize letter(QPageSize::Letter);
    const QPageSize a3(QPageSize::A3);
    QVERIFY(printer.setPageSize(letter));
    PrintDialog::PaperCapabilities forms{{QPageSize(QPageSize::EnvelopeDL), letter}, false, {}, {}};
    if (offersA4)
        forms.supported.append(QPageSize(QPageSize::A4));
    if (refresh)
        forms.supported.append(a3);
    const auto list = listOf({"Office"}, "Office");
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "fallback", nullptr, [&forms](const QString &) { return forms; },
                           list, onAnyPrinter);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(paper && print && system && preview);
    auto saved = dialog.preferences();
    saved.setDestination(QStringLiteral("Office"), false, a3);
    dialog.restorePreferences(saved);
    if (refresh) {
        QCOMPARE(printer.pageLayout().pageSize(), a3);
        forms.supported.removeLast();
        dialog.updatePrinters(list);
    }
    if (offersA4) {
        QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    } else {
        QCOMPARE(paper->currentIndex(), -1);
        QVERIFY(!print->isEnabled());
        system->click();
        QVERIFY(!dialog.useSystemDialog());
        QCOMPARE(preview->message(), QStringLiteral("Choose a paper size."));
        const int index = paper->findData(QVariant::fromValue(letter));
        QVERIFY(index >= 0);
        paper->setCurrentIndex(index);
    }
    QTRY_VERIFY(print->isEnabled());
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.pageLayout().pageSize().id(), offersA4 ? QPageSize::A4 : QPageSize::Letter);
}

void TstPrintDialog::systemHandoffRestoresMarginsAfterPaperChoice()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.duplexChangesMargins = true;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    const QPageSize letter(QPageSize::Letter);
    const PrintDialog::PaperCapabilities forms{{letter, QPageSize(QPageSize::Legal)}, false, {}, {}};
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "margins", nullptr, [forms](const QString &) { return forms; },
                           listOf({"Office"}, "Office"), onAnyPrinter);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *portrait = dialog.findChild<QRadioButton *>("printPortrait");
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(paper && portrait && twoSided && print && system);
    auto saved = dialog.preferences();
    saved.setDestination(QStringLiteral("Office"), false, QPageSize(QPageSize::A3));
    saved.orientation = QPageLayout::Landscape;
    saved.duplex = printing::DuplexMode::ShortSide;
    dialog.restorePreferences(saved);
    QCOMPARE(paper->currentIndex(), -1);
    portrait->setChecked(true);
    twoSided->setChecked(false);
    const int index = paper->findData(QVariant::fromValue(letter));
    QVERIFY(index >= 0);
    paper->setCurrentIndex(index);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Portrait);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(18, 24, 30, 36));
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.pageLayout().pageSize(), letter);
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(printer.duplex(), QPrinter::DuplexShortSide);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(42, 24, 42, 36));
}

template <typename PageSize>
static void addCustomPostcardRow()
{
    if constexpr (requires { PageSize::MervinCustom; }) {
        QTest::newRow("custom postcard")
            << PageSize(QSizeF(100, 148), PageSize::Millimeter, QString(), PageSize::MervinCustom)
            << QSizeF(283, 420) << QStringLiteral("Custom.100x148mm");
    }
}

void TstPrintDialog::customPaperKeepsMetricDimensions_data()
{
    QTest::addColumn<QPageSize>("label");
    QTest::addColumn<QSizeF>("points");
    QTest::addColumn<QString>("key");
    QTest::newRow("label")
        << QPageSize(QSizeF(100, 150), QPageSize::Millimeter, QString(), QPageSize::ExactMatch)
        << QSizeF(283, 425) << QStringLiteral("Custom.100x150mm");
    QTest::newRow("fractional near a postcard")
        << QPageSize(QSizeF(100.3, 148.6), QPageSize::Millimeter, QString(), QPageSize::ExactMatch)
        << QSizeF(284, 421) << QStringLiteral("Custom.100.3x148.6mm");
    addCustomPostcardRow<QPageSize>();
}

void TstPrintDialog::customPaperKeepsMetricDimensions()
{
    QFETCH(QPageSize, label);
    QFETCH(QSizeF, points);
    QFETCH(QString, key);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QSizeF millimeters = label.definitionSize();
    const QPageSize rounded(points, QPageSize::Point, QStringLiteral("Driver label"),
                            QPageSize::ExactMatch);
    const PrintDialog::PaperCapabilities stock{{QPageSize(QPageSize::A4), rounded}, true, {}, {}};
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "labels", nullptr, [stock](const QString &) { return stock; },
                           listOf({"Labels"}, "Labels"), onAnyPrinter);
    printing::Preferences saved;
    saved.setDestination(QStringLiteral("Labels"), false, label);
    const auto json = QJsonDocument::fromJson(QJsonDocument(saved.toJson()).toJson()).object();
    const auto restored = printing::Preferences::fromJson(json);
    QCOMPARE(restored.paperPoints, points);
    QCOMPARE(restored.paperMillimeters, millimeters);
    dialog.restorePreferences(restored);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    QVERIFY(paper);
    QCOMPARE(paper->currentData().value<QPageSize>().size(QPageSize::Millimeter), millimeters);
    QCOMPARE(printer.pageLayout().pageSize().size(QPageSize::Millimeter), millimeters);
    QCOMPARE(printer.pageLayout().pageSize().size(QPageSize::Point), points);
    QCOMPARE(dialog.preferences().paperKey, key);

    QJsonObject damaged = json;
    QJsonObject dimensions = json.value(QStringLiteral("paper")).toObject();
    dimensions.insert(QStringLiteral("widthMillimeters"), 210);
    damaged.insert(QStringLiteral("paper"), dimensions);
    dialog.restorePreferences(printing::Preferences::fromJson(damaged));
    QCOMPARE(printer.pageLayout().pageSize(), rounded);
}

// Shorter documents clamp ordinary ranges but preserve invalid custom text for correction.
void TstPrintDialog::preferencesHandleChangedPageCounts()
{
    using namespace mervin::printing;
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QCOMPARE(document->pageCount(), 3);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 2, "shorter");
    auto *from = dialog.findChild<QSpinBox *>("printFromPage");
    auto *to = dialog.findChild<QSpinBox *>("printToPage");
    auto *custom = dialog.findChild<QLineEdit *>("printPages");
    auto *confirm = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *pageLabel = dialog.findChild<QLabel *>("printPageLabel");
    QVERIFY(from && to && custom && confirm && preview && pageLabel);
    Preferences saved = dialog.preferences();
    saved.pageSelection = PageSelection::Range;
    saved.fromPage = 9;
    saved.toPage = 12;
    dialog.restorePreferences(saved);
    QCOMPARE(from->value(), 3);
    QCOMPARE(to->value(), 3);
    QVERIFY(from->isEnabled() && to->isEnabled());
    QVERIFY(confirm->isEnabled());
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 3 · 1 of 1 selected"));
    saved.fromPage = 2;
    dialog.restorePreferences(saved);
    QCOMPARE(from->value(), 2);
    QCOMPARE(to->value(), 3);
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 2 · 1 of 2 selected"));

    saved.pageSelection = PageSelection::Custom;
    saved.customPages = QStringLiteral("3,8,1");
    dialog.restorePreferences(saved);
    QCOMPARE(custom->text(), saved.customPages);
    QCOMPARE(dialog.preferences().pageSelection, PageSelection::Custom);
    QVERIFY(!confirm->isEnabled());
    QVERIFY(!preview->isReady());
    QVERIFY(QMetaObject::invokeMethod(&dialog, "accept"));
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
    saved.customPages = QStringLiteral("3,1,3");
    dialog.restorePreferences(saved);
    QVERIFY(confirm->isEnabled());
    QCOMPARE(pageLabel->text(), QStringLiteral("Page 3 · 1 of 3 selected"));
}

void TstPrintDialog::previewOnlyWritesChangedPrinterSettings_data()
{
    QTest::addColumn<bool>("windows");
    QTest::addColumn<bool>("updatesMargins");
    QTest::newRow("PDF") << false << false;
    QTest::newRow("Windows") << true << false;
    QTest::newRow("Windows refreshes margins on rotation") << true << true;
}

void TstPrintDialog::previewOnlyWritesChangedPrinterSettings()
{
    QFETCH(bool, windows);
    QFETCH(bool, updatesMargins);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    QVERIFY(geometry.setPageOrientation(QPageLayout::Portrait));
    RecordingPrintEngine properties(geometry.printEngine());
    properties.hasHardwareMargins = windows;
    properties.updatesMarginsOnRotation = updatesMargins;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, windows ? &windowsEngine : geometry.paintEngine());
    PrintDialog::setDefaultPaper(printer, QPageSize(QPageSize::A4));
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, onePaperEach(), listOf({"Home"}, "Home"),
                           onAnyPrinter);
    QVERIFY(properties.layoutWrites.isEmpty());
    QCOMPARE(properties.jobWrites, 0);

    dialog.restorePreferences(savedForHome(dialog));
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::Letter);
    QCOMPARE(printer.copyCount(), 3);
    QCOMPARE(properties.layoutWrites, QList{QPrintEngine::PPK_QPageSize});
    QCOMPARE(properties.jobWrites, 1);
    properties.layoutWrites.clear();

    dialog.show();
    auto *landscape = dialog.findChild<QRadioButton *>("printLandscape");
    auto *next = dialog.findChild<QPushButton *>("printNextPage");
    auto *previous = dialog.findChild<QPushButton *>("printPreviousPage");
    QVERIFY(landscape && next && previous);
    QVERIFY(!previous->isEnabled());
    next->click();
    QVERIFY(previous->isEnabled());
    QVERIFY(properties.layoutWrites.isEmpty());
    QCOMPARE(properties.jobWrites, 1);

    geometry.setCopyCount(1);
    landscape->click();
    previous->click();
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::Letter);
    QCOMPARE(printer.copyCount(), 3);
    QList expected{QPrintEngine::PPK_Orientation};
    if (windows && !updatesMargins)
        expected.append(QPrintEngine::PPK_QPageSize);
    QCOMPARE(properties.layoutWrites, expected);
    QCOMPARE(properties.jobWrites, 2);
}

void TstPrintDialog::duplexChangesRespectPreferredMargins_data()
{
    QTest::addColumn<bool>("switchPrinter");
    QTest::addColumn<QPageSize>("newDefault");
    QTest::newRow("same printer") << false << QPageSize();
    QTest::newRow("new printer with default") << true << QPageSize(QPageSize::Letter);
    QTest::newRow("new printer without default") << true << QPageSize();
}

void TstPrintDialog::duplexChangesRespectPreferredMargins()
{
    QFETCH(bool, switchPrinter);
    QFETCH(QPageSize, newDefault);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.duplexChangesMargins = true;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    const QPageSize letter(QPageSize::Letter);
    const auto forms = [letter](const QString &name) {
        if (name == QStringLiteral("Office"))
            return onePaperEach()(name);
        return PrintDialog::PaperCapabilities{{letter, QPageSize(QPageSize::Legal)}, false, {}, {}};
    };
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "duplex", nullptr, forms, listOf({"Office", "Home"}, "Office"),
                           onAnyPrinter);
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(toFile && twoSided && print && system);
    toFile->setChecked(false);
    if (switchPrinter) {
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        QVERIFY(printers && paper);
        const int home = printers->findData(QStringLiteral("Home"));
        QVERIFY(home >= 0);
        printers->setItemData(home, QVariant::fromValue(newDefault), Qt::UserRole + 1);
        printers->setCurrentIndex(home);
        if (!newDefault.isValid()) {
            QCOMPARE(paper->currentIndex(), -1);
            const int index = paper->findData(QVariant::fromValue(letter));
            QVERIFY(index >= 0);
            paper->setCurrentIndex(index);
        }
    }
    twoSided->setChecked(true);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.duplex(), QPrinter::DuplexLongSide);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(42, 24, 42, 36));
    twoSided->setChecked(false);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.duplex(), QPrinter::DuplexNone);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(18, 24, 30, 36));
    twoSided->setChecked(true);
    QTRY_COMPARE(printer.duplex(), QPrinter::DuplexLongSide);
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.duplex(), QPrinter::DuplexNone);
    QCOMPARE(printer.pageLayout().pageSize().id(), switchPrinter ? QPageSize::Letter : QPageSize::A4);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(18, 24, 30, 36));
}

void TstPrintDialog::rejectedDuplexCanBeUndone()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.rejectDuplex = true;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Landscape, 1,
                           "duplex", nullptr, onePaperEach(), listOf({"Office"}, "Office"),
                           onAnyPrinter);
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(toFile && twoSided && print && preview);
    dialog.show();
    toFile->setChecked(false);
    twoSided->setChecked(true);
    QTRY_COMPARE(printer.duplex(), QPrinter::DuplexLongSide);
    QVERIFY(!printer.pageLayout().isValid());
    QVERIFY(!print->isEnabled());
    QCOMPARE(preview->message(), QStringLiteral("Could not apply the printer settings."));
    twoSided->setChecked(false);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.duplex(), QPrinter::DuplexNone);
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::A4);
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(18, 24, 30, 36));
    QTRY_VERIFY(preview->isReady());
}

void TstPrintDialog::ignoredDuplexUsesSingleSided_data()
{
    QTest::addColumn<bool>("savedPdf");
    QTest::addColumn<bool>("handoff");
    QTest::newRow("print") << false << false;
    QTest::newRow("system dialog") << false << true;
    QTest::newRow("system dialog from PDF") << true << true;
}

void TstPrintDialog::ignoredDuplexUsesSingleSided()
{
    QFETCH(bool, savedPdf);
    QFETCH(bool, handoff);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.ignoreDuplex = true;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "duplex", nullptr, onePaperEach(), listOf({"Office"}, "Office"),
                           onAnyPrinter);
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    auto *next = dialog.findChild<QPushButton *>("printNextPage");
    QVERIFY(twoSided && print && system && next);
    auto saved = dialog.preferences();
    saved.printToFile = savedPdf;
    saved.duplex = printing::DuplexMode::ShortSide;
    dialog.restorePreferences(saved);
    QVERIFY(print->isEnabled());
    if (!savedPdf) {
        QVERIFY(!twoSided->isChecked());
        QCOMPARE(dialog.preferences().duplex, printing::DuplexMode::None);
        next->click();
        QCOMPARE(properties.jobWrites, 1);
    }
    (handoff ? system : print)->click();
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    QCOMPARE(dialog.useSystemDialog(), handoff);
    QCOMPARE(printer.duplex(), QPrinter::DuplexNone);
    QCOMPARE(properties.jobWrites, 1);
}

void TstPrintDialog::ignoredDuplexAfterPaperChoice_data()
{
    QTest::addColumn<bool>("handoff");
    QTest::newRow("print") << false;
    QTest::newRow("system dialog before preview") << true;
}

void TstPrintDialog::ignoredDuplexAfterPaperChoice()
{
    QFETCH(bool, handoff);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.missingDefaultPaper = true;
    properties.ignoreDuplex = true;
    WindowsPaintEngine windowsEngine;
    PrintDialog::PrinterPreparer preparer;
    preparer.start = [&](const QString &, auto, auto, auto, auto done) {
        auto result = std::make_shared<PrintDialog::Preparation>();
        result->printer = std::make_unique<EnginePrinter>(&properties, &windowsEngine);
        done(std::move(result));
    };
    QPrinter initial;
    configurePrinter(initial);
    const QPageSize letter(QPageSize::Letter);
    const PrintDialog::PaperCapabilities forms{{letter, QPageSize(QPageSize::Legal)}, false, {}, {}};
    TestPrintDialog dialog(&initial, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "duplex", nullptr, [forms](const QString &) { return forms; },
                           listOf({}), onAnyPrinter, {}, {}, preparer);
    auto saved = dialog.preferences();
    saved.setDestination(QStringLiteral("Office"), false, QPageSize(QPageSize::A4));
    saved.duplex = printing::DuplexMode::LongSide;
    dialog.restorePreferences(saved);
    dialog.updatePrinters(listOf({"Office"}, "Office"));
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(paper && print && system);
    QCOMPARE(paper->currentIndex(), -1);
    QVERIFY(!print->isEnabled());
    QCOMPARE(dialog.preferences().duplex, printing::DuplexMode::LongSide);
    const int index = paper->findData(QVariant::fromValue(letter));
    QVERIFY(index >= 0);
    paper->setCurrentIndex(index);
    if (!handoff)
        QTRY_VERIFY(print->isEnabled());
    (handoff ? system : print)->click();
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    QCOMPARE(dialog.useSystemDialog(), handoff);
    QCOMPARE(dialog.preferences().duplex, printing::DuplexMode::None);
    QCOMPARE(geometry.pageLayout().pageSize(), letter);
    QCOMPARE(geometry.pageLayout().orientation(), QPageLayout::Portrait);
    QCOMPARE(properties.jobWrites, 1);
}

void TstPrintDialog::duplexChoiceSurvivesSingleSidedPrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    QString current = QStringLiteral("Home");
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        "duplex", nullptr, onePaperEach(), listOf({"Home", "Office"}, "Home"),
        [&](const QPrinter &, const QString &name) { return current == name; },
        [&](QPrinter &device, const QString &name) {
            current = name;
            device.setDuplex(QPrinter::DuplexNone);
            properties.ignoreDuplex = name == QStringLiteral("Office");
        });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(printers && twoSided && print && system);
    auto saved = dialog.preferences();
    saved.printToFile = false;
    saved.duplex = printing::DuplexMode::ShortSide;
    dialog.restorePreferences(saved);
    QCOMPARE(printer.duplex(), QPrinter::DuplexShortSide);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
    QTRY_COMPARE(current, QStringLiteral("Office"));
    QVERIFY(print->isEnabled());
    QVERIFY(!twoSided->isChecked());
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QTRY_COMPARE(current, QStringLiteral("Home"));
    QCOMPARE(printer.duplex(), QPrinter::DuplexShortSide);
    QVERIFY(twoSided->isChecked());
    QCOMPARE(dialog.preferences().duplex, printing::DuplexMode::ShortSide);

    printer.setDuplex(QPrinter::DuplexLongSide);
    properties.ignoreDuplex = true;
    system->click();
    QVERIFY(!dialog.useSystemDialog());
    QVERIFY(!print->isEnabled());
    QCOMPARE(printer.duplex(), QPrinter::DuplexLongSide);
    properties.ignoreDuplex = false;
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.duplex(), QPrinter::DuplexShortSide);
}

void TstPrintDialog::preparingTheSamePrinterAgainRetriesSavedDuplex()
{
    using printing::PrinterPreparation;
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.ignoreDuplex = true;
    WindowsPaintEngine windowsEngine;
    PrinterPreparation preparation({
        [] { return listOf({"Office"}, "Office"); },
        [&](const QString &) {
            PrinterPreparation::Ready ready;
            ready.printer = std::make_unique<EnginePrinter>(&properties, &windowsEngine);
            ready.defaultPaper = QPageSize(QPageSize::A4);
            ready.paper.supported = {ready.defaultPaper};
            return ready;
        },
        [](auto work) { work(); },
        [] {
            PrinterPreparation::Ready pdf;
            pdf.printer = std::make_unique<QPrinter>();
            configurePrinter(*pdf.printer);
            return pdf;
        }
    });
    preparation.start();
    QTRY_VERIFY(preparation.list());
    printing::Preferences saved;
    saved.setDestination("Office", false, QPageSize(QPageSize::A4));
    saved.duplex = printing::DuplexMode::ShortSide;
    PrintDialog dialog(nullptr, &engine, document.get(), 0, QPageLayout::Portrait, 1, "duplex",
                       nullptr, {}, preparation.list(), onAnyPrinter, {}, {}, {}, &preparation, saved);
    dialog.show();
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(toFile && twoSided && print);
    QTRY_VERIFY(print->isEnabled());
    QVERIFY(!twoSided->isEnabled() && !twoSided->isChecked());
    toFile->click();
    QVERIFY(toFile->isChecked() && print->isEnabled());
    properties.ignoreDuplex = false;
    toFile->click();
    QTRY_VERIFY(!toFile->isChecked() && print->isEnabled());
    QVERIFY(twoSided->isEnabled() && twoSided->isChecked());
    print->click();
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    const auto device = dialog.takeDevice();
    QVERIFY(device && device->printer);
    QCOMPARE(device->printer->duplex(), QPrinter::DuplexShortSide);
}

void TstPrintDialog::systemHandoffRejectsFailedReset()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "duplex", nullptr, onePaperEach(), listOf({"Office"}, "Office"),
                           onAnyPrinter);
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(twoSided && print && system && preview);
    auto saved = dialog.preferences();
    saved.printToFile = false;
    saved.duplex = printing::DuplexMode::LongSide;
    dialog.restorePreferences(saved);
    QCOMPARE(printer.duplex(), QPrinter::DuplexLongSide);
    dialog.show();
    twoSided->setChecked(false);
    QTRY_COMPARE(printer.duplex(), QPrinter::DuplexNone);

    properties.rejectDuplex = true;
    system->click();
    QVERIFY(dialog.isVisible());
    QVERIFY(!dialog.useSystemDialog());
    QCOMPARE(preview->message(), QStringLiteral("Could not apply the printer settings."));
    QCOMPARE(printer.duplex(), QPrinter::DuplexNone);
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::A4);
    QVERIFY(print->isEnabled());
}

void TstPrintDialog::windowsDefaultPaperInitializesDriver_data()
{
    QTest::addColumn<bool>("hasMargins");
    QTest::addColumn<int>("copies");
    QTest::newRow("unconfirmed margins") << false << 1;
    QTest::newRow("driver collation") << true << 2;
}

void TstPrintDialog::windowsDefaultPaperInitializesDriver()
{
    QFETCH(bool, hasMargins);
    QFETCH(int, copies);
    QPrinter geometry;
    configurePrinter(geometry);
    geometry.setCopyCount(copies);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.hasHardwareMargins = hasMargins;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    PrintDialog::setDefaultPaper(printer, QPageSize(QPageSize::A4));
    QCOMPARE(properties.layoutWrites, QList{QPrintEngine::PPK_QPageSize});
}

void TstPrintDialog::missingDefaultPaperUsesSupportedFallback_data()
{
    QTest::addColumn<QPageSize>("reported");
    QTest::addColumn<PrintDialog::PaperCapabilities>("forms");
    QTest::addColumn<QPageSize>("expected");
    const QPageSize a4(QPageSize::A4);
    const QPageSize letter(QPageSize::Letter);
    const QPageSize legal(QPageSize::Legal);
    QTest::newRow("stale A3")
        << QPageSize(QPageSize::A3) << PrintDialog::PaperCapabilities{{a4}, false, {}, {}} << a4;
    QTest::newRow("A4 before other forms")
        << QPageSize() << PrintDialog::PaperCapabilities{{a4, letter}, false, {}, {}} << a4;
    QTest::newRow("no metadata") << QPageSize() << PrintDialog::PaperCapabilities{} << a4;
    QTest::newRow("only one form")
        << QPageSize() << PrintDialog::PaperCapabilities{{letter}, false, {}, {}} << letter;
    QTest::newRow("requires a choice")
        << QPageSize() << PrintDialog::PaperCapabilities{{letter, legal}, false, {}, {}}
        << QPageSize();
}

void TstPrintDialog::missingDefaultPaperUsesSupportedFallback()
{
    QFETCH(QPageSize, reported);
    QFETCH(PrintDialog::PaperCapabilities, forms);
    QFETCH(QPageSize, expected);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    if (reported.isValid())
        QVERIFY(geometry.setPageSize(reported));
    QVERIFY(geometry.setPageOrientation(QPageLayout::Portrait));
    RecordingPrintEngine properties(geometry.printEngine());
    properties.missingDefaultPaper = !reported.isValid();
    properties.hasHardwareMargins = reported.isValid();
    WindowsPaintEngine windowsEngine;
    PrintDialog::PrinterPreparer preparer;
    preparer.start = [&](const QString &, auto, auto, auto, auto done) {
        auto result = std::make_shared<PrintDialog::Preparation>();
        result->printer = std::make_unique<EnginePrinter>(&properties, &windowsEngine);
        done(std::move(result));
    };
    QPrinter initial;
    configurePrinter(initial);
    TestPrintDialog dialog(&initial, &engine, document.get(), 0, QPageLayout::Landscape, 1,
                           "coloured", nullptr, [forms](const QString &) { return forms; },
                           listOf({}), onAnyPrinter, {}, {}, preparer);
    dialog.updatePrinters(listOf({"Office"}, "Office"));
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(paper && print && preview);
    QCOMPARE(paper->currentData().value<QPageSize>(), expected);
    if (!expected.isValid()) {
        QCOMPARE(preview->message(), QStringLiteral("Choose a paper size."));
        QVERIFY(!print->isEnabled());
        QVERIFY(properties.layoutWrites.isEmpty());
        expected = QPageSize(QPageSize::Letter);
        const int letter = paper->findData(QVariant::fromValue(expected));
        QVERIFY(letter >= 0);
        paper->setCurrentIndex(letter);
    }
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(geometry.pageLayout().pageSize(), expected);
    QCOMPARE(geometry.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(properties.layoutWrites,
             (QList{QPrintEngine::PPK_Orientation, QPrintEngine::PPK_QPageSize}));
}

void TstPrintDialog::switchWithoutDefaultSelectsOnlyLabel()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize label(QSizeF(100, 150), QPageSize::Millimeter, QStringLiteral("Parcel"),
                          QPageSize::ExactMatch);
    const auto forms = [label](const QString &name) {
        const QPageSize sheet = name == QStringLiteral("Labels") ? label : QPageSize(QPageSize::A4);
        return PrintDialog::PaperCapabilities{{sheet}, false, {}, {}};
    };
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "labels", nullptr, forms, listOf({"Office", "Labels"}, "Office"),
                           onAnyPrinter);
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(toFile && printers && paper && print);
    toFile->setChecked(false);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Labels")));
    QCOMPARE(paper->currentData().value<QPageSize>(), label);
    QCOMPARE(paper->count(), 1);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().pageSize(), label);
}

void TstPrintDialog::printerChangesSelectDefaultPaper()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize custom(QSizeF(180, 260), QPageSize::Millimeter,
                           QStringLiteral("Custom stock"), QPageSize::ExactMatch);
    QVERIFY(printer.setPageSize(custom));
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && colour && print);
    QCOMPARE(paper->currentData().value<QPageSize>(), custom);

    // Supply device metadata without installed printers. PDF output still exercises
    // the dialog's timer and QPrinter settings without sending a native print job.
    const QList<QPageSize> defaults{QPageSize(QPageSize::A4), QPageSize(QPageSize::Letter),
                                    custom, QPageSize()};
    const int first = printers->count();
    for (qsizetype i = 0; i < defaults.size(); ++i) {
        printers->addItem(QStringLiteral("Test printer %1").arg(i), QString::number(i));
        printers->setItemData(first + i, QVariant::fromValue(defaults.at(i)), Qt::UserRole + 1);
    }
    const auto selectedPaper = [paper] { return paper->currentData().value<QPageSize>(); };
    for (int index : {0, 1, 2, 0}) {
        printers->setCurrentIndex(first + index);
        QCOMPARE(selectedPaper(), defaults.at(index)); // also before the preview timer fires
        QTRY_VERIFY(print->isEnabled());
        QCOMPARE(printer.pageLayout().pageSize(), defaults.at(index));
    }

    // Manual paper changes survive unrelated refreshes, then reset on a device switch.
    int a3 = -1;
    for (int i = 0; i < paper->count(); ++i) {
        if (paper->itemData(i).value<QPageSize>().id() == QPageSize::A3)
            a3 = i;
    }
    QVERIFY(a3 >= 0);
    paper->setCurrentIndex(a3);
    colour->setCurrentIndex(1);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::A3);
    printers->setCurrentIndex(first + 1);
    QCOMPARE(selectedPaper(), defaults.at(1));
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().pageSize(), defaults.at(1));

    // A device that reports no default cannot replace a valid selection with invalid paper.
    printers->setCurrentIndex(first + 3);
    QCOMPARE(selectedPaper(), defaults.at(1));
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().pageSize(), defaults.at(1));

    // A device that disappears before selection also leaves the paper unchanged.
    printers->addItem(QStringLiteral("Unavailable printer"),
                      QStringLiteral("missing-printer-for-test-f22c5263"));
    printers->setCurrentIndex(printers->count() - 1);
    QCOMPARE(selectedPaper(), defaults.at(1));
    const QVariant missingDefault = printers->currentData(Qt::UserRole + 1);
    QVERIFY(missingDefault.isValid()); // cache the failed lookup for this dialog
    QVERIFY(!missingDefault.value<QPageSize>().isValid());
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.pageLayout().pageSize(), defaults.at(1));
}

void TstPrintDialog::printerPaperAliasesReuseEntries()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    QVERIFY(printers && paper);
    const int commonCount = paper->count();
    const QList<QPageSize> defaults{
        QPageSize(QSizeF(8.5, 11), QPageSize::Inch, QStringLiteral("US Letter"), QPageSize::ExactMatch),
        QPageSize(QSizeF(8.5, 11), QPageSize::Inch, QStringLiteral("Letter"), QPageSize::ExactMatch),
        QPageSize(QSizeF(180, 260), QPageSize::Millimeter, QStringLiteral("Custom stock"), QPageSize::ExactMatch),
        QPageSize(QSizeF(180, 260), QPageSize::Millimeter, QStringLiteral("Custom alias"), QPageSize::ExactMatch),
        QPageSize(QSizeF(510, 737), QPageSize::Point, QStringLiteral("Distinct custom key"), QPageSize::ExactMatch),
    };
    QVERIFY(defaults.at(2).isEquivalentTo(defaults.at(4)));
    QVERIFY(defaults.at(2).key() != defaults.at(4).key());
    const QList<int> addedCounts{0, 0, 1, 1, 2};
    for (qsizetype i = 0; i < defaults.size(); ++i) {
        printers->addItem(QStringLiteral("Alias printer %1").arg(i), QString::number(i));
        printers->setItemData(printers->count() - 1, QVariant::fromValue(defaults.at(i)),
                              Qt::UserRole + 1);
        printers->setCurrentIndex(printers->count() - 1);
        QCOMPARE(paper->count(), commonCount + addedCounts.at(i));
        QCOMPARE(paper->currentData().value<QPageSize>(), defaults.at(i));
        QCOMPARE(paper->currentText(), defaults.at(i).name());
    }
}

void TstPrintDialog::paperAliasesPreserveFirstAndDefaultForms()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize preferred(QSizeF(210, 297), QPageSize::Millimeter,
                              QStringLiteral("A4 borderless"), QPageSize::ExactMatch);
    const QPageSize plain(QPageSize::A6);
    const QPageSize rotated(QSizeF(105, 148), QPageSize::Millimeter,
                            QStringLiteral("A6 rotated"), QPageSize::ExactMatch);
    QVERIFY(printer.setPageSize(preferred));
    const PrintDialog::PaperCapabilities forms{
        {QPageSize(QPageSize::A4), preferred, plain, rotated}, false, {}, {}};
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                          "coloured", nullptr, [forms](const QString &) { return forms; },
                          listOf({"Home"}, "Home"), onAnyPrinter);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    QVERIFY(paper && toFile);
    toFile->setChecked(false);
    QCOMPARE(paper->count(), 4);
    QCOMPARE(paper->currentData().value<QPageSize>(), preferred);
    auto legacy = dialog.preferences();
    legacy.paperName.clear();
    legacy.paperWindowsId = 0;
    const int plainIndex = paper->findText(plain.name());
    QVERIFY(plainIndex >= 0);
    QCOMPARE(paper->itemData(plainIndex).value<QPageSize>(), plain);
    dialog.restorePreferences(legacy);
    QCOMPARE(paper->currentData().value<QPageSize>(), preferred);
    QCOMPARE(printer.pageLayout().pageSize(), preferred);

    paper->setCurrentIndex(paper->findText(plain.name()));
    const auto selected = mervin::printing::Preferences::fromJson(dialog.preferences().toJson());
    QCOMPARE(selected.paperName, plain.name());
    QCOMPARE(selected.paperWindowsId, plain.windowsId());
    QPrinter reopened;
    configurePrinter(reopened);
    QVERIFY(reopened.setPageSize(rotated));
    TestPrintDialog next(&reopened, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                         "coloured", nullptr, [forms](const QString &) { return forms; },
                         listOf({"Home"}, "Home"), onAnyPrinter);
    next.restorePreferences(selected);
    QCOMPARE(reopened.pageLayout().pageSize(), plain);
    auto *choices = next.findChild<QComboBox *>("printPaperSize");
    QVERIFY(choices);
    auto renumbered = selected;
    renumbered.paperName = rotated.name();
    renumbered.paperWindowsId = 300;
    next.restorePreferences(renumbered);
    QCOMPARE(choices->currentData().value<QPageSize>(), rotated);
    next.restorePreferences(selected);
    QCOMPARE(choices->currentData().value<QPageSize>(), plain);
    next.show();
    const int alternate = choices->findText(rotated.name());
    QVERIFY(alternate >= 0);
    choices->setCurrentIndex(alternate);
    QTRY_COMPARE(reopened.pageLayout().pageSize(), rotated);
    auto *pdf = next.findChild<QCheckBox *>("printToFile");
    QVERIFY(pdf);
    pdf->setChecked(true);
    QCOMPARE(choices->currentData().value<QPageSize>(), rotated);
    QCOMPARE(choices->findText(plain.name()), -1);
}

void TstPrintDialog::legacyA4IgnoresUnrelatedLandscapeStock()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize stock(QSize(842, 595), QStringLiteral("A4 rotated"), QPageSize::ExactMatch);
    QVERIFY(printer.setPageSize(stock));
    const QPageSize a4(QPageSize::A4);
    const PrintDialog::PaperCapabilities forms{{stock, a4}, false, {}, {}};
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, [forms](const QString &) { return forms; },
                           listOf({"Home"}, "Home"), onAnyPrinter);
    printing::Preferences saved;
    saved.printerName = QStringLiteral("Home");
    saved.paperKey = QStringLiteral("A4");
    saved.paperPoints = QSizeF(595, 842);
    dialog.restorePreferences(saved);
    QCOMPARE(dialog.preferences().paperKey, saved.paperKey);
    QCOMPARE(printer.pageLayout().pageSize(), a4);
}

// Models the same supported/default/custom-bound fields exposed by QPrinterInfo.
void TstPrintDialog::nativePaperCapabilities_data()
{
    QTest::addColumn<PrintDialog::PaperCapabilities>("capabilities");
    QTest::addColumn<QPageSize>("requested");
    QTest::addColumn<QPageSize>("expected");
    const QPageSize a4(QPageSize::A4);
    const QPageSize letter(QSizeF(8.5, 11), QPageSize::Inch,
                           QStringLiteral("Driver US Letter"), QPageSize::ExactMatch);
    const PrintDialog::PaperCapabilities fixed{{a4, letter}, false, {}, {}};
    QTest::newRow("A4") << fixed << a4 << a4;
    QTest::newRow("Letter keeps driver definition")
        << fixed << QPageSize(QPageSize::Letter) << letter;
    QTest::newRow("exact driver form wins over same-key alias")
        << PrintDialog::PaperCapabilities{{QPageSize(QPageSize::Letter), letter}, false, {}, {}}
        << letter << letter;
    QTest::newRow("unsupported A3") << fixed << QPageSize(QPageSize::A3) << QPageSize();
    const auto custom = [](double width, double height) {
        return QPageSize(QSizeF(width, height), QPageSize::Point,
                         QStringLiteral("Custom stock"), QPageSize::ExactMatch);
    };
    const QPageSize stock = custom(510, 737);
    const PrintDialog::PaperCapabilities variable{{a4}, true, custom(200, 300), custom(700, 900)};
    QTest::newRow("custom unsupported") << fixed << stock << QPageSize();
    QTest::newRow("custom within bounds") << variable << stock << stock;
    QTest::newRow("unlisted standard dimensions within custom bounds")
        << variable << QPageSize(QPageSize::Letter) << QPageSize(QPageSize::Letter);
    QTest::newRow("unlisted standard dimensions beyond custom bounds")
        << variable << QPageSize(QPageSize::A3) << QPageSize();
    QTest::newRow("custom minimum") << variable << variable.minimum << variable.minimum;
    QTest::newRow("custom maximum") << variable << variable.maximum << variable.maximum;
    QTest::newRow("custom too narrow") << variable << custom(199, 500) << QPageSize();
    QTest::newRow("custom too short") << variable << custom(500, 299) << QPageSize();
    QTest::newRow("custom too wide") << variable << custom(701, 500) << QPageSize();
    QTest::newRow("custom too tall") << variable << custom(500, 901) << QPageSize();
    QTest::newRow("custom no bounds")
        << PrintDialog::PaperCapabilities{{a4}, true, {}, {}} << stock << stock;
    QTest::newRow("missing metadata") << PrintDialog::PaperCapabilities{} << stock << stock;
    QTest::newRow("invalid paper") << PrintDialog::PaperCapabilities{} << QPageSize() << QPageSize();
    // Same physical sheet, different driver keys. Equivalence alone must not merge
    // variants such as borderless media into a driver definition it did not report.
    const QPageSize alias(QSizeF(180, 260), QPageSize::Millimeter,
                          QStringLiteral("Other media key"), QPageSize::ExactMatch);
    QVERIFY(alias.isEquivalentTo(stock));
    QVERIFY(alias.key() != stock.key());
    QTest::newRow("distinct media key")
        << PrintDialog::PaperCapabilities{{stock}, false, {}, {}} << alias << QPageSize();
}

// Checks policy independently of whether this host has a native printer installed.
void TstPrintDialog::nativePaperCapabilities()
{
    QFETCH(PrintDialog::PaperCapabilities, capabilities);
    QFETCH(QPageSize, requested);
    QFETCH(QPageSize, expected);
    QCOMPARE(capabilities.acceptedPaper(requested), expected);
}

// Exercises the real dialog's device switches, lazy metadata and PDF independence.
void TstPrintDialog::nativePaperSwitchAndPdfFallback()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    QStringList queries;
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        "coloured", nullptr, [&queries](const QString &name) {
            queries.append(name);
            if (name == QStringLiteral("A4"))
                return PrintDialog::PaperCapabilities{{QPageSize(QSizeF(210, 297), QPageSize::Millimeter,
                    QStringLiteral("A4 210 x 297 mm"), QPageSize::ExactMatch)}, false, {}, {}};
            if (name == QStringLiteral("Letter"))
                return PrintDialog::PaperCapabilities{{QPageSize(QPageSize::Letter)}, false, {}, {}};
            return PrintDialog::PaperCapabilities{};
        }, std::nullopt, onAnyPrinter);
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && toFile && print);
    QVERIFY(queries.isEmpty());
    const int first = printers->count();
    for (const auto &[name, size] : QList<QPair<QString, QPageSize>>{
             {QStringLiteral("A4"), QPageSize(QPageSize::A4)},
             {QStringLiteral("Letter"), QPageSize(QPageSize::Letter)},
             {QStringLiteral("Missing"), QPageSize()}}) {
        printers->addItem(name, name);
        printers->setItemData(printers->count() - 1, QVariant::fromValue(size), Qt::UserRole + 1);
    }
    printers->setCurrentIndex(first);
    toFile->setEnabled(true);
    toFile->setChecked(false);
    QCOMPARE(queries, QStringList{"A4"});
    QCOMPARE(paper->count(), 1);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    // A stale or externally supplied choice must still fail at acceptance.
    paper->addItem("A3", QVariant::fromValue(QPageSize(QPageSize::A3)));
    paper->setCurrentIndex(paper->count() - 1);
    QVERIFY(QMetaObject::invokeMethod(&dialog, "accept"));
    QVERIFY(!print->isEnabled());
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(preview);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A3);
    QCOMPARE(preview->message(),
             QStringLiteral("This printer does not support the selected paper size."));
    printers->setCurrentIndex(first + 1);
    QCOMPARE(paper->count(), 1);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
    printers->setCurrentIndex(first);
    QCOMPARE(queries, (QStringList{"A4", "Letter"}));
    printers->setCurrentIndex(first + 2);
    QVERIFY(paper->count() >= 9);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    QCOMPARE(paper->currentText(), QStringLiteral("A4 210 x 297 mm"));
    QCOMPARE(paper->findText(QPageSize(QPageSize::A4).name()), -1);
    toFile->setChecked(true);
    const int a3 = paper->findData(QVariant::fromValue(QPageSize(QPageSize::A3)));
    QVERIFY(a3 >= 0);
    paper->setCurrentIndex(a3);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.outputFormat(), QPrinter::PdfFormat);
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::A3);
    QCOMPARE(queries, (QStringList{"A4", "Letter", "Missing"}));
}

void TstPrintDialog::systemHandoffKeepsSelectedPrinterDefault_data()
{
    QTest::addColumn<int>("switches");
    QTest::addColumn<QPageSize>("newDefault");
    QTest::addColumn<QPageSize>("expected");
    const QPageSize letter(QPageSize::Letter);
    QTest::newRow("unchanged printer keeps initial layout") << 0 << letter << QPageSize(QPageSize::A5);
    QTest::newRow("new printer default") << 1 << letter << letter;
    QTest::newRow("new printer without default keeps current paper")
        << 1 << QPageSize() << QPageSize(QPageSize::A3);
    QTest::newRow("original printer default after switching back")
        << 2 << letter << QPageSize(QPageSize::A4);
}

void TstPrintDialog::systemHandoffKeepsSelectedPrinterDefault()
{
    QFETCH(int, switches);
    QFETCH(QPageSize, newDefault);
    QFETCH(QPageSize, expected);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    QVERIFY(printer.setPageSize(QPageSize(QPageSize::A5)));
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured",
                       nullptr, {}, std::nullopt, onAnyPrinter);
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(printers && paper && system);
    const int initial = printers->currentIndex();
    printers->setItemData(initial, QVariant::fromValue(QPageSize(QPageSize::A4)),
                          Qt::UserRole + 1);
    printers->addItem(QStringLiteral("Letter printer"), QStringLiteral("test-letter"));
    printers->setItemData(printers->count() - 1, QVariant::fromValue(newDefault), Qt::UserRole + 1);
    if (switches > 0)
        printers->setCurrentIndex(printers->count() - 1);
    if (switches > 1)
        printers->setCurrentIndex(initial);
    // A manual choice must not replace the native handoff's printer default.
    const int a3 = paper->findData(QVariant::fromValue(QPageSize(QPageSize::A3)));
    QVERIFY(a3 >= 0);
    paper->setCurrentIndex(a3);
    QTRY_COMPARE(printer.pageLayout().pageSize().id(), QPageSize::A3);
    // Exercise the handoff callback even on hosts without a native print device.
    system->setEnabled(true);
    system->click();
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    QVERIFY(dialog.useSystemDialog());
    // Native drivers may give equivalent paper sizes different display names.
    QVERIFY(printer.pageLayout().pageSize().isEquivalentTo(expected));
}

void TstPrintDialog::systemHandoffFromSavedPdfUsesPrinterDefault_data()
{
    QTest::addColumn<bool>("offersA4");
    QTest::newRow("multiple labels") << false;
    QTest::newRow("driver default before A4") << true;
}

void TstPrintDialog::systemHandoffFromSavedPdfUsesPrinterDefault()
{
    QFETCH(bool, offersA4);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    const QPageSize label(QSizeF(100, 150), QPageSize::Millimeter, QStringLiteral("Shipping"),
                          QPageSize::ExactMatch);
    PrintDialog::PaperCapabilities forms{{QPageSize(QPageSize::EnvelopeDL), label}, false, {}, {}};
    if (offersA4)
        forms.supported.append(QPageSize(QPageSize::A4));
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "labels", nullptr, [forms](const QString &) { return forms; },
                           listOf({"Labels"}, "Labels"), onAnyPrinter);
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(printers && system);
    printers->setItemData(0, QVariant::fromValue(label), Qt::UserRole + 1);
    auto saved = dialog.preferences();
    saved.setDestination(QStringLiteral("Labels"), true, QPageSize(QPageSize::Letter));
    dialog.restorePreferences(saved);
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::Letter);
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.pageLayout().pageSize(), label);
}

void TstPrintDialog::systemHandoffRestoresPreferences_data()
{
    using mervin::printing::PageSelection;
    QTest::addColumn<int>("selection");
    QTest::addColumn<int>("expectedRange");
    QTest::newRow("all") << int(PageSelection::All) << int(QPrinter::AllPages);
    QTest::newRow("current") << int(PageSelection::Current) << int(QPrinter::CurrentPage);
    QTest::newRow("range") << int(PageSelection::Range) << int(QPrinter::PageRange);
}

// Native printing starts from accepted choices even after live custom-preview edits.
void TstPrintDialog::systemHandoffRestoresPreferences()
{
    using namespace mervin::printing;
    QFETCH(int, selection);
    QFETCH(int, expectedRange);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 2, "saved",
                       nullptr, {}, std::nullopt, onAnyPrinter);
    Preferences saved = dialog.preferences();
    saved.paperKey = QPageSize(QPageSize::A5).key();
    saved.paperPoints = QPageSize(QPageSize::A5).size(QPageSize::Point);
    saved.orientation = QPageLayout::Landscape;
    saved.copies = 3;
    saved.settings.colourMode = ColourMode::Grayscale;
    saved.pageSelection = static_cast<PageSelection>(selection);
    saved.fromPage = 2;
    saved.toPage = 3;
    saved.duplex = DuplexMode::ShortSide;
    dialog.restorePreferences(Preferences::fromJson(saved.toJson()));
    QCOMPARE(dialog.preferences().duplex, DuplexMode::ShortSide);
    auto *twoSided = dialog.findChild<QCheckBox *>("printTwoSided");
    QVERIFY(twoSided);
    QVERIFY(twoSided->isChecked());
    twoSided->setChecked(false);
    QCOMPARE(dialog.preferences().duplex, DuplexMode::None);
    twoSided->setChecked(true);
    QCOMPARE(dialog.preferences().duplex, DuplexMode::ShortSide);
    dialog.findChild<QSpinBox *>("printCopies")->setValue(1);
    dialog.findChild<QComboBox *>("printColour")->setCurrentIndex(0);
    dialog.findChild<QRadioButton *>("printPortrait")->setChecked(true);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A3))));
    QTRY_COMPARE(printer.pageLayout().pageSize().id(), QPageSize::A3);
    QCOMPARE(printer.copyCount(), 1);
    QCOMPARE(printer.colorMode(), QPrinter::Color);
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(system);
    system->setEnabled(true);
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(printer.pageLayout().pageSize().id(), QPageSize::A5);
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QCOMPARE(printer.copyCount(), 3);
    QCOMPARE(printer.colorMode(), QPrinter::GrayScale);
    QCOMPARE(printer.printRange(), static_cast<QPrinter::PrintRange>(expectedRange));
    const bool range = saved.pageSelection == PageSelection::Range;
    QCOMPARE(printer.fromPage(), range ? 2 : 1);
    QCOMPARE(printer.toPage(), 3);
    // Match the caller's native setup and confirm its bounds preserve saved endpoints.
    QPrintDialog native(&printer);
    native.setMinMax(1, document->pageCount());
    native.setOption(QAbstractPrintDialog::PrintPageRange, true);
    native.setOption(QAbstractPrintDialog::PrintCurrentPage, true);
    QCOMPARE(printer.printRange(), static_cast<QPrinter::PrintRange>(expectedRange));
    QCOMPARE(printer.fromPage(), range ? 2 : 1);
    QCOMPARE(printer.toPage(), 3);
}

void TstPrintDialog::systemPaperRememberedForReprint_data()
{
    QTest::addColumn<QPageSize>("label");
    QTest::addColumn<int>("minimumWidth");
    QTest::addColumn<bool>("previewPdf");
    QTest::addColumn<QString>("destination");
    QTest::addColumn<bool>("pdf");
    QTest::addColumn<QPageSize>("accepted");
    QTest::addColumn<QList<QPageSize>>("forms");
    QTest::addColumn<QPageSize>("reprintPaper");
    QTest::addColumn<QPageSize>("expected");
    QTest::addColumn<QSizeF>("savedMillimeters");
    const auto metric = [](qreal width, qreal height) {
        return QPageSize(QSizeF(width, height), QPageSize::Millimeter, QStringLiteral("Shipping"),
                         QPageSize::ExactMatch);
    };
    const QString labels = QStringLiteral("Labels");
    const QPageSize shipping = metric(50, 150);
    const QPageSize registered(QSize(142, 425), QStringLiteral("Shipping"), QPageSize::ExactMatch);
    const QPageSize unlisted(QSize(156, 411), QString(), QPageSize::ExactMatch);
    const QPageSize small = metric(45, 63.9);
    const QPageSize longer = metric(50, 150.2);
    const QPageSize wider = metric(50.1, 150);
    const QPageSize a5(QPageSize::A5);
    const QPageSize shortLabel(QSize(141, 425), QString(), QPageSize::ExactMatch);
    const QPageSize changed(QSize(141, 170), QString(), QPageSize::ExactMatch);
    const QPageSize taller(QSize(142, 510), QString(), QPageSize::ExactMatch);
    const QPageSize tooNarrow(QSize(140, 425), QString(), QPageSize::ExactMatch);
    QTest::newRow("one point below minimum")
        << shipping << 142 << false << labels << false << shortLabel << QList{shipping}
        << shipping << shipping << QSizeF(50, 150);
    QTest::newRow("confirmed point-defined form")
        << registered << 142 << false << labels << false << shortLabel << QList{registered}
        << registered << registered << QSizeF();
    QTest::newRow("confirmed unlisted custom size saved in points")
        << unlisted << 156 << false << labels << false
        << QPageSize(QSize(155, 411), QString(), QPageSize::ExactMatch) << QList<QPageSize>{}
        << unlisted << unlisted << QSizeF();
    QTest::newRow("confirmed form retains Windows paper ID")
        << a5 << 420 << false << labels << false
        << QPageSize(QSize(419, 595), QString(), QPageSize::ExactMatch) << QList{a5}
        << a5 << a5 << QSizeF();
    QTest::newRow("native output after PDF preview")
        << shipping << 142 << true << labels << false << shortLabel << QList{shipping}
        << shipping << shipping << QSizeF(50, 150);
    QTest::newRow("truncated points match JIS B9")
        << small << 128 << false << labels << false
        << QPageSize(QSize(127, 181), QString(), QPageSize::ExactMatch) << QList{small}
        << small << small << QSizeF(45, 63.9);
    QTest::newRow("no confirmation")
        << shipping << 142 << false << labels << false << shortLabel << QList{shipping}
        << QPageSize() << shortLabel << QSizeF();
    QTest::newRow("confirmation names another form")
        << registered << 142 << false << labels << false << shortLabel << QList{registered}
        << QPageSize(QSize(142, 425), QStringLiteral("Returns"), QPageSize::ExactMatch)
        << shortLabel << QSizeF();
    QTest::newRow("pixels rule out the previous length despite matching points")
        << longer << 142 << false << labels << false << shortLabel << QList{longer}
        << QPageSize() << shortLabel << QSizeF();
    QTest::newRow("different length")
        << shipping << 142 << false << labels << false << changed << QList{shipping}
        << QPageSize() << changed << QSizeF();
    QTest::newRow("width cannot truncate to 141 points")
        << wider << 142 << false << labels << false << shortLabel << QList{wider}
        << QPageSize() << shortLabel << QSizeF();
    QTest::newRow("listed below custom minimum")
        << shipping << 142 << false << labels << false << shortLabel << QList{shipping, shortLabel}
        << shipping << shortLabel << QSizeF();
    QTest::newRow("at minimum")
        << shipping << 142 << false << labels << false << taller << QList{shipping}
        << shipping << taller << QSizeF();
    QTest::newRow("two points below minimum")
        << shipping << 142 << false << labels << false << tooNarrow << QList{shipping}
        << shipping << tooNarrow << QSizeF();
    QTest::newRow("different printer")
        << shipping << 142 << false << QStringLiteral("Office") << false << shortLabel << QList{shipping}
        << shipping << shortLabel << QSizeF();
    QTest::newRow("PDF")
        << shipping << 142 << false << labels << true << shortLabel << QList{shipping}
        << shipping << shortLabel << QSizeF();
}

void TstPrintDialog::systemPaperRememberedForReprint()
{
    QFETCH(QPageSize, label);
    QFETCH(int, minimumWidth);
    QFETCH(bool, previewPdf);
    QFETCH(QString, destination);
    QFETCH(bool, pdf);
    QFETCH(QPageSize, accepted);
    QFETCH(QList<QPageSize>, forms);
    QFETCH(QPageSize, reprintPaper);
    QFETCH(QPageSize, expected);
    QFETCH(QSizeF, savedMillimeters);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    const QPageSize a4(QPageSize::A4);
    PrintDialog::PaperCapabilities stock{{a4}, true,
        QPageSize(QSize(minimumWidth, 142), QString(), QPageSize::ExactMatch), {}};
    stock.supported.append(forms);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "labels", nullptr, [stock](const QString &) { return stock; },
                           listOf({"Labels"}, "Labels"), onAnyPrinter);
    printing::Preferences saved;
    saved.setDestination(QStringLiteral("Labels"), false, label);
    dialog.restorePreferences(saved);
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(paper && system);
    paper->setCurrentIndex(paper->findData(QVariant::fromValue(a4)));
    QTRY_COMPARE(printer.pageLayout().pageSize(), a4);
    if (previewPdf) {
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        QVERIFY(toFile && !toFile->isChecked());
        toFile->click();
    }
    system->click();
    const auto handoff = dialog.systemHandoff();
    QVERIFY(handoff);
    QCOMPARE(printer.pageLayout().pageSize(), label);
    saved = dialog.preferences();
    QCOMPARE(saved.printToFile, previewPdf);
    const QPageLayout layout(accepted, QPageLayout::Landscape, {});
    handoff->rememberDestination(saved, destination, pdf, layout, reprintPaper);
    const auto restored = printing::Preferences::fromJson(saved.toJson());
    QCOMPARE(restored.printerName, destination);
    QCOMPARE(restored.printToFile, pdf);
    QCOMPARE(restored.orientation, QPageLayout::Landscape);
    QCOMPARE(restored.paperKey, expected.key());
    QCOMPARE(restored.paperPoints, expected.size(QPageSize::Point));
    QCOMPARE(restored.paperMillimeters, savedMillimeters);
    QCOMPARE(restored.paperName, pdf ? QString() : expected.name());
    QCOMPARE(restored.paperWindowsId, pdf ? 0 : expected.windowsId());
}

void TstPrintDialog::systemHandoffRestoresRejectedLayout_data()
{
    QTest::addColumn<QPageSize>("savedPaper");
    QTest::newRow("unlisted label")
        << QPageSize(QSizeF(100, 150), QPageSize::Millimeter, QString(), QPageSize::ExactMatch);
    QTest::newRow("different form with equivalent layout")
        << QPageSize(QSizeF(210, 297), QPageSize::Millimeter, QStringLiteral("A4 borderless"),
                     QPageSize::ExactMatch);
}

void TstPrintDialog::systemHandoffRestoresRejectedLayout()
{
    QFETCH(QPageSize, savedPaper);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    properties.rejectLayout = true;
    WindowsPaintEngine windowsEngine;
    EnginePrinter printer(&properties, &windowsEngine);
    const QPageSize a4(QPageSize::A4);
    PrintDialog::PaperCapabilities stock{{a4}, true, {}, {}};
    if (savedPaper.id() != QPageSize::Custom)
        stock.supported.append(savedPaper);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "labels", nullptr, [stock](const QString &) { return stock; },
                           listOf({"Labels"}, "Labels"), onAnyPrinter);
    printing::Preferences saved;
    saved.setDestination(QStringLiteral("Labels"), false, savedPaper);
    saved.orientation = QPageLayout::Landscape;
    saved.duplex = printing::DuplexMode::Auto;
    dialog.restorePreferences(printing::Preferences::fromJson(saved.toJson()));
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(paper && system);
    QVERIFY(printer.pageLayout().pageSize() != a4);
    paper->setCurrentIndex(paper->findText(a4.name()));
    QTRY_COMPARE(printer.pageLayout().pageSize(), a4);
    if (savedPaper.id() == QPageSize::Custom) {
        QVERIFY(printer.setPageOrientation(QPageLayout::Portrait));
        printer.setFullPage(true);
        QVERIFY(printer.setPageMargins(QMarginsF(), QPageLayout::Point));
    }
    printer.setDuplex(QPrinter::DuplexShortSide);
    properties.jobWrites = 0;
    system->click();
    QVERIFY(dialog.useSystemDialog());
    QCOMPARE(properties.jobWrites, 0);
    QCOMPARE(printer.duplex(), QPrinter::DuplexShortSide);
    QCOMPARE(printer.pageLayout().pageSize(), savedPaper);
    QCOMPARE(printer.pageLayout().orientation(), QPageLayout::Landscape);
    QVERIFY(!printer.fullPage());
    QCOMPARE(printer.pageLayout().margins(QPageLayout::Point), QMarginsF(18, 24, 30, 36));
}

// Binding survives JSON, custom-dialog application and native handoff without a device.
void TstPrintDialog::restoredDuplexReachesPrinter()
{
    using namespace mervin::printing;
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter geometry;
    configurePrinter(geometry);
    RecordingPrintEngine properties(geometry.printEngine());
    EnginePrinter printer(&properties, geometry.paintEngine());
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "duplex",
                       nullptr, {}, std::nullopt, onAnyPrinter);
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    QVERIFY(printers);
    {
        const QSignalBlocker blocker(printers);
        printers->clear();
        printers->addItem(QStringLiteral("Duplex test printer"), QStringLiteral("test-duplex"));
    }
    auto saved = dialog.preferences();
    saved.printerName = QStringLiteral("test-duplex");
    saved.printToFile = false;
    const QList<std::pair<DuplexMode, QPrinter::DuplexMode>> modes{
        {DuplexMode::ShortSide, QPrinter::DuplexShortSide},
        {DuplexMode::Auto, QPrinter::DuplexAuto},
        {DuplexMode::LongSide, QPrinter::DuplexLongSide},
        {DuplexMode::None, QPrinter::DuplexNone}};
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(system);
    system->setEnabled(true);
    for (const auto &[mode, nativeMode] : modes) {
        saved.duplex = mode;
        dialog.restorePreferences(Preferences::fromJson(saved.toJson()));
        QCOMPARE(printer.duplex(), nativeMode);
        printer.setDuplex(nativeMode == QPrinter::DuplexNone ? QPrinter::DuplexLongSide
                                                            : QPrinter::DuplexNone);
        system->click();
        QCOMPARE(printer.duplex(), nativeMode);
    }
}

void TstPrintDialog::customOrderValidationAndStaleResults()
{
    RenderEngine engine;
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 2, "coloured");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *custom = dialog.findChild<QRadioButton *>("printCustomPages");
    auto *edit = dialog.findChild<QLineEdit *>("printPages");
    auto *next = dialog.findChild<QPushButton *>("printNextPage");
    auto *previous = dialog.findChild<QPushButton *>("printPreviousPage");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(preview && custom && edit && next && previous && print);
    QTRY_VERIFY(preview->isReady());
    QVERIFY(!results.isEmpty());
    const RenderResult obsolete = qvariant_cast<RenderResult>(results.last().first());

    edit->setText("3,1,3");
    custom->setChecked(true);
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(centreColour(preview).blue() > 180);
    QVERIFY(!previous->isEnabled());
    QVERIFY(next->isEnabled());
    next->click();
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(centreColour(preview).red() > 180);
    next->click();
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(centreColour(preview).blue() > 180);
    QVERIFY(!next->isEnabled());
    QVERIFY(previous->isEnabled());

    // Simulate a completed worker result delivered after navigation superseded it.
    engine.resultReady(obsolete);
    QCoreApplication::processEvents();
    QVERIFY(centreColour(preview).blue() > 180);
    previous->click();
    next->click();
    previous->click();
    next->click();
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(centreColour(preview).blue() > 180);

    edit->setText("9");
    QTRY_VERIFY(!print->isEnabled());
    QVERIFY(!preview->isReady());
    QVERIFY(!next->isEnabled());
    QVERIFY(!previous->isEnabled());
    edit->setText("1");
    QTRY_VERIFY(print->isEnabled());
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(centreColour(preview).red() > 180);
}

void TstPrintDialog::sheetAlwaysFitsAfterResizeAndOrientation()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *landscape = dialog.findChild<QRadioButton *>("printLandscape");
    QVERIFY(preview && landscape);
    QTRY_VERIFY(preview->isReady());
    // The grab and the bounds found in it are in device pixels. A sheet the preview
    // clipped would reach the grab's edge, where the preview otherwise shows its well.
    const auto wholeSheet = [preview] {
        const QImage image = preview->grab().toImage();
        const QRect sheet = matchingBounds(image, true);
        return image.rect().adjusted(1, 1, -1, -1).contains(sheet) ? sheet : QRect();
    };
    const QRect portrait = wholeSheet();
    QVERIFY(!portrait.isEmpty());
    QVERIFY(portrait.height() > portrait.width());
    QVERIFY(std::abs(double(portrait.width()) / portrait.height() - 210.0 / 297.0) < 0.01);

    dialog.resize(dialog.width() + 240, dialog.height() + 160);
    QCoreApplication::processEvents();
    const QRect enlarged = wholeSheet();
    QVERIFY(enlarged.width() > portrait.width());
    QVERIFY(enlarged.height() > portrait.height());
    landscape->setChecked(true);
    // Wait for the whole landscape sheet, not only a sheet wider than it is tall.
    const auto landscapeSheet = [&wholeSheet] {
        const QRect sheet = wholeSheet();
        return !sheet.isEmpty()
               && std::abs(double(sheet.width()) / sheet.height() - 297.0 / 210.0) < 0.01;
    };
    QTRY_VERIFY(landscapeSheet());

    // Viewer rotation changes the content too. The source's 75 × 160 red region
    // becomes 160 × 75 after a quarter turn, independently of paper orientation.
    QPrinter rotatedPrinter;
    configurePrinter(rotatedPrinter);
    TestPrintDialog rotatedDialog(&rotatedPrinter, &engine, document.get(), 90,
                              QPageLayout::Landscape, 1, "rotated");
    rotatedDialog.show();
    auto *rotatedPreview = rotatedDialog.findChild<PrintPreviewWidget *>();
    QVERIFY(rotatedPreview);
    QTRY_VERIFY(rotatedPreview->isReady());
    const QRect turnedContent = matchingBounds(rotatedPreview->grab().toImage(), false);
    QVERIFY(!turnedContent.isEmpty());
    QVERIFY(std::abs(double(turnedContent.width()) / turnedContent.height() - 160.0 / 75.0) < 0.05);
}

void TstPrintDialog::settingsChangesRenderAtOnceAndCoalesceBursts()
{
    RenderEngine engine;
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    // A screen-resolution printer would cap the black-and-white preview below 150 dpi.
    QPrinter printer(QPrinter::HighResolution);
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    auto *quality = dialog.findChild<QComboBox *>("printQuality");
    auto *custom = dialog.findChild<QLineEdit *>("printPages");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(preview && colour && quality && custom && print);
    QTRY_VERIFY(preview->isReady());
    QTRY_VERIFY(previewRenderRetired(engine, results));
    const quint64 requester = results.constLast().constFirst().value<RenderResult>().requester;
    const int rasterizations = RenderEngine::testing::rasterizations(engine);
    const qsizetype earlier = results.size();

    // The first change after a pause is applied and rendered before control returns.
    colour->setCurrentIndex(colour->findData(int(printing::ColourMode::BlackAndWhite)));
    QVERIFY(print->isEnabled());
    const int queued = RenderEngine::testing::pendingRequests(engine, requester);
    QVERIFY(queued > 0 || RenderEngine::testing::rasterizations(engine) > rasterizations);

    // Further changes in the same burst wait for a pause, then render only the final state.
    quality->setCurrentIndex(quality->findData(600));
    QVERIFY(!print->isEnabled());
    quality->setCurrentIndex(quality->findData(150));
    QVERIFY(!print->isEnabled());
    QTRY_VERIFY(print->isEnabled());
    // Black and white renders at the print quality. The page is fitted to the printable
    // width or height, whichever is smaller relative to the page. The preview shows the
    // final state's 150 dpi render, although the first change's 300 dpi render can
    // arrive after it.
    const QRectF printable = printer.pageLayout().paintRect(QPageLayout::Point);
    const double fit = std::min(printable.width() / 100, printable.height() / 160);
    const auto widthAt = [fit](int dpi) { return 100 * fit * dpi / 72; };
    QTRY_VERIFY(std::abs(preview->imageSize().width() - widthAt(150)) <= 2);
    QTRY_VERIFY(previewRenderRetired(engine, results));
    QVERIFY(preview->isReady());
    const int shown = preview->imageSize().width();
    QVERIFY2(std::abs(shown - widthAt(150)) <= 2,
             qPrintable(QStringLiteral("%1 px wide").arg(shown)));
    QVERIFY(RenderEngine::testing::rasterizations(engine) - rasterizations <= 2);
    for (qsizetype i = earlier; i < results.size(); ++i) {
        const int width = results.at(i).constFirst().value<RenderResult>().image.width();
        QVERIFY2(std::abs(width - widthAt(150)) <= 2 || std::abs(width - widthAt(300)) <= 2,
                 qPrintable(QStringLiteral("unexpected %1 px render").arg(width)));
    }
}

// Typing "15" must not render page 1 first, so typed page numbers wait for a pause even
// after a quiet interval. The preview keeps the previous page until then. Steps with the
// arrows still render at once.
void TstPrintDialog::typedPageSelectionsWaitForAPause()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    // Pages 1, 2 and 3 are red, green and blue at the preview's centre.
    const auto shows = [](PrintPreviewWidget *preview, int page) {
        const QColor colour = centreColour(preview);
        const int channels[] = {colour.red(), colour.green(), colour.blue()};
        for (int i = 0; i < 3; ++i) {
            if ((i == page - 1) != (channels[i] > 150))
                return false;
        }
        return preview->isReady();
    };

    // Typing in the custom field selects Custom, and still waits.
    {
        TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
        dialog.show();
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        auto *customRadio = dialog.findChild<QRadioButton *>("printCustomPages");
        auto *custom = dialog.findChild<QLineEdit *>("printPages");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        QVERIFY(preview && customRadio && custom && print);
        QTRY_VERIFY(preview->isReady());
        QVERIFY(print->isEnabled());
        QVERIFY(!customRadio->isChecked());
        QTest::keyClicks(custom, QStringLiteral("2"));
        QVERIFY(customRadio->isChecked());
        QVERIFY(!print->isEnabled());
        QVERIFY(shows(preview, 1));
        QTRY_VERIFY(print->isEnabled());
        QTRY_VERIFY(shows(preview, 2));
    }

    // Typing in a page range box waits. An arrow step after the pause renders at once.
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *range = dialog.findChild<QRadioButton *>("printPageRange");
    auto *from = dialog.findChild<QSpinBox *>("printFromPage");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(preview && range && from && print);
    range->setChecked(true);
    QVERIFY(!print->isEnabled());
    dialog.show();
    // The change made while hidden renders after a pause, which leaves the dialog idle.
    QTRY_VERIFY(print->isEnabled());
    QTRY_VERIFY(shows(preview, 1));
    from->setFocus();
    from->selectAll();
    QTest::keyClicks(from, QStringLiteral("3"));
    QCOMPARE(from->value(), 3);
    QVERIFY(!print->isEnabled());
    QVERIFY(shows(preview, 1));
    QTRY_VERIFY(print->isEnabled());
    QTRY_VERIFY(shows(preview, 3));
    QTest::keyClick(from, Qt::Key_Down);
    QCOMPARE(from->value(), 2);
    QVERIFY(print->isEnabled());
    QVERIFY(!preview->isReady());
    QTRY_VERIFY(shows(preview, 2));
}

void TstPrintDialog::blackAndWhitePreviewConvertsOnce()
{
    RenderEngine engine;
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    // A screen-resolution printer would cap the black-and-white preview below 300 dpi.
    QPrinter printer(QPrinter::HighResolution);
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    QVERIFY(preview && colour);
    QTRY_VERIFY(preview->isReady());
    QSignalSpy rendered(preview, &PrintPreviewWidget::previewReady);
    colour->setCurrentIndex(2);
    QTRY_VERIFY(!rendered.isEmpty());
    QTRY_VERIFY(previewRenderRetired(engine, results));
    QCOMPARE(centreColour(preview), QColor(Qt::black));
    const int renders = rendered.size();
    const int conversions = preview->conversions();
    const int reductions = preview->reductions();
    QVERIFY(conversions > 0);
    QVERIFY(reductions > 0);

    // Exposes reuse the prepared raster. A resize reduces the conversion once for the
    // new device size and converts nothing, since the render's scale follows the print
    // quality rather than the widget size.
    for (int i = 0; i < 5; ++i)
        preview->repaint();
    QCOMPARE(preview->conversions(), conversions);
    QCOMPARE(preview->reductions(), reductions);
    const QSize before = preview->size();
    dialog.resize(dialog.width() + 120, dialog.height() + 80);
    QTRY_VERIFY(preview->size() != before);
    QCOMPARE(centreColour(preview), QColor(Qt::black));
    QTRY_COMPARE(preview->reductions(), reductions + 1);
    // The resize schedules a 100 ms debounce even when its raster is reusable.
    // Observe that interval before checking no request was submitted; worker
    // completion itself is observed below instead of guessed from a delay.
    const int rasterizations = RenderEngine::testing::rasterizations(engine);
    QTest::qWait(150);
    QTRY_VERIFY(previewRenderRetired(engine, results));
    for (int i = 0; i < 5; ++i)
        preview->repaint();
    QCOMPARE(preview->reductions(), reductions + 1);
    QCOMPARE(rendered.size(), renders);
    QCOMPARE(RenderEngine::testing::rasterizations(engine), rasterizations);
    QCOMPARE(preview->conversions(), conversions);
}

void TstPrintDialog::staleSamePagePreviewCannotReplaceNewGeneration()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    PrintPreviewWidget preview(&engine, document.get(), 0);
    preview.resize(420, 480);
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    QSignalSpy ready(&preview, &PrintPreviewWidget::previewReady);
    const QPageLayout layout(QPageSize(QPageSize::A4), QPageLayout::Portrait,
                             QMarginsF(), QPageLayout::Point);
    printing::Settings settings;
    preview.setPage(0, layout, settings);
    preview.show();
    QTRY_COMPARE(ready.size(), 1);
    QCOMPARE(results.size(), 1);
    QVERIFY(centreColour(&preview).red() > 180);
    RenderResult stale = results.front().front().value<RenderResult>();

    settings.colourMode = printing::ColourMode::BlackAndWhite;
    preview.setPage(0, layout, settings);
    QTRY_COMPARE(ready.size(), 2);
    QCOMPARE(results.size(), 2);
    const auto current = results.back().front().value<RenderResult>();
    QCOMPARE(current.requester, stale.requester);
    QCOMPARE(current.pageNo, stale.pageNo);
    QVERIFY(current.epoch != stale.epoch);
    QCOMPARE(centreColour(&preview), QColor(Qt::black));
    const QImage frame = preview.grab().toImage();

    // A late completion for this same page must not replace the newer raster.
    // White would visibly replace the current black ink if generation is ignored.
    stale.image.fill(Qt::white);
    emit engine.resultReady(stale);
    QCOMPARE(ready.size(), 2);
    QCOMPARE(preview.grab().toImage(), frame);

    // The same payload with the current generation is accepted, so the rejection
    // above cannot pass merely because result delivery or painting is disconnected.
    stale.epoch = current.epoch;
    stale.scale = current.scale;
    emit engine.resultReady(stale);
    QCOMPARE(ready.size(), 3);
    QCOMPARE(centreColour(&preview), QColor(Qt::white));
}

// A page whose raster at the preview's resolution is beyond what MuPDF draws must say
// so instead of staying on the loading text or keeping an earlier picture.
void TstPrintDialog::previewReportsAnUnrenderablePage()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    // 14.4 million points square (UserUnit 1000). Fitted to A4 it renders, but at
    // actual size even a screen-resolution raster is far beyond 2^20 pixels.
    const QString path = writePagePdf(dir, QStringLiteral("huge.pdf"),
                                      "/MediaBox [0 0 14400 14400] /UserUnit 1000",
                                      "0.86 0.08 0.08 rg 0 0 14400 14400 re f");
    QVERIFY(!path.isEmpty());
    RenderEngine engine;
    auto document = engine.openDocument(path);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "huge");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *scale = dialog.findChild<QComboBox *>("printScale");
    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
    QVERIFY(preview && scale && percent);
    QTRY_VERIFY(preview->isReady());
    QVERIFY(centreColour(preview).red() > 180);
    const QRectF printable = printer.pageLayout().paintRect(QPageLayout::Point);
    const double fitPercent = 100 * std::min(printable.width(), printable.height()) / 14400000;
    QVERIFY(fitPercent > 0 && fitPercent < 0.5);
    QVERIFY(!percent->isEnabled());
    QCOMPARE(percent->value(), 0);
    QVERIFY(!percent->specialValueText().isEmpty());
    QString number = percent->text();
    QVERIFY(number.endsWith(percent->suffix()));
    number.chop(percent->suffix().size());
    bool parsed = false;
    const double displayed = percent->locale().toDouble(number, &parsed);
    QVERIFY(parsed);
    QVERIFY(displayed > 0);
    QVERIFY(std::abs(displayed - fitPercent) / fitPercent < 0.01);

    QSignalSpy answered(preview, &PrintPreviewWidget::previewReady);
    scale->setCurrentIndex(1); // Actual size
    QCOMPARE(percent->value(), 100);
    QVERIFY(percent->specialValueText().isEmpty());
    QTRY_VERIFY(!answered.isEmpty());
    QVERIFY(!preview->isReady());
    // The message replaces the sheet, so no paper is drawn.
    QVERIFY(matchingBounds(preview->grab().toImage(), true).isEmpty());
    scale->setCurrentIndex(0);
    QTRY_VERIFY(preview->isReady());
    QVERIFY(centreColour(preview).red() > 180);
}

// The preview renders at a lower resolution than printing. A page that printing would
// refuse at the print quality must say so in the preview too, instead of showing it.
void TstPrintDialog::previewPredictsAPrintRefusal()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    // 432000 points square (UserUnit 30). At actual size and 300 dpi its raster is
    // 1.8 million pixels square, beyond 2^20, while a screen-resolution raster is not.
    const QString path = writePagePdf(dir, QStringLiteral("long.pdf"),
                                      "/MediaBox [0 0 14400 14400] /UserUnit 30",
                                      "0.86 0.08 0.08 rg 0 0 14400 14400 re f");
    QVERIFY(!path.isEmpty());
    RenderEngine engine;
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    auto document = engine.openDocument(path);
    QVERIFY(document);
    QPrinter printer(QPrinter::HighResolution);
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "long");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *scale = dialog.findChild<QComboBox *>("printScale");
    QVERIFY(preview && scale);
    QTRY_VERIFY(preview->isReady());

    QSignalSpy answered(preview, &PrintPreviewWidget::previewReady);
    scale->setCurrentIndex(1); // Actual size
    QTRY_VERIFY(!answered.isEmpty());
    QTRY_VERIFY(previewRenderRetired(engine, results));
    QVERIFY(!preview->isReady());
    QVERIFY(matchingBounds(preview->grab().toImage(), true).isEmpty());
}

// At actual size only the middle of a page larger than the sheet is visible. The
// preview renders just that part, places it where the page puts it, and in black and
// white keeps a hairline, as printing does.
void TstPrintDialog::previewShowsTheVisiblePartOfALargePage()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    // A white 1000 x 1400 pt page with a 40 pt black square at its centre and a 0.1 pt
    // hairline 100.5 pt below the centre.
    const QString path = writePagePdf(dir, QStringLiteral("large.pdf"),
                                      "/MediaBox [0 0 1000 1400]",
                                      "0 g 480 680 40 40 re f 0 G 0.1 w 400 599.5 m 600 599.5 l S");
    QVERIFY(!path.isEmpty());
    RenderEngine engine;
    QSignalSpy results(&engine, &RenderEngine::resultReady);
    auto document = engine.openDocument(path);
    QVERIFY(document);
    // A screen-resolution printer would cap the black-and-white preview below 300 dpi.
    QPrinter printer(QPrinter::HighResolution);
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "large");
    dialog.show();
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *scale = dialog.findChild<QComboBox *>("printScale");
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    QVERIFY(preview && scale && colour);
    QTRY_VERIFY(preview->isReady());
    scale->setCurrentIndex(1); // Actual size
    colour->setCurrentIndex(2);
    // The scale change renders in colour at once. Black and white follows after a pause,
    // at the 300 dpi print quality, which the colour preview's screen resolution is not.
    const auto showsBlackAndWhite = [preview] {
        return std::abs(preview->imageScale() - 300.0 / 72) < 0.001;
    };
    QTRY_VERIFY(showsBlackAndWhite());
    QTRY_VERIFY(previewRenderRetired(engine, results));
    QVERIFY(preview->isReady());
    QVERIFY(showsBlackAndWhite());

    // The page centre lands at the printable area's centre, in sheet points.
    const QImage image = preview->grab().toImage();
    const QRect sheet = matchingBounds(image, true);
    QVERIFY(!sheet.isEmpty());
    const QPageLayout layout = printer.pageLayout();
    const double perPoint = sheet.width() / layout.fullRect(QPageLayout::Point).width();
    const QPointF centre = QPointF(sheet.topLeft())
        + layout.paintRect(QPageLayout::Point).center() * perPoint;
    QRect marker;
    const int reach = int(40 * perPoint);
    for (int y = int(centre.y()) - reach; y <= int(centre.y()) + reach; ++y)
        for (int x = int(centre.x()) - reach; x <= int(centre.x()) + reach; ++x)
            if (image.rect().contains(x, y) && qGray(image.pixel(x, y)) < 100)
                marker |= QRect(x, y, 1, 1);
    QVERIFY2(!marker.isEmpty(), "no marker near the printable centre");
    const QPointF found = QRectF(marker).center();
    QVERIFY2(std::abs(found.x() - centre.x()) <= 2 && std::abs(found.y() - centre.y()) <= 2,
             qPrintable(QStringLiteral("marker at %1, %2, expected %3, %4").arg(found.x())
                            .arg(found.y()).arg(centre.x()).arg(centre.y())));
    QVERIFY(std::abs(marker.width() - 40 * perPoint) <= 2);

    // The hairline, rendered without antialiasing before the threshold, shows as a
    // darker row. Antialiased, it would turn white at the threshold.
    const int row = qRound(centre.y() + 100.5 * perPoint);
    int darkest = 255;
    for (int y = row - 1; y <= row + 1; ++y)
        for (int x = int(centre.x() - 50 * perPoint); x <= int(centre.x() + 50 * perPoint); ++x)
            darkest = std::min(darkest, qGray(image.pixel(x, y)));
    QVERIFY2(darkest < 240, qPrintable(QStringLiteral("darkest %1 at %2 px a point")
                                           .arg(darkest).arg(perPoint)));
}

void TstPrintDialog::cancellingSaveKeepsDialogOpen()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1, "coloured");
    dialog.show();
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(toFile && print);
    toFile->setChecked(true);
    bool pickerSeen = false;
    QTimer cancel;
    connect(&cancel, &QTimer::timeout, &dialog, [&] {
        if (auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget())) {
            pickerSeen = true;
            picker->reject();
        }
    });
    cancel.start(10);
    QTimer::singleShot(10000, &dialog, &QDialog::reject);
    print->click();
    cancel.stop();
    QVERIFY(pickerSeen);
    QVERIFY(dialog.isVisible());
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
    QVERIFY(printer.outputFileName().isEmpty());
}

void TstPrintDialog::foundPrintersJoinAndLeaveWithoutChangingTheSelection()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(),
                       listOf({"Office", "Home", "Lab"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && paper && toFile && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QTRY_VERIFY(preview->isReady());
    dialog.activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(&dialog));
    printers->setFocus();
    QCOMPARE(QApplication::focusWidget(), printers);
    QCoreApplication::processEvents();
    PaintCounter previewPaints(preview);

    // The same printers again change nothing at all.
    dialog.updatePrinters({namedPrinters({"Office", "Home", "Lab"}), "Office"});
    QCoreApplication::processEvents();
    QCOMPARE(previewPaints.paints, 0);
    QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Home", "Lab"}));

    // A new printer joins and a new default printer does not take the selection.
    dialog.updatePrinters({namedPrinters({"Office", "Home", "Lab", "Annex"}), "Annex"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Home", "Lab", "Annex"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    // Printers that are not selected leave.
    dialog.updatePrinters({namedPrinters({"Home", "Annex"}), "Annex"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Home", "Annex"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));
    QCOMPARE(QApplication::focusWidget(), printers);
    QCoreApplication::processEvents();
    QCOMPARE(previewPaints.paints, 0);

    // Losing the selected printer is a change the preview shows.
    dialog.updatePrinters({namedPrinters({"Annex"}), "Annex"});
    QTRY_VERIFY(previewPaints.paints > 0);
}

void TstPrintDialog::removedSelectedPrinterSwitchesLikeAManualChoice()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(),
                       listOf({"Office", "Home", "Lab"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && toFile && system && print);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
    QCOMPARE(paperIds(*paper), QList<QPageSize::PageSizeId>{QPageSize::A4});
    QTRY_VERIFY(print->isEnabled());

    // To the default printer, not the first one, with its paper sizes.
    dialog.updatePrinters({namedPrinters({"Lab", "Home"}), "Lab"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Home", "Lab"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Lab"));
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Legal, QPageSize::A4}));
    QTRY_VERIFY(print->isEnabled());

    // To the first printer left when the default printer is not among them.
    dialog.updatePrinters({namedPrinters({"Home", "Annex"}), "Lab"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Home", "Annex"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));
    QTRY_VERIFY(print->isEnabled());
    QVERIFY(!toFile->isChecked());

    // To Print to file when none is left, with the paper kept.
    dialog.updatePrinters({});
    QCOMPARE(printers->count(), 1);
    QCOMPARE(printers->itemText(0), QStringLiteral("No printers available"));
    QVERIFY(toFile->isChecked());
    QVERIFY(!toFile->isEnabled());
    QVERIFY(!printers->isEnabled());
    QVERIFY(!system->isEnabled());
    QVERIFY(paper->count() >= 9);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(printer.outputFormat(), QPrinter::PdfFormat);

    // A printer found later becomes available while Print to file stays selected.
    dialog.updatePrinters({namedPrinters({"Office"}), QString()});
    QCOMPARE(listedPrinters(*printers), QStringList{"Office"});
    QVERIFY(toFile->isChecked());
    QVERIFY(toFile->isEnabled());
    QVERIFY(!printers->isEnabled());
    QVERIFY(system->isEnabled());
    QVERIFY(paper->count() >= 9);
    toFile->setChecked(false);
    QCOMPARE(paperIds(*paper), QList<QPageSize::PageSizeId>{QPageSize::A4});
}

void TstPrintDialog::foundPrintersKeepTheDialogSize()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *settings = dialog.findChild<QScrollArea *>("printSettingsScroll");
    auto *layout = dialog.findChild<QComboBox *>("printPageLayout");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && settings && layout && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    // The dialog fits itself to its settings after showing, then renders the preview.
    QTRY_VERIFY(preview->isReady());
    QCoreApplication::processEvents();
    const QSize size = dialog.size();
    const int column = settings->width();
    const int content = settings->widget()->width();
    const int combo = printers->width();

    const QString wide = QStringLiteral("Second floor colour laser printer beside the stairs");
    QVERIFY(printers->fontMetrics().horizontalAdvance(wide) > combo);
    dialog.updatePrinters({namedPrinters({wide}), wide});
    QCOMPARE(printers->currentData().toString(), wide);
    // A theme change measures every control again.
    dialog.setStyleSheet(QStringLiteral("QComboBox {}"));
    QCoreApplication::processEvents();
    // Repeat page widens the settings column for its own controls only.
    layout->setCurrentIndex(layout->findData(static_cast<int>(printing::PageLayoutMode::Repeat)));
    layout->setCurrentIndex(layout->findData(static_cast<int>(printing::PageLayoutMode::Single)));
    // Repeat page asks for the dialog to grow on a zero-delay timer, which runs before
    // this later one, and the resize then lays the dialog out again.
    QEventLoop delayed;
    QTimer::singleShot(0, &delayed, &QEventLoop::quit);
    delayed.exec();
    QCoreApplication::sendPostedEvents();
    QTRY_COMPARE(dialog.size(), size);
    QTRY_COMPARE(settings->width(), column);
    QTRY_COMPARE(settings->widget()->width(), content);
    QTRY_COMPARE(printers->width(), combo);
}

void TstPrintDialog::firstInputEndsTheFirstSearchExceptions_data()
{
    QTest::addColumn<QString>("input");
    QTest::addColumn<bool>("counts");
    QTest::newRow("Copies cleared to type another number") << "copies" << true;
    QTest::newRow("a press in the open printer list") << "popup" << true;
    QTest::newRow("input method text being composed") << "compose" << true;
    QTest::newRow("a wheel turn") << "wheel" << true;
    QTest::newRow("the Ctrl+P that opened the dialog, held") << "held" << false;
    QTest::newRow("Shift alone") << "shift" << false;
}

// The first search may restore saved choices whose printer was missing at opening. The
// user's first input ends that, also before it changes a value, which an edit just
// begun has not done yet.
void TstPrintDialog::firstInputEndsTheFirstSearchExceptions()
{
    QFETCH(QString, input);
    QFETCH(bool, counts);
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office"}, "Office"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(printers && copies);
    dialog.restorePreferences(savedForHome(dialog));
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    auto *copiesEdit = copies->findChild<QLineEdit *>();
    QVERIFY(copiesEdit);
    if (input == "copies") {
        copiesEdit->setFocus();
        copiesEdit->selectAll();
        QTest::keyClick(copiesEdit, Qt::Key_Backspace);
        QCOMPARE(copiesEdit->text(), QString());
    } else if (input == "popup") {
        printers->setEnabled(true);
        printers->showPopup();
        QWidget *list = printers->view()->viewport();
        QTRY_VERIFY(list->isVisible());
        QMouseEvent press(QEvent::MouseButtonPress, QPointF(1, 1), list->mapToGlobal(QPointF(1, 1)),
                          Qt::RightButton, Qt::RightButton, Qt::NoModifier);
        QCoreApplication::sendEvent(list, &press);
        printers->hidePopup();
    } else if (input == "compose") {
        QInputMethodEvent compose(QStringLiteral("5"), {});
        QCoreApplication::sendEvent(copiesEdit, &compose);
    } else if (input == "wheel") {
        QWheelEvent wheel(QPointF(5, 5), dialog.mapToGlobal(QPointF(5, 5)), QPoint(), QPoint(0, 120),
                          Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QCoreApplication::sendEvent(&dialog, &wheel);
    } else if (input == "held") {
        QKeyEvent repeat(QEvent::KeyPress, Qt::Key_P, Qt::ControlModifier, QStringLiteral("p"), true);
        QCoreApplication::sendEvent(&dialog, &repeat);
    } else if (input == "shift") {
        QTest::keyPress(copiesEdit, Qt::Key_Shift);
        QTest::keyRelease(copiesEdit, Qt::Key_Shift);
    }
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCOMPARE(printers->currentData().toString(),
             counts ? QStringLiteral("Office") : QStringLiteral("Home"));
    if (input == "copies")
        QCOMPARE(copiesEdit->text(), QString());
}

// A list up to one search interval old can lack the file's saved printer. The first
// search after opening brings it back as a list that had it would have shown it.
void TstPrintDialog::firstSearchRestoresAMissingSavedPrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(printers && paper && copies);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    const auto saved = savedForHome(dialog);
    dialog.restorePreferences(saved);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QCOMPARE(copies->value(), 3);

    QPrinter freshPrinter;
    configurePrinter(freshPrinter);
    TestPrintDialog fresh(&freshPrinter, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                      "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}));
    fresh.restorePreferences(saved);
    auto *freshPaper = fresh.findChild<QComboBox *>("printPaperSize");
    QVERIFY(freshPaper);

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
    QCOMPARE(paperIds(*paper), paperIds(*freshPaper));
    QCOMPARE(dialog.preferences().toJson(), fresh.preferences().toJson());
    QCOMPARE(printer.pageLayout().pageSize().id(), freshPrinter.pageLayout().pageSize().id());
}

void TstPrintDialog::changedChoicesKeepTheirPrinterWhenTheSavedOneReturns()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(printers && copies);
    dialog.restorePreferences(savedForHome(dialog));
    copies->setValue(2);

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Home"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QCOMPARE(copies->value(), 2);
}

void TstPrintDialog::laterSearchesKeepTheSelectionWhenTheSavedPrinterReturns()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office"}));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(printers && copies);
    dialog.restorePreferences(savedForHome(dialog));

    // The first search after opening does not find it, so the chance is gone.
    dialog.updatePrinters({namedPrinters({"Office", "Lab"}), "Office"});
    dialog.updatePrinters({namedPrinters({"Office", "Lab", "Home"}), "Office"});
    QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Lab", "Home"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QCOMPARE(copies->value(), 3);
}

// Print to file in the saved choices stays when the saved printer turns up.
void TstPrintDialog::savedPrintToFileReturnsWithItsPrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    const auto open = [&](QPrinter &printer, const QStringList &names) {
        configurePrinter(printer);
        return std::make_unique<TestPrintDialog>(&printer, &engine, document.get(), 0,
            QPageLayout::Portrait, 1, "coloured", nullptr, onePaperEach(), listOf(names, "Office"));
    };
    QPrinter printer;
    auto dialog = open(printer, {"Office"});
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    QVERIFY(printers && toFile);
    auto saved = savedForHome(*dialog);
    saved.printToFile = true;
    dialog->restorePreferences(saved);
    QVERIFY(toFile->isChecked());

    // As a dialog opened with Home listed shows it: Home is the printer the system
    // dialogue opens on and the one Print to file saves.
    dialog->updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QVERIFY(toFile->isChecked());
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QPrinter freshPrinter;
    auto fresh = open(freshPrinter, {"Office", "Home"});
    fresh->restorePreferences(saved);
    QCOMPARE(dialog->preferences().toJson(), fresh->preferences().toJson());
}

// The default printer can change between searches. A selection still listed stays.
void TstPrintDialog::changedDefaultPrinterKeepsTheSelection()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    QVERIFY(printers);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    const auto opened = dialog.preferences();

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QCOMPARE(dialog.preferences().toJson(), opened.toJson());
}

// The first search after opening switches away from a removed printer as any later
// one does, with the new printer's paper sizes, and to Print to file when none is left.
void TstPrintDialog::firstSearchReplacesARemovedPrinterWithItsPaper()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    QVERIFY(printers && paper && toFile);
    // Opened on Office, as from saved choices that print there.
    auto saved = dialog.preferences();
    saved.printerName = QStringLiteral("Office");
    saved.printToFile = false;
    dialog.restorePreferences(saved);
    QVERIFY(!toFile->isChecked());
    QCOMPARE(paperIds(*paper), QList<QPageSize::PageSizeId>{QPageSize::A4});

    dialog.updatePrinters({namedPrinters({"Home"}), "Home"});
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));

    dialog.updatePrinters({});
    QVERIFY(toFile->isChecked());
    QVERIFY(paper->count() >= 9);
}

// A search that finds the same printers changes nothing the dialog shows, including
// the percentage Fit to page computed and the saved colour.
void TstPrintDialog::identicalSearchChangesNothing()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"));
    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
    auto *colour = dialog.findChild<QComboBox *>("printColour");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(percent && colour && paper && preview);
    auto saved = dialog.preferences();
    saved.printerName = QStringLiteral("Office");
    saved.settings.scaleMode = printing::ScaleMode::FitToPage;
    saved.settings.scalePercent = 77;
    saved.settings.colourMode = printing::ColourMode::Grayscale;
    dialog.restorePreferences(saved);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    QTRY_VERIFY(preview->isReady());
    QCoreApplication::processEvents();
    const int shownPercent = percent->value();
    QVERIFY(shownPercent != 77);
    const int shownColour = colour->currentIndex();
    const auto shownPaper = paperIds(*paper);
    const auto opened = dialog.preferences();
    PaintCounter previewPaints(preview);

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCoreApplication::processEvents();
    QCOMPARE(percent->value(), shownPercent);
    QCOMPARE(colour->currentIndex(), shownColour);
    QCOMPARE(paperIds(*paper), shownPaper);
    QCOMPARE(dialog.preferences().toJson(), opened.toJson());
    QCOMPARE(previewPaints.paints, 0);
}

void TstPrintDialog::dialogOpensOnTheListDefault()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Home"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    QVERIFY(printers);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
}

// Qt keeps a QPrinter on its previous printer when asked for one that is gone. Print
// then treats the selected printer as gone instead of printing elsewhere.
void TstPrintDialog::printRefusesAPrinterTheQPrinterIsNotOn()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    // CUPS printer names cannot contain spaces, so no print server has these.
    const QString office = QStringLiteral("Office test printer");
    const QString home = QStringLiteral("Home test printer");
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({office, home}, office));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    QVERIFY(printers && toFile && print && system);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(home));
    QTRY_VERIFY(print->isEnabled());

    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(preview && copies);
    print->click();
    QVERIFY(dialog.isVisible());
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
    // Qt can switch to neither printer, so only Print to file is left.
    QCOMPARE(printers->itemText(0), QStringLiteral("No printers available"));
    QVERIFY(toFile->isChecked());
    QVERIFY(!system->isEnabled());
    // It says which printer is gone until the next change, with Print available.
    QVERIFY(preview->message().contains(home));
    QVERIFY(print->isEnabled());
    QTest::qWait(250);
    QVERIFY(preview->message().contains(home));
    QVERIFY(print->isEnabled());
    copies->setValue(2);
    QTRY_VERIFY(preview->isReady());
}

// Print goes on past every printer Qt cannot switch to, and prints nothing.
void TstPrintDialog::printSkipsEveryGonePrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    // Only Office exists. Lab is the default printer.
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Home", "Lab", "Office"}, "Lab"),
                       [](const QPrinter &, const QString &name) { return name == "Office"; });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && print && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QTRY_VERIFY(print->isEnabled());
    print->click();
    QVERIFY(dialog.isVisible());
    QCOMPARE(dialog.result(), int(QDialog::Rejected));
    QCOMPARE(listedPrinters(*printers), QStringList{"Office"});
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QVERIFY(preview->message().contains(QStringLiteral("Home")));
}

// Qt asks the print server each time the QPrinter is to go to a printer it cannot
// switch to, which for a queue that is gone takes a fifth of a second or more. Once is
// enough until the selection changes or a search delivers a list. Print asks once more
// before it treats the printer as gone, as the printer may be back.
void TstPrintDialog::printerQtCannotSwitchToIsAskedAboutOnce()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    QHash<QString, int> switches;
    bool homeBack = false;
    QString on; // the printer the QPrinter is on
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"),
                       [&on](const QPrinter &, const QString &name) { return on == name; },
                       [&](QPrinter &switched, const QString &name) {
                           // Qt asks the print server only for a printer the QPrinter is
                           // not on.
                           if (on != name)
                               ++switches[name];
                           if (name == QStringLiteral("Office") || homeBack) {
                               // A printer's own settings replace some of those made for
                               // the previous one, as Qt maps duplex and paper to it.
                               if (on != name)
                                   switched.setCopyCount(1);
                               on = name;
                           }
                       });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && copies && print && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    // Changes within the preview's 100 ms pause refresh once it ends.
    const auto settle = [&] {
        QTest::qWait(200);
        QTRY_VERIFY(preview->isReady() && print->isEnabled());
    };
    const auto changeCopies = [&] {
        copies->setValue(copies->value() + 1);
        settle();
    };
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    settle();
    QCOMPARE(switches.value(QStringLiteral("Home")), 1);
    changeCopies();
    QCOMPARE(switches.value(QStringLiteral("Home")), 1);

    // Choosing it again asks once more, as does a search's list.
    printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    settle();
    QCOMPARE(switches.value(QStringLiteral("Home")), 2);
    dialog.updatePrinters(listOf({"Office", "Home"}, "Office"));
    changeCopies();
    QCOMPARE(switches.value(QStringLiteral("Home")), 3);

    print->click();
    QCOMPARE(switches.value(QStringLiteral("Home")), 4);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QVERIFY(preview->message().contains(QStringLiteral("Home")));

    // Home is listed again, and still cannot be switched to when chosen, but is back by
    // the time Print is pressed.
    dialog.updatePrinters(listOf({"Office", "Home"}, "Office"));
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    settle();
    QCOMPARE(switches.value(QStringLiteral("Home")), 5);
    homeBack = true;
    QTest::qWait(QApplication::doubleClickInterval());
    print->click();
    QCOMPARE(switches.value(QStringLiteral("Home")), 6);
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
    // The options shown apply to Home, set after the switch.
    QCOMPARE(copies->value(), 3);
    QCOMPARE(printer.copyCount(), 3);
}

// A double-click on Print, or Enter twice, must not print on the replacement before
// the notice about the gone printer can be read.
void TstPrintDialog::secondPrintRightAfterASwitchIsIgnored()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"),
                       [](const QPrinter &, const QString &name) { return name == "Office"; });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && print && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QTRY_VERIFY(print->isEnabled());
    print->click();
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QTest::keyClick(&dialog, Qt::Key_Return);
    QVERIFY(dialog.isVisible());
    QVERIFY(preview->message().contains(QStringLiteral("Home")));

    QTest::qWait(QApplication::doubleClickInterval() + 50);
    QTest::keyClick(&dialog, Qt::Key_Return);
    QCOMPARE(dialog.result(), int(QDialog::Accepted));
}

// Choosing a printer can open Qt's password dialog for the print server, whose event
// loop delivers searches. They must not change the dialog until Print or the system
// dialogue button is handled, and apply only if the dialog stays open.
void TstPrintDialog::searchesWaitWhilePrintersAreChosen()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    for (const bool systemDialogue : {false, true}) {
        QPrinter printer;
        configurePrinter(printer);
        PrintDialog *self = nullptr;
        bool pressed = false;
        bool delivered = false;
        TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
            "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"),
            [&self, &pressed, &delivered](const QPrinter &, const QString &name) {
                if (self && pressed && !std::exchange(delivered, true))
                    self->updatePrinters({namedPrinters({"Home"}), "Home"});
                return name == "Office";
            });
        self = &dialog;
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
        QVERIFY(printers && toFile && print && system);
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        toFile->setChecked(false);
        QTRY_VERIFY(print->isEnabled());
        pressed = true;
        (systemDialogue ? system : print)->click();
        QVERIFY(delivered);
        QCOMPARE(dialog.result(), int(QDialog::Accepted));
        QCOMPARE(dialog.useSystemDialog(), systemDialogue);
        QCOMPARE(dialog.preferences().printerName, QStringLiteral("Office"));
        QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Home"}));
    }
}

// The system dialogue opens on the printer that replaces a gone one, also from Print
// to file, which used to leave the button doing nothing visible.
void TstPrintDialog::systemDialogueOpensOnTheReplacementPrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    for (const bool toFileChecked : {false, true}) {
        QPrinter printer;
        configurePrinter(printer);
        // Only Office exists.
        TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"),
                           [](const QPrinter &, const QString &name) { return name == "Office"; });
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
        QVERIFY(printers && toFile && system);
        toFile->setChecked(false);
        printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
        toFile->setChecked(toFileChecked);
        system->click();
        QCOMPARE(dialog.result(), int(QDialog::Accepted));
        QVERIFY(dialog.useSystemDialog());
        QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
        QCOMPARE(listedPrinters(*printers), QStringList{"Office"});
    }
}

// The system dialogue button says which printer is gone when no printer is left.
void TstPrintDialog::systemDialogueWithNoPrinterLeftSaysSo()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"),
                       [](const QPrinter &, const QString &) { return false; });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    auto *system = dialog.findChild<QPushButton *>("printSystemDialog");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && print && system && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QTRY_VERIFY(print->isEnabled());
    system->click();
    QVERIFY(dialog.isVisible());
    QVERIFY(!dialog.useSystemDialog());
    QVERIFY(toFile->isChecked());
    QVERIFY(!system->isEnabled());
    QVERIFY(preview->message().contains(QStringLiteral("Home")));
    QVERIFY(print->isEnabled());
}

// The defaults for the printers the first search found apply as one change. Half
// applied, they would show the printer with paper it lacks and disable Print.
void TstPrintDialog::firstSearchAppliesPrinterDefaultsAtOnce()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    // Lab has no details, so the dialog's new QPrinter for it takes the paper of the
    // host's default printer, or of PDF output without one. Lab offers that paper and
    // lacks the paper the dialog opened with.
    const QPageSize hostPaper = QPrinter(QPrinterInfo(), QPrinter::HighResolution)
                                    .pageLayout().pageSize();
    const QPageSize opened(hostPaper.isEquivalentTo(QPageSize(QPageSize::A3)) ? QPageSize::A5
                                                                              : QPageSize::A3);
    int queries = 0;
    const auto paper = [&queries, hostPaper](const QString &) {
        ++queries;
        return PrintDialog::PaperCapabilities{{hostPaper}, false, {}, {}};
    };
    // Switches without asking the host's print server, which may have a printer named Lab.
    QString on;
    const auto onPrinter = [&on](const QPrinter &, const QString &name) { return on == name; };
    const auto switchTo = [&on](QPrinter &, const QString &name) { on = name; };
    int lookups = 0;
    const auto lookup = [&lookups](const QString &) {
        ++lookups;
        return QPrinterInfo();
    };
    for (const bool savedToFile : {false, true}) {
        QPrinter printer;
        configurePrinter(printer);
        printer.setPageSize(opened);
        on.clear();
        TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, paper, listOf({}), onPrinter, switchTo, lookup);
        auto *printers = dialog.findChild<QComboBox *>("printPrinter");
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        auto *print = dialog.findChild<QPushButton *>("printConfirm");
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        QVERIFY(printers && toFile && print && preview);
        if (savedToFile) {
            auto saved = dialog.preferences();
            saved.printerName = QStringLiteral("Lab");
            saved.printToFile = true;
            dialog.restorePreferences(saved);
        }
        auto *copies = dialog.findChild<QSpinBox *>("printCopies");
        QVERIFY(copies);
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        QTRY_VERIFY(preview->isReady());
        // A change undone leaves the choices as opened, with a preview update pending.
        copies->setValue(2);
        copies->setValue(1);
        QSignalSpy toggled(toFile, &QCheckBox::toggled);
        queries = 0;
        dialog.updatePrinters({namedPrinters({"Lab"}), "Lab"});
        QCOMPARE(printers->currentData().toString(), QStringLiteral("Lab"));
        QCOMPARE(toFile->isChecked(), savedToFile);
        // One change, so nothing reacted to a half-applied state. Saved choices that
        // print to a file never leave Print to file, so Lab's paper is not asked for.
        QCOMPARE(toggled.size(), 0);
        QCOMPARE(queries == 0, savedToFile);
        // Lab's details came with the list.
        QCOMPARE(lookups, 0);
        QVERIFY(print->isEnabled());
        QVERIFY(preview->message()
                != QStringLiteral("This printer does not support the selected paper size."));
    }
}

// The dialog opened from a list without printers. The search Print started finds some.
void TstPrintDialog::firstSearchShowsWhatAFreshListWouldShow()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    const auto open = [&](QPrinter &printer) {
        configurePrinter(printer);
        return std::make_unique<TestPrintDialog>(&printer, &engine, document.get(), 0,
            QPageLayout::Portrait, 1, "coloured", nullptr, onePaperEach(), listOf({}));
    };
    {
        QPrinter printer;
        auto dialog = open(printer);
        auto *printers = dialog->findChild<QComboBox *>("printPrinter");
        auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
        auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
        auto *system = dialog->findChild<QPushButton *>("printSystemDialog");
        QVERIFY(printers && paper && toFile && system);
        QVERIFY(toFile->isChecked() && !toFile->isEnabled());

        dialog->updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
        QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
        QVERIFY(printers->isEnabled());
        QVERIFY(!toFile->isChecked() && toFile->isEnabled());
        QVERIFY(system->isEnabled());
        QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));
    }
    {
        // A choice made meanwhile keeps Print to file, as with any later search.
        QPrinter printer;
        auto dialog = open(printer);
        auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
        auto *copies = dialog->findChild<QSpinBox *>("printCopies");
        QVERIFY(toFile && copies);
        copies->setValue(2);
        dialog->updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
        QVERIFY(toFile->isChecked());
    }
    {
        // So does a search that ended without a list, and the one after it.
        QPrinter printer;
        auto dialog = open(printer);
        auto *printers = dialog->findChild<QComboBox *>("printPrinter");
        auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
        QVERIFY(printers && toFile);
        dialog->searchEndedWithoutList();
        dialog->updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
        QVERIFY(toFile->isChecked());
        QCOMPARE(printers->count(), 2);
    }
    {
        // So does pressing Print, even when the file picker is cancelled.
        QPrinter printer;
        auto dialog = open(printer);
        auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
        auto *print = dialog->findChild<QPushButton *>("printConfirm");
        QVERIFY(toFile && print);
        dialog->show();
        QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
        QTRY_VERIFY(print->isEnabled());
        QTimer cancel;
        connect(&cancel, &QTimer::timeout, dialog.get(), [] {
            if (auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget()))
                picker->reject();
        });
        cancel.start(10);
        QTimer::singleShot(10000, dialog.get(), &QDialog::reject);
        print->click();
        cancel.stop();
        QVERIFY(dialog->isVisible());
        dialog->updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
        QVERIFY(toFile->isChecked());
    }
    {
        // A search that finds what the dialog opened with changes nothing.
        QPrinter printer;
        auto dialog = open(printer);
        dialog->show();
        QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
        auto *preview = dialog->findChild<PrintPreviewWidget *>();
        QVERIFY(preview);
        QTRY_VERIFY(preview->isReady());
        QCoreApplication::processEvents();
        PaintCounter previewPaints(preview);
        dialog->updatePrinters({});
        QCoreApplication::processEvents();
        QCOMPARE(previewPaints.paints, 0);
    }
}

// Print to file shows the file picker while the dialog stays open behind it. The output
// must match the choices it showed when Print was pressed.
void TstPrintDialog::searchesWaitWhilePrintIsCarriedOut()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, onePaperEach(), listOf({"Office", "Home"}, "Office"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && toFile && print);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    QVERIFY(toFile->isChecked());
    QTRY_VERIFY(print->isEnabled());
    QString duringPicker;
    QTimer cancel;
    connect(&cancel, &QTimer::timeout, &dialog, [&] {
        if (auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget())) {
            dialog.updatePrinters({namedPrinters({"Home"}), "Home"});
            duringPicker = printers->currentData().toString();
            picker->reject();
        }
    });
    cancel.start(10);
    QTimer::singleShot(10000, &dialog, &QDialog::reject);
    print->click();
    cancel.stop();
    QCOMPARE(duringPicker, QStringLiteral("Office"));
    // Cancelled, so the search applies now, as any later one does.
    QCOMPARE(listedPrinters(*printers), QStringList{"Home"});
    QVERIFY(toFile->isChecked());
}

// A search's list lacks the details of discovered printers, as reading them asks the
// printer. The selected printer keeps the paper sizes read for it, and another printer
// has its details read again when it is chosen.
void TstPrintDialog::listsWithoutDetailsKeepTheSelectedPaperSizes()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    QHash<QString, int> queries;
    const auto paper = [&queries](const QString &name) {
        ++queries[name];
        return PrintDialog::PaperCapabilities{
            {QPageSize(QPageSize::A4), QPageSize(QPageSize::Letter)}, false, {}, {}};
    };
    QHash<QString, int> lookups;
    const auto lookup = [&lookups](const QString &name) {
        ++lookups[name];
        return QPrinterInfo();
    };
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, paper, listOf({"Office", "Home"}, "Office"), {}, {},
                       lookup);
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    QVERIFY(printers && toFile);
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QCOMPARE(queries.value(QStringLiteral("Office")), 1);
    QCOMPARE(queries.value(QStringLiteral("Home")), 1);
    QVERIFY(lookups.isEmpty());

    mervin::printing::PrinterList list;
    for (const QString &name : {QStringLiteral("Office"), QStringLiteral("Home")})
        list.printers.append({name, QString(), std::nullopt});
    list.defaultName = QStringLiteral("Office");
    dialog.updatePrinters(list);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    toFile->setChecked(true);
    toFile->setChecked(false);
    QCOMPARE(queries.value(QStringLiteral("Home")), 1);
    QCOMPARE(lookups.value(QStringLiteral("Home")), 0);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
    QCOMPARE(queries.value(QStringLiteral("Office")), 2);
    QCOMPARE(lookups.value(QStringLiteral("Office")), 1);
}

void TstPrintDialog::newPrinterDetailsRefreshPaperSizes()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    // Home's first details lack its paper sizes, as when Qt cannot read them.
    int homeQueries = 0;
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        "coloured", nullptr, [&homeQueries](const QString &name) {
            if (name == QStringLiteral("Home") && ++homeQueries == 1)
                return PrintDialog::PaperCapabilities{};
            return PrintDialog::PaperCapabilities{
                {QPageSize(QPageSize::A4), QPageSize(QPageSize::Letter)}, false, {}, {}};
        }, listOf({"Office", "Home"}, "Office"));
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *preview = dialog.findChild<PrintPreviewWidget *>();
    QVERIFY(printers && paper && toFile && preview);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QVERIFY(paper->count() >= 9);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    QTRY_VERIFY(preview->isReady());
    QCoreApplication::processEvents();
    PaintCounter previewPaints(preview);

    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
    QCoreApplication::processEvents();
    QCOMPARE(previewPaints.paints, 0);
}

// Saved choices for a printer other than the one the dialog opens on take its paper sizes
// from the details the list brings, so restoring them before the dialog shows asks the
// print server nothing. Only a printer the list has no details for is looked up.
void TstPrintDialog::savedChoicesUseTheListsDetails()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    QPrinter printer;
    configurePrinter(printer);
    QStringList lookups;
    auto list = listOf({"Office", "Home"}, "Office");
    list.printers.append({QStringLiteral("Lab"), QString(), std::nullopt, true});
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                       "coloured", nullptr, {}, list, onAnyPrinter, {},
                       [&lookups](const QString &name) {
                           lookups.append(name);
                           return QPrinterInfo();
                       });
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    QVERIFY(printers);
    auto saved = dialog.preferences();
    saved.printToFile = false;
    saved.printerName = QStringLiteral("Home");
    dialog.restorePreferences(saved);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QVERIFY(lookups.isEmpty());

    saved.printerName = QStringLiteral("Lab");
    dialog.restorePreferences(saved);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Lab"));
    QCOMPARE(lookups, QStringList{"Lab"});
}

namespace {
// A dialog on Office, given a QPrinter on it, with Home and Lab also listed.
std::unique_ptr<TestPrintDialog> preparingDialog(QPrinter &printer, RenderEngine &engine,
                                                 Document &document, FakePreparer &fake)
{
    configurePrinter(printer);
    fake.on.insert(&printer, QStringLiteral("Office"));
    return std::make_unique<TestPrintDialog>(&printer, &engine, &document, 0,
        QPageLayout::Portrait, 1, "coloured", nullptr, onePaperEach(),
        listOf({"Office", "Home", "Lab"}, "Office"), fake.check(), PrintDialog::PrinterSwitch(),
        PrintDialog::PrinterLookup(), fake.preparer());
}
} // namespace

// A chosen printer's QPrinter is prepared away from the GUI thread. Meanwhile the dialog
// works, Print and the choices that need the printer wait, and the preview says what it
// waits for once the answer is late.
void TstPrintDialog::chosenPrinterIsPreparedWhileTheDialogWorks()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *copies = dialog->findChild<QSpinBox *>("printCopies");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    auto *system = dialog->findChild<QPushButton *>("printSystemDialog");
    auto *cancel = dialog->findChild<QPushButton *>("printCancel");
    auto *preview = dialog->findChild<PrintPreviewWidget *>();
    QVERIFY(printers && paper && toFile && copies && print && system && cancel && preview);
    dialog->show();
    toFile->setChecked(false);
    // The given QPrinter is on the printer the dialog opens with, which waits for nothing.
    QTRY_VERIFY(print->isEnabled());
    QTRY_VERIFY(preview->isReady() && preview->message().isEmpty());
    QVERIFY(fake.requested.isEmpty());

    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QCOMPARE(fake.requested, QStringList{"Home"});
    QVERIFY(!print->isEnabled());
    QVERIFY(!paper->isEnabled());
    QVERIFY(!system->isEnabled());
    QVERIFY(printers->isEnabled() && toFile->isEnabled() && copies->isEnabled() && cancel->isEnabled());
    QVERIFY(preview->message().isEmpty());
    QTRY_VERIFY(preview->message().contains(QStringLiteral("Home")));
    copies->setValue(4);
    QVERIFY(!print->isEnabled());

    fake.answer(QStringLiteral("Home"));
    QTRY_VERIFY(print->isEnabled());
    QVERIFY(paper->isEnabled() && system->isEnabled());
    QTRY_VERIFY(preview->isReady() && preview->message().isEmpty());
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Letter, QPageSize::A4}));
    QCOMPARE(copies->value(), 4);
    // The caller prints with the QPrinter prepared for Home.
    const auto chosen = dialog->takePrinter();
    QVERIFY(chosen);
    QCOMPARE(fake.on.value(chosen.get()), QStringLiteral("Home"));
    QCOMPARE(chosen->copyCount(), 4);
}

// An answer within the time before the waiting notice keeps the previous preview.
void TstPrintDialog::quickPreparationShowsNoWaitingNotice()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    auto *preview = dialog->findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && print && preview);
    dialog->show();
    toFile->setChecked(false);
    QTRY_VERIFY(print->isEnabled() && preview->isReady());
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QVERIFY(preview->isReady());
    // Watches the preview from the choice until well past the time the notice needs.
    bool noticed = false;
    const auto watch = [&](int ms) {
        QElapsedTimer elapsed;
        elapsed.start();
        while (elapsed.elapsed() < ms) {
            noticed = noticed || preview->message().contains(QStringLiteral("Home"));
            QTest::qWait(5);
        }
    };
    watch(100);
    fake.answer(QStringLiteral("Home"));
    watch(500);
    QVERIFY(!noticed);
    QVERIFY(print->isEnabled());
}

// A QPrinter that arrives for a printer no longer selected changes neither the selection
// nor the user's choices, and is destroyed.
void TstPrintDialog::preparationForAnotherPrinterChangesNothing()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *copies = dialog->findChild<QSpinBox *>("printCopies");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && toFile && copies && print);
    dialog->show();
    toFile->setChecked(false);
    QTRY_VERIFY(print->isEnabled());
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    printers->setCurrentIndex(printers->findData(QStringLiteral("Lab")));
    QCOMPARE(fake.requested, (QStringList{"Home", "Lab"}));
    copies->setValue(3);
    const auto before = dialog->preferences();
    fake.answer(QStringLiteral("Home"));
    QCOMPARE(dialog->preferences(), before);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Lab"));
    QVERIFY(!print->isEnabled() && !paper->isEnabled());
    QCOMPARE(fake.destroyed, 1);
    QVERIFY(!dialog->takePrinter());
    fake.answer(QStringLiteral("Lab"));
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(paperIds(*paper), (QList<QPageSize::PageSizeId>{QPageSize::Legal, QPageSize::A4}));
    QCOMPARE(copies->value(), 3);
}

// Closing the dialog while a QPrinter is prepared leaves the late answer nothing to change,
// and its QPrinter is destroyed.
void TstPrintDialog::closedDialogDropsALatePreparation()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    {
        QPrinter printer;
        auto dialog = preparingDialog(printer, engine, *document, fake);
        auto *printers = dialog->findChild<QComboBox *>("printPrinter");
        auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
        QVERIFY(printers && toFile);
        dialog->show();
        toFile->setChecked(false);
        printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
        QCOMPARE(fake.pending(), 1);
    }
    fake.answer(QStringLiteral("Home"));
    QCOMPARE(fake.destroyed, 1);
}

// The print server asks for a password while a chosen printer's QPrinter is prepared. A
// dialog over the Print dialog asks, and its answer goes back to the preparation. Cancel
// sends none and leaves the Print dialog usable.
void TstPrintDialog::preparationAsksForThePasswordOverTheDialog()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && toFile && print);
    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
    toFile->setChecked(false);
    const QByteArray typed = QUuid::createUuid().toByteArray(QUuid::WithoutBraces);
    QList<QWidget *> parents;
    bool cancel = false;
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, dialog.get(), [&] {
        auto *asking = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!asking)
            return;
        parents.append(asking->parentWidget());
        if (cancel) {
            asking->reject();
            return;
        }
        asking->findChild<QLineEdit *>("printPasswordField")->setText(QString::fromLatin1(typed));
        asking->accept();
    });
    answering.start(10);

    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    auto given = fake.askPassword(QStringLiteral("Home"));
    QTRY_VERIFY(given.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    const auto credentials = given.get();
    QVERIFY(credentials);
    QCOMPARE(credentials->user, QStringLiteral("print-user"));
    // Compared without QCOMPARE, which would print the password on failure.
    QVERIFY(credentials->password == typed);
    fake.answer(QStringLiteral("Home"));
    QTRY_VERIFY(print->isEnabled());

    cancel = true;
    printers->setCurrentIndex(printers->findData(QStringLiteral("Lab")));
    auto none = fake.askPassword(QStringLiteral("Lab"));
    QTRY_VERIFY(none.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    QVERIFY(!none.get());
    fake.answer(QStringLiteral("Lab"), false);
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(parents, (QList<QWidget *>{dialog.get(), dialog.get()}));
    QVERIFY(dialog->isVisible());
}

// A password request for a printer the dialog no longer waits for is refused without
// asking, and so is one still open when the Print dialog closes, without leaving the
// preparation waiting.
void TstPrintDialog::passwordRequestsEndWithTheirPrinter()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    QVERIFY(printers && toFile);
    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
    toFile->setChecked(false);
    int shown = 0;
    bool closeDialog = false;
    QTimer watching;
    QObject::connect(&watching, &QTimer::timeout, [&] {
        auto *asking = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!asking)
            return;
        ++shown;
        if (closeDialog)
            dialog.reset();
        else
            asking->reject();
    });
    watching.start(10);

    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    printers->setCurrentIndex(printers->findData(QStringLiteral("Lab")));
    auto stale = fake.askPassword(QStringLiteral("Home"));
    QTRY_VERIFY(stale.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    QVERIFY(!stale.get());
    QCOMPARE(shown, 0);

    closeDialog = true;
    auto open = fake.askPassword(QStringLiteral("Lab"));
    QTRY_VERIFY(open.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    QVERIFY(!open.get());
    QCOMPARE(shown, 1);
    QVERIFY(!dialog);
}

// A printer whose QPrinter could not be prepared is asked about again at Print, as without
// a preparer, and Print waits for that answer. Gone again, it is replaced as when a search
// no longer finds it, and Print stays open and says so.
void TstPrintDialog::printWaitsForAGonePrinterToBeAskedAgain()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    auto *preview = dialog->findChild<PrintPreviewWidget *>();
    QVERIFY(printers && toFile && print && preview);
    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    fake.answer(QStringLiteral("Home"), false);
    QTRY_VERIFY(print->isEnabled());
    print->click();
    QCOMPARE(fake.requested, (QStringList{"Home", "Home"}));
    QVERIFY(!print->isEnabled());
    QVERIFY(dialog->isVisible());
    fake.answer(QStringLiteral("Home"), false);
    QVERIFY(dialog->isVisible());
    QCOMPARE(dialog->result(), int(QDialog::Rejected));
    QCOMPARE(listedPrinters(*printers), (QStringList{"Office", "Lab"}));
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
    QVERIFY(preview->message().contains(QStringLiteral("Home")));
    // The replacing printer's QPrinter was ready, so nothing more was asked.
    QCOMPARE(fake.requested.size(), 2);
}

// Saved choices that name another printer apply at once, except the paper, which waits
// for that printer's paper sizes.
void TstPrintDialog::restoredPrinterWaitsForItsPaper()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
    auto *copies = dialog->findChild<QSpinBox *>("printCopies");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && copies && print);
    dialog->restorePreferences(savedForHome(*dialog));
    dialog->show();
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(copies->value(), 3);
    QCOMPARE(fake.requested, QStringList{"Home"});
    QVERIFY(!paper->isEnabled() && !print->isEnabled());
    // Home's paper sizes are not read before its QPrinter arrives.
    QVERIFY(paper->findData(QVariant::fromValue(QPageSize(QPageSize::Letter))) < 0
            || paper->currentData().value<QPageSize>().id() != QPageSize::Letter);
    fake.answer(QStringLiteral("Home"));
    QTRY_VERIFY(print->isEnabled());
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
    QCOMPARE(dialog->preferences(), savedForHome(*dialog));
}

// The first search finds printers for a dialog that opened without them. What it would
// have opened with shows once that printer's QPrinter arrives, while the user has changed
// nothing, and not after the user's input.
void TstPrintDialog::firstSearchWaitsForThePrinterItShows()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    for (const bool input : {false, true}) {
        FakePreparer fake;
        QPrinter printer;
        configurePrinter(printer);
        TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                               "coloured", nullptr, onePaperEach(), listOf({}), fake.check(),
                               PrintDialog::PrinterSwitch(), PrintDialog::PrinterLookup(),
                               fake.preparer());
        auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
        QVERIFY(toFile);
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
        QCOMPARE(fake.requested, QStringList{"Home"});
        QVERIFY(toFile->isChecked());
        // A click that changes no choice is input too.
        if (input)
            QTest::mouseClick(&dialog, Qt::LeftButton, {}, QPoint(2, 2));
        fake.answer(QStringLiteral("Home"));
        QCOMPARE(toFile->isChecked(), input);
    }
}

// A printer chosen again keeps the QPrinter prepared for it, until a list without its
// details makes the dialog read them again, which preparing a new QPrinter does.
void TstPrintDialog::printerWithDroppedDetailsIsPreparedAgain()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && toFile && print);
    dialog->show();
    toFile->setChecked(false);
    const auto choose = [printers](const char *name) {
        printers->setCurrentIndex(printers->findData(QString::fromLatin1(name)));
    };
    choose("Home");
    fake.answer(QStringLiteral("Home"));
    choose("Office");
    choose("Home");
    QCOMPARE(fake.requested, QStringList{"Home"});
    QTRY_VERIFY(print->isEnabled());
    choose("Office");
    // A list without details, as one made on the GUI thread.
    printing::PrinterList withoutDetails;
    for (const char *name : {"Office", "Home", "Lab"})
        withoutDetails.printers.append({QString::fromLatin1(name), QString(), std::nullopt});
    withoutDetails.defaultName = QStringLiteral("Office");
    dialog->updatePrinters(withoutDetails);
    choose("Home");
    QCOMPARE(fake.requested, (QStringList{"Home", "Home"}));
    QVERIFY(!print->isEnabled());
}

// Restored choices name Home, whose paper waits for its QPrinter. Print to file, chosen
// meanwhile, ends the wait, so the saved paper applies then, before the paper the user
// picks next. A later answer for Home changes nothing of this, as on a dialog that
// applies every step at once.
void TstPrintDialog::stepsThatWaitedRunWhenTheWaitEndsOtherwise()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    QVERIFY(paper && toFile);
    dialog->restorePreferences(savedForHome(*dialog));
    dialog->show();
    QCOMPARE(fake.requested, QStringList{"Home"});
    toFile->setChecked(true);
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::Letter);
    paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A4))));
    toFile->setChecked(false);
    fake.answer(QStringLiteral("Home"));
    QCOMPARE(paper->currentData().value<QPageSize>().id(), QPageSize::A4);
}

// With Print to file selected, the system dialogue button waits for the selected printer's
// QPrinter. Print pressed meanwhile does nothing, and the button goes on once it arrives.
void TstPrintDialog::printPressedWhileTheSystemDialogueWaitsChangesNothing()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    auto *print = dialog->findChild<QPushButton *>("printConfirm");
    auto *system = dialog->findChild<QPushButton *>("printSystemDialog");
    QVERIFY(printers && toFile && print && system);
    dialog->show();
    QVERIFY(toFile->isChecked());
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    QVERIFY(fake.requested.isEmpty());
    system->click();
    QCOMPARE(fake.requested, QStringList{"Home"});
    QTRY_VERIFY(print->isEnabled());
    print->click();
    QVERIFY(dialog->isVisible());
    fake.answer(QStringLiteral("Home"));
    QCOMPARE(dialog->result(), int(QDialog::Accepted));
    QVERIFY(dialog->useSystemDialog());
    const auto chosen = dialog->takePrinter();
    QVERIFY(chosen);
    QCOMPARE(fake.on.value(chosen.get()), QStringLiteral("Home"));
}

// A dialog opened without printers with saved choices for Home. The first search finds
// printers, but its default printer's QPrinter cannot be prepared. The saved choices still
// apply, as when the search shows what the dialog would have opened with.
void TstPrintDialog::firstSearchRestoresSavedChoicesWhenItsPrinterIsGone()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, onePaperEach(), listOf({}), fake.check(),
                           PrintDialog::PrinterSwitch(), PrintDialog::PrinterLookup(),
                           fake.preparer());
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
    QVERIFY(printers && toFile && copies);
    dialog.restorePreferences(savedForHome(dialog));
    dialog.show();
    QVERIFY(toFile->isChecked());
    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Office"});
    QCOMPARE(fake.requested, QStringList{"Office"});
    fake.answer(QStringLiteral("Office"), false);
    QVERIFY(!toFile->isChecked());
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
    QCOMPARE(copies->value(), 3);
    QCOMPARE(fake.requested, (QStringList{"Office", "Home"}));
}

// A dialog opened without printers. The first search's printer asks for a password while
// it is prepared. Typing the answer is no change of the user's in the Print dialog, so the
// answer goes to the print server and the search's showing still applies.
void TstPrintDialog::typingAPasswordIsNoInputInThePrintDialog()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    configurePrinter(printer);
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, onePaperEach(), listOf({}), fake.check(),
                           PrintDialog::PrinterSwitch(), PrintDialog::PrinterLookup(),
                           fake.preparer());
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    QVERIFY(toFile);
    dialog.show();
    QVERIFY(QTest::qWaitForWindowExposed(&dialog));
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, &dialog, [&] {
        auto *asking = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!asking)
            return;
        auto *field = asking->findChild<QLineEdit *>("printPasswordField");
        QTest::keyClicks(field, QStringLiteral("x"));
        QTest::keyClick(field, Qt::Key_Return);
    });
    answering.start(10);
    dialog.updatePrinters({namedPrinters({"Office", "Home"}), "Home"});
    QCOMPARE(fake.requested, QStringList{"Home"});
    auto given = fake.askPassword(QStringLiteral("Home"));
    QTRY_VERIFY(given.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    QVERIFY(given.get().has_value());
    fake.answer(QStringLiteral("Home"));
    QVERIFY(!toFile->isChecked());
}

// A list without Home arrives while Home's password request is open. The request closes,
// refused, as Home is no longer the printer the dialog waits for.
void TstPrintDialog::passwordRequestClosesWhenItsPrinterLeaves()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    auto dialog = preparingDialog(printer, engine, *document, fake);
    auto *printers = dialog->findChild<QComboBox *>("printPrinter");
    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
    QVERIFY(printers && toFile);
    dialog->show();
    QVERIFY(QTest::qWaitForWindowExposed(dialog.get()));
    toFile->setChecked(false);
    int seen = 0;
    bool listed = false;
    QTimer watching;
    QObject::connect(&watching, &QTimer::timeout, dialog.get(), [&] {
        auto *asking = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!asking)
            return;
        if (!listed) {
            listed = true;
            dialog->updatePrinters(listOf({"Office", "Lab"}, "Office"));
        } else if (++seen == 50) {
            // Still open well after the list: close it, so the test ends.
            asking->reject();
        }
    });
    watching.start(10);
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    auto given = fake.askPassword(QStringLiteral("Home"));
    QTRY_VERIFY(given.wait_for(std::chrono::seconds(0)) == std::future_status::ready);
    QVERIFY(!given.get());
    QVERIFY(listed);
    QCOMPARE(seen, 0);
    QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
}

// Print to file ticked while Home is prepared ends the wait, and the choice's steps run.
// Home's details are unread, and reading them would ask the print server on this thread,
// so nothing does: the paper stays.
void TstPrintDialog::printToFileWhileAPrinterIsPreparedAsksNobodyHere()
{
    RenderEngine engine;
    auto document = engine.openDocument(sourcePath_);
    QVERIFY(document);
    FakePreparer fake;
    QPrinter printer;
    configurePrinter(printer);
    fake.on.insert(&printer, QStringLiteral("Office"));
    QStringList lookups;
    // Only the default printer comes with details, as from a search.
    printing::PrinterList list{{{QStringLiteral("Office"), QString(), QPrinterInfo()}}, "Office"};
    for (const char *name : {"Home", "Lab"})
        list.printers.append({QString::fromLatin1(name), QString(), std::nullopt});
    TestPrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
                           "coloured", nullptr, onePaperEach(), list, fake.check(),
                           PrintDialog::PrinterSwitch(),
                           [&lookups](const QString &name) {
                               lookups.append(name);
                               return QPrinterInfo();
                           },
                           fake.preparer());
    auto *printers = dialog.findChild<QComboBox *>("printPrinter");
    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
    auto *toFile = dialog.findChild<QCheckBox *>("printToFile");
    auto *print = dialog.findChild<QPushButton *>("printConfirm");
    QVERIFY(printers && paper && toFile && print);
    dialog.show();
    toFile->setChecked(false);
    QTRY_VERIFY(print->isEnabled());
    const QStringList before = lookups;
    const QPageSize chosen = paper->currentData().value<QPageSize>();
    printers->setCurrentIndex(printers->findData(QStringLiteral("Home")));
    toFile->setChecked(true);
    QCOMPARE(lookups, before);
    QVERIFY(paper->currentData().value<QPageSize>() == chosen);
    QTRY_VERIFY(print->isEnabled());
    fake.answer(QStringLiteral("Home"));
    QCOMPARE(lookups, before);
    QVERIFY(paper->currentData().value<QPageSize>() == chosen);
}

QTEST_MAIN(TstPrintDialog)
#include "tst_print_dialog.moc"
