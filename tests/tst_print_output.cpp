#include "TestWaits.h"
#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "io/AppFiles.h"
#include "io/Background.h"
#include "io/DestinationConsent.h"
#include "io/JobContext.h"
#include "dialogs/PrintDialog.h"
#include "dialogs/PrintPasswordDialog.h"
#include "print/PrintLayout.h"
#include "print/PrintOutput.h"
#include "print/PrintServer.h"
#include "print/PrinterSearch.h"
#include "print/PrintPreviewWidget.h"
#include "recent/PathKey.h"
#include "render/Document.h"
#include "render/AnnotModel.h"
#include "render/FormModel.h"
#include "render/RenderEngine.h"
#include "ui/MainWindow.h"
#include "ui/TabPage.h"
#include "ui/ViewerWidget.h"
#include "ui/WaitBar.h"
#include "security/MeasureExport.h"
#include "Stalls.h"

#include <qpdf/QPDF.hh>
#include <qpdf/QPDFPageDocumentHelper.hh>
#include <qpdf/QPDFPageObjectHelper.hh>

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QElapsedTimer>
#include <QDir>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPdfWriter>
#include <QPrinter>
#include <QPrinterInfo>
#include <QRadioButton>
#include <QPushButton>
#include <QSpinBox>
#include <QTemporaryDir>
#include <QScopeGuard>
#include <QTimer>
#include <QTransform>
#include <QUuid>
#include <QtTest>

#ifdef Q_OS_WIN
#include "ipc/Handoff.h"
#include <qt_windows.h>
#include <aclapi.h>
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <functional>
#include <condition_variable>
#include <mutex>
#include <thread>

using namespace mervin;

namespace {

// Drives the actual custom dialog and file picker while leaving asynchronous
// completion active for assertions, including worker failures after acceptance.
class PrintInteraction
{
public:
    // Polls real print controls until acceptance or a bounded interaction timeout.
    PrintInteraction(MainWindow &window, QString output,
                     std::function<void(PrintDialog &)> preview = {},
                     std::function<void(PrintDialog &)> configure = {})
    {
        elapsed_.start();
        QObject::connect(&timer_, &QTimer::timeout, &window,
                [this, &window, output = std::move(output), preview = std::move(preview),
                 configure = std::move(configure)] {
            QWidget *modal = QApplication::activeModalWidget();
            if (elapsed_.elapsed() > 20000) {
                if (messages.isEmpty())
                    messages.append(QStringLiteral("Print interaction timed out"));
                if (auto *dialog = qobject_cast<QDialog *>(modal))
                    dialog->reject();
                return;
            }
            if (auto *box = qobject_cast<QMessageBox *>(modal)) {
                messageOwner = box->parentWidget();
                const bool retry = !retrySuggestion.isEmpty() && !retryOutput.isEmpty();
                if (!(retry ? approvedRetry : askedToReplace) && replacementAnswer != QMessageBox::NoButton
                    && box->standardButtons() == (QMessageBox::Yes | QMessageBox::No)) {
                    if (box->parentWidget() != &window
                        || box->defaultButton() != box->button(QMessageBox::No)
                        || !box->text().contains(QFileInfo(retry ? retryOutput : output).fileName()))
                        messages.append(box->text());
                    askedToReplace = true;
                    approvedRetry = retry;
                    if (!retry && replacementAnswer == QMessageBox::No)
                        saveQueued_ = false;
                    box->button(retry ? QMessageBox::Yes : replacementAnswer)->click();
                    return;
                }
                messages.append(box->text());
                box->accept();
            } else if (auto *dialog = qobject_cast<PrintDialog *>(modal)) {
                auto *print = dialog->findChild<QPushButton *>("printConfirm");
                auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
                auto *quality = dialog->findChild<QComboBox *>("printQuality");
                auto *colour = dialog->findChild<QComboBox *>("printColour");
                if (!print || !toFile || !quality || !colour) {
                    messages.append(QStringLiteral("Print controls were missing"));
                    dialog->reject();
                    return;
                }
                if (!configured_) {
                    configured_ = true;
                    toFile->setChecked(true);
                    // Changing the selection also refreshes the preview at this quality.
                    quality->addItem(QStringLiteral("Test (72 dpi)"), 72);
                    quality->setCurrentIndex(quality->count() - 1);
                    // The red fixture requires colour regardless of the default printer.
                    colour->setCurrentIndex(colour->findData(
                        static_cast<int>(printing::ColourMode::Colour)));
                    if (configure)
                        configure(*dialog);
                }
                if (!print->isEnabled() || queued_)
                    return;
                if (preview) {
                    auto *rendered = dialog->findChild<PrintPreviewWidget *>();
                    if (!rendered || !rendered->isReady())
                        return;
                }
                if (preview)
                    preview(*dialog);
                queued_ = true;
                QTimer::singleShot(0, print, &QPushButton::click);
            } else if (auto *picker = qobject_cast<QFileDialog *>(modal)) {
                if (saveQueued_)
                    return;
                auto *name = picker->findChild<QLineEdit *>("fileNameEdit");
                if (!name) {
                    messages.append(QStringLiteral("Save controls were missing"));
                    picker->reject();
                    return;
                }
                saveQueued_ = true;
                if (askedToReplace) {
                    retrySuggestion = picker->selectedFiles().value(0);
                    if (retryOutput.isEmpty()) {
                        picker->reject();
                        return;
                    }
                }
                QTimer::singleShot(0, picker, [this, picker, name, path = askedToReplace ? retryOutput : output] {
                    name->setText(QDir::toNativeSeparators(path));
                    QMetaObject::invokeMethod(picker, "accept", Qt::DirectConnection);
                    saved = picker->result() == QDialog::Accepted;
                });
            }
        });
        timer_.start(10);
    }

    QStringList messages;
    QPointer<QWidget> messageOwner;
    QMessageBox::StandardButton replacementAnswer = QMessageBox::NoButton;
    bool askedToReplace = false;
    QString retryOutput;
    QString retrySuggestion;
    bool approvedRetry = false;
    bool saved = false;

private:
    QTimer timer_;
    QElapsedTimer elapsed_;
    bool configured_ = false;
    bool queued_ = false;
    bool saveQueued_ = false;
};

// Inspects the real restored controls, optionally edits them, then chooses Cancel.
bool inspectPrintAndCancel(MainWindow &window,
                           const std::function<void(PrintDialog &)> &inspect)
{
    bool finished = false;
    bool cancelled = false;
    QElapsedTimer elapsed;
    elapsed.start();
    QTimer driver;
    QObject::connect(&driver, &QTimer::timeout, &window, [&] {
        QWidget *modal = QApplication::activeModalWidget();
        if (auto *dialog = qobject_cast<PrintDialog *>(modal)) {
            driver.stop();
            auto dismiss = qScopeGuard([dialog] { dialog->reject(); });
            inspect(*dialog);
            if (auto *cancel = dialog->findChild<QPushButton *>("printCancel")) {
                cancel->click();
                dismiss.dismiss();
                cancelled = true;
            }
            finished = true;
        } else if (qobject_cast<QMessageBox *>(modal) || elapsed.elapsed() > 20000) {
            if (auto *dialog = qobject_cast<QDialog *>(modal))
                dialog->reject();
            finished = true;
            driver.stop();
        }
    });
    driver.start(10);
    return QMetaObject::invokeMethod(&window, "printDocument")
        && QTest::qWaitFor([&] { return finished; }, 21000) && cancelled;
}

// Writes explicit PDF objects with a complete cross-reference table.
bool writePdfObjects(const QString &path, const QList<QByteArray> &objects)
{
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
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(pdf) == pdf.size();
}

// Writes a one-page PDF with a complete cross-reference table to `path`.
bool writePagePdf(const QString &path, const QByteArray &page, const QByteArray &content)
{
    return writePdfObjects(path, {
        "<< /Type /Catalog /Pages 2 0 R >>",
        "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        "<< /Type /Page /Parent 2 0 R " + page + " /Contents 4 0 R >>",
        "<< /Length " + QByteArray::number(content.size()) + " >>\nstream\n" + content
            + "\nendstream",
    });
}

// The printable area of the app's PDF printer on A4. The app creates this same printer
// before showing its dialog, and the dialog keeps that printer's margins when it
// switches to PDF output, clamped to what the page allows. Without printers (Linux CI)
// the first printer is already PDF, with Qt's nonzero default margins, which expose the
// former double-offset bug. On Windows it is the default printer, whose margins can be
// zero. The app turns the sheet to match the page's orientation. Empty if the margins
// cannot be set.
QRectF applicationPrintable(QPageLayout::Orientation orientation = QPageLayout::Portrait)
{
    const QMarginsF preferred =
        QPrinter(QPrinter::HighResolution).pageLayout().margins(QPageLayout::Point);
    QPrinter reference(QPrinter::HighResolution);
    reference.setOutputFormat(QPrinter::PdfFormat);
    reference.setFullPage(false);
    reference.setPageSize(QPageSize(QPageSize::A4));
    reference.setPageOrientation(orientation);
    QPageLayout layout = reference.pageLayout();
    layout.setUnits(QPageLayout::Point);
    const QMarginsF minimum = layout.minimumMargins();
    const QMarginsF maximum = layout.maximumMargins();
    if (!reference.setPageMargins(
            QMarginsF(qBound(minimum.left(), preferred.left(), maximum.left()),
                      qBound(minimum.top(), preferred.top(), maximum.top()),
                      qBound(minimum.right(), preferred.right(), maximum.right()),
                      qBound(minimum.bottom(), preferred.bottom(), maximum.bottom())),
            QPageLayout::Point))
        return {};
    return reference.pageLayout().paintRect(QPageLayout::Point);
}

// Selects the app's independent repeat controls through the actual print dialog.
bool selectRepeatLayout(PrintDialog &dialog, int rows, int columns,
                        printing::PageOrientation orientation = printing::PageOrientation::AsShown)
{
    auto *layout = dialog.findChild<QComboBox *>("printPageLayout");
    auto *rowCount = dialog.findChild<QSpinBox *>("printRows");
    auto *columnCount = dialog.findChild<QSpinBox *>("printColumns");
    auto *pageOrientation = dialog.findChild<QComboBox *>("printPageOrientation");
    if (!layout || !rowCount || !columnCount || !pageOrientation)
        return false;
    layout->setCurrentIndex(layout->findData(static_cast<int>(printing::PageLayoutMode::Repeat)));
    rowCount->setValue(rows);
    columnCount->setValue(columns);
    pageOrientation->setCurrentIndex(pageOrientation->findData(static_cast<int>(orientation)));
    return true;
}

// Print dialog choices for placement checks. The indexes follow the dialog's
// alignment, scale and colour lists.
struct PlacementChoices
{
    int alignment = 0;
    int scaleMode = 1;
    int percent = 100;
    int colour = 0;
    int qualityDpi = 72;
};

// Drives the custom dialog on A4 with `choices` and the file picker, and records any
// message box, until stop(). Collects what went wrong in `errors`.
class PlacementInteraction
{
public:
    PlacementInteraction(MainWindow &window, QString output, PlacementChoices choices,
                         std::function<void(PrintPreviewWidget &)> preview = {})
    {
        elapsed_.start();
        QObject::connect(&timer_, &QTimer::timeout, &window,
                [this, output = std::move(output), choices, preview = std::move(preview)] {
            QWidget *modal = QApplication::activeModalWidget();
            if (errors.isEmpty() && elapsed_.elapsed() > 20000) {
                const QString stage = !configured ? QStringLiteral("waiting for the print dialog")
                    : !printQueued_ ? QStringLiteral("waiting for validated print settings")
                    : !saveQueued_ ? QStringLiteral("waiting for the save dialog")
                    : !saved ? QStringLiteral("saving the selected output path")
                             : QStringLiteral("waiting for print completion");
                errors.append(QStringLiteral("Print interaction timed out while %1").arg(stage));
            }
            if (!errors.isEmpty()) {
                if (auto *dialog = qobject_cast<QDialog *>(modal))
                    dialog->reject();
                return;
            }
            if (auto *box = qobject_cast<QMessageBox *>(modal)) {
                errors.append(box->text());
                box->reject();
                return;
            }
            if (auto *dialog = qobject_cast<PrintDialog *>(modal)) {
                auto *print = dialog->findChild<QPushButton *>("printConfirm");
                auto *rendered = dialog->findChild<PrintPreviewWidget *>();
                if (!configured) {
                    configured = true;
                    auto *toFile = dialog->findChild<QCheckBox *>("printToFile");
                    auto *paper = dialog->findChild<QComboBox *>("printPaperSize");
                    auto *align = dialog->findChild<QComboBox *>("printAlignment");
                    auto *scale = dialog->findChild<QComboBox *>("printScale");
                    auto *percentage = dialog->findChild<QSpinBox *>("printScalePercent");
                    auto *colourCombo = dialog->findChild<QComboBox *>("printColour");
                    auto *quality = dialog->findChild<QComboBox *>("printQuality");
                    if (!toFile || !paper || !align || !scale || !percentage || !colourCombo
                        || !quality || !print || (preview && !rendered)) {
                        errors.append(QStringLiteral("Print controls were missing"));
                        dialog->reject();
                        return;
                    }
                    // Discard a render from the initial settings before changing them.
                    // Print becomes enabled before the replacement raster arrives.
                    if (preview)
                        rendered->clear({});
                    toFile->setChecked(true);
                    for (int index = 0; index < paper->count(); ++index) {
                        if (paper->itemData(index).value<QPageSize>().id() == QPageSize::A4) {
                            paper->setCurrentIndex(index);
                            break;
                        }
                    }
                    align->setCurrentIndex(choices.alignment);
                    scale->setCurrentIndex(choices.scaleMode);
                    percentage->setValue(choices.percent);
                    colourCombo->setCurrentIndex(choices.colour);
                    // Most checks probe placement, which raster quality does not affect,
                    // at 72 dpi, where one raster pixel is one printed point.
                    // A new index schedules a refresh even when every other choice
                    // already matches the initial settings.
                    quality->addItem(QStringLiteral("Test (%1 dpi)").arg(choices.qualityDpi),
                                     choices.qualityDpi);
                    quality->setCurrentIndex(quality->count() - 1);
                }
                // Validation is debounced. Wait for its result instead of assuming
                // it finished after a fixed delay on a busy machine.
                if (!printQueued_ && print->isEnabled()) {
                    if (preview) {
                        if (!rendered->isReady())
                            return;
                        preview(*rendered);
                    }
                    printQueued_ = true;
                    QTimer::singleShot(0, print, &QPushButton::click);
                }
                return;
            }
            if (auto *picker = qobject_cast<QFileDialog *>(modal)) {
                if (saveQueued_)
                    return;
                auto *name = picker->findChild<QLineEdit *>("fileNameEdit");
                if (!name) {
                    errors.append(QStringLiteral("The save dialog filename field was missing"));
                    picker->reject();
                    return;
                }
                saveQueued_ = true;
                QTimer::singleShot(0, picker, [this, output, picker, name] {
                    // An absolute typed filename avoids selectFile() racing the
                    // asynchronous directory model and restoring the suggested name.
                    name->setText(QDir::toNativeSeparators(output));
                    const QStringList selected = picker->selectedFiles();
                    if (selected.size() != 1
                        || QFileInfo(selected.front()).absoluteFilePath() != output) {
                        errors.append(
                            QStringLiteral("The save dialog selected the wrong output path"));
                        picker->reject();
                        return;
                    }
                    // Validate and accept in one event turn so directory updates
                    // cannot replace the filename between these two operations.
                    QMetaObject::invokeMethod(picker, "accept", Qt::DirectConnection);
                    saved = picker->result() == QDialog::Accepted;
                });
            }
        });
        timer_.start(10);
    }

    void stop() { timer_.stop(); }

    QStringList errors;
    bool configured = false;
    bool saved = false;

private:
    QTimer timer_;
    QElapsedTimer elapsed_;
    bool printQueued_ = false;
    bool saveQueued_ = false;
};

// Collects where a page draws each image, in drawing order, by following the content
// stream's q, Q and cm operators. Rectangles are in points from the page's top-left.
class ImagePlacements : public QPDFObjectHandle::ParserCallbacks
{
public:
    explicit ImagePlacements(double pageHeight) : pageHeight_(pageHeight) {}

    void handleObject(QPDFObjectHandle object) override
    {
        if (!object.isOperator()) {
            operands_.push_back(object);
            return;
        }
        const std::string op = object.getOperatorValue();
        if (op == "q") {
            stack_.push_back(ctm_);
        } else if (op == "Q" && !stack_.empty()) {
            ctm_ = stack_.back();
            stack_.pop_back();
        } else if (op == "cm" && operands_.size() == 6) {
            const auto value = [this](size_t i) { return operands_[i].getNumericValue(); };
            ctm_ = QTransform(value(0), value(1), value(2), value(3), value(4), value(5)) * ctm_;
        } else if (op == "Do" && operands_.size() == 1) {
            const QRectF unit = ctm_.mapRect(QRectF(0, 0, 1, 1));
            names.push_back(operands_[0].getName());
            rects.append(QRectF(unit.left(), pageHeight_ - unit.bottom(), unit.width(),
                                unit.height()));
        }
        operands_.clear();
    }
    void handleEOF() override {}

    std::vector<std::string> names; // the image resources, in drawing order
    QList<QRectF> rects;            // where each one lands

private:
    double pageHeight_;
    QTransform ctm_;
    std::vector<QTransform> stack_;
    std::vector<QPDFObjectHandle> operands_;
};

// Reads fixture bytes to prove stopped output leaves an existing destination intact.
QByteArray bytes(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

// Finds the synthetic page while excluding the surrounding preview controls.
QRect redPageBounds(const QImage &image)
{
    QRect red;
    for (int y = 0; y < image.height(); ++y)
        for (int x = 0; x < image.width(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            if (pixel.red() > 170 && pixel.green() < 90 && pixel.blue() < 90)
                red |= QRect(x, y, 1, 1);
        }
    return red;
}

// Counts black label text in the full-size flattened print output.
int darkInkOnRedPage(const QImage &image)
{
    const QRect red = redPageBounds(image);
    int ink = 0;
    for (int y = red.top(); !red.isEmpty() && y <= red.bottom(); ++y)
        for (int x = red.left(); x <= red.right(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            ink += pixel.red() < 80 && pixel.green() < 80 && pixel.blue() < 80;
        }
    return ink;
}

// Counts the blue measurement stroke, which remains visible in low-resolution previews.
int blueInkOnRedPage(const QImage &image)
{
    const QRect red = redPageBounds(image);
    int ink = 0;
    for (int y = red.top(); !red.isEmpty() && y <= red.bottom(); ++y)
        for (int x = red.left(); x <= red.right(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            ink += pixel.blue() > pixel.red() + 50 && pixel.blue() > pixel.green() + 20;
        }
    return ink;
}

} // namespace

// Checks rendered print placement, worker cancellation and prepared-input ownership.
class TstPrintOutput : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void cleanup();
    void applicationPrintPlacement_data();
    void applicationPrintPlacement();
    void repeatedSheetGeometry_data();
    void repeatedSheetGeometry();
    void previewMatchesPrintedSheet_data();
    void previewMatchesPrintedSheet();
    void printedRasterGeometry_data();
    void printedRasterGeometry();
    void unrenderablePageReportsFailure();
    void printDoesNotWaitForPageAccess();
    void selectedPagesReachOutput_data();
    void selectedPagesReachOutput();
    void printPreferencesPersistOnlyAfterPrint();
    void windowsPrintToFileUsesDriver();
    void windowsPrintToFileCanCancel();
    void driverOutputWaitsForCompletion();
    void driverOutputKeepsUnapprovedChanges_data();
    void driverOutputKeepsUnapprovedChanges();
    void driverOutputProtectsLinkedTab();
    void driverOutputStopsWaiting();
    void driverOutputTimesOut_data();
    void driverOutputTimesOut();
#ifdef Q_OS_WIN
    void driverOutputExcludesWriters();
    void driverOutputCleansUpAfterRelease();
    void driverOutputRecoversOnlyAbandonedJobs();
#endif
#ifdef Q_OS_LINUX
    void printerSwitchSavesOnlyWithPrint();
#endif
    void activeFormTextAndAnnotationEditsReachOutput();
    void laterBandFailureStartsNoSheet();
    void stopDuringPrinterStart_data();
    void stopDuringPrinterStart();
    void independentBandBoundaryCoverage();
    void printDestinationConflict_data();
    void printDestinationConflict();
    void pdfOutputKeepsUnapprovedChanges_data();
    void pdfOutputKeepsUnapprovedChanges();
    void declinedReplacementKeepsPrintChoices();
    void pdfReplacementWaitsForSourceTab_data();
    void pdfReplacementWaitsForSourceTab();
    void stoppedFileOutputKeepsDestination_data();
    void stoppedFileOutputKeepsDestination();
    void printEndFailureIsReported();
    void refusedPrintServerPasswordEndsTheJob();
    void openPasswordRequestShowsNoWaitNotice();
    void cancelledPasswordRequestIsNotAskedAgain();
    void printServerFailuresAfterTheJob_data();
    void printServerFailuresAfterTheJob();
    void unencryptedPasswordRequestSaysSo();
    void measuredPreparationRunsInBackground();
    void stoppedMeasuredPreparationRemovesItsFiles();
    void editorCommitCanDeletePrintOwner();
    void queuedDeliverySurvivesOldOwnerDestruction_data();
    void queuedDeliverySurvivesOldOwnerDestruction();

private:
    QTemporaryDir files_;
    QString sourcePath_;
    QString largePath_;
    QString hugePath_;
};

void TstPrintOutput::initTestCase()
{
    QVERIFY(files_.isValid());
    ConfigPaths::setOverrideDir(files_.filePath("profile"));
    QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    sourcePath_ = files_.filePath("source.pdf");
    QPdfWriter writer(sourcePath_);
    writer.setResolution(72);
    writer.setPageSize(QPageSize(QSizeF(100, 160), QPageSize::Point));
    writer.setPageMargins(QMarginsF());
    QPainter painter(&writer);
    QVERIFY(painter.isActive());
    painter.fillRect(QRectF(0, 0, 100, 160), QColor(220, 20, 20));
    painter.fillRect(QRectF(10, 10, 20, 20), QColor(200, 200, 200));
    painter.setPen(QPen(Qt::black, 0.1));
    painter.drawLine(QLineF(12, 20.5, 28, 20.5));
    QVERIFY(painter.end());

    // A page larger than A4 with a 40 pt black square at its centre.
    largePath_ = files_.filePath("large.pdf");
    QPdfWriter large(largePath_);
    large.setResolution(72);
    large.setPageSize(QPageSize(QSizeF(1000, 1400), QPageSize::Point));
    large.setPageMargins(QMarginsF());
    QPainter marker(&large);
    QVERIFY(marker.isActive());
    marker.fillRect(QRectF(480, 680, 40, 40), Qt::black);
    QVERIFY(marker.end());

    // A 2.88 million point square page (UserUnit 200), whose raster even at 72 dpi is
    // beyond the 2^20 pixels MuPDF draws correctly.
    hugePath_ = files_.filePath("huge.pdf");
    QVERIFY(writePagePdf(hugePath_, "/MediaBox [0 0 14400 14400] /UserUnit 200",
                         "0.86 0.08 0.08 rg 0 0 14400 14400 re f 0 g 7100 7100 200 200 re f"));
}

void TstPrintOutput::cleanupTestCase()
{
    QVERIFY(mervin::appfiles::flush(10000));
    ConfigPaths::setOverrideDir({});
}

// Releases print stalls and settles background closes between output cases.
void TstPrintOutput::cleanup()
{
    job::testing::release();
    job::testing::failWhen({});
    printing::testing::setHook({});
    TabPage::setSlowDelayForTesting(TabPage::kSlowMs);
    QVERIFY(background::settle(10000));
    QCoreApplication::processEvents();
    QVERIFY(Document::waitForCloses(10000));
    QVERIFY(appfiles::flush(10000));
}

void TstPrintOutput::windowsPrintToFileUsesDriver()
{
    QWidget owner;
    const QString pdf = files_.filePath("driver.pdf");
    QStringList suggestions;
    QTimer driver;
    connect(&driver, &QTimer::timeout, &owner, [&] {
        auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget());
        if (!picker)
            return;
        auto *name = picker->findChild<QLineEdit *>("fileNameEdit");
        if (!name || picker->parentWidget() != &owner || suggestions.size() >= 2) {
            picker->reject();
            return;
        }
        suggestions.append(QFileInfo(picker->selectedFiles().value(0)).fileName());
        name->setText(QDir::toNativeSeparators(suggestions.size() == 1 ? pdf : pdf + ".prn"));
        QMetaObject::invokeMethod(picker, "accept", Qt::DirectConnection);
    });
    driver.start(10);
    const auto selected = printing::systemPrintOutput(&owner, QPrinter::NativeFormat,
                                                       "FILE:", "report");
    QVERIFY(selected);
    QCOMPARE(selected->path, pdf + ".prn");
    QCOMPARE(suggestions, (QStringList{"report.prn", "driver.pdf.prn"}));
    QVERIFY(!selected->pdf);
    QCOMPARE(QFileInfo(selected->stageName()).suffix(), QStringLiteral("prn"));
    const auto queue = printing::systemPrintOutput(&owner, QPrinter::NativeFormat, {}, "report");
    QVERIFY(queue);
    QVERIFY(!queue->pdf);
    QVERIFY(queue->path.isEmpty());
    const auto file = printing::systemPrintOutput(&owner, QPrinter::PdfFormat, pdf, "report");
    QVERIFY(file);
    QVERIFY(file->pdf);
    QCOMPARE(file->path, pdf);
    QCOMPARE(QFileInfo(file->stageName()).suffix(), QStringLiteral("pdf"));
}

void TstPrintOutput::windowsPrintToFileCanCancel()
{
    QWidget owner;
    bool cancelled = false;
    QTimer driver;
    connect(&driver, &QTimer::timeout, &owner, [&] {
        if (auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget())) {
            picker->reject();
            cancelled = true;
        }
    });
    driver.start(10);
    const auto selected = printing::systemPrintOutput(&owner, QPrinter::NativeFormat,
                                                       "FILE:", "report");
    QVERIFY(cancelled);
    QVERIFY(!selected);
}

void TstPrintOutput::driverOutputWaitsForCompletion()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString destination = files.filePath("report.prn");
    QString path;
    {
        printing::DriverOutput output(files.path());
        path = output.path();
        QVERIFY(!path.isEmpty());
        int waits = 0;
        QString error;
        const auto approved = DestinationConsent::read(destination);
        QVERIFY(approved);
        const auto result = output.publish(destination, *approved, &error, [&] {
            ++waits;
            QFile spool(path);
            if (waits == 1) {
                QVERIFY(spool.open(QIODevice::NewOnly | QIODevice::WriteOnly));
            } else if (waits == 2 || waits == 3) {
                QVERIFY(spool.open(QIODevice::Append));
                const QByteArray chunk = waits == 2 ? "first page" : " and last page";
                QCOMPARE(spool.write(chunk), chunk.size());
            }
        });
        QCOMPARE(result, printing::DriverOutput::Result::Published);
        QCOMPARE(bytes(destination), QByteArray("first page and last page"));
    }
    QVERIFY(!QFileInfo::exists(QFileInfo(path).absolutePath()));
}

void TstPrintOutput::driverOutputKeepsUnapprovedChanges_data()
{
    QTest::addColumn<bool>("existing");
    QTest::addColumn<QString>("change");
    QTest::newRow("created while printing") << false << QStringLiteral("printing");
    QTest::newRow("replaced while waiting for spool") << true << QStringLiteral("waiting");
    QTest::newRow("created during copy") << false << QStringLiteral("copying");
#ifndef Q_OS_WIN
    QTest::newRow("replaced during final read") << true << QStringLiteral("replacing");
#endif
    QTest::newRow("edited during final read") << true << QStringLiteral("editing");
    QTest::newRow("approved overwrite") << true << QString();
}

void TstPrintOutput::driverOutputKeepsUnapprovedChanges()
{
    QFETCH(bool, existing);
    QFETCH(QString, change);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QFile destination(files.filePath("report.prn"));
    const bool duringRead = change == "replacing" || change == "editing";
    const QByteArray tail(duringRead ? 1024 * 1024 : 0, 'x');
    if (existing) {
        QVERIFY(destination.open(QIODevice::WriteOnly));
        QCOMPARE(destination.write("original"), 8);
        QCOMPARE(destination.write(tail), tail.size());
        destination.close();
    }
    const auto approved = DestinationConsent::read(destination.fileName());
    QVERIFY(approved);
    QCOMPARE(approved->exists, existing);
    job::State state;
    job::Scope scope(state);
    QVERIFY(job::reserveDestinations({approved->key}));
    printing::DriverOutput output(files.path());
    QVERIFY(!output.path().isEmpty());
    QFile spool(output.path());
    QVERIFY(spool.open(QIODevice::WriteOnly));
    QCOMPARE(spool.write("printed"), 7);
    spool.close();

    bool changed = false;
    const auto replace = [&] {
        if (change == "editing") {
            QVERIFY(destination.open(QIODevice::ReadWrite));
            QCOMPARE(destination.write("new data"), 8);
            QVERIFY(destination.flush());
            QVERIFY(destination.setFileTime(QDateTime::fromSecsSinceEpoch(1700000000),
                                            QFileDevice::FileModificationTime));
        } else {
            if (existing)
                QVERIFY(destination.remove());
            QVERIFY(destination.open(QIODevice::WriteOnly | QIODevice::NewOnly));
            QCOMPARE(destination.write("new data"), 8);
            QCOMPARE(destination.write(tail), tail.size());
        }
        destination.close();
        changed = true;
    };
    if (change == "printing")
        replace();
    quint64 beforeFinalRead = 0;
    if (change == "copying" || duringRead) {
        job::testing::failWhen([&](job::Step step, const QString &path) {
            const auto ticks = state.snapshot().ticks;
            if (!changed && step == job::Step::Writing && path == files.path() && ticks > 0) {
                if (change == "copying")
                    replace();
                else
                    beforeFinalRead = ticks;
            }
            if (!changed && step == job::Step::Reading && path == destination.fileName()
                && beforeFinalRead && ticks > beforeFinalRead)
                replace();
            return false;
        });
    }
    const auto unhook = qScopeGuard([] { job::testing::failWhen({}); });
    QString error;
    const auto result = output.publish(destination.fileName(), *approved, &error, [&] {
        if (!changed && change == "waiting")
            replace();
    });
    if (change.isEmpty()) {
        QCOMPARE(result, printing::DriverOutput::Result::Published);
        QCOMPARE(bytes(destination.fileName()), QByteArray("printed"));
    } else {
        QVERIFY(changed);
        QCOMPARE(bytes(destination.fileName()), QByteArray("new data") + tail);
        QCOMPARE(result, printing::DriverOutput::Result::Changed);
    }
}

void TstPrintOutput::driverOutputProtectsLinkedTab()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString destination = files.filePath("report.prn");
    const QString pdf = files.filePath("open.pdf");
    QVERIFY(QFile::copy(sourcePath_, pdf));
    job::OpenPath tab(fileKey(QFileInfo(pdf)));
    QVERIFY(tab.admitted());
    job::State state;
    job::Scope scope(state);
    const auto approved = DestinationConsent::read(destination);
    QVERIFY(approved && !approved->exists);
    QVERIFY(job::reserveDestinations({approved->key}));
    printing::DriverOutput output(files.path());
    QVERIFY(!output.path().isEmpty());
    QFile spool(output.path());
    QVERIFY(spool.open(QIODevice::WriteOnly));
    QCOMPARE(spool.write("printed"), 7);
    spool.close();
#ifdef Q_OS_WIN
    const auto link = QDir::toNativeSeparators(destination).toStdWString();
    const auto target = QDir::toNativeSeparators(pdf).toStdWString();
    if (!CreateSymbolicLinkW(link.c_str(), target.c_str(),
                             SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE)) {
        if (GetLastError() == ERROR_PRIVILEGE_NOT_HELD)
            QSKIP("File symlink fixture needs Developer Mode or symbolic-link privilege.");
        QFAIL(qPrintable(QString::number(GetLastError())));
    }
#else
    QVERIFY(QFile::link(pdf, destination));
#endif
    QString error;
    const auto result = output.publish(destination, *approved, &error, [] {});
    QCOMPARE(bytes(pdf), bytes(sourcePath_));
    QVERIFY(QFileInfo(destination).isSymbolicLink());
    QCOMPARE(result, printing::DriverOutput::Result::Changed);
}

void TstPrintOutput::driverOutputStopsWaiting()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QFile destination(files.filePath("report.prn"));
    QVERIFY(destination.open(QIODevice::WriteOnly));
    QCOMPARE(destination.write("original"), 8);
    destination.close();
    job::State state;
    job::Scope scope(state);
    printing::DriverOutput output(files.path());
    QVERIFY(!output.path().isEmpty());
    int waits = 0;
    QString error;
    const auto approved = DestinationConsent::read(destination.fileName());
    QVERIFY(approved);
    const auto result = output.publish(destination.fileName(), *approved, &error, [&] {
        ++waits;
        state.stop();
    });
    QCOMPARE(result, printing::DriverOutput::Result::Incomplete);
    QCOMPARE(waits, 1);
    QCOMPARE(bytes(destination.fileName()), QByteArray("original"));
}

void TstPrintOutput::driverOutputTimesOut_data()
{
    QTest::addColumn<bool>("empty");
    QTest::newRow("missing") << false;
    QTest::newRow("empty") << true;
}

void TstPrintOutput::driverOutputTimesOut()
{
    QFETCH(bool, empty);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QFile destination(files.filePath("report.prn"));
    QVERIFY(destination.open(QIODevice::WriteOnly));
    QCOMPARE(destination.write("original"), 8);
    destination.close();
    printing::DriverOutput output(files.path());
    QVERIFY(!output.path().isEmpty());
    if (empty) {
        QFile spool(output.path());
        QVERIFY(spool.open(QIODevice::WriteOnly));
    }
    int waits = 0;
    QString error;
    const auto approved = DestinationConsent::read(destination.fileName());
    QVERIFY(approved);
    const auto result = output.publish(destination.fileName(), *approved, &error, [&] { ++waits; });
    QCOMPARE(result, printing::DriverOutput::Result::Incomplete);
    QVERIFY(waits > 1);
    QCOMPARE(bytes(destination.fileName()), QByteArray("original"));
}

#ifdef Q_OS_WIN
void TstPrintOutput::driverOutputExcludesWriters()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    printing::DriverOutput output(files.path());
    const QString path = output.path();
    QVERIFY(!path.isEmpty());
    const auto openWriter = [&] {
        return CreateFileW(reinterpret_cast<LPCWSTR>(path.utf16()), FILE_APPEND_DATA,
                           FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    };
    HANDLE writer = openWriter();
    QVERIFY(writer != INVALID_HANDLE_VALUE);
    const auto close = qScopeGuard([&] {
        if (writer != INVALID_HANDLE_VALUE)
            CloseHandle(writer);
    });
    DWORD written = 0;
    QVERIFY(WriteFile(writer, "first", 5, &written, nullptr));
    QCOMPARE(written, 5u);
    const QString destination = files.filePath("report.prn");
    bool excluded = false;
    job::testing::failWhen([&](job::Step step, const QString &file) {
        if (step == job::Step::Commit && file == destination) {
            const HANDLE other = openWriter();
            excluded = other == INVALID_HANDLE_VALUE && GetLastError() == ERROR_SHARING_VIOLATION;
            if (other != INVALID_HANDLE_VALUE)
                CloseHandle(other);
        }
        return false;
    });
    const auto unhook = qScopeGuard([] { job::testing::failWhen({}); });
    int waits = 0;
    QString error;
    const auto approved = DestinationConsent::read(destination);
    QVERIFY(approved);
    const auto result = output.publish(destination, *approved, &error, [&] {
        if (++waits == 12) {
            QVERIFY(WriteFile(writer, "last", 4, &written, nullptr));
            QCOMPARE(written, 4u);
            QVERIFY(CloseHandle(writer));
            writer = INVALID_HANDLE_VALUE;
        }
    });
    QCOMPARE(result, printing::DriverOutput::Result::Published);
    QCOMPARE(bytes(destination), QByteArray("firstlast"));
    QVERIFY(excluded);
}

void TstPrintOutput::driverOutputCleansUpAfterRelease()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QFile spool;
    {
        job::State state;
        job::Scope scope(state);
        printing::DriverOutput output(files.path());
        QVERIFY(!output.path().isEmpty());
        spool.setFileName(output.path());
        QVERIFY(spool.open(QIODevice::WriteOnly));
        QCOMPARE(spool.write("private"), 7);
        QVERIFY(spool.flush());
        QString error;
        const QString destination = files.filePath("report.prn");
        const auto approved = DestinationConsent::read(destination);
        QVERIFY(approved);
        QCOMPARE(output.publish(destination, *approved, &error, [&] { state.stop(); }),
                 printing::DriverOutput::Result::Incomplete);
        QVERIFY(state.stopped());
        QVERIFY(!QFileInfo::exists(destination));
    }
    QVERIFY(QFileInfo::exists(spool.fileName()));
    spool.close();
    QVERIFY(background::settleUnawaited(10000));
    QVERIFY(!QFileInfo::exists(QFileInfo(spool.fileName()).absolutePath()));
}

void TstPrintOutput::driverOutputRecoversOnlyAbandonedJobs()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QDir unmarked(files.filePath("MervinPDF-print-0123456789abcdef0123456789abcdef"));
    QVERIFY(QDir().mkdir(unmarked.path()));
    QFile keep(unmarked.filePath("printed.prn"));
    QVERIFY(keep.open(QIODevice::WriteOnly));
    QCOMPARE(keep.write("keep"), 4);
    keep.close();
    const QString other = files.filePath("unrelated.prn");
    QString path;
    {
        printing::DriverOutput output(files.path());
        path = output.path();
        QVERIFY(!path.isEmpty());
        QFile spool(path);
        QVERIFY(spool.open(QIODevice::WriteOnly));
        QCOMPARE(spool.write("private"), 7);
        spool.close();
        printing::DriverOutput::recover(files.path());
        QCOMPARE(bytes(path), QByteArray("private"));
        QVERIFY(CreateHardLinkW(reinterpret_cast<LPCWSTR>(QDir::toNativeSeparators(other).utf16()),
                                reinterpret_cast<LPCWSTR>(path.utf16()), nullptr));
    }
    printing::DriverOutput::recover(files.path());
    QCOMPARE(bytes(path), QByteArray("private"));
    QCOMPARE(bytes(other), QByteArray("private"));
    const QDir root(files.path());
    const auto markers = root.entryList({QStringLiteral("*.job")}, QDir::Files);
    QCOMPARE(markers.size(), 1);
    const auto user = ipc::currentUser();
    QVERIFY(!user.isEmpty());
    const QString folder = QFileInfo(path).absolutePath();
    const QString marker = root.filePath(markers.first());
    for (const QString &item : {folder, marker}) {
        const auto native = QDir::toNativeSeparators(item).toStdWString();
        PSECURITY_DESCRIPTOR descriptor = nullptr;
        PSID owner = nullptr;
        PACL acl = nullptr;
        QCOMPARE(GetNamedSecurityInfoW(native.c_str(), SE_FILE_OBJECT,
                                       OWNER_SECURITY_INFORMATION | DACL_SECURITY_INFORMATION,
                                       &owner, nullptr, &acl, nullptr, &descriptor), DWORD(ERROR_SUCCESS));
        const auto freeDescriptor = qScopeGuard([&] { LocalFree(descriptor); });
        QVERIFY(owner && EqualSid(owner, const_cast<char *>(user.constData())));
        SECURITY_DESCRIPTOR_CONTROL control = 0;
        DWORD revision = 0;
        QVERIFY(GetSecurityDescriptorControl(descriptor, &control, &revision));
        QVERIFY(control & SE_DACL_PROTECTED);
        QVERIFY(acl);
        bool userAccess = false;
        bool systemAccess = false;
        for (DWORD i = 0; i < acl->AceCount; ++i) {
            void *raw = nullptr;
            QVERIFY(GetAce(acl, i, &raw));
            auto *ace = static_cast<ACCESS_ALLOWED_ACE *>(raw);
            QCOMPARE(ace->Header.AceType, BYTE(ACCESS_ALLOWED_ACE_TYPE));
            PSID sid = &ace->SidStart;
            if (EqualSid(sid, const_cast<char *>(user.constData())))
                userAccess = true;
            else if (IsWellKnownSid(sid, WinLocalSystemSid))
                systemAccess = true;
            else
                QFAIL("Unexpected access to private print job");
        }
        QVERIFY(userAccess && systemAccess);
    }
    QVERIFY(QFile::remove(other));
    printing::DriverOutput::recover(files.path());
    QVERIFY(!QFileInfo::exists(QFileInfo(path).absolutePath()));
    QVERIFY(!QFileInfo::exists(marker));
    QCOMPARE(bytes(keep.fileName()), QByteArray("keep"));
}
#endif

// Accepted choices survive restart per document, while Cancel preserves the last Print.
void TstPrintOutput::printPreferencesPersistOnlyAfterPrint()
{
    const QString previousProfile = ConfigPaths::overrideDir();
    ConfigPaths::setOverrideDir(files_.filePath("print-preferences-profile"));
    const auto restoreProfile = qScopeGuard([&] {
        appfiles::flush(10000);
        ConfigPaths::setOverrideDir(previousProfile);
    });
    Settings settings;
    settings.autoUpdate = false;
    settings.closeToTray = false;
    QVERIFY(settings.save());
    const QString recentPath = QDir(ConfigPaths::configDir()).filePath("recent.json");
    const QString secondPath = files_.filePath("second-print-source.pdf");
    QVERIFY(QFile::copy(sourcePath_, secondPath));

    // Read the actual profile file rather than relying only on the manager's cache.
    const auto storedChoices = [&](const QString &path) {
        const QJsonArray entries = QJsonDocument::fromJson(bytes(recentPath)).array();
        for (const QJsonValue &entry : entries) {
            const QJsonObject object = entry.toObject();
            if (normalizePathKey(object.value("p").toString()) == normalizePathKey(path))
                return object.value("print").toObject();
        }
        return QJsonObject();
    };
    printing::Preferences firstAccepted;
    printing::Preferences secondAccepted;
    {
        WindowManager manager;
        MainWindow *first = manager.createWindow();
        QVERIFY(testing::openAndWait(*first, sourcePath_));
        QVERIFY(!manager.printPreferences(sourcePath_));
        printing::Preferences defaults;
        QVERIFY(inspectPrintAndCancel(*first, [&](PrintDialog &dialog) {
            defaults = dialog.preferences();
            auto *scale = dialog.findChild<QComboBox *>("printScale");
            auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
            QVERIFY(scale && percent);
            scale->setCurrentIndex(scale->findData(static_cast<int>(printing::ScaleMode::Custom)));
            percent->setValue(77);
            QVERIFY(selectRepeatLayout(dialog, 5, 3, printing::PageOrientation::Landscape));
        }));
        QVERIFY(!manager.printPreferences(sourcePath_));
        QVERIFY(appfiles::flush(10000));
        QVERIFY(storedChoices(sourcePath_).isEmpty());
        QVERIFY(inspectPrintAndCancel(*first, [&](PrintDialog &dialog) {
            QCOMPARE(dialog.preferences().toJson(), defaults.toJson());
        }));

        const QString firstOutput = files_.filePath("first-preferences-output.pdf");
        {
            PrintInteraction dialogs(*first, firstOutput,
                [&](PrintDialog &dialog) { firstAccepted = dialog.preferences(); },
                [&](PrintDialog &dialog) {
                    auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
                    auto *landscape = dialog.findChild<QRadioButton *>("printLandscape");
                    auto *customPages = dialog.findChild<QRadioButton *>("printCustomPages");
                    auto *pages = dialog.findChild<QLineEdit *>("printPages");
                    auto *copies = dialog.findChild<QSpinBox *>("printCopies");
                    auto *scale = dialog.findChild<QComboBox *>("printScale");
                    auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
                    auto *align = dialog.findChild<QComboBox *>("printAlignment");
                    auto *colour = dialog.findChild<QComboBox *>("printColour");
                    auto *quality = dialog.findChild<QComboBox *>("printQuality");
                    QVERIFY(paper && landscape && customPages && pages && copies && scale
                            && percent && align && colour && quality);
                    const int a5 = paper->findData(QVariant::fromValue(QPageSize(QPageSize::A5)));
                    QVERIFY(a5 >= 0);
                    paper->setCurrentIndex(a5);
                    landscape->setChecked(true);
                    pages->setText(QStringLiteral("1"));
                    customPages->setChecked(true);
                    copies->setValue(2);
                    scale->setCurrentIndex(scale->findData(static_cast<int>(printing::ScaleMode::Custom)));
                    percent->setValue(75);
                    align->setCurrentIndex(align->findData(static_cast<int>(printing::Alignment::TopLeft)));
                    colour->setCurrentIndex(colour->findData(static_cast<int>(printing::ColourMode::Grayscale)));
                    quality->setCurrentIndex(quality->findData(150));
                    QVERIFY(selectRepeatLayout(dialog, 2, 4, printing::PageOrientation::Portrait));
                });
            QVERIFY(QMetaObject::invokeMethod(first, "printDocument"));
            auto *tab = first->findChild<TabPage *>();
            QVERIFY(tab);
            QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
            QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
            QVERIFY(dialogs.saved);
        }
        QVERIFY(QFileInfo::exists(firstOutput));
        auto printed = manager.engine()->openDocument(firstOutput);
        QVERIFY(printed && printed->pageCount() > 0);
        QVERIFY(firstAccepted.printToFile);
        QCOMPARE(firstAccepted.settings.scalePercent, 75);
        QCOMPARE(firstAccepted.settings.scaleMode, printing::ScaleMode::Custom);
        QCOMPARE(firstAccepted.settings.layoutMode, printing::PageLayoutMode::Repeat);
        QCOMPARE(firstAccepted.settings.rows, 2);
        QCOMPARE(firstAccepted.settings.columns, 4);
        QCOMPARE(firstAccepted.settings.pageOrientation, printing::PageOrientation::Portrait);
        QCOMPARE(firstAccepted.pageSelection, printing::PageSelection::Custom);
        QCOMPARE(firstAccepted.copies, 2);
        QVERIFY(manager.printPreferences(sourcePath_) == firstAccepted);
        QVERIFY(appfiles::flush(10000));
        QCOMPARE(storedChoices(sourcePath_), firstAccepted.toJson());
        QVERIFY(!bytes(recentPath).contains(firstOutput.toUtf8()));

        QVERIFY(inspectPrintAndCancel(*first, [&](PrintDialog &dialog) {
            QCOMPARE(dialog.preferences().toJson(), firstAccepted.toJson());
            auto *percent = dialog.findChild<QSpinBox *>("printScalePercent");
            QVERIFY(percent);
            percent->setValue(125);
            QVERIFY(selectRepeatLayout(dialog, 6, 3, printing::PageOrientation::Landscape));
            auto *layout = dialog.findChild<QComboBox *>("printPageLayout");
            layout->setCurrentIndex(layout->findData(static_cast<int>(printing::PageLayoutMode::Single)));
        }));
        QVERIFY(manager.printPreferences(sourcePath_) == firstAccepted);
        QVERIFY(appfiles::flush(10000));
        QCOMPARE(storedChoices(sourcePath_), firstAccepted.toJson());

        MainWindow *second = manager.createWindow();
        QVERIFY(testing::openAndWait(*second, secondPath));
        QVERIFY(!manager.printPreferences(secondPath));
        QVERIFY(inspectPrintAndCancel(*second, [&](PrintDialog &dialog) {
            QCOMPARE(dialog.preferences().toJson(), defaults.toJson());
        }));
        const QString secondOutput = files_.filePath("second-preferences-output.pdf");
        {
            PrintInteraction dialogs(*second, secondOutput,
                [&](PrintDialog &dialog) { secondAccepted = dialog.preferences(); },
                [&](PrintDialog &dialog) {
                    auto *scale = dialog.findChild<QComboBox *>("printScale");
                    auto *quality = dialog.findChild<QComboBox *>("printQuality");
                    auto *currentPage = dialog.findChild<QRadioButton *>("printCurrentPage");
                    QVERIFY(scale && quality && currentPage);
                    scale->setCurrentIndex(scale->findData(static_cast<int>(printing::ScaleMode::ActualSize)));
                    quality->setCurrentIndex(quality->findData(150));
                    currentPage->setChecked(true);
                });
            QVERIFY(QMetaObject::invokeMethod(second, "printDocument"));
            auto *tab = second->findChild<TabPage *>();
            QVERIFY(tab);
            QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
            QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
            QVERIFY(dialogs.saved);
        }
        QVERIFY(QFileInfo::exists(secondOutput));
        QVERIFY(secondAccepted != firstAccepted);
        QVERIFY(appfiles::flush(10000));
        QCOMPARE(storedChoices(sourcePath_), firstAccepted.toJson());
        QCOMPARE(storedChoices(secondPath), secondAccepted.toJson());
    }
    QVERIFY(background::settle(10000));
    QVERIFY(Document::waitForCloses(10000));
    QVERIFY(appfiles::flush(10000));
    {
        WindowManager reloaded;
        QVERIFY(reloaded.printPreferences(sourcePath_) == firstAccepted);
        QVERIFY(reloaded.printPreferences(secondPath) == secondAccepted);
        for (const QString &path : {sourcePath_, secondPath}) {
            MainWindow *window = reloaded.createWindow();
            QVERIFY(testing::openAndWait(*window, path));
            QVERIFY(inspectPrintAndCancel(*window, [&](PrintDialog &dialog) {
                const auto &expected = path == sourcePath_ ? firstAccepted : secondAccepted;
                QCOMPARE(dialog.preferences().toJson(), expected.toJson());
            }));
        }
    }
}

#ifdef Q_OS_LINUX
// A printer search that removes the saved printer while Print is open switches the
// dialog, which is remembered only if the user then prints, as a choice by hand is.
// Only Linux searches for printers on another thread.
void TstPrintOutput::printerSwitchSavesOnlyWithPrint()
{
    const QString previousProfile = ConfigPaths::overrideDir();
    ConfigPaths::setOverrideDir(files_.filePath("printer-switch-profile"));
    const auto restoreProfile = qScopeGuard([&] {
        appfiles::flush(10000);
        ConfigPaths::setOverrideDir(previousProfile);
    });
    Settings settings;
    settings.autoUpdate = false;
    settings.closeToTray = false;
    QVERIFY(settings.save());

    struct Found
    {
        std::mutex mutex;
        QStringList names;
        qint64 now = 0;
    };
    auto found = std::make_shared<Found>();
    found->names = {"Office", "Home"};
    printing::PrinterSearch::Backend backend;
    // The QPrinters below are real, so Qt's print support is too.
    backend.loadSupport = printing::loadPrintSupport;
    backend.search = [found] {
        printing::PrinterList list;
        const std::lock_guard<std::mutex> lock(found->mutex);
        for (const QString &name : std::as_const(found->names))
            list.printers.append({name, QString(), QPrinterInfo()});
        return list;
    };
    backend.details = [](const QString &) { return QPrinterInfo(); };
    backend.printer = [](const printing::Printer *) {
        return std::make_unique<QPrinter>(QPrinter::HighResolution);
    };
    backend.usable = [](const QPrinter &, const QString &, const QPrinterInfo &) { return true; };
    backend.now = [found] { return found->now; };
    backend.run = background::startUnawaited;
    backend.refusingPasswords = [](const std::function<void()> &work) {
        work();
        return false;
    };
    // Runs a search as the interval would, with the given printers.
    const auto searchNow = [found](printing::PrinterSearch &search, const QStringList &names) {
        {
            const std::lock_guard<std::mutex> lock(found->mutex);
            found->names = names;
        }
        QVERIFY(QTest::qWaitFor([&search] { return !search.searching(); }, 10000));
        found->now += printing::PrinterSearch::kIntervalMs;
        search.checkDue();
        QVERIFY(QTest::qWaitFor([&search, names] {
            return !search.searching() && search.list()
                && search.list()->printers.size() == names.size();
        }, 10000));
    };

    {
        WindowManager manager;
        manager.searchPrinters(std::make_unique<printing::PrinterSearch>(backend));
        printing::PrinterSearch *search = manager.printerSearch();
        MainWindow *window = manager.createWindow();
        QVERIFY(testing::openAndWait(*window, sourcePath_));
        QTRY_VERIFY(search->list());
        const QString output = files_.filePath("printer-switch-output.pdf");
        {
            PrintInteraction dialogs(*window, output, {}, [](PrintDialog &dialog) {
                auto *printers = dialog.findChild<QComboBox *>("printPrinter");
                QVERIFY(printers);
                printers->setCurrentIndex(printers->findData(QStringLiteral("Office")));
            });
            QVERIFY(QMetaObject::invokeMethod(window, "printDocument"));
            auto *tab = window->findChild<TabPage *>();
            QVERIFY(tab);
            QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
            QVERIFY(QFileInfo::exists(output));
            QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
        }
        QCOMPARE(manager.printPreferences(sourcePath_)->printerName, QStringLiteral("Office"));

        QVERIFY(inspectPrintAndCancel(*window, [&](PrintDialog &dialog) {
            auto *printers = dialog.findChild<QComboBox *>("printPrinter");
            QVERIFY(printers);
            QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
            searchNow(*search, {"Home"});
            QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
        }));
        QCOMPARE(manager.printPreferences(sourcePath_)->printerName, QStringLiteral("Office"));

        searchNow(*search, {"Office", "Home"});
        {
            PrintInteraction dialogs(*window, output, {}, [&](PrintDialog &dialog) {
                auto *printers = dialog.findChild<QComboBox *>("printPrinter");
                QVERIFY(printers);
                QCOMPARE(printers->currentData().toString(), QStringLiteral("Office"));
                searchNow(*search, {"Home"});
                QCOMPARE(printers->currentData().toString(), QStringLiteral("Home"));
            });
            dialogs.replacementAnswer = QMessageBox::Yes;
            QVERIFY(QMetaObject::invokeMethod(window, "printDocument"));
            auto *tab = window->findChild<TabPage *>();
            QTRY_VERIFY_WITH_TIMEOUT(dialogs.askedToReplace && !tab->isBusy(), 10000);
            QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
            QVERIFY(dialogs.saved);
        }
        QCOMPARE(manager.printPreferences(sourcePath_)->printerName, QStringLiteral("Home"));
    }
    QTRY_COMPARE_WITH_TIMEOUT(background::running(), 0, 10000);
    QVERIFY(Document::waitForCloses(10000));
}
#endif

void TstPrintOutput::applicationPrintPlacement_data()
{
    QTest::addColumn<int>("alignment");
    QTest::addColumn<int>("scaleMode");
    QTest::addColumn<int>("percent");
    QTest::addColumn<int>("colour");
    QTest::newRow("actual centered") << 0 << 1 << 100 << 0;
    QTest::newRow("actual vertical") << 1 << 1 << 100 << 0;
    QTest::newRow("actual horizontal") << 2 << 1 << 100 << 0;
    QTest::newRow("actual top left") << 3 << 1 << 100 << 0;
    QTest::newRow("custom centered") << 0 << 2 << 150 << 0;
    QTest::newRow("custom top left") << 3 << 2 << 50 << 0;
    QTest::newRow("fit centered") << 0 << 0 << 100 << 0;
    QTest::newRow("grayscale") << 0 << 1 << 100 << 1;
    QTest::newRow("black and white") << 0 << 1 << 100 << 2;
}

// Checks asynchronous PDF output preserves placement and requested colour conversion.
void TstPrintOutput::applicationPrintPlacement()
{
    QFETCH(int, alignment);
    QFETCH(int, scaleMode);
    QFETCH(int, percent);
    QFETCH(int, colour);
    const QString output = files_.filePath(QString::fromLatin1(QTest::currentDataTag()) + ".pdf");
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));

    const QRectF printable = applicationPrintable();
    QVERIFY(!printable.isEmpty());
    if (QPrinterInfo::availablePrinters().isEmpty()) {
        QVERIFY(printable.left() > 0);
        QVERIFY(printable.top() > 0);
    }

    PlacementInteraction dialogs(window, output, {alignment, scaleMode, percent, colour, 72});
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
    dialogs.stop();
    QVERIFY2(dialogs.errors.isEmpty(), qPrintable(dialogs.errors.join('\n')));
    QVERIFY(dialogs.configured);
    QVERIFY(dialogs.saved);
    QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(output), 10000);
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    QCOMPARE(printed->pageCount(), 1);
    const QImage image = engine.renderPageImage(printed.get(), 0, 1.0, 0);
    QVERIFY(!image.isNull());

    QRect actual;
    for (int y = 0; y < image.height(); ++y) {
        for (int x = 0; x < image.width(); ++x) {
            const QColor pixel = image.pixelColor(x, y);
            if (pixel.red() < 240 || pixel.green() < 240 || pixel.blue() < 240)
                actual |= QRect(x, y, 1, 1);
        }
    }
    QVERIFY(!actual.isEmpty());
    double factor = scaleMode == 2 ? percent / 100.0 : 1.0;
    if (scaleMode == 0)
        factor = std::min(printable.width() / 100, printable.height() / 160);
    const QSizeF expectedSize(100 * factor, 160 * factor);
    double left = printable.left();
    double top = printable.top();
    if (alignment == 0 || alignment == 2)
        left += (printable.width() - expectedSize.width()) / 2;
    if (alignment == 0 || alignment == 1)
        top += (printable.height() - expectedSize.height()) / 2;
    const QRectF expected(QPointF(left, top), expectedSize);
    QVERIFY2(std::abs(actual.left() - expected.left()) <= 2,
             qPrintable(QString("Printed x %1, expected %2").arg(actual.left()).arg(expected.left())));
    QVERIFY2(std::abs(actual.top() - expected.top()) <= 2,
             qPrintable(QString("Printed y %1, expected %2").arg(actual.top()).arg(expected.top())));
    QVERIFY(std::abs(actual.width() - expected.width()) <= 2);
    QVERIFY(std::abs(actual.height() - expected.height()) <= 2);
    {
        // Qt's PDF engine embeds an image at its own pixel size, and this 72 dpi
        // probe renders one pixel per printed point, whatever the page's scale.
        QPDF pdf;
        pdf.processFile(output.toUtf8().constData());
        auto images = QPDFPageDocumentHelper(pdf).getAllPages().front().getImages();
        QCOMPARE(images.size(), size_t(1));
        auto dict = images.begin()->second.getDict();
        const long long width = dict.getKey("/Width").getIntValue();
        const long long height = dict.getKey("/Height").getIntValue();
        QVERIFY2(std::abs(width - expectedSize.width()) <= 2
                     && std::abs(height - expectedSize.height()) <= 2,
                 qPrintable(QString("Embedded %1 x %2, printed %3 x %4 pt").arg(width)
                                .arg(height).arg(expectedSize.width())
                                .arg(expectedSize.height())));
    }
    const QColor ink = image.pixelColor(actual.center());
    if (colour == 0) {
        QVERIFY(ink.red() > 180 && ink.green() < 80 && ink.blue() < 80);
    } else if (colour == 1) {
        QCOMPARE(ink.red(), ink.green());
        QCOMPARE(ink.green(), ink.blue());
        QVERIFY(ink.red() > 20 && ink.red() < 220);
    } else {
        QCOMPARE(ink, QColor(Qt::black));
        // Check the actual PDF image samples, avoiding viewer interpolation at
        // the page edges. GrayScale alone would retain the source's 200-gray patch.
        QPDF pdf;
        pdf.processFile(output.toUtf8().constData());
        auto page = QPDFPageDocumentHelper(pdf).getAllPages().front();
        auto images = page.getImages();
        QVERIFY(!images.empty());
        bool black = false;
        bool white = false;
        for (auto &[name, stream] : images) {
            const int bits = stream.getDict().getKey("/BitsPerComponent").getIntValue();
            QVERIFY(bits == 1 || bits == 8);
            const auto data = stream.getStreamData(qpdf_dl_all);
            for (size_t i = 0; i < data->getSize(); ++i) {
                const unsigned char sample = data->getBuffer()[i];
                if (bits == 8)
                    QVERIFY(sample == 0 || sample == 255);
                black |= sample != 255;
                white |= sample != 0;
            }
        }
        QVERIFY(black);
        QVERIFY(white);
        // The 0.1 pt hairline across the light patch, 20 pt below the page top, prints
        // black. Antialiased, its light gray would fall above the threshold and vanish.
        QCOMPARE(images.size(), size_t(1));
        QPDFObjectHandle stream = images.begin()->second;
        QCOMPARE(stream.getDict().getKey("/BitsPerComponent").getIntValue(), 8);
        const long long width = stream.getDict().getKey("/Width").getIntValue();
        const auto data = stream.getStreamData(qpdf_dl_all);
        bool hairline = false;
        for (long long row = 18; row <= 22 && !hairline; ++row) {
            bool line = true;
            for (long long x = 14; x <= 26; ++x)
                line &= data->getBuffer()[row * width + x] == 0;
            hairline |= line;
        }
        QVERIFY(hairline);
    }
}

void TstPrintOutput::repeatedSheetGeometry_data()
{
    QTest::addColumn<int>("rows");
    QTest::addColumn<int>("columns");
    QTest::addColumn<int>("scaleMode");
    QTest::addColumn<int>("percent");
    QTest::addColumn<printing::PageOrientation>("pageOrientation");
    QTest::addColumn<bool>("landscapePaper");
    QTest::addColumn<int>("viewerRotation");
    QTest::addColumn<int>("expectedRotation");
    QTest::newRow("initial 2 by 4") << 2 << 4 << 0 << 100
        << printing::PageOrientation::AsShown << false << 0 << 0;
    QTest::newRow("landscape pages on portrait paper") << 2 << 4 << 0 << 100
        << printing::PageOrientation::Landscape << false << 0 << 90;
    QTest::newRow("portrait pages on landscape paper") << 3 << 2 << 0 << 100
        << printing::PageOrientation::Portrait << true << 90 << 180;
    QTest::newRow("custom scale clips each cell") << 2 << 3 << 2 << 300
        << printing::PageOrientation::Landscape << true << 0 << 90;
    QTest::newRow("actual size clips maximum grid") << 8 << 8 << 1 << 100
        << printing::PageOrientation::AsShown << false << 0 << 0;
}

// Reopens real PDF output and checks every cell's independently known quadrant
// colours, placement, clipping and orientation, plus the same locations in preview.
void TstPrintOutput::repeatedSheetGeometry()
{
    QFETCH(int, rows);
    QFETCH(int, columns);
    QFETCH(int, scaleMode);
    QFETCH(int, percent);
    QFETCH(printing::PageOrientation, pageOrientation);
    QFETCH(bool, landscapePaper);
    QFETCH(int, viewerRotation);
    QFETCH(int, expectedRotation);
    QTemporaryDir files;
    const QString source = files.filePath("quadrants.pdf");
    const QString output = files.filePath("repeated.pdf");
    const QList<QColor> colours{QColor(220, 20, 20), QColor(20, 170, 20),
                                QColor(20, 20, 220), QColor(220, 170, 20)};
    {
        QPdfWriter writer(source);
        writer.setResolution(72);
        writer.setPageSize(QPageSize(QSizeF(100, 160), QPageSize::Point));
        writer.setPageMargins({});
        QPainter painter(&writer);
        QVERIFY(painter.isActive());
        for (int quadrant = 0; quadrant < 4; ++quadrant)
            painter.fillRect(QRect((quadrant % 2) * 50, (quadrant / 2) * 80, 50, 80),
                             colours.at(quadrant));
        QVERIFY(painter.end());
    }
    std::atomic<int> renderBands{0};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::RenderBand)
            ++renderBands;
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(testing::openAndWait(window, source));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    tab->viewer()->setRotation(viewerRotation);
    QImage previewImage;
    double previewScale = 0;
    PrintInteraction dialogs(window, output, [&](PrintDialog &dialog) {
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        previewImage = preview->grab().toImage();
        previewScale = preview->scale();
    }, [&](PrintDialog &dialog) {
        dialog.findChild<PrintPreviewWidget *>()->clear({});
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A4))));
        dialog.findChild<QRadioButton *>(landscapePaper ? "printLandscape" : "printPortrait")
            ->setChecked(true);
        dialog.findChild<QComboBox *>("printScale")->setCurrentIndex(scaleMode);
        dialog.findChild<QSpinBox *>("printScalePercent")->setValue(percent);
        QVERIFY(selectRepeatLayout(dialog, rows, columns, pageOrientation));
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && QFileInfo::exists(output), 10000);
    QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
    QCOMPARE(renderBands.load(), 1);
    QVERIFY(!previewImage.isNull());
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    QCOMPARE(printed->pageCount(), 1);
    const QImage sheet = printed->renderPage(0, 1, 0);
    QVERIFY(!sheet.isNull());
    const QSizeF paper = printed->pageSize(0);
    QCOMPARE(paper.width() > paper.height(), landscapePaper);
    const QRectF printable = applicationPrintable(landscapePaper ? QPageLayout::Landscape
                                                                : QPageLayout::Portrait);
    const QSizeF cellSize(printable.width() / columns, printable.height() / rows);
    const QSizeF pageSize = expectedRotation % 180 ? QSizeF(160, 100) : QSizeF(100, 160);
    const double factor = scaleMode == 0
        ? std::min(cellSize.width() / pageSize.width(), cellSize.height() / pageSize.height())
        : scaleMode == 2 ? percent / 100.0 : 1.0;
    QVERIFY(qAbs(previewScale - factor) < 1e-9);
    const double previewPadding = 20 * previewImage.devicePixelRatio();
    const double screenScale = std::min((previewImage.width() - 2 * previewPadding) / paper.width(),
                                        (previewImage.height() - 2 * previewPadding) / paper.height());
    const QPointF screenOrigin((previewImage.width() - paper.width() * screenScale) / 2,
                                (previewImage.height() - paper.height() * screenScale) / 2);
    QPDF pdf;
    pdf.processFile(output.toUtf8().constData());
    auto pdfPage = QPDFPageDocumentHelper(pdf).getAllPages().front();
    ImagePlacements placements(paper.height());
    pdfPage.parseContents(&placements);
    QCOMPARE(placements.rects.size(), rows * columns);
    QCOMPARE(pdfPage.getImages().size(), size_t(1));
    const auto matches = [](const QColor &actual, const QColor &expected) {
        return qAbs(actual.red() - expected.red()) < 15
            && qAbs(actual.green() - expected.green()) < 15
            && qAbs(actual.blue() - expected.blue()) < 15;
    };
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            const QRectF cell(printable.topLeft()
                                  + QPointF(column * cellSize.width(), row * cellSize.height()),
                              cellSize);
            const QSizeF size = pageSize * factor;
            const QRectF destination(cell.center() - QPointF(size.width(), size.height()) / 2, size);
            const QRectF visible = destination & cell;
            const QRectF placed = placements.rects.at(row * columns + column);
            QVERIFY(qAbs(placed.left() - visible.left()) < 1.1);
            QVERIFY(qAbs(placed.top() - visible.top()) < 1.1);
            QVERIFY(qAbs(placed.right() - visible.right()) < 1.1);
            QVERIFY(qAbs(placed.bottom() - visible.bottom()) < 1.1);
            for (double y : {0.23, 0.77}) {
                for (double x : {0.23, 0.77}) {
                    const QPointF point = visible.topLeft()
                        + QPointF(x * visible.width(), y * visible.height());
                    double u = (point.x() - destination.left()) / destination.width();
                    double v = (point.y() - destination.top()) / destination.height();
                    if (expectedRotation == 90) {
                        const double originalU = v;
                        v = 1 - u;
                        u = originalU;
                    } else if (expectedRotation == 180) {
                        u = 1 - u;
                        v = 1 - v;
                    }
                    const QColor expected = colours.at((v >= 0.5 ? 2 : 0) + (u >= 0.5 ? 1 : 0));
                    QVERIFY2(matches(sheet.pixelColor(point.toPoint()), expected),
                             qPrintable(QStringLiteral("Printed cell %1,%2 at %3,%4")
                                            .arg(row).arg(column).arg(x).arg(y)));
                    const QPoint screen = (screenOrigin + point * screenScale).toPoint();
                    QVERIFY2(matches(previewImage.pixelColor(screen), expected),
                             qPrintable(QStringLiteral("Preview cell %1,%2 at %3,%4")
                                            .arg(row).arg(column).arg(x).arg(y)));
                }
            }
            // Centered fitting leaves white gaps. Cell guides must remain preview-only.
            if (visible.height() < cell.height() - 6) {
                const QPoint gap(qRound(cell.center().x()), qRound(cell.top() + 2));
                QCOMPARE(sheet.pixelColor(gap), QColor(Qt::white));
            }
        }
    }
}

void TstPrintOutput::previewMatchesPrintedSheet_data()
{
    QTest::addColumn<int>("scaleMode");
    QTest::newRow("fit to page") << 0;
    QTest::newRow("actual size") << 1;
}

// Compares the visible preview with the PDF produced by accepting those same settings.
void TstPrintOutput::previewMatchesPrintedSheet()
{
    QFETCH(int, scaleMode);
    const QString output = files_.filePath(
        QStringLiteral("preview-%1.pdf").arg(scaleMode));
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);

    QImage previewImage;
    PlacementInteraction dialogs(window, output, {0, scaleMode, 100, 0, 72},
                                 [&](PrintPreviewWidget &preview) {
        previewImage = preview.grab().toImage();
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
    dialogs.stop();
    QVERIFY2(dialogs.errors.isEmpty(), qPrintable(dialogs.errors.join('\n')));
    QVERIFY(dialogs.saved);
    QVERIFY(!previewImage.isNull());
    QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(output), 10000);
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    const QImage printedImage = engine.renderPageImage(printed.get(), 0, 1.0, 0);
    QVERIFY(!printedImage.isNull());

    // Find the white sheet and dashed printable boundary independently of the
    // preview's layout calculations. Neither colour occurs in the red fixture.
    QRect sheet;
    QRect margins;
    for (int y = 0; y < previewImage.height(); ++y) {
        for (int x = 0; x < previewImage.width(); ++x) {
            const QColor pixel = previewImage.pixelColor(x, y);
            if (pixel == QColor(Qt::white))
                sheet |= QRect(x, y, 1, 1);
            if (pixel == QColor(160, 164, 170))
                margins |= QRect(x, y, 1, 1);
        }
    }
    QVERIFY(!sheet.isEmpty());
    QVERIFY(!margins.isEmpty());
    const QRect previewContent = redPageBounds(previewImage);
    const QRect printedContent = redPageBounds(printedImage);
    QVERIFY(!previewContent.isEmpty());
    QVERIFY(!printedContent.isEmpty());

    const QSizeF paper = printed->pageSize(0);
    const double scale = sheet.width() / paper.width();
    QVERIFY(std::abs(sheet.height() - paper.height() * scale) <= 2);
    const QTransform onPreview(scale, 0, 0, scale, sheet.left(), sheet.top());
    const QRectF expectedContent = onPreview.mapRect(QRectF(printedContent));
    const QRectF expectedMargins = onPreview.mapRect(applicationPrintable());
    // Allow raster rounding on the screenshot and on the 72 dpi printed page.
    const double tolerance = 2 + 2 * scale;
    const auto matches = [tolerance](const QRectF &actual, const QRectF &expected) {
        return std::abs(actual.left() - expected.left()) <= tolerance
            && std::abs(actual.top() - expected.top()) <= tolerance
            && std::abs(actual.right() - expected.right()) <= tolerance
            && std::abs(actual.bottom() - expected.bottom()) <= tolerance;
    };
    QVERIFY2(matches(QRectF(previewContent), expectedContent),
             qPrintable(QStringLiteral("Preview content %1,%2 %3x%4, printed equivalent "
                                       "%5,%6 %7x%8")
                            .arg(previewContent.x()).arg(previewContent.y())
                            .arg(previewContent.width()).arg(previewContent.height())
                            .arg(expectedContent.x()).arg(expectedContent.y())
                            .arg(expectedContent.width()).arg(expectedContent.height())));
    QVERIFY(matches(QRectF(margins), expectedMargins));
    if (QPrinterInfo::availablePrinters().isEmpty()) {
        // Qt's PDF printer has nonzero margins. The sheet extends beyond them,
        // while Fit to page fills their height for this tall source page.
        QVERIFY(margins.left() > sheet.left());
        QVERIFY(margins.top() > sheet.top());
        QVERIFY(margins.right() < sheet.right());
        QVERIFY(margins.bottom() < sheet.bottom());
    }
    if (scaleMode == 0) {
        QVERIFY(std::abs(previewContent.height() - margins.height()) <= tolerance);
    } else {
        QVERIFY(std::abs(printedContent.width() - 100) <= 2);
        QVERIFY(std::abs(printedContent.height() - 160) <= 2);
    }
}

void TstPrintOutput::printedRasterGeometry_data()
{
    QTest::addColumn<bool>("large");
    QTest::addColumn<int>("rotation");
    QTest::addColumn<int>("scaleMode");
    QTest::addColumn<int>("quality");
    // Only the middle of the page is visible, so the raster starts inside the page.
    QTest::newRow("oversized page") << true << 0 << 1 << 72;
    // More than 2^24 visible pixels, so the page prints in several bands.
    QTest::newRow("bands at 600 dpi") << true << 0 << 0 << 600;
    QTest::newRow("turned page") << false << 90 << 1 << 72;
}

// Checks the black and white raster of a printed page: its embedded bands, where its
// marker lands, and a page turned in the viewer.
void TstPrintOutput::printedRasterGeometry()
{
    QFETCH(bool, large);
    QFETCH(int, rotation);
    QFETCH(int, scaleMode);
    QFETCH(int, quality);
    const QString output =
        files_.filePath(QString::fromLatin1(QTest::currentDataTag()).replace(' ', '-') + ".pdf");
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, large ? largePath_ : sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    tab->viewer()->setRotation(rotation);
    // The page size printPages reads: 1000 x 1400 pt or 100 x 160 pt, turned with the view.
    QSizeF page = tab->viewer()->document()->pageSize(0);
    QCOMPARE(page, large ? QSizeF(1000, 1400) : QSizeF(100, 160));
    if (rotation == 90)
        page.transpose();
    const QRectF printable = applicationPrintable(
        page.width() > page.height() ? QPageLayout::Landscape : QPageLayout::Portrait);
    QVERIFY(!printable.isEmpty());

    PlacementInteraction dialogs(window, output, {0, scaleMode, 100, 2, quality});
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 20000);
    dialogs.stop();
    QVERIFY2(dialogs.errors.isEmpty(), qPrintable(dialogs.errors.join('\n')));
    QVERIFY(dialogs.saved);
    QTRY_VERIFY_WITH_TIMEOUT(QFileInfo::exists(output), 10000);

    // Where the centred page lands, from its size alone.
    const double factor = scaleMode == 0
        ? std::min(printable.width() / page.width(), printable.height() / page.height())
        : 1.0;
    const QSizeF size = page * factor;
    const QRectF destination(printable.center() - QPointF(size.width(), size.height()) / 2,
                             size);

    // The bands, in drawing order, are the rows rasterBands splits the planned raster
    // into under the print path's 2^24-pixel budget. Every band but the last also
    // carries the next band's first row, and each lands exactly where its rows belong,
    // so the repeated row sits under the next band's first row.
    printing::Settings settings;
    settings.scaleMode = printing::ScaleMode(scaleMode);
    settings.colourMode = printing::ColourMode::BlackAndWhite;
    const printing::RasterPlan plan = printing::rasterPlan(page, printable, settings, quality);
    QVERIFY(!plan.isEmpty());
    const QList<QRect> expected = printing::rasterBands(plan.source, qint64(1) << 24);
    QVERIFY(quality == 600 ? expected.size() >= 2 : expected.size() == 1);
    QPDF pdf;
    pdf.processFile(output.toUtf8().constData());
    QPDFPageObjectHelper sheet = QPDFPageDocumentHelper(pdf).getAllPages().front();
    ImagePlacements placements(sheet.getMediaBox().getArrayItem(3).getNumericValue());
    sheet.parseContents(&placements);
    auto images = sheet.getImages();
    QCOMPARE(placements.rects.size(), expected.size());
    // Qt's PDF engine puts the printable area's origin on a whole 1200 dpi device pixel
    // (QPdfEnginePrivate::pageMatrix), which moves everything drawn by the same amount,
    // under one device pixel (0.06 pt). Each band is placed relative to that.
    QPointF shift;
    for (qsizetype index = 0; index < expected.size(); ++index) {
        QPDFObjectHandle band = images.at(placements.names[index]);
        QPDFObjectHandle dict = band.getDict();
        QCOMPARE(dict.getKey("/BitsPerComponent").getIntValue(), 8);
        const int width = int(dict.getKey("/Width").getIntValue());
        const int height = int(dict.getKey("/Height").getIntValue());
        const bool last = index + 1 == expected.size();
        QCOMPARE(width, plan.source.width());
        QCOMPARE(height, expected[index].height() + (last ? 0 : 1));
        const QRectF want = printing::rasterTarget(
            plan.destination, page, plan.scale,
            QRect(expected[index].topLeft(), QSize(width, height)));
        if (index == 0) {
            shift = placements.rects[0].topLeft() - want.topLeft();
            QVERIFY2(std::abs(shift.x()) < 0.06 && std::abs(shift.y()) < 0.06,
                     qPrintable(QStringLiteral("shifted by %1, %2").arg(shift.x())
                                    .arg(shift.y())));
        }
        const QRectF got = placements.rects[index].translated(-shift);
        QVERIFY2(std::abs(got.left() - want.left()) < 0.005
                     && std::abs(got.top() - want.top()) < 0.005
                     && std::abs(got.width() - want.width()) < 0.005
                     && std::abs(got.height() - want.height()) < 0.005,
                 qPrintable(QStringLiteral("band %1 drawn at %2, %3, %4 x %5 instead of %6, %7, "
                                           "%8 x %9")
                                .arg(index).arg(got.left()).arg(got.top()).arg(got.width())
                                .arg(got.height()).arg(want.left()).arg(want.top())
                                .arg(want.width()).arg(want.height())));
        if (!last) {
            const auto above = band.getStreamData(qpdf_dl_all);
            const auto below = images.at(placements.names[index + 1]).getStreamData(qpdf_dl_all);
            QCOMPARE(QByteArray(reinterpret_cast<const char *>(above->getBuffer())
                                    + qsizetype(height - 1) * width, width),
                     QByteArray(reinterpret_cast<const char *>(below->getBuffer()), width));
        }
    }

    // The marker, the black square at the large page's centre or the light patch near
    // the small page's top-left corner, lands where the page puts it.
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    const QImage image = engine.renderPageImage(printed.get(), 0, 1.0, 0);
    QVERIFY(!image.isNull());
    if (large) {
        QRect marker;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
                if (qGray(image.pixel(x, y)) < 128)
                    marker |= QRect(x, y, 1, 1);
        const QPointF centre = QRectF(marker).center();
        QVERIFY2(std::abs(centre.x() - printable.center().x()) <= 1.5
                     && std::abs(centre.y() - printable.center().y()) <= 1.5,
                 qPrintable(QStringLiteral("marker at %1, %2, printable centre %3, %4")
                                .arg(centre.x()).arg(centre.y())
                                .arg(printable.center().x()).arg(printable.center().y())));
        QVERIFY(std::abs(marker.width() - 40 * factor) <= 2);
        QVERIFY(std::abs(marker.height() - 40 * factor) <= 2);
    } else {
        // Turned clockwise, the patch from (10, 10) to (30, 30) of the 100 x 160 page
        // covers (130, 10) to (150, 30) of the 160 x 100 page. The hairline across it
        // becomes a vertical line at x 139.5, so sample the patch beside the line.
        const QPointF patch = destination.topLeft() + QPointF(146, 14);
        const QPointF unturned = destination.topLeft() + QPointF(14, 14);
        QCOMPARE(image.pixelColor(patch.toPoint()), QColor(Qt::white));
        QCOMPARE(image.pixelColor(unturned.toPoint()), QColor(Qt::black));
    }
}

// A page whose raster is beyond what MuPDF draws reports its page instead of printing
// a blank sheet.
void TstPrintOutput::unrenderablePageReportsFailure()
{
    const QString output = files_.filePath("unrenderable.pdf");
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, hugePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    PlacementInteraction dialogs(window, output, {0, 1, 100, 0, 72});
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(!dialogs.errors.isEmpty(), 20000);
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
    dialogs.stop();
    QCOMPARE(dialogs.errors, QStringList{QStringLiteral("Could not render page 1.")});
    QVERIFY(!QFileInfo::exists(output));
}

// Checks the accepted print command returns while live document access is stalled.
void TstPrintOutput::printDoesNotWaitForPageAccess()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    const auto lifetime = tab->viewer()->document()->lifetime();
    const QString output = files_.filePath("held-access.pdf");
    job::testing::holdWhen([](job::Step step, const QString &) {
        return step == job::Step::Printing;
    });
    PrintInteraction dialogs(window, output);
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QVERIFY(tab->isBusy());
    QTRY_COMPARE(job::testing::held(), 1);
    bool heartbeat = false;
    QTimer::singleShot(0, &window, [&] { heartbeat = true; });
    QTRY_VERIFY(heartbeat);
    QCOMPARE(job::testing::held(), 1);
    mervin::testing::Stall access(tab->viewer()->document()->accessMutex(), 10000);
    const int guiSteps = job::testing::stepsOnMainThread();
    const int tasks = background::running() - 1;
    job::testing::release();
    QTRY_VERIFY(lifetime->holds.load() > 0);
    tab->stopWaiting();
    QVERIFY(tab->isBusy());
    QVERIFY(tab->isOperationStopped());
    QCOMPARE(job::testing::stepsOnMainThread(), guiSteps);
    access.release();
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable(), 10000);
    QTRY_VERIFY_WITH_TIMEOUT(background::running() <= tasks, 10000);
    QVERIFY(!QFileInfo::exists(output));
    QVERIFY(dialogs.messages.isEmpty());
}

// Selects current-page and non-monotonic repeated-page output requests.
void TstPrintOutput::selectedPagesReachOutput_data()
{
    QTest::addColumn<bool>("current");
    QTest::addColumn<bool>("repeat");
    QTest::newRow("current page 2") << true << false;
    QTest::newRow("custom 3,1,3") << false << false;
    QTest::newRow("repeat mixed pages 3,2,1,3") << false << true;
}

// Reopens every printed sheet and checks distinct source-page colour in exact order.
void TstPrintOutput::selectedPagesReachOutput()
{
    QFETCH(bool, current);
    QFETCH(bool, repeat);
    QTemporaryDir files;
    const QString source = files.filePath("pages.pdf");
    const QString output = files.filePath("printed.pdf");
    const QList<QColor> colours{QColor(220, 20, 20), QColor(20, 170, 20), QColor(20, 20, 220)};
    {
        QPdfWriter writer(source);
        writer.setResolution(72);
        writer.setPageSize(QPageSize(QSizeF(100, 160), QPageSize::Point));
        writer.setPageMargins({});
        QPainter painter(&writer);
        QVERIFY(painter.isActive());
        for (int page = 0; page < 3; ++page) {
            const QSizeF size = repeat && page == 1 ? QSizeF(160, 100) : QSizeF(100, 160);
            if (page) {
                writer.setPageSize(QPageSize(size, QPageSize::Point));
                QVERIFY(writer.newPage());
            }
            painter.fillRect(QRectF(QPointF(), size), colours[page]);
        }
        QVERIFY(painter.end());
    }
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.resize(1000, 800);
    window.show();
    QVERIFY(testing::openAndWait(window, source));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    tab->viewer()->goToPage(1);
    QCOMPARE(tab->viewer()->currentPage(), 1);
    PrintInteraction dialogs(window, output, {}, [current, repeat](PrintDialog &dialog) {
        dialog.findChild<QRadioButton *>(current ? "printCurrentPage" : "printCustomPages")
            ->setChecked(true);
        if (!current)
            dialog.findChild<QLineEdit *>("printPages")->setText(repeat ? "3,2,1,3" : "3,1,3");
        if (repeat) {
            auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
            paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A4))));
            dialog.findChild<QRadioButton *>("printPortrait")->setChecked(true);
            QVERIFY(selectRepeatLayout(dialog, 2, 4, printing::PageOrientation::Landscape));
        }
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && QFileInfo::exists(output), 10000);
    QVERIFY(dialogs.messages.isEmpty());
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    const QList<int> expected = current ? QList<int>{1}
        : repeat ? QList<int>{2, 1, 0, 2} : QList<int>{2, 0, 2};
    QCOMPARE(printed->pageCount(), expected.size());
    for (int page = 0; page < expected.size(); ++page) {
        const QImage image = printed->renderPage(page, 1, 0);
        QVERIFY(!image.isNull());
        const QColor want = colours[expected[page]];
        QList<QPoint> samples{QPoint(image.width() / 2, image.height() / 2)};
        if (repeat) {
            samples.clear();
            const QRectF printable = applicationPrintable();
            for (int row = 0; row < 2; ++row)
                for (int column = 0; column < 4; ++column)
                    samples.append((printable.topLeft()
                        + QPointF((column + 0.5) * printable.width() / 4,
                                  (row + 0.5) * printable.height() / 2)).toPoint());
        }
        for (const QPoint &point : samples) {
            const QColor sample = image.pixelColor(point);
            QVERIFY(qAbs(sample.red() - want.red()) < 10);
            QVERIFY(qAbs(sample.green() - want.green()) < 10);
            QVERIFY(qAbs(sample.blue() - want.blue()) < 10);
        }
    }
    if (repeat) {
        QPDF pdf;
        pdf.processFile(output.toUtf8().constData());
        for (auto &page : QPDFPageDocumentHelper(pdf).getAllPages()) {
            ImagePlacements placed(page.getMediaBox().getArrayItem(3).getNumericValue());
            page.parseContents(&placed);
            QCOMPARE(placed.rects.size(), 8);
            for (const QRectF &rect : placed.rects)
                QVERIFY(qAbs(rect.width() / rect.height() - 1.6) < 0.02);
        }
    }
}

// Print commits the actual form and comment editors, and paints live markup.
void TstPrintOutput::activeFormTextAndAnnotationEditsReachOutput()
{
    QTemporaryDir files;
    const QString source = files.filePath("editable.pdf");
    const QString output = files.filePath("edited-print.pdf");
    QVERIFY(writePdfObjects(source, {
        "<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [5 0 R] "
        "/DR << /Font << /F1 6 0 R >> >> /DA (/F1 14 Tf 0 g) >> >>",
        "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 160] /Annots [5 0 R] "
        "/Resources << /Font << /F1 6 0 R >> >> /Contents 4 0 R >>",
        "<< /Length 0 >>\nstream\n\nendstream",
        "<< /Type /Annot /Subtype /Widget /FT /Tx /T (printed-text) /V () "
        "/Rect [20 90 180 120] /P 3 0 R /F 4 /DA (/F1 14 Tf 0 g) >>",
        "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>",
    }));
    const QByteArray original = bytes(source);
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.resize(1000, 800);
    window.show();
    QVERIFY(testing::openAndWait(window, source));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    auto *viewer = tab->viewer();
    viewer->setFormMode(true);
    QTRY_COMPARE(viewer->viewport()->findChildren<QLineEdit *>(Qt::FindDirectChildrenOnly).size(), 1);
    auto *editor = viewer->viewport()->findChildren<QLineEdit *>(Qt::FindDirectChildrenOnly).front();
    editor->setText(QStringLiteral("IIIIIIII"));
    // setText leaves the live PDF untouched until Print commits the active editor.
    QCOMPARE(viewer->formModel()->pageFields(0).size(), size_t(1));
    QCOMPARE(viewer->formModel()->pageFields(0).front().value, QString());
    int markup = -1;
    QVERIFY(testing::retryMutation([&] {
        markup = viewer->annotModel()->addTextMarkup(
            0, AnnotType::Highlight, {{20, 100, 160, 12}}, QColor(Qt::yellow), {});
        return markup >= 0;
    }));
    PrintInteraction dialogs(window, output, {}, [](PrintDialog &dialog) {
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A4))));
        dialog.findChild<QComboBox *>("printScale")->setCurrentIndex(1); // Actual size
        dialog.findChild<QComboBox *>("printAlignment")->setCurrentIndex(3); // Top left
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && QFileInfo::exists(output), 10000);
    QVERIFY(dialogs.messages.isEmpty());
    QVERIFY(testing::waitForPage(viewer->formModel(), 0));
    QCOMPARE(viewer->formModel()->pageFields(0).size(), size_t(1));
    QCOMPARE(viewer->formModel()->pageFields(0).front().value, QStringLiteral("IIIIIIII"));
    QCOMPARE(bytes(source), original);
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    const QImage image = printed->renderPage(0, 2, 0);
    QVERIFY(!image.isNull());
    const QRectF printable = applicationPrintable(QPageLayout::Landscape);
    const QPoint origin = (printable.topLeft() * 2).toPoint();
    // Each I contributes one separate column group. Blank/stale text or a different
    // glyph count cannot pass just because some ink was printed in the field.
    int glyphs = 0;
    bool previousInk = false;
    for (int x = 40; x < 360; ++x) {
        bool ink = false;
        for (int y = 82; y < 138; ++y)
            ink |= qGray(image.pixel(origin + QPoint(x, y))) < 100;
        if (ink && !previousInk)
            ++glyphs;
        previousInk = ink;
    }
    QCOMPARE(glyphs, 8);
    const QColor highlight = image.pixelColor(origin + QPoint(200, 212));
    QVERIFY(highlight.red() > 220 && highlight.green() > 220 && highlight.blue() < 80);
    QCOMPARE(image.pixelColor(origin + QPoint(200, 240)), QColor(Qt::white));

    // A sticky-note body belongs to popup metadata. Printing commits it but only
    // the note icon, not its body text, is page content.
    viewer->setFormMode(false);
    int note = -1;
    QVERIFY(testing::retryMutation([&] {
        note = viewer->annotModel()->addTextNote(
            0, QPointF(30, 130), Qt::yellow, {}, QStringLiteral("Before Print"));
        return note >= 0;
    }));
    viewer->setCommentToolEnabled(true);
    viewer->setAnnotSubMode(AnnotSubMode::Note);
    viewer->revealAnnotation(0, note);
    QPointer<QPlainTextEdit> comment;
    QTRY_VERIFY((comment = viewer->findChild<QPlainTextEdit *>()) && comment->isVisible());
    comment->setPlainText(QStringLiteral("Comment committed by Print"));
    PrintInteraction commentDialogs(window, files.filePath("comment-print.pdf"));
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && QFileInfo::exists(files.filePath("comment-print.pdf")), 10000);
    QVERIFY(testing::waitForPage(viewer->annotModel(), 0));
    const auto committed = viewer->annotModel()->annot(0, note);
    QVERIFY(committed.has_value());
    QCOMPARE(committed->contents, QStringLiteral("Comment committed by Print"));
    QVERIFY(commentDialogs.messages.isEmpty());
    QCOMPARE(bytes(source), original);
}

/// A later rendering failure must discard a prepared page before any driver submission.
void TstPrintOutput::laterBandFailureStartsNoSheet()
{
    using Phase = printing::testing::Phase;
    QTemporaryDir files;
    const QString output = files.filePath("existing.pdf");
    QFile previous(output);
    QVERIFY(previous.open(QIODevice::WriteOnly));
    QVERIFY(previous.write("keep original") > 0);
    previous.close();
    const QByteArray before = bytes(output);
    std::atomic<int> rendered{0};
    std::atomic<int> begun{0};
    std::atomic<int> submitted{0};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == Phase::RenderBand) {
            ++rendered;
            if (event.band == 1)
                return false;
        }
        if (event.phase == Phase::Begin)
            ++begun;
        if (event.phase == Phase::PageSubmitted)
            ++submitted;
        return !call || call();
    });
    const auto cleanup = qScopeGuard([] {
        background::settle(10000);
        printing::testing::setHook({});
    });
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.show();
    QVERIFY(testing::openAndWait(window, sourcePath_));
    PrintInteraction dialogs(window, output, {}, [](PrintDialog &dialog) {
        dialog.findChild<QComboBox *>("printQuality")->setCurrentIndex(2); // 600 dpi
    });
    dialogs.replacementAnswer = QMessageBox::Yes;
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE(dialogs.messages, QStringList{"Could not render page 1."});
    QVERIFY(dialogs.askedToReplace);
    QCOMPARE(rendered.load(), 2);
    QCOMPARE(begun.load(), 0);
    QCOMPARE(submitted.load(), 0);
    QCOMPARE(bytes(output), before);
}

void TstPrintOutput::stopDuringPrinterStart_data()
{
    QTest::addColumn<bool>("nextPage");
    QTest::newRow("begin") << false;
    QTest::newRow("newPage") << true;
}

// Holds the successful driver start before control returns to the band loop.
// Stop finishes the prepared sheet, submits it once, and renders no further page.
void TstPrintOutput::stopDuringPrinterStart()
{
    QFETCH(bool, nextPage);
    using Phase = printing::testing::Phase;
    QTemporaryDir files;
    const QString output = files.filePath("stopped.pdf");
    const QString partial = files.filePath("partial-evidence.pdf");
    struct State {
        std::mutex mutex;
        std::condition_variable changed;
        bool held = false;
        bool released = false;
        bool timedOut = false;
        bool printerClosed = false;
        bool copied = false;
        QString copyError;
        int startIndex = -1;
        QList<printing::testing::Event> events;
    };
    const auto state = std::make_shared<State>();
    printing::testing::setHook([state, nextPage, partial](const printing::testing::Event &event,
                                                       const printing::testing::PrinterCall &call) {
        const bool success = !call || call();
        std::unique_lock lock(state->mutex);
        state->events.append(event);
        if (event.phase == (nextPage ? Phase::NewPage : Phase::Begin)) {
            state->startIndex = state->events.size() - 1;
            state->held = true;
            state->timedOut = !state->changed.wait_for(lock, std::chrono::seconds(20),
                                                      [&] { return state->released; });
        }
        if (event.phase == Phase::PrinterClosed) {
            QFile file(event.path);
            state->copied = file.copy(partial);
            state->copyError = file.errorString();
            state->printerClosed = true;
        }
        return success;
    });
    const auto release = [state] {
        std::lock_guard lock(state->mutex);
        state->released = true;
        state->changed.notify_all();
    };
    const auto cleanup = qScopeGuard([&] {
        release();
        background::settle(10000);
        printing::testing::setHook({});
    });
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    PrintInteraction dialogs(window, output, {}, [](PrintDialog &dialog) {
        dialog.findChild<QComboBox *>("printQuality")->setCurrentIndex(2); // 600 dpi
        dialog.findChild<QRadioButton *>("printCustomPages")->setChecked(true);
        dialog.findChild<QLineEdit *>("printPages")->setText("1,1,1");
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    const auto held = [state] {
        std::lock_guard lock(state->mutex);
        return state->held;
    };
    QTRY_VERIFY_WITH_TIMEOUT(held(), 10000);
    QVERIFY(tab->isBusy());
    tab->stopWaiting();
    QVERIFY(tab->isUsable());
    release();
    // Unrelated tasks can finish while this printer is still closing.
    const auto printerClosed = [state] {
        std::lock_guard lock(state->mutex);
        return state->printerClosed;
    };
    QTRY_VERIFY_WITH_TIMEOUT(printerClosed(), 10000);
    QVERIFY(!QFileInfo::exists(output));
    QVERIFY(dialogs.messages.isEmpty());
    std::lock_guard lock(state->mutex);
    QVERIFY(!state->timedOut);
    QVERIFY2(state->copied, qPrintable(state->copyError));
    QVERIFY(state->startIndex >= 0);
    int drawn = 0;
    int submitted = 0;
    bool aborted = false;
    for (int index = state->startIndex + 1; index < state->events.size(); ++index) {
        const auto &event = state->events[index];
        QVERIFY(event.phase != Phase::RenderBand);
        if (event.phase == Phase::BandDrawn)
            ++drawn;
        if (event.phase == Phase::PageSubmitted) {
            ++submitted;
            QCOMPARE(event.submittedPages, nextPage ? 2 : 1);
        }
        if (event.phase == Phase::CancelJob)
            aborted = true;
    }
    QVERIFY(drawn > 1);
    QCOMPARE(submitted, 1);
    QVERIFY(aborted);
    QPDF pdf;
    pdf.processFile(partial.toUtf8().constData());
    auto pages = QPDFPageDocumentHelper(pdf).getAllPages();
    QCOMPARE(pages.size(), nextPage ? 2u : 1u);
    QCOMPARE(pages.back().getImages().size(), size_t(drawn));
    auto printed = engine.openDocument(partial);
    QVERIFY(printed);
    const QImage sheet = printed->renderPage(printed->pageCount() - 1, 1, 0);
    QVERIFY(!sheet.isNull());
    const QRect red = redPageBounds(sheet);
    QVERIFY(!red.isEmpty());
    QVERIFY(red.height() > sheet.height() * 0.9);
    // Optional retained output for independent-reader verification of the staged sheet.
    const QString evidence = qEnvironmentVariable("MERVIN_PRINT_EVIDENCE");
    if (!evidence.isEmpty()) {
        QVERIFY(QDir().mkpath(evidence));
        QVERIFY(QFile::copy(partial, QDir(evidence).filePath(nextPage
            ? QStringLiteral("stopped-after-next-page.pdf")
            : QStringLiteral("stopped-after-first-page.pdf"))));
    }
}

// A vertical strip spans every band boundary. Its independently known placement
// exposes gaps, shifts and wrong image transforms without reusing raster helpers.
void TstPrintOutput::independentBandBoundaryCoverage()
{
    QTemporaryDir files;
    const QString source = files.filePath("strip.pdf");
    const QString output = files.filePath("strip-print.pdf");
    QVERIFY(writePagePdf(source, "/MediaBox [0 0 200 300]",
                         "0 g 80 0 20 300 re f"));
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(testing::openAndWait(window, source));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    PlacementInteraction dialogs(window, output, {0, 0, 100, 2, 600});
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && QFileInfo::exists(output), 20000);
    dialogs.stop();
    QVERIFY2(dialogs.errors.isEmpty(), qPrintable(dialogs.errors.join('\n')));
    const QRectF printable = applicationPrintable(QPageLayout::Portrait);
    const double scale = std::min(printable.width() / 200, printable.height() / 300);
    const QSizeF size(200 * scale, 300 * scale);
    const QRectF expected(printable.center() - QPointF(size.width(), size.height()) / 2, size);
    QPDF pdf;
    pdf.processFile(output.toUtf8().constData());
    auto page = QPDFPageDocumentHelper(pdf).getAllPages().front();
    ImagePlacements placed(page.getMediaBox().getArrayItem(3).getNumericValue());
    page.parseContents(&placed);
    QVERIFY(placed.rects.size() >= 2);
    QCOMPARE(placed.rects.size(), page.getImages().size());
    QRectF coverage;
    for (int index = 0; index < placed.rects.size(); ++index) {
        const QRectF rect = placed.rects[index];
        QVERIFY(qAbs(rect.left() - expected.left()) < 0.2);
        QVERIFY(qAbs(rect.width() - expected.width()) < 0.2);
        if (index) {
            const double overlap = placed.rects[index - 1].bottom() - rect.top();
            QVERIFY(qAbs(overlap - 72.0 / 600) < 0.01);
        }
        coverage |= rect;
    }
    QVERIFY(qAbs(coverage.top() - expected.top()) < 0.2);
    QVERIFY(qAbs(coverage.bottom() - expected.bottom()) < 0.2);
    auto printed = engine.openDocument(output);
    QVERIFY(printed);
    const QImage image = printed->renderPage(0, 2, 0);
    const int inside = qRound((expected.left() + 90 * scale) * 2);
    const int outside = qRound((expected.left() + 70 * scale) * 2);
    for (int y = qCeil(expected.top() * 2) + 2; y < qFloor(expected.bottom() * 2) - 2; ++y) {
        QVERIFY2(qGray(image.pixel(inside, y)) < 32, qPrintable(QString::number(y)));
        QVERIFY2(qGray(image.pixel(outside, y)) > 240, qPrintable(QString::number(y)));
    }
}

// Selects the source, its alias and another tab as protected print destinations.
void TstPrintOutput::printDestinationConflict_data()
{
    QTest::addColumn<int>("kind");
    QTest::newRow("source") << 0;
    QTest::newRow("another open file") << 1;
#ifdef Q_OS_UNIX
    QTest::newRow("source alias") << 2;
    QTest::newRow("unopened symlink") << 3;
#endif
}

// Checks protected destination refusal preserves original PDF bytes.
void TstPrintOutput::printDestinationConflict()
{
    QFETCH(int, kind);
    QTemporaryDir files;
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QString output = sourcePath_;
    if (kind == 1) {
        output = files.filePath("other.pdf");
        QVERIFY(QFile::copy(sourcePath_, output));
        QVERIFY(mervin::testing::openAndWait(window, output));
    } else if (kind == 2 || kind == 3) {
        output = files.filePath("alias.pdf");
        QVERIFY(QFile::link(kind == 2 ? sourcePath_ : largePath_, output));
    }
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    const QByteArray before = bytes(output);
    QVERIFY(!before.isEmpty());
    PrintInteraction dialogs(window, output);
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    const QString expected = kind == 3
        ? QStringLiteral("Could not check the destination. Try again or choose another name.")
        : QStringLiteral("The destination is open in a tab.");
    QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages, QStringList{expected}, 10000);
    QCOMPARE(bytes(output), before);
    QCOMPARE(bytes(kind == 3 ? largePath_ : sourcePath_), before);
    if (kind == 2 || kind == 3)
        QVERIFY(QFileInfo(output).isSymbolicLink());
}

void TstPrintOutput::pdfOutputKeepsUnapprovedChanges_data()
{
    QTest::addColumn<bool>("existing");
    QTest::addColumn<bool>("redirect");
    QTest::newRow("created while printing") << false << false;
    QTest::newRow("same size edit after approval") << true << false;
#ifdef Q_OS_UNIX
    QTest::newRow("redirected to open tab with identical bytes") << true << true;
#endif
}

void TstPrintOutput::pdfOutputKeepsUnapprovedChanges()
{
    QFETCH(bool, existing);
    QFETCH(bool, redirect);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString source = files.filePath("open.pdf");
    const QString output = files.filePath("report.pdf");
    QVERIFY(QFile::copy(sourcePath_, source));
    if (existing)
        QVERIFY(QFile::copy(source, output));
    const QByteArray original = bytes(source);
    const QByteArray updated(original.size(), 'x');
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.show();
    QVERIFY(testing::openAndWait(window, source));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    const auto changed = std::make_shared<std::atomic_bool>(false);
    printing::testing::setHook([=](const printing::testing::Event &event,
                                   const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::PublishFile && event.path == output) {
            QFile file(output);
            if (redirect)
                *changed = file.remove() && QFile::link(source, output);
            else
                *changed = file.open(QIODevice::WriteOnly
                                     | (existing ? QIODevice::ExistingOnly : QIODevice::NewOnly))
                    && file.write(updated) == updated.size() && file.flush();
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    PrintInteraction dialogs(window, output);
    if (existing)
        dialogs.replacementAnswer = QMessageBox::Yes;
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(changed->load() && tab->isUsable(), 10000);
    QCOMPARE(bytes(source), original);
    QCOMPARE(bytes(output), redirect ? original : updated);
    QCOMPARE(QFileInfo(output).isSymbolicLink(), redirect);
    QCOMPARE(dialogs.askedToReplace, existing);
    QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages,
                             QStringList{"The destination changed. Try again to review it."}, 10000);
}

void TstPrintOutput::declinedReplacementKeepsPrintChoices()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString source = files.filePath("source.pdf");
    const QString first = files.filePath("declined.pdf");
    const QString second = files.filePath("approved.pdf");
    QVERIFY(QFile::copy(sourcePath_, source));
    QVERIFY(QFile::copy(largePath_, first));
    QVERIFY(QFile::copy(largePath_, second));
    WindowManager manager;
    MainWindow *window = manager.createWindow();
    QVERIFY(testing::openAndWait(*window, source));
    auto *tab = window->findChild<TabPage *>();
    QVERIFY(tab);
    PrintInteraction dialogs(*window, first, {}, [](PrintDialog &dialog) {
        auto *paper = dialog.findChild<QComboBox *>("printPaperSize");
        paper->setCurrentIndex(paper->findData(QVariant::fromValue(QPageSize(QPageSize::A5))));
        dialog.findChild<QRadioButton *>("printPortrait")->setChecked(true);
        dialog.findChild<QRadioButton *>("printCustomPages")->setChecked(true);
        dialog.findChild<QLineEdit *>("printPages")->setText("1,1");
    });
    dialogs.replacementAnswer = QMessageBox::No;
    dialogs.retryOutput = second;
    QVERIFY(QMetaObject::invokeMethod(window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(dialogs.approvedRetry && tab->isUsable(), 10000);
    QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
    QCOMPARE(dialogs.retrySuggestion, first);
    QCOMPARE(bytes(first), bytes(largePath_));
    auto printed = manager.engine()->openDocument(second);
    QVERIFY(printed);
    QCOMPARE(printed->pageCount(), 2);
    QCOMPARE(printed->pageSize(0).toSize(), QPageSize(QPageSize::A5).sizePoints());
    const auto choices = manager.printPreferences(source);
    QVERIFY(choices);
    QCOMPARE(choices->pageSelection, printing::PageSelection::Custom);
}

void TstPrintOutput::pdfReplacementWaitsForSourceTab_data()
{
    QTest::addColumn<bool>("move");
    QTest::addColumn<bool>("unload");
    QTest::newRow("switch tabs and decline") << false << false;
    QTest::newRow("move tab and approve after restoring window") << true << false;
    QTest::newRow("unload pending source") << false << true;
}

void TstPrintOutput::pdfReplacementWaitsForSourceTab()
{
    QFETCH(bool, move);
    QFETCH(bool, unload);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString source = files.filePath("source.pdf");
    const QString output = files.filePath("report.pdf");
    QVERIFY(QFile::copy(sourcePath_, source));
    QVERIFY(QFile::copy(largePath_, output));
    const QByteArray before = bytes(output);
    WindowManager manager;
    const QPointer<MainWindow> first(manager.createWindow());
    MainWindow *owner = move ? manager.createWindow() : first.data();
    QVERIFY(testing::openAndWait(*first, source));
    const QPointer<TabPage> tab(first->findChild<TabPage *>());
    QVERIFY(tab);
    if (!move)
        QVERIFY(testing::openAndWait(*first, largePath_, false, -1, false));
    const auto rendered = std::make_shared<std::atomic_bool>(false);
    printing::testing::setHook([rendered](const printing::testing::Event &event,
                                          const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::RenderBand)
            *rendered = true;
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    job::testing::holdWhen([output](job::Step step, const QString &path) {
        return step == job::Step::Reading && path == output;
    });
    const auto release = qScopeGuard([] { job::testing::release(); });
    PrintInteraction dialogs(*owner, output);
    dialogs.replacementAnswer = move ? QMessageBox::Yes : QMessageBox::No;
    QVERIFY(QMetaObject::invokeMethod(first, "printDocument"));
    QVERIFY(!dialogs.askedToReplace);
    QTRY_COMPARE_WITH_TIMEOUT(job::testing::held(), 1, 10000);
    QVERIFY(tab->isBusy());
    if (move) {
        manager.mergeTab(first, 0, owner, 0);
        owner->showMinimized();
        QVERIFY(owner->isMinimized());
    } else {
        QVERIFY(owner->focusTabIfOpen(QFileInfo(largePath_).canonicalFilePath()));
    }
    job::testing::release();
    QTRY_VERIFY_WITH_TIMEOUT(tab && tab->isUsable(), 10000);
    QCoreApplication::processEvents();
    owner->runTabChanges();
    QVERIFY(!dialogs.askedToReplace);
    QVERIFY(!rendered->load());
    QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
    QCOMPARE(bytes(output), before);
    QVERIFY(!manager.printPreferences(source));
    if (unload) {
        QVERIFY(tab->suspend());
        QVERIFY(tab->isSuspended());
        QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages, QStringList{"Could not start the print job."}, 10000);
        QVERIFY(!dialogs.askedToReplace);
        QVERIFY(!rendered->load());
        QCOMPARE(bytes(output), before);
        QVERIFY(!manager.printPreferences(source));
        return;
    }
    if (move)
        owner->showNormal();
    else
        QVERIFY(owner->focusTabIfOpen(tab->canonicalPath()));
    QTRY_VERIFY_WITH_TIMEOUT(dialogs.askedToReplace && tab && tab->isUsable(), 10000);
    QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
    QCOMPARE(dialogs.messageOwner.data(), static_cast<QWidget *>(owner));
    QCOMPARE(owner->currentTabPath(), tab->canonicalPath());
    if (move) {
        auto printed = manager.engine()->openDocument(output);
        QVERIFY(printed);
        QCOMPARE(printed->pageCount(), 1);
        QVERIFY(!redPageBounds(printed->renderPage(0, 1, 0)).isEmpty());
    } else {
        QTRY_COMPARE_WITH_TIMEOUT(dialogs.retrySuggestion, output, 10000);
        QVERIFY(!rendered->load());
        QCOMPARE(bytes(output), before);
        QVERIFY(!manager.printPreferences(source));
    }
}

// Selects Stop during writing and before final print-to-file commit.
void TstPrintOutput::stoppedFileOutputKeepsDestination_data()
{
    QTest::addColumn<bool>("commit");
    QTest::newRow("destination writing") << false;
    QTest::newRow("before rename") << true;
}

// Checks Stop preserves earlier destination bytes and removes only private print output.
void TstPrintOutput::stoppedFileOutputKeepsDestination()
{
    QFETCH(bool, commit);
    QTemporaryDir files;
    const QString output = files.filePath("existing.pdf");
    const QByteArray before("Existing destination bytes");
    QFile destination(output);
    QVERIFY(destination.open(QIODevice::WriteOnly));
    QCOMPARE(destination.write(before), before.size());
    destination.close();
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.show();
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    const QString outputKey = fileKey(QFileInfo(output));
    std::atomic<bool> publishing{false};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::PublishFile && event.path == output)
            publishing = true;
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    job::testing::holdWhen([&](job::Step step, const QString &path) {
        if (commit)
            return step == job::Step::Commit && path == output;
        return publishing && step == job::Step::Writing && path == files.path();
    });
    const auto release = qScopeGuard([] { job::testing::release(); });
    PrintInteraction dialogs(window, output);
    dialogs.replacementAnswer = QMessageBox::Yes;
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(job::testing::held(), 1, 10000);
    QVERIFY(dialogs.askedToReplace);
    tab->stopWaiting();
    QVERIFY(tab->isUsable());
    QCOMPARE(bytes(output), before);
    QVERIFY(job::destinationInUse(outputKey));
    job::testing::release();
    QTRY_VERIFY_WITH_TIMEOUT(!job::destinationInUse(outputKey), 10000);
    QCOMPARE(bytes(output), before);
    QCOMPARE(QDir(files.path()).entryList(QDir::Files | QDir::Hidden), QStringList{"existing.pdf"});

    // The worker posts completion after unlocking the file. Completion can queue a warning.
    engine.shutdown();
    QTRY_COMPARE_WITH_TIMEOUT(background::running(), 0, 10000);
    QCoreApplication::sendPostedEvents(QCoreApplication::instance(), QEvent::MetaCall);
    window.runTabChanges();
    QVERIFY(!MainWindow::testing::hasQueuedTabChanges(window));
    QVERIFY2(dialogs.messages.isEmpty(), qPrintable(dialogs.messages.join('\n')));
}

// Checks final printer submission failure is reported after the tab restores use.
void TstPrintOutput::printEndFailureIsReported()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    const QString output = files_.filePath("failed-end.pdf");
    std::atomic<bool> reachedFinish{false};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::FinishJob) {
            reachedFinish = true;
            return false;
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    PrintInteraction dialogs(window, output);
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages, QStringList{"Could not finish the print job."}, 10000);
    QVERIFY(reachedFinish);
    QVERIFY(!QFileInfo::exists(output));
}

// The print server asks for a password as the job is sent, on the job's worker. The
// answer reaches it from a dialog on the GUI thread. When the server refuses it and the
// user then cancels, the job is reported as failed and publishes nothing.
void TstPrintOutput::refusedPrintServerPasswordEndsTheJob()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    const QString output = files_.filePath("refused-password.pdf");
    const QByteArray typed = QUuid::createUuid().toByteArray(QUuid::WithoutBraces);
    std::mutex mutex;
    std::optional<printing::Credentials> first;
    std::optional<printing::Credentials> second;
    bool asked = false;
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::FinishJob) {
            auto answer = printing::testing::requestPassword(QStringLiteral("print-user"));
            auto again = printing::testing::requestPassword(QStringLiteral("other-user"));
            printing::testing::refuseLastRequest();
            std::lock_guard<std::mutex> lock(mutex);
            first = std::move(answer);
            second = std::move(again);
            asked = true;
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    // The user answers the first request as another user and cancels the second.
    QStringList shown;
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, &window, [&] {
        auto *dialog = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!dialog)
            return;
        auto *user = dialog->findChild<QLineEdit *>("printPasswordUser");
        auto *password = dialog->findChild<QLineEdit *>("printPasswordField");
        auto *ok = dialog->findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok);
        const bool refused = dialog->findChild<QLabel *>("printPasswordRefused") != nullptr;
        shown.append(user->text() + (refused ? QStringLiteral(" refused") : QString()));
        if (shown.size() == 1) {
            user->setText(QStringLiteral("print-account"));
            QVERIFY(!ok->isEnabled());
            password->setText(QString::fromLatin1(typed));
            ok->click();
        } else {
            dialog->reject();
        }
    });
    answering.start(10);
    PrintInteraction dialogs(window, output);
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages,
                              QStringList{"The print server did not accept the print job."}, 10000);
    QCOMPARE(shown, (QStringList{"print-user", "other-user refused"}));
    std::lock_guard<std::mutex> lock(mutex);
    QVERIFY(asked);
    QVERIFY(first);
    // Compared without QCOMPARE, which would print the user name and password on failure.
    QVERIFY(first->user == QStringLiteral("print-account"));
    QVERIFY(first->password == typed);
    QVERIFY(!second);
    QVERIFY(!QFileInfo::exists(output));
}

// A job waits for the printer long enough to show its wait notice, and then for the user
// to answer the print server's password request. While the request is open, the tab does
// not say that the printer is not answering.
void TstPrintOutput::openPasswordRequestShowsNoWaitNotice()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    auto *bar = tab ? tab->findChild<WaitBar *>() : nullptr;
    QVERIFY(bar);
    TabPage::setSlowDelayForTesting(50);
    const auto restoreDelay = qScopeGuard([] { TabPage::setSlowDelayForTesting(TabPage::kSlowMs); });
    std::atomic<bool> noticeShown{false};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::FinishJob) {
            for (int i = 0; i < 1000 && !noticeShown; ++i)
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            printing::testing::requestPassword(QStringLiteral("print-user"));
            printing::testing::refuseLastRequest();
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    // The request's dialog runs its own event loop, so a timer answers it. It looks at
    // the bar well past the delay after which a job without progress shows its notice.
    bool busyWhileAsked = false;
    bool barHiddenWhileAsked = false;
    QElapsedTimer asked;
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, &window, [&] {
        auto *dialog = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!dialog)
            return;
        if (!asked.isValid())
            asked.start();
        if (asked.elapsed() < 300)
            return;
        busyWhileAsked = tab->isBusy();
        barHiddenWhileAsked = bar->isHidden();
        dialog->reject();
    });
    answering.start(10);
    PrintInteraction dialogs(window, files_.filePath("waiting-password.pdf"));
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    // The window is not shown, so the bar's own state says whether the tab shows it.
    QTRY_VERIFY_WITH_TIMEOUT(!bar->isHidden(), 10000);
    noticeShown = true;
    QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages,
                              QStringList{"The print server did not accept the print job."}, 10000);
    QVERIFY(busyWhileAsked);
    QVERIFY(barHiddenWhileAsked);
}

// After Cancel in the password dialog, a further request of the same job is refused
// without showing the dialog again.
void TstPrintOutput::cancelledPasswordRequestIsNotAskedAgain()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    std::atomic<bool> asked{false};
    std::atomic<bool> secondAnswered{true};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::FinishJob) {
            printing::testing::requestPassword(QStringLiteral("print-user"));
            secondAnswered = printing::testing::requestPassword(QStringLiteral("print-user"))
                                 .has_value();
            asked = true;
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    int shown = 0;
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, &window, [&] {
        if (auto *dialog = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget())) {
            ++shown;
            dialog->reject();
        }
    });
    answering.start(10);
    PrintInteraction dialogs(window, files_.filePath("cancelled-password.pdf"));
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    // A second dialog would hold the job until the timer cancelled it too.
    QTRY_VERIFY_WITH_TIMEOUT(asked, 10000);
    QCOMPARE(shown, 1);
    QVERIFY(!secondAnswered);
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
}

void TstPrintOutput::printServerFailuresAfterTheJob_data()
{
    QTest::addColumn<int>("status");
    QTest::addColumn<QStringList>("messages");
    const QStringList refused{"The print server did not accept the print job."};
    QTest::newRow("accepted") << 0x0000 << QStringList();
    QTest::newRow("forbidden") << 0x0401 << refused;
    QTest::newRow("not authorized") << 0x0403 << refused;
    QTest::newRow("authentication canceled") << 0x1000 << refused;
    // CUPS gives its internal error also when it could not read the server's answer.
    QTest::newRow("internal error") << 0x0500 << QStringList{"Could not finish the print job."};
    QTest::newRow("service unavailable") << 0x0502
                                         << QStringList{"Could not finish the print job."};
    // CUPS cancels a job whose document got another successful status.
    QTest::newRow("ignored attributes") << 0x0001
                                        << QStringList{"Could not finish the print job."};
    QTest::newRow("conflicting attributes") << 0x0002
                                            << QStringList{"Could not finish the print job."};
}

// After the job, the print server's status tells a refusal, before the server took the
// job, from another failure, after which it may have taken it.
void TstPrintOutput::printServerFailuresAfterTheJob()
{
    QFETCH(int, status);
    QFETCH(QStringList, messages);
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    const QString output = files_.filePath("status-%1.pdf").arg(status);
    std::atomic<bool> finished{false};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        const bool ok = !call || call();
        if (event.phase == printing::testing::Phase::FinishJob) {
            printing::testing::setLastStatus(status);
            finished = true;
        }
        return ok;
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    PrintInteraction dialogs(window, output);
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(finished, 10000);
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy(), 10000);
    if (!messages.isEmpty())
        QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages, messages, 10000);
    QCOMPARE(dialogs.messages, messages);
    QCOMPARE(QFileInfo::exists(output), messages.isEmpty());
}

// A request whose password would go unencrypted over the network says so in its dialog,
// and one that stays on this computer says nothing of it.
void TstPrintOutput::unencryptedPasswordRequestSaysSo()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    std::atomic<bool> asked{false};
    printing::testing::setHook([&](const printing::testing::Event &event,
                                  const printing::testing::PrinterCall &call) {
        if (event.phase == printing::testing::Phase::FinishJob) {
            printing::testing::requestPassword(QStringLiteral("print-user"), false);
            printing::testing::requestPassword(QStringLiteral("print-user"), true);
            asked = true;
        }
        return !call || call();
    });
    const auto clearHook = qScopeGuard([] { printing::testing::setHook({}); });
    QList<bool> warned;
    QTimer answering;
    QObject::connect(&answering, &QTimer::timeout, &window, [&] {
        auto *dialog = qobject_cast<PrintPasswordDialog *>(QApplication::activeModalWidget());
        if (!dialog)
            return;
        warned.append(dialog->findChild<QLabel *>("printPasswordInsecure") != nullptr);
        dialog->findChild<QLineEdit *>("printPasswordField")->setText(QStringLiteral("x"));
        dialog->accept();
    });
    answering.start(10);
    PrintInteraction dialogs(window, files_.filePath("unencrypted-password.pdf"));
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_VERIFY_WITH_TIMEOUT(asked, 10000);
    QCOMPARE(warned, (QList<bool>{false, true}));
}

// Checks measured preparation returns while held and produces a real flattened preview.
void TstPrintOutput::measuredPreparationRunsInBackground()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    tab->viewer()->loadMeasurements(
        {{0, MeasureKind::Distance, {{15, 80}, {85, 80}}}}, {}, MeasureUnit::Millimeter, 2, 2);
    const QString output = files_.filePath("measured-print.pdf");
    job::testing::holdWhen([](job::Step step, const QString &path) {
        return step == job::Step::Writing && path != QDir::tempPath();
    });
    bool previewReady = false;
    int previewInk = 0;
    QString previewDetails;
    PrintInteraction dialogs(window, output, [&](PrintDialog &dialog) {
        auto *preview = dialog.findChild<PrintPreviewWidget *>();
        previewReady = preview && preview->isReady();
        if (previewReady) {
            const QImage image = preview->grab().toImage();
            previewInk = blueInkOnRedPage(image);
            const int labelInk = darkInkOnRedPage(image);
            previewDetails = QStringLiteral(
                "Preview blue stroke %1, black label %2, colour mode %3, image %4x%5, DPR %6")
                .arg(previewInk).arg(labelInk)
                .arg(static_cast<int>(dialog.printSettings().colourMode))
                .arg(image.width()).arg(image.height()).arg(image.devicePixelRatio());
        }
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(job::testing::held(), 1, 10000);
    QVERIFY(tab->isBusy());
    QVERIFY(!previewReady);
    bool heartbeat = false;
    QTimer::singleShot(0, &window, [&] { heartbeat = true; });
    QTRY_VERIFY(heartbeat);
    QCOMPARE(job::testing::held(), 1);
    job::testing::release();
    QTRY_VERIFY_WITH_TIMEOUT(previewReady, 10000);
    QVERIFY2(previewInk > 20, qPrintable(previewDetails));
    QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy() && QFileInfo::exists(output), 10000);
    QVERIFY(dialogs.messages.isEmpty());
    auto document = engine.openDocument(output);
    QVERIFY(document);
    QVERIFY(!document->mervinMeasurements());
    const QImage image = document->renderPage(0, 1, 0);
    QVERIFY(!image.isNull());
    QVERIFY(darkInkOnRedPage(image) > 100);
    QVERIFY(tab->viewer()->hasMeasurements());
}

// Checks editor-driven owner deletion prevents Print from using a stale tab.
void TstPrintOutput::editorCommitCanDeletePrintOwner()
{
    RenderEngine engine;
    const QPointer<MainWindow> window(new MainWindow(&engine, nullptr));
    const auto destroyWindow = qScopeGuard([window] { delete window.data(); });
    QVERIFY(mervin::testing::openAndWait(*window, sourcePath_));
    const QPointer<TabPage> tab(window->findChild<TabPage *>());
    QVERIFY(tab);
    auto *viewer = tab->viewer();
    int note = -1;
    QVERIFY(testing::retryMutation([&] {
        note = viewer->annotModel()->addTextNote(
            0, QPointF(30, 60), QColor(Qt::yellow), {}, QStringLiteral("Initial comment"));
        return note >= 0;
    }));
    window->show();
    viewer->setCommentToolEnabled(true);
    viewer->setAnnotSubMode(AnnotSubMode::Note);
    viewer->revealAnnotation(0, note);
    QPointer<QPlainTextEdit> editor;
    QTRY_VERIFY((editor = viewer->findChild<QPlainTextEdit *>()) && editor->isVisible());
    editor->setPlainText(QStringLiteral("Typed before Print"));
    // Edit acceptance is synchronous even though the annotation snapshot arrives later.
    connect(viewer, &ViewerWidget::annotEditsChanged, this, [window] { delete window.data(); });
    QVERIFY(QMetaObject::invokeMethod(window.data(), "printDocument"));
    QVERIFY(!window && !tab);
    QVERIFY(!qobject_cast<PrintDialog *>(QApplication::activeModalWidget()));
}

// Checks canceled measured preparation removes private documents and folders.
void TstPrintOutput::stoppedMeasuredPreparationRemovesItsFiles()
{
    RenderEngine engine;
    MainWindow window(&engine, nullptr);
    QVERIFY(mervin::testing::openAndWait(window, sourcePath_));
    auto *tab = window.findChild<TabPage *>();
    QVERIFY(tab);
    tab->viewer()->loadMeasurements(
        {{0, MeasureKind::Distance, {{15, 80}, {85, 80}}}}, {}, MeasureUnit::Millimeter, 2, 2);
    QString stage;
    job::testing::holdWhen([&](job::Step step, const QString &path) {
        if (step != job::Step::Writing || path == QDir::tempPath())
            return false;
        stage = path;
        return true;
    });
    QVERIFY(QMetaObject::invokeMethod(&window, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(job::testing::held(), 1, 10000);
    QVERIFY(!stage.isEmpty() && QFileInfo::exists(stage));
    tab->stopWaiting();
    QVERIFY(tab->isBusy());
    job::testing::release();
    QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable(), 10000);
    QTRY_VERIFY_WITH_TIMEOUT(!QFileInfo::exists(stage), 10000);
    QVERIFY(tab->viewer()->hasMeasurements());
    QVERIFY(!qobject_cast<PrintDialog *>(QApplication::activeModalWidget()));
}

// Selects prepared dialog and error delivery after an earlier queued owner move.
void TstPrintOutput::queuedDeliverySurvivesOldOwnerDestruction_data()
{
    QTest::addColumn<bool>("preparation");
    QTest::addColumn<bool>("normalMove");
    QTest::newRow("prepared dialog after last-tab merge") << true << true;
    QTest::newRow("prepared dialog after immediate deletion") << true << false;
    QTest::newRow("failure after last-tab merge") << false << true;
    QTest::newRow("failure after immediate deletion") << false << false;
}

// Checks queued print delivery follows the moved tab after its previous window closes.
void TstPrintOutput::queuedDeliverySurvivesOldOwnerDestruction()
{
    QFETCH(bool, preparation);
    QFETCH(bool, normalMove);
    Settings settings;
    settings.autoUpdate = false;
    settings.closeToTray = false;
    QVERIFY(settings.save());
    WindowManager manager;
    const QPointer<MainWindow> source(manager.createWindow());
    MainWindow *target = manager.createWindow();
    QVERIFY(source->openFile(sourcePath_));
    const QPointer<TabPage> tab(source->findChild<TabPage *>());
    QTRY_VERIFY_WITH_TIMEOUT(tab && tab->isUsable(), 10000);
    if (preparation) {
        tab->viewer()->loadMeasurements(
            {{0, MeasureKind::Distance, {{15, 80}, {85, 80}}}}, {}, MeasureUnit::Millimeter, 2, 2);
        job::testing::holdWhen([](job::Step step, const QString &path) {
            return step == job::Step::Writing && path != QDir::tempPath();
        });
    } else {
        job::testing::holdWhen([](job::Step step, const QString &) {
            return step == job::Step::Printing;
        });
        job::testing::failWhen([prints = 0](job::Step step, const QString &) mutable {
            return step == job::Step::Printing && ++prints == 3;
        });
    }
    const auto release = qScopeGuard([] { job::testing::release(); });
    QTemporaryDir files;
    const QString output = files.filePath("printed.pdf");
    bool previewReady = false;
    bool correctOwner = false;
    PrintInteraction dialogs(*target, output, preparation ? std::function<void(PrintDialog &)>(
        [&](PrintDialog &dialog) {
            previewReady = true;
            correctOwner = dialog.parentWidget() == target;
        }) : std::function<void(PrintDialog &)>());
    QVERIFY(QMetaObject::invokeMethod(source, "printDocument"));
    QTRY_COMPARE_WITH_TIMEOUT(job::testing::held(), 1, 10000);
    QVERIFY(tab->isBusy());
    QDialog modal;
    modal.setWindowModality(Qt::ApplicationModal);
    modal.show();
    if (normalMove)
        source->whenTabsCanChange([&manager, source, target] {
            manager.mergeTab(source, 0, target, 0);
        });
    job::testing::release();
    QTRY_VERIFY_WITH_TIMEOUT(tab && !tab->isBusy(), 10000);
    QCoreApplication::processEvents();
    QCoreApplication::processEvents();
    QVERIFY(source && !source->canChangeTabs());
    if (!normalMove) {
        target->adoptTab(source->releaseTab(0));
        delete source.data();
    }
    modal.hide();
    if (normalMove)
        source->runTabChanges();
    QTRY_VERIFY_WITH_TIMEOUT(!source, 10000);
    QVERIFY(tab && tab->window() == target);
    if (preparation) {
        QTRY_VERIFY_WITH_TIMEOUT(previewReady, 10000);
        QVERIFY(correctOwner);
        QTRY_VERIFY_WITH_TIMEOUT(!tab->isBusy() && QFileInfo::exists(output), 10000);
        QVERIFY(dialogs.messages.isEmpty());
        auto document = manager.engine()->openDocument(output);
        QVERIFY(document);
        QCOMPARE(document->pageCount(), 1);
        QVERIFY(!document->mervinMeasurements());
        QVERIFY(darkInkOnRedPage(document->renderPage(0, 1, 0)) > 100);
    } else {
        QTRY_COMPARE_WITH_TIMEOUT(dialogs.messages,
                                 QStringList{"Could not finish the print job."}, 10000);
        QCOMPARE(dialogs.messageOwner.data(), static_cast<QWidget *>(target));
        QVERIFY(!QFileInfo::exists(output));
    }
}

QTEST_MAIN(TstPrintOutput)
#include "tst_print_output.moc"
