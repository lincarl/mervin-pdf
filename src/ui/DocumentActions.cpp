#include "ui/MainWindow.h"
#include "app/WindowManager.h"
#include "dialogs/ExportMeasureDialog.h"
#include "dialogs/ExtractDialog.h"
#include "dialogs/MergeDialog.h"
#include "dialogs/PrintDialog.h"
#include "dialogs/PrintPasswordDialog.h"
#include "dialogs/SecurityDialog.h"
#include "io/Background.h"
#include "io/DestinationConsent.h"
#include "io/JobContext.h"
#include "print/PageRange.h"
#include "print/PrintLayout.h"
#include "print/PrintOutput.h"
#include "print/PrintServer.h"
#include "print/PrinterPreparation.h"
#include "print/PrinterSearch.h"
#include "render/Document.h"
#include "render/MeasureContent.h"
#include "render/MeasureMath.h"
#include "render/RenderEngine.h"
#include "recent/PathKey.h"
#include "security/DocumentOutput.h"
#include "security/MeasureExport.h"
#include "security/PageOps.h"
#include "ui/TabPage.h"
#include "ui/TextLayout.h"
#include "ui/ViewerWidget.h"
#include "ui/WaitBar.h"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QDialog>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPointer>
#include <QPrintDialog>
#include <QPrinter>
#include <QPrinterInfo>
#include <QScreen>
#include <QSet>
#include <QScopeGuard>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTemporaryFile>

#include <QTimer>
#include <QToolButton>
#include <QVariant>
#include <QWidgetAction>

#include <algorithm>
#include <unordered_map>
#include <utility>

using mervin::TabPage;
using mervin::ViewerWidget;
using mervin::Document;
using mervin::Measurement;
using mervin::MeasureModel;
using mervin::MeasureScale;
using mervin::MeasureExport;
using mervin::ExportMeasureDialog;
using mervin::QpdfService;
using mervin::SecurityDialog;

namespace {

using mervin::PageOps;

// Shows a message that blocks only `window`, so the other windows stay usable. A
// `name`, such as a printer's, takes the place of %1 in `text`.
void tellInWindow(QWidget *window, QMessageBox::Icon icon, const QString &title,
                  const QString &text, const QString &name = {})
{
    const QPointer<QMessageBox> box(new QMessageBox(icon, title, text, QMessageBox::Ok, window));
    box->setWindowModality(Qt::WindowModal);
    if (!name.isEmpty())
        mervin::setTextWithName(*box, text, name);
    box->exec();
    delete box.data(); // a Quit in another window may already have deleted its parent
}

// Comparison keys of the files open in tabs, which hold canonical paths already, so
// this reads no disk. A page tool's job compares its outputs' fileKey() with them.
QSet<QString> openFileKeys(const QStringList &paths)
{
    QSet<QString> keys;
    for (const QString &path : paths)
        keys.insert(mervin::normalizePathKey(path));
    return keys;
}

// The measured preview's files must outlive its Document, including pending preview
// renders. Neither document closure nor temporary-folder cleanup runs on the GUI.
struct PreparedPrintDocument
{
    std::unique_ptr<QTemporaryDir> stage;
    mervin::OwnedDocument document;

    // Defers private-folder removal until the prepared document and its readers close.
    ~PreparedPrintDocument()
    {
        if (stage) {
            auto files = std::shared_ptr<QTemporaryDir>(std::move(stage));
            Document::closeInBackground(std::unique_ptr<Document>(document.release()),
                                       [files = std::move(files)] {});
        }
    }
};

// Carries printer start, page and final submission failures to GUI reporting.
struct PrintResult
{
    enum class Failure { None, DestinationOpen, DestinationCheckFailed, DestinationChanged, TemporaryFile, Start,
                         PrinterGone, NextPage, Render, End, Refused, Write };
    Failure failure = Failure::None;
    QString error;
    std::optional<mervin::DestinationConsent> consent;
    int page = 0;
    int submittedPages = 0; // counted once per page, never once per band
};

bool checkPrintDestination(const mervin::printing::PrintOutput &output, const QSet<QString> &open,
                           PrintResult &result)
{
    if (!mervin::job::reading(output.path))
        return false;
    const QFileInfo destination(output.path);
    const QString key = mervin::fileKey(destination);
    if (open.contains(key) || !mervin::job::reserveDestinations({key})) {
        result.failure = PrintResult::Failure::DestinationOpen;
        return false;
    }
    if (key.isEmpty() || destination.isSymbolicLink()
        || (!output.pdf && !key.endsWith(QStringLiteral(".prn"), Qt::CaseInsensitive))
        || (result.consent && result.consent->key != key)) {
        result.failure = result.consent ? PrintResult::Failure::DestinationChanged
                                        : PrintResult::Failure::DestinationCheckFailed;
        return false;
    }
    if (result.consent)
        return true;

    // The picker cannot tell us which version it would have asked to overwrite.
    // Keep this snapshot through the question and the final locked replacement.
    result.consent = mervin::DestinationConsent::read(output.path, &result.error);
    if (!result.consent) {
        result.failure = PrintResult::Failure::Write;
        return false;
    }
    if (result.consent->key != key || QFileInfo(output.path).isSymbolicLink()) {
        result.failure = PrintResult::Failure::DestinationChanged;
        return false;
    }
    return !result.consent->exists;
}

// The most raster pixels one printed band holds. While Qt's PDF engine, which PDF
// output and CUPS printers use, draws a band, it holds about 8 bytes a pixel: the render
// (RGB888, or Grayscale8 once converted), the engine's ARGB32 copy, and its samples or
// soft mask. 2^24 pixels keep that near 135 MB on any sheet and quality, while a Letter
// or A4 sheet at 300 dpi (8.4 and 8.7 million pixels) still prints as one image. Qt's
// Windows engine keeps a sheet's images until the sheet ends, so there the budget bounds
// only the render and its conversion. Every band runs the page again, so a smaller
// budget costs time for little memory.
constexpr qint64 kPrintBandPixels = qint64(1) << 24;

// Prepares a whole page before starting it. Multi-band pages use a private raw
// spool so the application holds one band at a time. Once a sheet starts, Stop
// finishes its prepared bands before asking the backend to abort. A disk/driver
// failure can still leave part of a page, and submitted sheets cannot be retracted.
void printPages(QPrinter &printer, const std::shared_ptr<mervin::DocumentLifetime> &lifetime,
                const QList<int> &pages, int rotation, const mervin::printing::Settings &settings,
                const QString &printerName, bool liveDocument, PrintResult &result)
{
    namespace printing = mervin::printing;
    if (!mervin::job::printing(printerName)) {
        result.failure = PrintResult::Failure::Start;
        return;
    }
    // Asking here keeps a server that does not answer under the job's waiting notice.
    // On Windows a fresh native lookup avoids Qt's cached print devices.
    // A server that asks for a password gives no answer here, so the job goes on as it
    // did before this check.
    if (printer.outputFormat() == QPrinter::NativeFormat) {
        const QString queue = printer.printerName();
        auto state = printing::QueueState::Unavailable;
        printing::testing::checkpoint({printing::testing::Phase::CheckPrinter, 0, 0, queue},
                                      [&queue, &state] {
            state = printing::queueState(queue);
            return state != printing::QueueState::Unavailable;
        });
        if (state == printing::QueueState::Gone) {
            result.failure = PrintResult::Failure::PrinterGone;
            result.error = queue;
            return;
        }
        if (state == printing::QueueState::Unavailable) {
            result.failure = PrintResult::Failure::Start;
            return;
        }
    }
    const int resolution = printer.resolution();
    const int renderDpi = qMin(resolution, qMax(72, settings.qualityDpi));
    const QRectF printable = printer.pageLayout().paintRect(QPageLayout::Point);
    const auto cells = printing::sheetCells(printable, settings);
    // Black and white thresholds colours. Antialiasing would turn strokes thinner
    // than a raster pixel into light grays that the threshold drops.
    const bool antialias = settings.colourMode != printing::ColourMode::BlackAndWhite;
    // Runs `use` under a short document hold, which ends before any painting or
    // printer call. Does nothing once the job stopped or the document closed.
    const auto withDocument = [&](const auto &use) {
        if (liveDocument && !mervin::job::beginHolding())
            return;
        const auto release = qScopeGuard([liveDocument] {
            if (liveDocument)
                mervin::job::endHolding();
        });
        const Document::Hold hold(lifetime, mervin::job::stopped);
        if (hold.document())
            use(*hold.document());
    };
    QPainter painter;
    bool finished = false;
    bool started = false;
    // Call abort on the printer's owning worker before QPainter's fallback end.
    // Backends that cannot cancel return false. Neither outcome retracts paper.
    const auto cancel = qScopeGuard([&] {
        if (!finished && started)
            printing::testing::checkpoint({printing::testing::Phase::CancelJob,
                0, 0, {}, result.submittedPages}, [&] { return printer.abort(); });
    });
    for (int page : pages) {
        if (mervin::job::stopped())
            return;
        QSizeF pagePoints;
        int effectiveRotation = rotation;
        printing::RasterPlan plan;
        QList<QRect> bands;
        withDocument([&](const Document &document) {
            pagePoints = document.pageSize(page - 1);
            effectiveRotation = printing::pageRotation(pagePoints, rotation, settings);
            if (effectiveRotation == 90 || effectiveRotation == 270)
                pagePoints.transpose();
            plan = printing::rasterPlan(pagePoints, cells.value(0), settings, renderDpi);
            bands = printing::rasterBands(plan.source, kPrintBandPixels);
        });
        if (bands.isEmpty()) {
            if (!mervin::job::stopped()) {
                result.failure = PrintResult::Failure::Render;
                result.page = page;
            }
            return;
        }
        // The extra row overlaps the next band to cover Windows device rounding.
        const auto clip = [&bands](qsizetype index) {
            return index + 1 < bands.size() ? bands.at(index).adjusted(0, 0, 0, 1)
                                            : bands.at(index);
        };
        struct StoredBand {
            qint64 offset;
            QSize size;
            QImage::Format format;
        };
        QList<StoredBand> stored;
        QTemporaryFile spool;
        QImage single;
        const auto spoolFailure = [&] {
            result.failure = PrintResult::Failure::TemporaryFile;
            result.error = spool.errorString();
        };
        if (bands.size() > 1) {
            if (!mervin::job::writing(QDir::tempPath()))
                return;
            if (!spool.open()) {
                spoolFailure();
                return;
            }
        }
        for (qsizetype index = 0; index < bands.size(); ++index) {
            QImage band;
            withDocument([&](const Document &document) {
                if (!printing::testing::checkpoint(
                        {printing::testing::Phase::RenderBand, page, int(index)}))
                    return;
                band = document.renderPage(page - 1, plan.scale, effectiveRotation,
                                           clip(index), antialias);
            });
            if (mervin::job::stopped())
                return;
            const QImage prepared = printing::convertColour(band, settings.colourMode);
            band = {};
            if (prepared.isNull()) {
                result.failure = PrintResult::Failure::Render;
                result.page = page;
                return;
            }
            if (bands.size() == 1) {
                single = prepared;
            } else {
                stored.append({spool.pos(), prepared.size(), prepared.format()});
                if (!mervin::job::writing(QDir::tempPath()))
                    return;
                if (spool.write(reinterpret_cast<const char *>(prepared.constBits()),
                                prepared.sizeInBytes()) != prepared.sizeInBytes()) {
                    spoolFailure();
                    return;
                }
            }
            mervin::job::progressed();
        }
        if (spool.isOpen() && !spool.flush()) {
            spoolFailure();
            return;
        }
        if (!mervin::job::printing(printerName))
            return;
        for (qsizetype index = 0; index < bands.size(); ++index) {
            QImage prepared = single;
            if (spool.isOpen()) {
                const auto &saved = stored.at(index);
                prepared = QImage(saved.size, saved.format);
                if (prepared.isNull() || !spool.seek(saved.offset)
                    || spool.read(reinterpret_cast<char *>(prepared.bits()), prepared.sizeInBytes())
                        != prepared.sizeInBytes()) {
                    spoolFailure();
                    return;
                }
            }
            if (index == 0) {
                // Stop before a sheet begins discards it. Stop during begin/newPage
                // finishes the already prepared page, without further document access.
                if (mervin::job::stopped())
                    return;
                if (!painter.isActive()) {
                    if (!printing::testing::checkpoint({printing::testing::Phase::Begin, page},
                                                       [&] { return painter.begin(&printer); })) {
                        result.failure = PrintResult::Failure::Start;
                        return;
                    }
                    started = true;
                } else if (!printing::testing::checkpoint({printing::testing::Phase::NewPage, page},
                                                           [&] { return printer.newPage(); })) {
                    result.failure = PrintResult::Failure::NextPage;
                    return;
                }
            }
            const QRectF target = printing::rasterTarget(
                plan.destination, pagePoints, plan.scale,
                QRect(clip(index).topLeft(), prepared.size()));
            painter.save();
            painter.scale(resolution / 72.0, resolution / 72.0);
            if (!printer.fullPage())
                painter.translate(-printable.topLeft());
            // Render and prepare each band once, then reuse it in every equal cell.
            // Per-cell clips keep actual size and custom scale inside their slots.
            for (const QRectF &cell : cells) {
                printing::drawImage(painter, prepared,
                                    target.translated(cell.topLeft() - cells.first().topLeft()),
                                    cell, settings.colourMode);
            }
            painter.restore();
            if (index == 0) {
                ++result.submittedPages;
                printing::testing::checkpoint({printing::testing::Phase::PageSubmitted,
                    page, 0, {}, result.submittedPages});
            }
            printing::testing::checkpoint({printing::testing::Phase::BandDrawn, page, int(index)});
            mervin::job::progressed();
        }
    }
    if (!mervin::job::beginPrintingCommit(printerName)) {
        result.failure = PrintResult::Failure::End;
        return;
    }
    const bool ended = printing::testing::checkpoint({printing::testing::Phase::FinishJob},
                                                     [&] { return painter.end(); });
    mervin::job::endCommit();
    finished = ended;
    if (!ended)
        result.failure = PrintResult::Failure::End;
}

// The state of each output of a page tool, by path, as its job found it.
using OutputStates = QHash<QString, mervin::DestinationConsent>;

// `text` as a bidirectional isolate, so a path keeps its order in a right-to-left
// sentence.
QString isolated(const QString &text)
{
    return QChar(0x2068) + text + QChar(0x2069);
}

// The sentence `compose` makes of the file `name` in `folder` for `box`. QMessageBox
// wraps a translated sentence but clips an unbroken name or folder piece, so the
// folder wraps after its separators and a piece wider than half the screen is
// shortened in the middle (see fitFileSentence).
QString fileSentenceFor(QMessageBox &box, const mervin::FileSentence &compose,
                        const QString &name, const QString &folder)
{
    box.ensurePolished();
    return mervin::fitFileSentence(compose, name, QDir::toNativeSeparators(folder),
                                   box.fontMetrics(),
                                   qMax(1, box.screen()->availableGeometry().width() / 2));
}

// Says `compose` of the file `name` in `folder` in a box that blocks only `window`.
void tellInWindow(QWidget *window, QMessageBox::Icon icon, const QString &title,
                  const mervin::FileSentence &compose, const QString &name,
                  const QString &folder)
{
    const QPointer<QMessageBox> box(new QMessageBox(icon, title, QString(), QMessageBox::Ok,
                                                    window));
    box->setTextFormat(Qt::PlainText);
    box->setText(fileSentenceFor(*box, compose, name, folder));
    box->setWindowModality(Qt::WindowModal);
    box->exec();
    delete box.data(); // a Quit in another window may already have deleted its parent
}

} // namespace

struct MainWindow::PageToolResult
{
    PageOps::Status status = PageOps::Status::Failed;
    QString error;
    bool destinationOpen = false; // nothing written, as an output is open in a tab
    QStringList written;          // the files a split wrote
    // Every output's state, absent ones included, when some outputs already exist
    // and the run had no approval to replace them. Nothing was written.
    OutputStates toApprove;
    QString changed; // the output a split kept and stopped at, as it changed since the check
};

struct MainWindow::PageTool
{
    QString title;       // of its messages, such as "Rotate Pages"
    QString destination; // the folder it writes to, which its tab's wait bar names
    bool rememberPassword = true; // Split's retry password lives only in retained consent
    // The outputs' states that the user approved replacing, empty before any approval.
    OutputStates approved;
    // On the job's thread, with the password to open the source with and `approved`.
    std::function<PageToolResult(const QString &password, const OutputStates &approved)> work;
    // In the tab's window once the tool succeeded.
    std::function<void(MainWindow &window, TabPage &tab, const PageToolResult &result)> succeeded;
};

// Owns one page-tool attempt and its consent across tab moves. Passwords stay here
// only until a retry completes, consent is declined, or the source is replaced.
struct MainWindow::RetainedPageTool : QObject
{
    /// Captures the source identity before the worker starts.
    RetainedPageTool(TabPage *tab, std::shared_ptr<const PageTool> tool)
        : QObject(tab), page(tab), tool(std::move(tool)),
          source(tab->viewer()->document()->lifetime()), path(tab->path()), stamp(tab->source())
    {
        setObjectName(QStringLiteral("retainedPageTool"));
        page->installEventFilter(this);
        connect(page, &TabPage::stateChanged, this, [this] {
            if (!validSource())
                deleteLater();
            else
                schedule();
        });
        connect(page, &TabPage::waitingStopped, this, &QObject::deleteLater);
    }

    /// Rejects callbacks for another loaded document or a saved replacement.
    bool validSource() const
    {
        return page && page->viewer()->document()
            && page->viewer()->document()->lifetime() == source
            && page->path() == path && page->source() == stamp;
    }

    /// Starts a retry without changing the retained operation's identity.
    void run(QString supplied, bool prompted)
    {
        if (!validSource() || !page->isUsable()) {
            deleteLater();
            return;
        }
        ++generation; // invalidate callbacks queued for an earlier attempt
        queued = false;
        password = std::move(supplied);
        asked = prompted;
        result.reset();
        const auto answer = std::make_shared<PageToolResult>();
        TabPage::Operation operation;
        operation.destination = tool->destination;
        operation.work = [tool = tool, password = password, answer] {
            *answer = tool->work(password, tool->approved);
        };
        operation.finished = [self = QPointer<RetainedPageTool>(this), answer] {
            if (self) {
                self->result = answer;
                self->schedule();
            }
        };
        page->startOperation(std::move(operation));
    }

    /// Observes selection, owner changes and restoration without opening a modal in an event.
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::Show || event->type() == QEvent::Hide
            || event->type() == QEvent::ParentChange || event->type() == QEvent::WindowStateChange)
            schedule();
        return false;
    }

    /// Coalesces events without polling an inactive tab.
    void schedule()
    {
        if (scheduled)
            return;
        scheduled = true;
        QTimer::singleShot(0, this, [this] { scheduled = false; tryQueue(); });
    }

    /// Consent belongs only to the selected, visible source tab.
    bool canAsk(MainWindow *owner) const
    {
        return validSource() && page->isUsable() && owner && !owner->closeConfirmed_
            && !owner->hiddenToTray_ && owner->isVisible() && !owner->isMinimized()
            && !owner->recentActive_ && owner->currentTab() == page;
    }

    /// Queues completion through the current owner's ordinary tab-change queue.
    void tryQueue()
    {
        if (presenting)
            return;
        if (!validSource()) {
            deleteLater();
            return;
        }
        auto *owner = qobject_cast<MainWindow *>(page->window());
        if (owner != observedOwner) {
            disconnect(selectionChanged);
            if (observedOwner)
                observedOwner->removeEventFilter(this);
            observedOwner = owner;
            queued = false;
            ++generation;
            if (owner) {
                owner->installEventFilter(this);
                selectionChanged = connect(owner->tabs_, &QTabWidget::currentChanged,
                                            this, [this] { schedule(); });
            }
        }
        if (!owner || !result || queued || !page->isUsable())
            return;
        const bool consent = !result->toApprove.isEmpty()
            || (result->status == PageOps::Status::NeedsPassword && !asked);
        if (consent && !canAsk(owner))
            return;
        queued = true;
        const quint64 delivery = ++generation;
        owner->whenTabsCanChange([self = QPointer<RetainedPageTool>(this),
                                  owner = QPointer<MainWindow>(owner), delivery, consent] {
            if (!self || self->generation != delivery)
                return;
            self->queued = false;
            if (!owner || owner != self->page->window()
                || (consent && !self->canAsk(owner))) {
                self->schedule();
                return;
            }
            if (!self->validSource() || owner->closeConfirmed_
                || (owner->wm_ && owner->wm_->isClosing())) {
                self->deleteLater();
                return;
            }
            const auto result = self->result;
            if (!result)
                return;
            const auto tool = self->tool;
            const QString password = consent
                || (tool->rememberPassword && result->status == PageOps::Status::Ok)
                ? self->password : QString();
            self->presenting = true;
            const auto presented = qScopeGuard([self] {
                if (self)
                    self->presenting = false;
            });
            owner->finishPageTool(self->page, tool, password, self->asked, *result, self);
        });
    }

    QPointer<TabPage> page;
    std::shared_ptr<const PageTool> tool;
    std::shared_ptr<mervin::DocumentLifetime> source;
    QString path;
    mervin::SourceStamp stamp;
    QString password;
    bool asked = false;
    std::shared_ptr<PageToolResult> result;
    QPointer<MainWindow> observedOwner;
    QMetaObject::Connection selectionChanged;
    quint64 generation = 0;
    bool scheduled = false;
    bool queued = false;
    bool presenting = false;
};

/// Starts a new command and drops superseded consent for this tab.
void MainWindow::runPageTool(TabPage *tab, const std::shared_ptr<const PageTool> &tool,
                             const QString &password, bool asked)
{
    const auto previous = tab->findChildren<QObject *>(QStringLiteral("retainedPageTool"),
                                                      Qt::FindDirectChildrenOnly);
    for (QObject *pending : previous)
        delete pending;
    (new RetainedPageTool(tab, tool))->run(password, asked);
}

void MainWindow::finishPageTool(TabPage *tab, const std::shared_ptr<const PageTool> &tool,
                                const QString &password, bool asked,
                                const PageToolResult &result, RetainedPageTool *retained)
{
    const OperationScope operation(this);
    const QPointer<RetainedPageTool> request(retained);
    const QPointer<MainWindow> ownerGuard(this);
    bool retrying = false;
    const auto clear = qScopeGuard([&] { if (request && !retrying) delete request.data(); });
    // The boxes below run their own event loops, in which the tab can go.
    const QPointer<TabPage> page(tab);
    if (result.status == PageOps::Status::NeedsPassword && !asked && !hiddenToTray_) {
        const QPointer<QInputDialog> prompt(new QInputDialog(this));
        prompt->setWindowModality(Qt::WindowModal);
        prompt->setWindowTitle(tr("Password Required"));
        prompt->setLabelText(tr("Enter the document password:"));
        prompt->setTextEchoMode(QLineEdit::Password);
        const bool accepted = prompt->exec() == QDialog::Accepted;
        const QString supplied = prompt ? prompt->textValue() : QString();
        delete prompt.data();
        if (accepted && ownerGuard && request && request->canAsk(ownerGuard)) {
            retrying = true;
            request->run(supplied, true);
        }
        return;
    }
    // Outputs that exist and are not open in a tab. The tool wrote nothing yet.
    if (!result.toApprove.isEmpty()) {
        const int existing = int(std::count_if(result.toApprove.cbegin(), result.toApprove.cend(),
            [](const mervin::DestinationConsent &state) { return state.exists; }));
        // Yes approves the states the job found. The next run replaces each file
        // only if it is still in that state when its part commits.
        auto approved = std::make_shared<PageTool>(*tool);
        approved->approved = result.toApprove;
        const QString retry = password;
        const QPointer<MainWindow> self(this);
        const QPointer<QMessageBox> question(new QMessageBox(QMessageBox::Question, tool->title,
            QString(), QMessageBox::Yes | QMessageBox::No, this));
        question->setObjectName(QStringLiteral("pageToolReplace"));
        question->setTextFormat(Qt::PlainText);
        question->setDefaultButton(QMessageBox::No);
        question->setWindowModality(Qt::WindowModal);
        question->setText(fileSentenceFor(*question,
            [existing](const QString &, const QString &folder) {
                //: Asked after Split found that some of the files it would write, such as
                //: plan-002.pdf, already exist. %n is the number of those files, %1 the
                //: folder Split writes to. Nothing has been replaced yet. Yes replaces
                //: those files and writes the others; No writes no file.
                return tr("%n file(s) in %1 already exist. Replace them?", nullptr, existing)
                    .arg(folder);
            }, {}, tool->destination));
        const bool replace = question->exec() == QMessageBox::Yes;
        delete question.data();
        if (replace && self && request && request->canAsk(this)
            && !(wm_ && wm_->isClosing())) {
            retrying = true;
            request->tool = approved;
            request->run(retry, asked);
        }
        return;
    }
    // Terminal results need no retained consent or retry password, even while
    // their informational message runs a nested event loop.
    if (request)
        delete request.data();
    if (!result.changed.isEmpty()) {
        const QString name = QFileInfo(result.changed).fileName();
        const mervin::FileSentence kept = [](const QString &shown, const QString &) {
            //: Split checked each of its files before writing. %1 is the name of one that
            //: another program changed, created or removed before Split replaced it.
            //: Split left that file as it is and wrote none of the files after it. The
            //: files with lower numbers that Split wrote before stay.
            return tr("\"%1\" changed after Split checked it, so Split stopped without "
                      "replacing it.").arg(shown);
        };
        if (!hiddenToTray_)
            tellInWindow(this, QMessageBox::Warning, tool->title, kept, name, {});
        else if (wm_)
            wm_->notifyInTray(tool->title, kept(isolated(name), {}));
        return;
    }
    QString title = tr("Operation failed");
    QString failure;
    if (result.destinationOpen) {
        title = tool->title;
        failure = tr("The destination is open in a tab.");
    } else if (result.status == PageOps::Status::NeedsPassword) {
        failure = tr("A password is required.");
    } else if (result.status != PageOps::Status::Ok) {
        failure = tr("The operation failed.\n\n%1").arg(result.error);
    }
    if (!failure.isEmpty()) {
        if (!hiddenToTray_)
            tellInWindow(this, QMessageBox::Warning, title, failure);
        else if (wm_)
            wm_->notifyInTray(title, failure);
        return;
    }
    if (asked && tool->rememberPassword)
        page->setPassword(password);
    if (!hiddenToTray_)
        tool->succeeded(*this, *page, result);
}

QList<int> MainWindow::askPageRange(const QString &title, int pageCount)
{
    bool ok = false;
    // Lower case, since it sits inside the hint. PageRange::isAll() ignores case.
    const QString all = PageRange::allKeyword().toLower();
    const QString spec = QInputDialog::getText(
        this, title,
        //: %1 is the word for every page (PageRange "All"), %2 the page count.
        tr("Pages (e.g. \"%1\", \"1-%2\", \"1,3,5-9\"):").arg(all, QString::number(pageCount)),
        QLineEdit::Normal, all, &ok);
    if (!ok)
        return {};
    QString error;
    QList<int> pages;
    QSet<int> seen;
    for (int page : PageRange::parseAllowingAll(spec, pageCount, &error))
        if (!seen.contains(page)) {
            seen.insert(page);
            pages.append(page - 1);
        }
    if (pages.isEmpty())
        QMessageBox::warning(this, title, error);
    return pages;
}

void MainWindow::offerToOpen(const QString &path, const QString &password)
{
    const QPointer<MainWindow> self(this);
    const QPointer<QMessageBox> box(new QMessageBox(QMessageBox::Information,
                    //: Title of the message after a new file was written.
                    tr("Done"),
                    tr("Saved to:\n%1\n\nOpen it now?").arg(QDir::toNativeSeparators(path)),
                    QMessageBox::Yes | QMessageBox::No, this));
    box->setDefaultButton(QMessageBox::Yes);
    box->setWindowModality(Qt::WindowModal);
    const int answer = box->exec();
    delete box.data();
    if (self && answer == QMessageBox::Yes) {
        whenTabsCanChange([self, path, password] {
            if (self)
                self->openFile(path, false, -1, true, password);
        });
    }
}

void MainWindow::addSectionHeader(QMenu *menu, const QString &text)
{
    // QWidgetAction allows theme styling that native menu section labels lack.
    auto *label = new QLabel(menu);
    label->setObjectName(QStringLiteral("menuSectionHeader"));
    // No '&' escaping: a QLabel without a buddy shows ampersands literally
    // (doubling them rendered "Select && Annotate").
    label->setText(text);
    QFont f = label->font();
    f.setPointSizeF(f.pointSizeF() * 0.82);
    f.setWeight(QFont::DemiBold);
    f.setLetterSpacing(QFont::PercentageSpacing, 102);
    label->setFont(f);
    // Align with icons; QWidgetAction does not inherit QMenu::item padding.
    label->setContentsMargins(2, 7, 10, 3);
    label->setAttribute(Qt::WA_TransparentForMouseEvents, true);

    auto *wa = new QWidgetAction(menu);
    wa->setDefaultWidget(label);
    wa->setEnabled(false); // never selectable or hoverable
    menu->addAction(wa);
}

void MainWindow::createDocumentMenu()
{
    // applyActionIcons() refreshes the menu icons when the theme changes.
    documentMenu_ = new QMenu(documentButton_);
    documentMenu_->addAction(tr("&Rotate Pages"), this, &MainWindow::rotatePagesOp);
    documentMenu_->addAction(tr("&Delete Pages"), this, &MainWindow::deletePagesOp);
    documentMenu_->addAction(tr("&Extract Pages"), this, &MainWindow::extractPagesOp);
    documentMenu_->addAction(tr("Split All Pages into One File Each"), this,
                             &MainWindow::splitDocument);
    documentMenu_->addAction(tr("&Merge PDFs"), this, &MainWindow::mergeDocuments);
    documentMenu_->addSeparator();
    //: Menu item that opens the document's password and permission settings.
    documentMenu_->addAction(tr("&Security"), this, &MainWindow::openSecurity);
    // Save / Save as copy / Export with measurements live on the toolbar's
    // dropdown-only Save button (see createToolBar), not in this menu.

    documentButton_->setMenu(documentMenu_);
}

/// Freezes source credentials, write choices and approved destination contents for each attempt.
struct MainWindow::SecurityRequest
{
    QString source;
    QString password;
    QpdfService::Info info;
    QString infoError;
    std::optional<SecurityDialog::Request> action;
    std::optional<mervin::DestinationConsent> consent;
};

/// Returns metadata read by the worker or the write outcome and destination conflict.
struct MainWindow::SecurityResult
{
    enum class Destination { None, OpenTab, Confirm, Changed, CheckFailed };
    QpdfService::Status status = QpdfService::Status::Failed;
    QpdfService::Info info;
    QString error;
    Destination destination = Destination::None;
    std::optional<mervin::DestinationConsent> consent;
};

struct MainWindow::RetainedDialog : QObject
{
    RetainedDialog(TabPage *tab, const QString &name)
        : QObject(tab), page(tab)
    {
        setObjectName(name);
        tab->installEventFilter(this);
        connect(tab, &TabPage::stateChanged, this, [this] { schedule(); });
    }

    void deliver(std::function<void(MainWindow *)> action)
    {
        resume = std::move(action);
        schedule();
    }

    static void discard(TabPage *tab, const QString &name)
    {
        const auto pending = tab->findChildren<QObject *>(name, Qt::FindDirectChildrenOnly);
        for (QObject *object : pending)
            delete object;
    }

    /// Observes restoration and reparenting without handling UI inside those events.
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        switch (event->type()) {
        case QEvent::Show:
        case QEvent::Hide:
        case QEvent::ParentChange:
        case QEvent::WindowStateChange:
            if (page && (watched == page || watched == page->window()))
                schedule();
            break;
        default:
            break;
        }
        return false;
    }

    /// Coalesces real state changes into one attempt on the next GUI turn.
    void schedule()
    {
        if (scheduled || !resume)
            return;
        scheduled = true;
        QTimer::singleShot(0, this, [this] {
            scheduled = false;
            tryQueue();
        });
    }

    /// Returns the eligible current owner without selecting a tab or raising a window.
    MainWindow *eligibleOwner() const
    {
        auto *owner = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!owner || owner->closeConfirmed_ || !page->isUsable() || !page->isVisible()
            || owner->hiddenToTray_ || !owner->isVisible()
            || owner->isMinimized() || owner->recentActive_ || owner->currentTab() != page)
            return nullptr;
        return owner;
    }

    /// Enters the ordinary tab queue only while the retained form can be presented.
    void tryQueue()
    {
        if (!resume)
            return;
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (current != observedOwner) {
            disconnect(selectionChanged);
            if (observedOwner)
                observedOwner->removeEventFilter(this);
            observedOwner = current;
            queued = false;
            ++deliveryGeneration;
            if (current) {
                current->installEventFilter(this);
                selectionChanged = connect(current->tabs_, &QTabWidget::currentChanged,
                    this, [this] { schedule(); });
            }
        }
        if (!page || (current && current->closeConfirmed_)) {
            deleteLater();
            return;
        }
        auto *owner = eligibleOwner();
        if (!owner || queued)
            return;
        queued = true;
        const quint64 generation = ++deliveryGeneration;
        owner->whenTabsCanChange([self = QPointer<RetainedDialog>(this),
                                  owner = QPointer<MainWindow>(owner), generation] {
            if (!self || self->deliveryGeneration != generation)
                return;
            self->queued = false;
            if (!owner || self->eligibleOwner() != owner) {
                self->schedule();
                return;
            }
            if (owner->wm_ && owner->wm_->isClosing()) {
                self->deleteLater();
                return;
            }
            const auto resume = std::exchange(self->resume, {});
            resume(owner);
            if (self)
                self->deleteLater();
        });
    }

    QPointer<TabPage> page;
    std::function<void(MainWindow *)> resume;
    QPointer<MainWindow> observedOwner;
    QMetaObject::Connection selectionChanged;
    quint64 deliveryGeneration = 0;
    bool scheduled = false;
    bool queued = false;
};

/// Starts a background security-information read for the current usable tab.
void MainWindow::openSecurity()
{
    const OperationScope operation(this);
    TabPage *tab = currentTab();
    if (!tab || !tab->isUsable())
        return;
    RetainedDialog::discard(tab, QStringLiteral("securityRetainedChoices"));
    const auto request = std::make_shared<SecurityRequest>();
    request->source = tab->path();
    request->password = tab->password();
    runSecurity(tab, request, false);
}

/// Retains an accepted request and its exact consent until its current owner can start it.
void MainWindow::queueSecurityOperation(TabPage *tab,
                                         const std::shared_ptr<SecurityRequest> &request, bool asked)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || window->closeConfirmed_)
        return;
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request, asked] {
        QTimer::singleShot(0, page, [page, request, asked] {
            if (page)
                queueSecurityOperation(page, request, asked);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), request, asked, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            queueSecurityOperation(page, request, asked);
            return;
        }
        runSecurity(page, request, asked);
    });
}

/// Captures consent before source reads and validates it under the writer's publication lock.
void MainWindow::runSecurity(TabPage *tab, const std::shared_ptr<SecurityRequest> &request,
                              bool asked)
{
    auto *owner = qobject_cast<MainWindow *>(tab->window());
    if (!owner || !tab->isUsable() || owner->closeConfirmed_
        || (owner->wm_ && owner->wm_->isClosing()))
        return;
    const QSet<QString> open = openFileKeys(owner->wm_ ? owner->wm_->openTabPaths() : owner->tabPaths());
    const auto result = std::make_shared<SecurityResult>();
    TabPage::Operation operation;
    if (request->action)
        operation.destination = QFileInfo(request->action->output).absolutePath();
    operation.work = [request, result, open] {
        QpdfService service;
        if (!request->action) {
            result->status = service.readInfo(request->source, request->password,
                                              result->info, &result->error);
            return;
        }
        const auto &action = *request->action;
        result->consent = request->consent;
        if (!result->consent) {
            result->consent = mervin::DestinationConsent::read(action.output, &result->error);
            if (!result->consent) {
                result->destination = SecurityResult::Destination::CheckFailed;
                return;
            }
            // Open-tab keys are already in memory. Reject them before asking to
            // replace an existing file, without touching the source filesystem.
            if (open.contains(result->consent->key)) {
                result->destination = SecurityResult::Destination::OpenTab;
                return;
            }
            if (result->consent->exists) {
                result->destination = SecurityResult::Destination::Confirm;
                return;
            }
        }
        if (!mervin::job::reading(request->source)) {
            result->error = mervin::job::notRunError();
            return;
        }
        const QString source = mervin::fileKey(QFileInfo(request->source));
        if (!mervin::job::writing(QFileInfo(action.output).absolutePath())) {
            result->error = mervin::job::notRunError();
            return;
        }
        const QString destination = mervin::fileKey(QFileInfo(action.output));
        if (destination == source || open.contains(destination)
            || !mervin::job::reserveDestinations({destination})) {
            result->destination = SecurityResult::Destination::OpenTab;
            return;
        }
        const mervin::DestinationConsent consent = *result->consent;
        QString consentError;
        const auto mayCommit = [&] {
            const auto current = mervin::DestinationConsent::read(action.output, &consentError);
            if (!current) {
                result->destination = SecurityResult::Destination::CheckFailed;
                return false;
            }
            if (*current != consent) {
                result->destination = SecurityResult::Destination::Changed;
                return false;
            }
            return true;
        };
        if (action.action == SecurityDialog::Action::Encrypt) {
            result->status = service.encrypt(request->source, action.output, request->password,
                action.userPassword, action.ownerPassword, action.algorithm, action.permissions,
                &result->error, mayCommit);
        } else {
            result->status = service.decrypt(request->source, action.output, request->password,
                                             &result->error, mayCommit);
        }
        if (result->destination == SecurityResult::Destination::Changed)
            result->error.clear();
        else if (!consentError.isEmpty())
            result->error = consentError;
    };
    operation.finished = [page = QPointer<TabPage>(tab), request, result, asked] {
        if (page)
            deliverSecurity(page, request, result, asked);
    };
    tab->startOperation(std::move(operation));
}

/// Queues the worker result for its tab owner unless shutdown was confirmed.
void MainWindow::deliverSecurity(TabPage *tab, const std::shared_ptr<SecurityRequest> &request,
                                  const std::shared_ptr<SecurityResult> &result, bool asked)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || window->closeConfirmed_)
        return;
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request, result, asked] {
        QTimer::singleShot(0, page, [page, request, result, asked] {
            if (page)
                deliverSecurity(page, request, result, asked);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window),
                              request, result, asked, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            deliverSecurity(page, request, result, asked);
            return;
        }
        current->finishSecurity(page, request, result, asked);
    });
}

/// Selects the launching tab for questions and handles password retry or output opening.
void MainWindow::finishSecurity(TabPage *tab, const std::shared_ptr<SecurityRequest> &request,
                                 const std::shared_ptr<SecurityResult> &result, bool asked)
{
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> page(tab);
    if (closeConfirmed_ || (wm_ && wm_->isClosing()))
        return;
    std::shared_ptr<SecurityRequest> ready;
    if (!request->action) {
        ready = std::make_shared<SecurityRequest>(*request);
        ready->info = result->info;
        ready->infoError = result->status == QpdfService::Status::NeedsPassword
            ? SecurityDialog::tr("A password is required.")
            : result->status == QpdfService::Status::Ok ? QString() : result->error;
        // Housekeeping can unload the tab before this queued result arrives.
        // Keep completed information through unload and resume, without retaining
        // results superseded by another user operation on the busy tab.
        if (result->status == QpdfService::Status::Ok
            && (hiddenToTray_ || !tab->isUsable())
            && (!tab->isBusy() || tab->isUnloading())) {
            if (asked)
                page->setPassword(request->password);
            retainSecurityDialog(page, ready);
            return;
        }
    }
    if (!tab->isUsable())
        return;
    // A requested information dialog belongs to its tab, even after the user
    // selected another one while the read waited. Do not raise its window.
    if (!hiddenToTray_ && (!request->action || result->status != QpdfService::Status::Ok)) {
        recentActive_ = false;
        tabs_->setCurrentWidget(tab);
        if (!self || !page || !page->isUsable() || page->window() != self
            || closeConfirmed_ || (wm_ && wm_->isClosing()))
            return;
        updateForCurrentTab();
        if (!self || !page || !page->isUsable() || page->window() != self
            || closeConfirmed_ || (wm_ && wm_->isClosing()))
            return;
    }
    if (result->destination == SecurityResult::Destination::Confirm) {
        if (!request->action || !result->consent)
            return;
        if (hiddenToTray_ || !isVisible() || isMinimized() || currentTab() != page) {
            retainSecurityDialog(page, request);
            return;
        }
        // The question approves this exact background snapshot. Nested events
        // cannot refresh it while the user is deciding whether to replace it.
        const auto confirmed = std::make_shared<SecurityRequest>(*request);
        confirmed->consent = result->consent;
        const QPointer<QMessageBox> question(new QMessageBox(QMessageBox::Question,
            SecurityDialog::tr("Document Security"), QString(),
            QMessageBox::Yes | QMessageBox::No, this));
        question->setObjectName(QStringLiteral("securityReplace"));
        question->setTextFormat(Qt::PlainText);
        question->setDefaultButton(QMessageBox::No);
        question->setWindowModality(Qt::WindowModal);
        question->ensurePolished();
        // QMessageBox wraps the sentence but can clip an unbroken filename.
        // Keep both ends of the name and leave room for the icon and translated text.
        const QString name = QChar(0x2068) + mervin::elidedLabelText(question->fontMetrics(),
            QFileInfo(request->action->output).fileName(), Qt::ElideMiddle,
            qMax(1, question->screen()->availableGeometry().width() / 2)) + QChar(0x2069);
        //: %1 is the destination filename for a Security action or Print to file
        //: (PDF or printer output). Yes approves replacing only the version checked
        //: in the background. Nothing has been replaced yet. A changed file will
        //: require another decision.
        question->setText(SecurityDialog::tr("\"%1\" already exists. Replace it?").arg(name));
        const int answer = question->exec();
        delete question.data();
        if (!self || !page || !page->isUsable() || page->window() != self
            || closeConfirmed_ || hiddenToTray_
            || !isVisible() || isMinimized() || currentTab() != page) {
            if (page)
                retainSecurityDialog(page, request);
            return;
        }
        if (answer == QMessageBox::Yes)
            queueSecurityOperation(page, confirmed, asked);
        else
            queueSecurityDialog(page, request);
        return;
    }
    if (result->status == QpdfService::Status::NeedsPassword && !asked
        && !hiddenToTray_ && isVisible() && !isMinimized() && currentTab() == page) {
        const QPointer<QInputDialog> prompt(new QInputDialog(this));
        prompt->setWindowModality(Qt::WindowModal);
        prompt->setWindowTitle(tr("Password required"));
        //: %1 is the document's name. This asks for the password needed to open
        //: its contents, not the owner password that guards permission flags.
        prompt->setLabelText(tr("Enter the password for %1.").arg(page->tabTitle()));
        prompt->setTextEchoMode(QLineEdit::Password);
        const bool accepted = prompt->exec() == QDialog::Accepted;
        const QString password = prompt && accepted ? prompt->textValue() : QString();
        delete prompt.data();
        if (!self || !page || !page->isUsable() || page->window() != self
            || closeConfirmed_ || !accepted)
            return;
        const auto retry = std::make_shared<SecurityRequest>(*request);
        retry->password = password;
        // An absent output can reach a password prompt on its first attempt.
        // Preserve that attempt's consent instead of checking a newer file here.
        retry->consent = result->consent;
        queueSecurityOperation(page, retry, true);
        return;
    }
    if (result->status == QpdfService::Status::Ok && asked)
        page->setPassword(request->password);
    if (ready) {
        if (hiddenToTray_) {
            if (!ready->infoError.isEmpty() && wm_)
                wm_->notifyInTray(SecurityDialog::tr("Document Security"), ready->infoError);
            return;
        }
        showSecurityDialog(page, ready);
        return;
    }
    if (result->status == QpdfService::Status::Ok) {
        if (!hiddenToTray_)
            offerToOpen(request->action->output,
                request->action->action == SecurityDialog::Action::Encrypt
                    ? request->action->userPassword : QString());
        return;
    }
    QString failure;
    if (result->destination == SecurityResult::Destination::OpenTab)
        failure = tr("The destination is open in a tab.");
    else if (result->destination == SecurityResult::Destination::Changed) {
        //: The destination file or its contents changed during a Security action or
        //: Print to file. Nothing was replaced. Try again means repeating
        //: the action to check the destination and confirm any replacement.
        failure = SecurityDialog::tr("The destination changed. Try again to review it.");
    } else if (result->destination == SecurityResult::Destination::CheckFailed) {
        //: Nothing was replaced. Security reopens with the same choices.
        //: Print to file ends without reopening the dialog. The user must
        //: start Print again to retry or choose another output filename.
        failure = SecurityDialog::tr("Could not check the destination. Try again or choose another name.");
    } else if (result->status == QpdfService::Status::NeedsPassword)
        failure = SecurityDialog::tr("The correct password is required.");
    else {
        //: %1 is the reason the security copy could not be written.
        failure = SecurityDialog::tr("The operation failed.\n\n%1").arg(result->error);
    }
    const QString title = SecurityDialog::tr("Operation failed");
    if (hiddenToTray_) {
        if (wm_)
            wm_->notifyInTray(title, failure);
        return;
    }
    tellInWindow(this, QMessageBox::Warning, title, failure);
    if (self && page && page->isUsable())
        queueSecurityDialog(page, request);
}

/// Retains completed information or interrupted choices without keeping an old approval.
void MainWindow::retainSecurityDialog(TabPage *tab, const std::shared_ptr<SecurityRequest> &request)
{
    RetainedDialog::discard(tab, QStringLiteral("securityRetainedChoices"));
    auto *pending = new RetainedDialog(tab, QStringLiteral("securityRetainedChoices"));
    pending->deliver([tab, request](MainWindow *owner) { owner->showSecurityDialog(tab, request); });
}

/// Queues a retained information dialog or failed request in the surviving tab's window.
void MainWindow::queueSecurityDialog(TabPage *tab, const std::shared_ptr<SecurityRequest> &request)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || window->closeConfirmed_)
        return;
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request] {
        QTimer::singleShot(0, page, [page, request] {
            if (page)
                queueSecurityDialog(page, request);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window),
                              request, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            queueSecurityDialog(page, request);
            return;
        }
        current->showSecurityDialog(page, request);
    });
}

/// Edits retained choices in the current owner and starts the accepted worker write.
void MainWindow::showSecurityDialog(TabPage *tab, const std::shared_ptr<SecurityRequest> &request)
{
    auto *owner = qobject_cast<MainWindow *>(tab->window());
    if (!owner || !tab->isUsable() || owner->closeConfirmed_
        || (owner->wm_ && owner->wm_->isClosing()))
        return;
    if (owner != this) {
        queueSecurityDialog(tab, request);
        return;
    }
    if (hiddenToTray_)
        return;
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> page(tab);
    recentActive_ = false;
    tabs_->setCurrentWidget(tab);
    if (!self || !page || !page->isUsable() || page->window() != self)
        return;
    updateForCurrentTab();
    if (!self || !page || !page->isUsable() || page->window() != self)
        return;
    const QPointer<SecurityDialog> dialog(new SecurityDialog(request->source, request->info,
                                                request->infoError, request->action, this));
    dialog->setWindowModality(Qt::WindowModal);
    const bool accepted = dialog->exec() == QDialog::Accepted;
    const auto action = dialog && accepted ? dialog->request() : std::nullopt;
    delete dialog.data();
    if (!self || !page || !page->isUsable() || !action)
        return;
    const auto write = std::make_shared<SecurityRequest>(*request);
    write->action = action;
    write->consent.reset();
    queueSecurityOperation(page, write, false);
}

// Builds PDF output values while its caller protects the live document. Measurement
// preferences were captured beforehand, and no widget belongs to this work.
static std::vector<mervin::RenderMeasurement> renderMeasurements(
    const Document &document, const mervin::MeasureDoc &measurements)
{
    std::vector<mervin::RenderMeasurement> out;
    const MeasureModel overrides = measurements.overridesModel();
    std::unordered_map<int, std::array<double, 6>> matrices;
    for (const Measurement &mark : measurements.measurements) {
        if (mervin::job::stopped())
            break;
        if (mark.pts.size() < 2)
            continue;
        auto matrix = matrices.find(mark.page);
        if (matrix == matrices.end())
            matrix = matrices.emplace(mark.page, document.pagePointToPdfMatrix(mark.page)).first;
        const auto page = document.pageMeasurement(mark.page);
        const MeasureScale scale = mervin::measure::resolveScale(
            page, mark.pts.front(), overrides.override(mark.page));
        mervin::RenderMeasurement rendered;
        rendered.page = mark.page;
        rendered.kind = mark.kind;
        rendered.pts = mark.pts;
        rendered.hasLabelPos = mark.hasLabelPos;
        rendered.labelPos = mark.labelPos;
        rendered.label = mervin::formatMeasurementValue(
            mark.kind, mark.pts, scale, measurements.unit, measurements.precision);
        rendered.lineWidth = measurements.lineWidth;
        const auto &a = matrix->second;
        rendered.toPdf = mervin::Mat6{a[0], a[1], a[2], a[3], a[4], a[5]};
        out.push_back(std::move(rendered));
    }
    return out;
}

// Carries a copy worker outcome and destination conflicts to the owning window.
struct MainWindow::CopyResult
{
    enum class Conflict { None, Original, OpenTab };
    Conflict conflict = Conflict::None;
    bool success = false;
    QString error;
};

// Copies the tab's edits on a worker, optionally flattening its measurements.
void MainWindow::startCopy(TabPage *tab, const QString &destination, bool flatten)
{
    if (!tab || !tab->isUsable())
        return;
    ViewerWidget *viewer = tab->viewer();
    viewer->commitActiveFormEditor();
    viewer->commitActiveAnnotEditor();
    const mervin::MeasureDoc measurements = collectMeasureDoc(viewer);
    // Measurements the document could not read stay in the copy as they are.
    const bool keepStored = viewer->document()->measurementsUnreadable();
    const auto lifetime = viewer->document()->lifetime();
    const QString password = tab->password();
    const QString sourceKey = mervin::normalizePathKey(tab->canonicalPath());
    QSet<QString> open = openFileKeys(wm_ ? wm_->openTabPaths() : tabPaths());
    open.insert(sourceKey);
    const auto result = std::make_shared<CopyResult>();
    TabPage::Operation operation;
    operation.destination = QFileInfo(destination).absolutePath();
    operation.work = [lifetime, measurements, keepStored, password, sourceKey, open, destination,
                      flatten, result] {
        const QString folder = QFileInfo(destination).absolutePath();
        if (!mervin::job::writing(folder)) {
            result->error = mervin::job::notRunError();
            return;
        }
        const QString outputKey = mervin::fileKey(QFileInfo(destination));
        if (!flatten && outputKey == sourceKey) {
            result->conflict = CopyResult::Conflict::Original;
            return;
        }
        if (open.contains(outputKey) || !mervin::job::reserveDestinations({outputKey})) {
            result->conflict = CopyResult::Conflict::OpenTab;
            return;
        }
        if (!mervin::job::writing(QDir::tempPath())) {
            result->error = mervin::job::notRunError();
            return;
        }
        QTemporaryDir stage;
        if (!stage.isValid()) {
            result->error = QCoreApplication::translate(
                "mervin::DocumentOutput", "Could not create a temporary document.");
            return;
        }
        const QString live = stage.filePath(QStringLiteral("live.pdf"));
        const QString output = stage.filePath(QStringLiteral("output.pdf"));
        std::vector<mervin::RenderMeasurement> marks;
        {
            if (!mervin::job::beginHolding())
                return;
            // This guard runs after Hold releases its gate, including on failure.
            const auto release = qScopeGuard([] { mervin::job::endHolding(); });
            const Document::Hold hold(lifetime, mervin::job::stopped);
            Document *document = hold.document();
            if (!document) {
                result->error = mervin::job::notRunError();
                return;
            }
            if (flatten)
                marks = renderMeasurements(*document, measurements);
            if (!mervin::job::writing(stage.path())) {
                result->error = mervin::job::notRunError();
                return;
            }
            if (!document->savePdfTo(live, &result->error))
                return;
            mervin::job::progressed();
        }
        if (mervin::job::stopped())
            return;
        const auto written = flatten
            ? MeasureExport::flatten(live, output, marks, password, &result->error, keepStored)
            : keepStored ? MeasureExport::keepMervin(live, output, password, &result->error)
                         : MeasureExport::embedMervin(live, output, measurements, password,
                                                      &result->error);
        if (written == MeasureExport::Status::Ok && !mervin::job::stopped())
            result->success = mervin::DocumentOutput::replace(output, destination, &result->error);
    };
    operation.finished = [page = QPointer<TabPage>(tab), destination, password, flatten, result] {
        if (page)
            deliverCopy(page, destination, password, flatten, result);
    };
    tab->startOperation(std::move(operation));
}

// Queues copy completion in the surviving owner of its source tab.
void MainWindow::deliverCopy(TabPage *tab, const QString &destination, const QString &password,
                              bool flatten, const std::shared_ptr<CopyResult> &result)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window)
        return;
    const auto discarded = connect(window, &QObject::destroyed, page,
        [page, destination, password, flatten, result] {
            if (page)
                QTimer::singleShot(0, page, [page, destination, password, flatten, result] {
                    if (page)
                        deliverCopy(page, destination, password, flatten, result);
                });
        });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), destination, password,
                               flatten, result, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            deliverCopy(page, destination, password, flatten, result);
            return;
        }
        current->finishCopy(destination, password, flatten, *result);
    });
}

// Reports copy failure or offers the completed file from the current window.
void MainWindow::finishCopy(const QString &destination, const QString &password, bool flatten,
                            const CopyResult &result)
{
    const OperationScope operation(this);
    //: Title of messages about exporting with measurements.
    const QString title = flatten ? tr("Export") : tr("Save as Copy");
    QString error;
    if (result.conflict == CopyResult::Conflict::Original) {
        //: "Save edits" is a command in the Save menu. Use its translation here.
        error = tr("Choose a different file name - use Save edits to write back to "
                   "the original.");
    } else if (result.conflict == CopyResult::Conflict::OpenTab) {
        error = tr("The destination is open in a tab.");
    } else if (!result.success) {
        error = flatten ? tr("Could not export:\n%1").arg(result.error)
                        : tr("Could not save:\n%1").arg(result.error);
    }
    if (!error.isEmpty()) {
        if (hiddenToTray_) {
            if (wm_)
                wm_->notifyInTray(title, error);
        } else {
            tellInWindow(this, QMessageBox::Warning, title, error);
        }
    } else if (!hiddenToTray_) {
        offerToOpen(destination, password);
    }
}

// Captures the source tab across the destination picker and starts its copy job.
void MainWindow::saveAsCopy()
{
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> tab(currentTab());
    if (!tab || !tab->isUsable())
        return;
    const QFileInfo source(tab->path());
    const QString suggested = source.absolutePath() + QLatin1Char('/') + source.completeBaseName()
                              + QStringLiteral("-copy.pdf");
    const QString destination = QFileDialog::getSaveFileName(
        this, tr("Save as Copy"), suggested,
        //: File type filter. Keep the pattern in parentheses.
        tr("PDF documents (*.pdf)"));
    if (!destination.isEmpty() && self && tab && tab->isUsable())
        startCopy(tab, destination, false);
}

mervin::MeasureDoc MainWindow::collectMeasureDoc(ViewerWidget *viewer) const
{
    return viewer ? viewer->measurementDocument() : mervin::MeasureDoc{};
}

std::vector<mervin::RenderMeasurement> MainWindow::collectRenderMeasurements(ViewerWidget *viewer) const
{
    return viewer && viewer->document()
        ? renderMeasurements(*viewer->document(), collectMeasureDoc(viewer))
        : std::vector<mervin::RenderMeasurement>{};
}


// Dispatches the current tab Save through the common background-save entry point.
void MainWindow::saveMeasurements()
{
    saveTab(currentTab(), {});
}

// Starts Save for a usable loaded tab or retained recovery and queues owner delivery.
void MainWindow::saveTab(TabPage *tab, std::function<void(TabPage::SaveResult)> completion)
{
    if (!tab || tab->isBusy()) {
        if (completion)
            completion(TabPage::SaveResult::Failed);
        return;
    }
    const QPointer<TabPage> page(tab);
    TabPage::SaveCallbacks callbacks;
    callbacks.changed = [page](auto valid, auto answer) {
        askSaveReplacement(page, std::move(valid), std::move(answer));
    };
    callbacks.finished = [page, completion = std::move(completion)](const auto &result) {
        if (completion)
            completion(result.result);
        if (page)
            deliverSave(page, result);
    };
    tab->startSave(std::move(callbacks));
}

// Asks the current owner to approve a changed source only while its checkpoint is valid.
void MainWindow::askSaveReplacement(QPointer<TabPage> page, std::function<bool()> valid,
                                     std::function<void(bool)> answer)
{
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || !valid()) {
        answer(false);
        return;
    }
    // A moved tab survives its old window, whose pending queue is discarded.
    const auto discarded = connect(window, &QObject::destroyed, page, [page, valid, answer] {
        QTimer::singleShot(0, page, [page, valid, answer] {
            if (page && valid())
                askSaveReplacement(page, valid, answer);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window),
                               valid = std::move(valid), answer = std::move(answer), discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || !valid()) {
            answer(false);
            return;
        }
        if (current != owner) {
            askSaveReplacement(page, valid, answer);
            return;
        }
        if (current->hiddenToTray_) {
            answer(false);
            return;
        }
        const OperationScope operation(current);
        const QPointer<QMessageBox> prompt(new QMessageBox(
            QMessageBox::Question, tr("File changed"),
            //: %1 is the file name.
            tr("%1 changed on disk since it was opened. Replace it with your edited copy?")
                .arg(page->tabTitle()),
            QMessageBox::Yes | QMessageBox::Cancel, current));
        prompt->setWindowModality(Qt::WindowModal);
        prompt->setDefaultButton(QMessageBox::Cancel);
        const bool replace = prompt->exec() == QMessageBox::Yes;
        delete prompt.data();
        answer(replace && valid() && page && page->window() == owner);
    });
}

// Delivers terminal Save status in the surviving owner of the source tab.
void MainWindow::deliverSave(QPointer<TabPage> page, const TabPage::SaveCompletion &result)
{
    if (!page || page->saveGeneration() != result.generation)
        return;
    if (result.result == TabPage::SaveResult::Stopped
        || result.result == TabPage::SaveResult::Canceled)
        return;
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window)
        return;
    const auto discarded = connect(window, &QObject::destroyed, page, [page, result] {
        QTimer::singleShot(0, page, [page, result] {
            if (page)
                deliverSave(page, result);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), result, discarded] {
        disconnect(discarded);
        if (!page || page->saveGeneration() != result.generation)
            return;
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current)
            return;
        if (current != owner) {
            deliverSave(page, result);
            return;
        }
        if (result.result == TabPage::SaveResult::Saved) {
            if (!current->hiddenToTray_ && current->currentTab() == page) {
                current->updateForCurrentTab();
                //: Status bar text. %1 is the saved file's path.
                if (owner && page && owner->currentTab() == page)
                    owner->statusInfo_->setText(tr("Saved %1").arg(QDir::toNativeSeparators(page->path())));
            }
            return;
        }
        if (result.error.isEmpty())
            return;
        QString error;
        if (result.originalSaved) {
            //: The original file was replaced successfully, but reading it again
            //: failed. The retained edited copy may still be loading for recovery.
            error = tr("The file was saved, but could not be reopened.");
        } else {
            error = tr("Could not save:\n%1").arg(result.error);
        }
        if (result.originalSaved && page->isLoaded()) {
            error = tr("The file was saved, but could not be reopened. The edited copy remains open.");
        } else if (page->hasRecoverySnapshot()) {
            //: %1 describes the Save or reopening result, %2 is the retained copy,
            //: and %3 is a recovery error.
            error = tr("%1\nEdited document retained at %2.\n%3")
                .arg(error, QDir::toNativeSeparators(page->recoveryPath()), QString());
        }
        const OperationScope operation(current);
        if (current->hiddenToTray_) {
            if (current->wm_)
                current->wm_->notifyInTray(tr("Save"), error);
        } else {
            tellInWindow(current, QMessageBox::Warning, tr("Save"), error);
        }
    });
}


int MainWindow::askClose(TabPage *tab)
{
    const OperationScope operation(this);
    const QPointer<TabPage> page(tab);
    const QPointer<MainWindow> window(this);
    // Active editors can contain text that has not emitted an edit signal yet.
    if (tab->isUsable()) {
        auto *viewer = tab->viewer();
        viewer->commitActiveFormEditor();
        if (!page || !window)
            return QMessageBox::Discard;
        viewer->commitActiveAnnotEditor();
        if (!page || !window)
            return QMessageBox::Discard;
    }
    if (!tab->hasUnsavedEdits())
        return QMessageBox::Discard;
    const QPointer<QMessageBox> box(new QMessageBox(QMessageBox::Question, tr("Unsaved changes"),
                    //: %1 is the file name.
                    tr("Save changes to %1?").arg(tab->tabTitle()),
                    QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel, this));
    box->setDefaultButton(QMessageBox::Save);
    box->setWindowModality(Qt::WindowModal);
    // Qt names this button after the platform ("Discard", or "Close without
    // Saving" on GNOME). Say what it does, in the app's own catalogs.
    //: Button in the unsaved-changes question. Closes the document and loses the
    //: changes made since it was last saved. The file on disk stays as it is.
    box->button(QMessageBox::Discard)->setText(tr("Don't save"));
    closeQuestion_ = box; // External installer cancellation can dismiss this exact question.
    const int answer = box->exec();
    delete box.data();
    return answer;
}

// Explains flattened output, then starts export for the guarded source tab.
void MainWindow::exportMeasuredCopy()
{
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> tab(currentTab());
    if (!tab || !tab->isUsable())
        return;
    if (!tab->viewer()->hasMeasurements()) {
        QMessageBox::information(this, tr("Export with Measurements"),
                                 tr("There are no measurements to export. Add measurements first."));
        return;
    }
    const QPointer<ExportMeasureDialog> dialog = new ExportMeasureDialog(this);
    const bool accepted = dialog->exec() == QDialog::Accepted;
    delete dialog.data();
    if (!accepted || !self || !tab || !tab->isUsable())
        return;
    const QFileInfo source(tab->path());
    const QString suggested = source.absolutePath() + QLatin1Char('/') + source.completeBaseName()
                              + QStringLiteral("-measured.pdf");
    const QString destination = QFileDialog::getSaveFileName(
        this, tr("Export with Measurements"), suggested, tr("PDF documents (*.pdf)"));
    if (!destination.isEmpty() && self && tab && tab->isUsable())
        startCopy(tab, destination, true);
}

// Captures the selected page tool choices and starts a protected tab operation.
void MainWindow::rotatePagesOp()
{
    const OperationScope operation(this);
    TabPage *t = currentTab();
    ViewerWidget *v = currentViewer();
    if (!t || !v)
        return;
    const QList<int> pages = askPageRange(tr("Rotate Pages"), v->pageCount());
    if (pages.isEmpty())
        return;
    // "180°" is a number and a unit symbol, so it is not translated.
    const QStringList angles{tr("90° clockwise"), QStringLiteral("180°"),
                             tr("90° counter-clockwise")};
    bool ok = false;
    const QString choice = QInputDialog::getItem(this, tr("Rotate Pages"), tr("Rotation:"), angles,
                                                 0, false, &ok);
    if (!ok)
        return;
    const int angle = choice == angles[1] ? 180 : (choice == angles[2] ? 270 : 90);

    const QFileInfo fi(t->path());
    const QString out = QFileDialog::getSaveFileName(
        this, tr("Save Rotated Copy"),
        fi.absolutePath() + QLatin1Char('/') + fi.completeBaseName() + QStringLiteral("-rotated.pdf"),
        tr("PDF documents (*.pdf)"));
    if (out.isEmpty())
        return;
    // Only the tab waits. qpdf reads the file on disk and writes the copy in the
    // background.
    auto tool = std::make_shared<PageTool>();
    tool->title = tr("Rotate Pages");
    tool->destination = QFileInfo(out).absolutePath();
    // The file picker asked before replacing the copy, so Rotate needs no approval.
    tool->work = [in = t->path(), out, pages, angle,
                  open = openFileKeys(wm_ ? wm_->openTabPaths() : tabPaths())](
                     const QString &password, const OutputStates &) {
        PageToolResult result;
        // Copy tools must not replace a file open in a tab.
        const QString key = mervin::fileKey(QFileInfo(out));
        if (open.contains(key) || !mervin::job::reserveDestinations({key}))
            result.destinationOpen = true;
        else
            result.status = PageOps::rotatePages(in, out, pages, angle, true, password,
                                                 &result.error);
        return result;
    };
    tool->succeeded = [out](MainWindow &window, TabPage &tab, const PageToolResult &) {
        window.offerToOpen(out, tab.password()); // output keeps the source's encryption
    };
    runPageTool(t, tool, t->password(), false);
}

void MainWindow::deletePagesOp()
{
    // The page being read is the one most often deleted, so it is the first row.
    if (ViewerWidget *v = currentViewer())
        pagesDialog(mervin::ExtractPlan::Mode::Delete, v->currentPage());
}

void MainWindow::extractPagesOp()
{
    pagesDialog(mervin::ExtractPlan::Mode::Extract, std::nullopt);
}

// The probe and failed-attempt choices travel with their tab. Only the worker
// mutates a running result, published through TabPage's job mutex before delivery.
struct MainWindow::PagesJob
{
    mervin::ExtractDialog::Source source;
    std::optional<mervin::ExtractDialog::Choices> choices;
    mervin::ExtractPlan::Job output;
    bool writing = false;
    bool succeeded = false;
};

/// Captures the launching tab and starts its source probe before opening the editor.
void MainWindow::pagesDialog(mervin::ExtractPlan::Mode mode, std::optional<int> seedPage)
{
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> tab(currentTab());
    if (!tab || !tab->isUsable())
        return;
    tab->viewer()->commitActiveFormEditor();
    if (!self || !tab || !tab->isUsable())
        return;
    tab->viewer()->commitActiveAnnotEditor();
    if (!self || !tab || !tab->isUsable())
        return;
    auto job = std::make_shared<PagesJob>();
    auto &source = job->source;
    source.mode = mode;
    source.path = tab->path();
    source.canonicalPath = tab->canonicalPath();
    source.password = tab->password();
    source.viewerPageCount = tab->viewer()->pageCount();
    source.seedPage = seedPage;
    source.hasUnsavedEdits = tab->hasUnsavedEdits();
    source.openWhenDone = settings_.extractOpenWhenDone;
    runPagesJob(tab, job, false);
}

/// Runs a source probe or accepted page plan as a tab-owned worker operation.
void MainWindow::runPagesJob(TabPage *tab, const std::shared_ptr<PagesJob> &result, bool write)
{
    if (!tab || !tab->isUsable())
        return;
    auto *owner = qobject_cast<MainWindow *>(tab->window());
    if (!owner)
        return;
    const QSet<QString> open = openFileKeys(owner->wm_ ? owner->wm_->openTabPaths()
                                                     : owner->tabPaths());
    result->writing = write;
    result->succeeded = false;
    TabPage::Operation operation;
    operation.destination = QFileInfo(write ? result->output.path : result->source.path).absolutePath();
    operation.work = [result, open, write] {
        using Dialog = mervin::ExtractDialog;
        auto &source = result->source;
        if (!write) {
            source.probe = Dialog::probeSource(source.path, source.password);
            return;
        }
        auto &choices = *result->choices;
        choices.failure = Dialog::Choices::Failure::Write;
        choices.error = mervin::job::notRunError();
        const QString folder = QFileInfo(result->output.path).absolutePath();
        if (!mervin::job::writing(folder))
            return;
        const QString key = mervin::fileKey(QFileInfo(result->output.path));
        // The source may have been redirected while the dialog was open. Its
        // current target must remain protected even when the tab owns the old key.
        if (!mervin::job::reading(source.path))
            return;
        const QString sourceKey = mervin::fileKey(QFileInfo(source.path));
        if (mervin::job::stopped())
            return;
        if (key == sourceKey) {
            choices.failure = Dialog::Choices::Failure::Source;
            choices.error.clear();
            return;
        }
        if (open.contains(key) || !mervin::job::reserveDestinations({key})) {
            choices.failure = Dialog::Choices::Failure::Destination;
            choices.error.clear();
            return;
        }
        const int oldCount = source.probe.status == PageOps::Status::Ok
            ? source.probe.pageCount : source.viewerPageCount;
        // Verification belongs here even if the row was absent. The source may
        // have changed since the first probe while the user chose its pages.
        Dialog::Probe probe;
        probe.status = PageOps::probe(source.path, &probe.pageCount, choices.password, &probe.error);
        if (probe.status == PageOps::Status::Ok)
            probe.password = choices.password;
        source.probe = probe;
        if (probe.status != PageOps::Status::Ok) {
            choices.failure = probe.status == PageOps::Status::NeedsPassword
                ? Dialog::Choices::Failure::Password : Dialog::Choices::Failure::Read;
            choices.error = probe.error;
            return;
        }
        if (probe.pageCount != oldCount) {
            choices.failure = Dialog::Choices::Failure::ChangedCount;
            choices.error.clear();
            return;
        }
        // Use page indices captured on the GUI thread. A language change cannot
        // change the meaning of a localized range while this worker runs.
        const auto job = result->output;
        if (mervin::job::stopped())
            return;
        int failedInput = -1; // 0 when the source could not be read
        const PageOps::Status status = job.mode == mervin::ExtractPlan::Mode::Delete
            ? PageOps::deletePages(source.path, job.path, job.pages, choices.password,
                                   &choices.error, &failedInput)
            : PageOps::merge({PageOps::MergeInput{source.path, job.pages, choices.password}},
                             job.path, &choices.error, &failedInput);
        result->succeeded = status == PageOps::Status::Ok;
        if (!result->succeeded)
            choices.failure = status == PageOps::Status::NeedsPassword
                ? Dialog::Choices::Failure::Password
                : failedInput == 0 ? Dialog::Choices::Failure::Read
                                   : Dialog::Choices::Failure::Write;
    };
    operation.finished = [page = QPointer<TabPage>(tab), result] {
        if (page)
            queuePagesResult(page, result);
    };
    tab->startOperation(std::move(operation));
}

/// Routes completed page work through the surviving tab owner and close guards.
void MainWindow::queuePagesResult(TabPage *tab, const std::shared_ptr<PagesJob> &result)
{
    const QPointer<TabPage> page(tab);
    const QPointer<MainWindow> owner(qobject_cast<MainWindow *>(tab->window()));
    if (!owner)
        return;
    const auto discarded = connect(owner, &QObject::destroyed, page, [page, result] {
        if (page)
            QTimer::singleShot(0, page, [page, result] {
                if (page)
                    queuePagesResult(page, result);
            });
    });
    owner->whenTabsCanChange([page, owner, result, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            queuePagesResult(page, result);
            return;
        }
        if (page->isUsable())
            current->finishPagesJob(page, result);
    });
}

/// Opens accepted output or restores failed choices in the launching tab context.
void MainWindow::finishPagesJob(TabPage *tab, const std::shared_ptr<PagesJob> &result)
{
    const OperationScope operation(this);
    const QPointer<MainWindow> self(this);
    const QPointer<TabPage> page(tab);
    if (result->writing && result->succeeded) {
        if (!result->source.probe.password.isEmpty())
            page->setPassword(result->source.probe.password);
        statusBar()->showMessage(mervin::ExtractPlan::doneText(result->output), 5000);
        // Both modes keep the source's encryption, so the password that read it opens the copy.
        if (result->choices->openWhenDone && !hiddenToTray_)
            openFile(result->output.path, false, -1, true, result->source.probe.password);
        return;
    }
    if (hiddenToTray_) {
        if (result->writing && wm_)
            wm_->notifyInTray(tr("Operation failed"),
                mervin::ExtractDialog::failureText(*result->choices, result->source.mode));
        return;
    }
    auto source = result->source;
    source.doc = page->viewer()->document();
    source.engine = engine_;
    source.hasUnsavedEdits = page->hasUnsavedEdits();
    source.openPaths = wm_ ? wm_->openTabPaths() : tabPaths();
    const QPointer<mervin::ExtractDialog> dialog =
        new mervin::ExtractDialog(source, this, result->choices);
    dialog->setWindowModality(Qt::WindowModal);
    const bool accepted = dialog->exec() == QDialog::Accepted;
    if (!self || !page || !dialog) {
        delete dialog.data();
        return;
    }
    if (!accepted) {
        delete dialog.data();
        return;
    }
    result->choices = dialog->choices();
    result->output = dialog->job();
    delete dialog.data();
    if (result->choices->openWhenDone != settings_.extractOpenWhenDone) {
        settings_.extractOpenWhenDone = result->choices->openWhenDone;
        settings_.save();
    }
    runPagesJob(page, result, true);
}

// Captures split choices. The job reserves every output and finds the existing ones,
// which the window asks to replace, before it writes any file.
void MainWindow::splitDocument()
{
    const OperationScope operation(this);
    const QPointer<TabPage> t(currentTab());
    if (!t || !t->isUsable())
        return;
    const auto source = t->viewer()->document()->lifetime();
    const QString dir = QFileDialog::getExistingDirectory(this, tr("Choose Output Folder"),
                                                          QFileInfo(t->path()).absolutePath());
    if (dir.isEmpty() || !t || !t->isUsable()
        || t->viewer()->document()->lifetime() != source)
        return;
    // Only the tab waits. qpdf reads the file on disk and writes the pages in the
    // background.
    auto tool = std::make_shared<PageTool>();
    //: Title of the action that saves each PDF page as a separate file. Split is
    //: an action, not an adjective describing pages that have already been split.
    tool->title = tr("Split Pages");
    tool->rememberPassword = false;
    tool->destination = dir;
    tool->work = [in = t->path(), dir, base = QFileInfo(t->path()).completeBaseName(),
                  open = openFileKeys(wm_ ? wm_->openTabPaths() : tabPaths())](
                     const QString &password, const OutputStates &approved) {
        PageToolResult result;
        // Each output's state before the first write, which its commit must still find.
        OutputStates checked;
        // Copy tools must not replace a file open in a tab, and Split replaces no
        // other file the user has not approved.
        const auto mayWrite = [&result, &open, &dir, &approved, &checked](
                                  const QStringList &outputs) {
            // Resolving an output's canonical path can wait on its drive too.
            if (!mervin::job::writing(dir)) {
                result.error = mervin::job::notRunError();
                return false;
            }
            QSet<QString> keys;
            for (const QString &output : outputs) {
                const QString key = mervin::fileKey(QFileInfo(output));
                keys.insert(key);
                result.destinationOpen = result.destinationOpen || open.contains(key);
            }
            if (!result.destinationOpen && !mervin::job::stopped())
                result.destinationOpen = !mervin::job::reserveDestinations(keys);
            if (result.destinationOpen)
                return false;
            // An approved output keeps the state the question showed, so a change
            // since then shows at its commit, as in Merge. Others are read now, which
            // also covers a source that gained pages since the question.
            bool unapproved = false;
            for (const QString &output : outputs) {
                if (const auto state = approved.constFind(output); state != approved.cend()) {
                    checked.insert(output, *state);
                    continue;
                }
                QString error;
                const auto state = mervin::DestinationConsent::read(output, &error);
                if (!state) {
                    result.error = QFileInfo(output).fileName() + QStringLiteral(": ") + error;
                    return false;
                }
                unapproved = unapproved || state->exists;
                checked.insert(output, *state);
            }
            if (unapproved)
                result.toApprove = checked;
            return !unapproved;
        };
        // Runs under the output's destination lock, after its part is flushed.
        const auto mayCommit = [&result, &checked](const QString &output) {
            QString error;
            const auto current = mervin::DestinationConsent::read(output, &error);
            if (!current) {
                result.error = QFileInfo(output).fileName() + QStringLiteral(": ") + error;
                return false;
            }
            if (*current != checked.value(output)) {
                result.changed = output;
                return false;
            }
            return true;
        };
        QString splitError;
        result.status = PageOps::split(in, dir, base, password, &result.written, &splitError,
                                       mayWrite, mayCommit);
        // A refused commit throws the generic step error. Keep the reason found here.
        if (result.error.isEmpty() && result.changed.isEmpty())
            result.error = splitError;
        return result;
    };
    tool->succeeded = [dir](MainWindow &window, TabPage &, const PageToolResult &result) {
        // The English catalog supplies "file" and "files" for "%n file(s)".
        //: Title of the action that saves each PDF page as a separate file. Split is
        //: an action, not an adjective describing pages that have already been split.
        tellInWindow(&window, QMessageBox::Information, tr("Split Pages"),
                     //: %1 is the folder the files were written to.
                     tr("Wrote %n file(s) to:\n%1", nullptr, int(result.written.size()))
                         .arg(QDir::toNativeSeparators(dir)));
    };
    runPageTool(t, tool, t->password(), false);
}

/// Captures the probed plan, output path and replacement consent independently of its dialog.
struct MainWindow::MergeRequest
{
    mervin::MergePlan plan;
    QString output;
    mervin::DestinationConsent consent;
};

/// Returns the worker outcome and the input or destination that blocked it.
struct MainWindow::MergeResult
{
    PageOps::Status status = PageOps::Status::Failed;
    QString error;
    int failedIndex = -1;
    mervin::MergeDialog::Conflict conflict = mervin::MergeDialog::Conflict::None;
};

/// Opens Merge for the current usable tab.
void MainWindow::mergeDocuments()
{
    TabPage *tab = currentTab();
    if (tab && tab->isUsable())
        showMergeDialog(tab);
}

/// Edits a fresh or failed plan in its launching tab and current owner.
void MainWindow::showMergeDialog(TabPage *tab, const std::shared_ptr<MergeRequest> &request,
                                 const std::shared_ptr<MergeResult> &result)
{
    const OperationScope operation(this);
    const QPointer<MainWindow> owner(this);
    const QPointer<TabPage> page(tab);
    if (!tab->isUsable() || closeConfirmed_ || (wm_ && wm_->isClosing()))
        return;
    if (hiddenToTray_) {
        if (result && wm_)
            wm_->notifyInTray(mervin::MergeDialog::tr("Merge PDFs"), mervin::MergeDialog::failureSummary(
                request->plan, request->output, result->failedIndex, result->conflict,
                result->error));
        return;
    }
    // Reopening the failed plan belongs to its launching tab, even if the user
    // selected another one while the write waited.
    recentActive_ = false;
    tabs_->setCurrentWidget(tab);
    if (!owner || !page || !page->isUsable() || page->window() != owner
        || closeConfirmed_ || (wm_ && wm_->isClosing()))
        return;
    updateForCurrentTab();
    if (!owner || !page || !page->isUsable() || page->window() != owner
        || closeConfirmed_ || (wm_ && wm_->isClosing()))
        return;
    const QPointer<mervin::MergeDialog> dialog(request
        ? new mervin::MergeDialog(request->plan, request->output, result->error,
                                  result->failedIndex, result->conflict, this)
        : new mervin::MergeDialog(tab->path(), tab->viewer()->pageCount(), tab->password(), this));
    dialog->setWindowModality(Qt::WindowModal);
    dialog->setOpenFiles(wm_ ? wm_->openTabPaths() : tabPaths());
    const bool accepted = dialog->exec() == QDialog::Accepted;
    std::shared_ptr<MergeRequest> next;
    if (dialog && accepted) {
        next = std::make_shared<MergeRequest>();
        next->plan = dialog->plan();
        next->output = dialog->outputPath();
        next->consent = dialog->outputConsent();
    }
    delete dialog.data();
    if (next && owner && page && page->isUsable())
        queueMergeOperation(page, next);
}

/// Keeps an accepted plan and destination snapshot queued across a pending session outcome.
void MainWindow::queueMergeOperation(TabPage *tab, const std::shared_ptr<MergeRequest> &request)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || window->closeConfirmed_)
        return;
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request] {
        QTimer::singleShot(0, page, [page, request] {
            if (page)
                queueMergeOperation(page, request);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), request, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            queueMergeOperation(page, request);
            return;
        }
        runMerge(page, request);
    });
}

/// Checks identities, reserves output and revalidates replacement consent on the tab worker.
void MainWindow::runMerge(TabPage *tab, const std::shared_ptr<MergeRequest> &request)
{
    auto *owner = qobject_cast<MainWindow *>(tab->window());
    if (!owner || !tab->isUsable() || owner->closeConfirmed_
        || (owner->wm_ && owner->wm_->isClosing()))
        return;
    const auto open = openFileKeys(owner->wm_ ? owner->wm_->openTabPaths() : owner->tabPaths());
    const auto result = std::make_shared<MergeResult>();
    TabPage::Operation operation;
    operation.destination = QFileInfo(request->output).absolutePath();
    operation.work = [request, result, open] {
        if (!mervin::job::writing(QFileInfo(request->output).absolutePath()))
            return;
        const QString destination = mervin::fileKey(QFileInfo(request->output));
        for (const auto &entry : request->plan.entries()) {
            if (!mervin::job::reading(entry.path))
                return;
            if (mervin::fileKey(QFileInfo(entry.path)) == destination) {
                result->conflict = mervin::MergeDialog::Conflict::Input;
                return;
            }
        }
        if (open.contains(destination) || !mervin::job::reserveDestinations({destination})) {
            result->conflict = mervin::MergeDialog::Conflict::OpenTab;
            return;
        }
        QString consentError;
        result->status = PageOps::merge(request->plan.inputs(), request->output,
            &result->error, &result->failedIndex, [&] {
                const auto current = mervin::DestinationConsent::read(request->output, &consentError);
                if (!current) {
                    result->conflict = mervin::MergeDialog::Conflict::CheckFailed;
                    return false;
                }
                if (*current != request->consent) {
                    result->conflict = mervin::MergeDialog::Conflict::Changed;
                    return false;
                }
                return true;
            });
        if (!consentError.isEmpty())
            result->error = consentError;
        else if (result->conflict == mervin::MergeDialog::Conflict::Changed)
            result->error.clear();
    };
    operation.finished = [page = QPointer<TabPage>(tab), request, result] {
        if (page)
            deliverMergeDialog(page, request, result);
    };
    tab->startOperation(std::move(operation));
}

/// Queues the result for its surviving tab owner before reopening or offering output.
void MainWindow::deliverMergeDialog(TabPage *tab, const std::shared_ptr<MergeRequest> &request,
                                    const std::shared_ptr<MergeResult> &result)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || window->closeConfirmed_)
        return;
    // The old window drops its queue on destruction. A tab that moved away must
    // still receive the result in its surviving owner.
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request, result] {
        QTimer::singleShot(0, page, [page, request, result] {
            if (page)
                deliverMergeDialog(page, request, result);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), request, result,
                              discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || current->closeConfirmed_ || (current->wm_ && current->wm_->isClosing()))
            return;
        if (current != owner) {
            deliverMergeDialog(page, request, result);
            return;
        }
        if (result->status == PageOps::Status::Ok) {
            if (!current->hiddenToTray_)
                current->offerToOpen(request->output, request->plan.resultPassword());
        } else {
            current->showMergeDialog(page, request, result);
        }
    });
}

// Retains captured print choices and any prepared document across owner moves.
struct MainWindow::PrintRequest
{
    std::shared_ptr<mervin::DocumentLifetime> liveLifetime;
    std::shared_ptr<PreparedPrintDocument> prepared;
    mervin::printing::PrinterPreparation::Device device;
    QList<int> pages;
    mervin::printing::Settings settings;
    mervin::printing::Preferences preferences;
    int pageCount = 0;
    int currentPage = 0;
    int rotation = 0;
    QPageLayout::Orientation orientation = QPageLayout::Portrait;
    QString baseName;
    QString sourceKey;
    QString error;
};

// Captures source choices and prepares measured print input before showing a dialog.
void MainWindow::printDocument()
{
    const OperationScope operation(this);
    TabPage *tab = currentTab();
    ViewerWidget *viewer = currentViewer();
    if (!tab || !tab->isUsable() || !viewer)
        return;
    const bool exclusive = wm_ && wm_->printerPreparation();
    if (!exclusive)
        RetainedDialog::discard(tab, QStringLiteral("printRetainedChoices"));
    const QPointer<MainWindow> owner(this);
    const QPointer<TabPage> page(tab);
    const QPointer<ViewerWidget> view(viewer);
    viewer->commitActiveFormEditor();
    if (!owner || !page || !view)
        return;
    viewer->commitActiveAnnotEditor();
    if (!owner || !page || !view || !page->isUsable() || !view->document())
        return;
    auto request = std::make_shared<PrintRequest>();
    request->liveLifetime = viewer->document()->lifetime();
    request->pageCount = viewer->pageCount();
    request->currentPage = viewer->currentPage();
    request->rotation = viewer->rotation();
    request->baseName = QFileInfo(tab->path()).completeBaseName();
    request->sourceKey = mervin::normalizePathKey(tab->canonicalPath());
    if (request->pageCount <= 0)
        return;
    QSizeF pageSize = viewer->document()->pageSize(request->currentPage);
    if (request->rotation == 90 || request->rotation == 270)
        pageSize.transpose();
    request->orientation = pageSize.width() > pageSize.height()
        ? QPageLayout::Landscape : QPageLayout::Portrait;
    if (!viewer->hasMeasurements()) {
        if (exclusive && QApplication::activeModalWidget())
            deliverPrintDialog(tab, request);
        else
            showPrintDialog(tab, request);
        return;
    }
    const auto measurements = collectMeasureDoc(viewer);
    const auto opener = engine_->opener();
    const QString password = tab->password();
    request->prepared = std::make_shared<PreparedPrintDocument>();
    TabPage::Operation prepare;
    prepare.destination = QDir::tempPath();
    prepare.work = [request, measurements, opener, password] {
        if (!mervin::job::writing(QDir::tempPath()))
            return;
        auto &prepared = *request->prepared;
        prepared.stage = std::make_unique<QTemporaryDir>();
        if (!prepared.stage->isValid()) {
            request->error = prepared.stage->errorString();
            return;
        }
        const QString live = prepared.stage->filePath(QStringLiteral("live.pdf"));
        const QString flat = prepared.stage->filePath(QStringLiteral("measured.pdf"));
        std::vector<mervin::RenderMeasurement> marks;
        {
            if (!mervin::job::beginHolding())
                return;
            const auto release = qScopeGuard([] { mervin::job::endHolding(); });
            const Document::Hold hold(request->liveLifetime, mervin::job::stopped);
            Document *document = hold.document();
            if (!document)
                return;
            marks = renderMeasurements(*document, measurements);
            if (!mervin::job::writing(prepared.stage->path())
                || !document->savePdfTo(live, &request->error))
                return;
        }
        if (mervin::job::stopped()
            || MeasureExport::flatten(live, flat, marks, password, &request->error)
                != MeasureExport::Status::Ok)
            return;
        prepared.document.reset(opener->open(flat, password, &request->error).release());
    };
    prepare.finished = [page = QPointer<TabPage>(tab), request] {
        if (page)
            deliverPrintDialog(page, request);
    };
    tab->startOperation(std::move(prepare));
}

// Queues the prepared print dialog in the surviving owner of its source tab.
void MainWindow::deliverPrintDialog(TabPage *tab, const std::shared_ptr<PrintRequest> &request)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window)
        return;
    // The old owner discards its queue when its last tab moves away. Retain the
    // prepared document and deliver through the surviving tab after destruction.
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, request] {
        QTimer::singleShot(0, page, [page, request] {
            if (page)
                deliverPrintDialog(page, request);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), request, discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current)
            return;
        if (current != owner) {
            deliverPrintDialog(page, request);
            return;
        }
        current->showPrintDialog(page, request);
    });
}

namespace {

std::optional<mervin::printing::PrintOutput> pickPrintFile(
    QWidget *parent, mervin::printing::PrintOutput suggested)
{
    const QPointer<QWidget> owner(parent);
    const QString title = QCoreApplication::translate("PrintDialog", "Print to file");
    const QString filter = suggested.pdf
        ? QCoreApplication::translate("PrintDialog", "PDF files (*.pdf)") : QStringLiteral("*.prn");
    while (owner) {
        const QPointer<QFileDialog> picker(new QFileDialog(owner, title, suggested.path, filter));
        picker->setAcceptMode(QFileDialog::AcceptSave);
        picker->setOption(QFileDialog::DontConfirmOverwrite);
        if (!suggested.pdf)
            picker->setDefaultSuffix(QStringLiteral("prn"));
        const bool accepted = picker->exec() == QDialog::Accepted;
        const QString path = accepted && picker ? picker->selectedFiles().value(0) : QString();
        delete picker.data();
        if (!owner || path.isEmpty())
            return std::nullopt;
        if (suggested.pdf || path.endsWith(QStringLiteral(".prn"), Qt::CaseInsensitive))
            return mervin::printing::PrintOutput{path, suggested.pdf};
        // Overwrite consent must cover the final name, including the suffix.
        suggested.path = path + QStringLiteral(".prn");
    }
    return std::nullopt;
}

}

std::optional<mervin::printing::PrintOutput> mervin::printing::systemPrintOutput(
    QWidget *parent, QPrinter::OutputFormat format, const QString &fileName, const QString &baseName)
{
    if (format != QPrinter::NativeFormat || fileName != QStringLiteral("FILE:"))
        return PrintOutput{fileName, format == QPrinter::PdfFormat || !fileName.isEmpty()};

    // Windows would prompt inside StartDoc on the worker, without the tab's owner.
    const QString base = baseName.isEmpty() ? QCoreApplication::translate("PrintDialog", "document")
                                            : baseName;
    QString directory = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (directory.isEmpty())
        directory = QDir::homePath();
    return pickPrintFile(parent, {QDir(directory).filePath(base + QStringLiteral(".prn")), false});
}

// Collects printer choices on the GUI, then transfers all output calls to a tab worker.
void MainWindow::showPrintDialog(TabPage *tab, const std::shared_ptr<PrintRequest> &request)
{
    const OperationScope operation(this);
    const QPointer<MainWindow> owner(this);
    const QPointer<TabPage> page(tab);
    if (!tab->isUsable() || tab->viewer()->document()->lifetime() != request->liveLifetime)
        return;
    if (request->prepared && !request->prepared->document) {
        if (!hiddenToTray_)
            tellInWindow(this, QMessageBox::Warning, tr("Print"),
                         tr("Could not prepare the document:\n%1").arg(request->error));
        else if (wm_)
            wm_->notifyInTray(tr("Print"), tr("Could not prepare the document:\n%1").arg(request->error));
        return;
    }
    if (hiddenToTray_)
        return;
    Document *document = request->prepared ? request->prepared->document.get()
                                           : tab->viewer()->document();
    mervin::printing::PrinterSearch *search = wm_ ? wm_->printerSearch() : nullptr;
    auto *preparation = wm_ ? wm_->printerPreparation() : nullptr;
    if (preparation && !preparation->list()) {
        disconnect(firstPrinterList_);
        firstPrinterList_ = connect(preparation, &mervin::printing::PrinterPreparation::listed,
                                    this, [this, page, request] {
            if (page && page == currentTab())
                deliverPrintDialog(page, request);
        }, Qt::SingleShotConnection);
        preparation->start();
        return;
    }
    auto work = std::make_shared<mervin::printing::PrinterPreparation::Ready>();
    mervin::printing::PrinterList list;
    if (preparation) {
        list = *preparation->list();
    } else {
        auto &printer = work->printer;
        QPrinterInfo details;
        if (search) {
            auto ready = search->forDialog();
            printer = std::move(ready.printer);
            list = std::move(ready.list);
            details = ready.details;
        } else {
            auto found = PrintDialog::findPrinters();
            printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            list.printers = mervin::printing::printersFrom(found.get());
            if (printer->outputFormat() == QPrinter::NativeFormat)
                list.defaultName = printer->printerName();
        }
        mervin::printing::Printers &printers = list.printers;
        if (printer->outputFormat() == QPrinter::NativeFormat) {
            const auto info = std::ranges::find(printers, printer->printerName(),
                                                &mervin::printing::Printer::name);
            // Of the printers discovered on the network, a search reads the details only of
            // the one it prepares the QPrinter for.
            QPrinterInfo selected = info != printers.cend() && info->info ? *info->info
                : details.printerName() == printer->printerName() ? details
                                                                  : QPrinterInfo(*printer);
            if (info != printers.end())
                info->info = selected;
            // A default printer added since the last search joins the list it opens with.
            if (search && info == printers.cend() && !selected.isNull())
                printers.append({selected.printerName(), selected.description(), selected});
            PrintDialog::initializePaper(*printer, selected);
        }
    }
    const auto saved = wm_ ? wm_->printPreferences(request->sourceKey) : std::nullopt;
    const QPointer<PrintDialog> dialog(new PrintDialog(
        work->printer.get(), engine_, document, request->rotation, request->orientation,
        request->currentPage + 1, request->baseName, this, {}, std::move(list), {}, {}, {},
        search ? PrintDialog::backgroundPreparer() : PrintDialog::PrinterPreparer(), preparation,
        preparation ? saved : std::nullopt));
    if (search) {
        connect(search, &mervin::printing::PrinterSearch::found, dialog.data(),
                &PrintDialog::updatePrinters);
        connect(search, &mervin::printing::PrinterSearch::endedWithoutList, dialog.data(),
                &PrintDialog::searchEndedWithoutList);
    }
    if (!preparation && saved)
        dialog->restorePreferences(*saved);
    const bool accepted = dialog->exec() == QDialog::Accepted;
    auto &pages = request->pages;
    auto &settings = request->settings;
    auto &preferences = request->preferences;
    const auto system = dialog ? dialog->systemHandoff() : std::nullopt;
    if (dialog) {
        pages = dialog->selectedPages();
        settings = dialog->printSettings();
        preferences = dialog->preferences();
        if (preparation)
            work = dialog->takeDevice();
        else if (auto chosen = dialog->takePrinter())
            work->printer = std::move(chosen);
    }
    delete dialog.data();
    if (!accepted || !owner || !page || !page->isUsable() || !work || !work->printer)
        return;
    mervin::printing::PrintOutput output;
    auto &printer = work->printer;
    if (system) {
        const QPointer<QPrintDialog> native(new QPrintDialog(printer.get(), this));
#ifdef Q_OS_LINUX
        native->setProperty("_mervin_checksPrintDestination", true);
#endif
        native->setMinMax(1, request->pageCount);
        native->setWindowTitle(tr("Print"));
        native->setOption(QAbstractPrintDialog::PrintPageRange, true);
        native->setOption(QAbstractPrintDialog::PrintCurrentPage, true);
        const bool accepted = native->exec() == QDialog::Accepted;
        const QPageSize reprintPaper = accepted && native
            ? native->property("_mervin_reprintPaper").value<QPageSize>() : QPageSize();
        delete native.data();
        if (!accepted || !owner || !page || !page->isUsable())
            return;
        const QPageLayout layout = printer->pageLayout();
        if (!layout.isValid()) {
            deliverPrintFailure(page, tr("Could not start the print job."));
            return;
        }
        const auto selected = mervin::printing::systemPrintOutput(
            this, printer->outputFormat(), printer->outputFileName(), request->baseName);
        if (!selected || !owner || !page || !page->isUsable()
            || page->viewer()->document()->lifetime() != request->liveLifetime)
            return;
        output = *selected;
        const auto pageLayoutSettings = settings;
        settings = {};
        // The system dialog selects the printer and paper. Repetition and page
        // orientation remain application-rendered choices that it cannot replace.
        settings.layoutMode = pageLayoutSettings.layoutMode;
        settings.rows = pageLayoutSettings.rows;
        settings.columns = pageLayoutSettings.columns;
        settings.pageOrientation = pageLayoutSettings.pageOrientation;
        settings.colourMode = printer->colorMode() == QPrinter::GrayScale
            ? mervin::printing::ColourMode::Grayscale : mervin::printing::ColourMode::Colour;
        pages.clear();
        switch (printer->printRange()) {
        case QPrinter::PageRange: {
            const int first = qBound(1, printer->fromPage(), request->pageCount);
            const int last = qBound(first, printer->toPage(), request->pageCount);
            for (int p = first; p <= last; ++p)
                pages.append(p);
            break;
        }
        case QPrinter::CurrentPage:
            pages.append(request->currentPage + 1);
            break;
        default:
            for (int p = 1; p <= request->pageCount; ++p)
                pages.append(p);
            break;
        }
        system->rememberDestination(preferences, printer->printerName(), output.pdf, layout,
                                    reprintPaper);
        preferences.copies = printer->copyCount();
        using mervin::printing::DuplexMode;
        switch (printer->duplex()) {
        case QPrinter::DuplexNone: preferences.duplex = DuplexMode::None; break;
        case QPrinter::DuplexAuto: preferences.duplex = DuplexMode::Auto; break;
        case QPrinter::DuplexLongSide: preferences.duplex = DuplexMode::LongSide; break;
        case QPrinter::DuplexShortSide: preferences.duplex = DuplexMode::ShortSide; break;
        }
        preferences.settings = settings;
        preferences.pageSelection = printer->printRange() == QPrinter::PageRange
            ? mervin::printing::PageSelection::Range
            : printer->printRange() == QPrinter::CurrentPage
                ? mervin::printing::PageSelection::Current : mervin::printing::PageSelection::All;
        preferences.fromPage = printer->fromPage();
        preferences.toPage = printer->toPage();
    } else {
        output.path = printer->outputFileName();
        output.pdf = !output.path.isEmpty();
    }
    if (pages.isEmpty())
        return;
    request->device = std::move(work);
    startPrintJob(page, request, output);
}

void MainWindow::startPrintJob(TabPage *tab, const std::shared_ptr<PrintRequest> &request,
                               const mervin::printing::PrintOutput &output)
{
    const QPointer<TabPage> page(tab);
    const QPointer<mervin::printing::PrinterPreparation> preparation(
        wm_ ? wm_->printerPreparation() : nullptr);
    const QPrinter &selected = *request->device->printer;
    const QString name = selected.printerName();
    if (preparation && !request->preferences.printToFile
        && (selected.outputFormat() != QPrinter::NativeFormat || name.isEmpty()
            || name != request->preferences.printerName || output.pdf
            || (output.path.isEmpty() ? !selected.outputFileName().isEmpty()
                                      : selected.outputFileName() != QStringLiteral("FILE:")))) {
        deliverPrintFailure(page, QCoreApplication::translate("PrintDialog",
            "The printer %1 is no longer available."), request->preferences.printerName);
        return;
    }
    const QString printerName = name.isEmpty()
        ? QCoreApplication::translate("PrintDialog", "Print to file") : name;
    const auto remember = [page, key = request->sourceKey, preferences = request->preferences] {
        auto *owner = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (owner && owner->wm_)
            owner->wm_->savePrintPreferences(key, preferences);
    };
    QPointer<RetainedDialog> pending;
    QSet<QString> open;
    if (!output.path.isEmpty()) {
        pending = new RetainedDialog(page, QStringLiteral("printRetainedChoices"));
        connect(page, &TabPage::waitingStopped, pending, &QObject::deleteLater);
        open = openFileKeys(wm_ ? wm_->openTabPaths() : tabPaths());
        open.insert(request->sourceKey);
    }
    const auto lifetime = request->prepared ? request->prepared->document->lifetime() : request->liveLifetime;
    auto result = std::make_shared<PrintResult>();
    TabPage::Operation print;
    print.settleBeforeAppExit = preparation != nullptr;
    print.destination = output.path.isEmpty() ? QString() : QFileInfo(output.path).absolutePath();
    print.work = [request, lifetime, printerName, output, open, result,
                  page, remember, choice = QPointer<QObject>(pending)] {
        if (!output.path.isEmpty()) {
            if (!checkPrintDestination(output, open, *result))
                return;
            if (!result->consent->exists)
                mervin::background::post(choice, remember);
        }
        std::optional<mervin::printing::DriverOutput> driver;
        std::unique_ptr<QTemporaryDir> stage;
        // This worker alone uses and destroys the printer. Keep capability queries
        // before this handoff because the next setup can write Qt's unlocked Windows cache.
        auto device = std::move(request->device);
        auto printer = std::move(device->printer);
        device.reset();
        QString staged;
        if (!output.path.isEmpty()) {
            if (!mervin::job::writing(QDir::tempPath()))
                return;
            if (output.pdf) {
                stage = std::make_unique<QTemporaryDir>();
                if (!stage->isValid()) {
                    result->failure = PrintResult::Failure::TemporaryFile;
                    result->error = stage->errorString();
                    return;
                }
                staged = stage->filePath(output.stageName());
            } else {
                staged = driver.emplace(QDir::tempPath()).path();
                if (staged.isEmpty()) {
                    result->failure = PrintResult::Failure::Start;
                    return;
                }
            }
            printer->setOutputFileName(staged);
            if (!output.pdf && (printer->outputFormat() != QPrinter::NativeFormat
                                || printer->printerName() != printerName
                                || printer->outputFileName() != staged)) {
                result->failure = PrintResult::Failure::Start;
                return;
            }
        }
        // Qt's CUPS engine sends the job from here, where CUPS would ask on the terminal
        // for a password the print server wants, and reports no refusal.
        const auto submission = mervin::printing::answeringPasswords(
            [page, printerName](const mervin::printing::PasswordRequest &asked) {
                return askPrintPassword(page, printerName, asked);
            },
            [&] {
                printPages(*printer, lifetime, request->pages, request->rotation, request->settings,
                           printerName, !request->prepared, *result);
            });
        // A failure other than a refusal may come after the server took the job, so it
        // keeps the warning that submitted pages may have printed.
        using mervin::printing::Submission;
        if (submission != Submission::Accepted && result->failure == PrintResult::Failure::None)
            result->failure = submission == Submission::Refused ? PrintResult::Failure::Refused
                                                                : PrintResult::Failure::End;
        // QPrinter can keep the PDF engine's file open until destruction on Windows.
        printer.reset();
        mervin::printing::testing::checkpoint({mervin::printing::testing::Phase::PrinterClosed,
                                               0, 0, staged});
        mervin::printing::testing::checkpoint({mervin::printing::testing::Phase::PublishFile,
                                               0, 0, output.path});
        if (output.path.isEmpty() || result->failure != PrintResult::Failure::None
            || mervin::job::stopped())
            return;
        using mervin::printing::PublishResult;
        const auto outcome = driver
            ? driver->publish(output.path, *result->consent, &result->error)
            : mervin::printing::replacePrintFile(staged, output.path, *result->consent, &result->error);
        if (outcome == PublishResult::Incomplete)
            result->failure = PrintResult::Failure::End;
        else if (outcome == PublishResult::Changed)
            result->failure = PrintResult::Failure::DestinationChanged;
        else if (outcome == PublishResult::WriteFailed)
            result->failure = PrintResult::Failure::Write;
    };
    // Output paths identify staged Print to file, whose private bytes are discarded.
    // A native job can have irreversible side effects even after Stop releases its tab.
    print.settled = [page, result, output](bool stopped) {
        if (page && stopped && output.path.isEmpty() && result->submittedPages > 0) {
            //: Warning after stopping a native printer job. Pages already submitted
            //: to the printer system may be on paper, even if backend cancellation worked.
            deliverPrintFailure(page, tr("Pages sent to the printer may already have printed."));
        }
    };
    print.finished = [page, result, output] {
        if (!page || result->failure == PrintResult::Failure::None)
            return;
        QString message;
        QString printer;
        switch (result->failure) {
        case PrintResult::Failure::None:
            return;
        case PrintResult::Failure::DestinationOpen:
            message = tr("The destination is open in a tab.");
            break;
        case PrintResult::Failure::DestinationCheckFailed:
            message = SecurityDialog::tr("Could not check the destination. Try again or choose another name.");
            break;
        case PrintResult::Failure::DestinationChanged:
            message = SecurityDialog::tr("The destination changed. Try again to review it.");
            break;
        case PrintResult::Failure::TemporaryFile:
            message = tr("Could not prepare the document:\n%1").arg(result->error);
            break;
        case PrintResult::Failure::Write:
            message = tr("Could not save:\n%1").arg(result->error);
            break;
        case PrintResult::Failure::Start:
            message = tr("Could not start the print job.");
            break;
        case PrintResult::Failure::PrinterGone:
            message = QCoreApplication::translate("PrintDialog", "The printer %1 is no longer available.");
            printer = result->error;
            break;
        case PrintResult::Failure::NextPage:
            message = tr("Could not start the next printed page.");
            break;
        case PrintResult::Failure::Render:
            message = tr("Could not render page %1.").arg(result->page);
            break;
        case PrintResult::Failure::End:
            //: The printer system rejected completion of the print job. It may
            //: have accepted earlier pages.
            message = tr("Could not finish the print job.");
            break;
        case PrintResult::Failure::Refused:
            //: The print server, such as CUPS, refused the print job, as when the user
            //: canceled its request for a user name and password or the server did not
            //: accept them. The server took no pages.
            message = tr("The print server did not accept the print job.");
            break;
        }
        if (output.path.isEmpty() && result->submittedPages > 0
            && result->failure != PrintResult::Failure::Refused) {
            //: Warning after a native print failure. Submitted pages cannot be retracted.
            message += QStringLiteral("\n\n")
                + tr("Pages sent to the printer may already have printed.");
        }
        deliverPrintFailure(page, message, printer);
    };
    if (output.path.isEmpty()) {
        remember();
        page->startOperation(std::move(print));
        return;
    }

    TabPage::Operation check = print;
    const auto keepPending = [pending, page, request, save = page->saveGeneration(),
                              edit = page->editGeneration()] {
        if (!pending)
            return false;
        if (page && page->isUsable() && !page->isClosing()
            && page->saveGeneration() == save && page->editGeneration() == edit
            && page->viewer()->document()->lifetime() == request->liveLifetime)
            return true;
        if (page && !page->isClosing() && !page->isOperationStopped())
            deliverPrintFailure(page, tr("Could not start the print job."));
        delete pending.data();
        return false;
    };
    check.finished = [pending, page, request, keepPending, output, result, remember, preparation,
                      print = std::move(print)]() mutable {
        if (result->failure != PrintResult::Failure::None || !result->consent
            || !result->consent->exists) {
            if (pending)
                pending->deleteLater();
            print.finished();
            return;
        }
        if (!keepPending())
            return;
        connect(page, &TabPage::stateChanged, pending, [keepPending] { keepPending(); });
        pending->deliver([pending, page, request, keepPending, output, remember,
                          print = std::move(print)](MainWindow *window) mutable {
            const QPointer<MainWindow> owner(window);
            const auto valid = [&] {
                return keepPending() && owner && pending->eligibleOwner() == owner
                    && (!owner->wm_ || !owner->wm_->isClosing());
            };
            if (!valid())
                return;
            const OperationScope operation(owner);
            const QPointer<QMessageBox> question(new QMessageBox(QMessageBox::Question,
                tr("Print"), QString(), QMessageBox::Yes | QMessageBox::No, owner));
            question->setWindowModality(Qt::WindowModal);
            question->setDefaultButton(QMessageBox::No);
            mervin::setTextWithName(*question,
                SecurityDialog::tr("\"%1\" already exists. Replace it?"),
                QFileInfo(output.path).fileName());
            const bool accepted = question->exec() == QMessageBox::Yes;
            delete question.data();
            if (!valid())
                return;
            if (!accepted) {
                const auto selected = pickPrintFile(owner, output);
                if (!selected || !valid())
                    return;
                delete pending.data();
                owner->startPrintJob(page, request, *selected);
                return;
            }
            delete pending.data();
            remember();
            page->startOperation(std::move(print));
        });
        if (preparation && pending && request->device && !request->device->independentPdf) {
            preparation->whenDialogWaiting(pending, [pending, page] {
                // Once presented, the question owns the device until the user answers.
                if (!pending->resume)
                    return;
                delete pending.data();
                auto *notice = new RetainedDialog(page, {});
                notice->deliver([page](MainWindow *) {
                    deliverPrintFailure(page, tr("Could not start the print job."));
                });
            });
        }
    };
    page->startOperation(std::move(check));
}

std::optional<mervin::printing::Credentials> MainWindow::askPrintPassword(
    QPointer<TabPage> page, const QString &printer, const mervin::printing::PasswordRequest &request)
{
    mervin::job::waitingForUser(true);
    const auto answered = qScopeGuard([] { mervin::job::waitingForUser(false); });
    return mervin::printing::PasswordAsk::wait(
        [&](std::shared_ptr<mervin::printing::PasswordAsk> ask) {
            mervin::background::post(page, [page, printer, request, ask = std::move(ask)] {
                showPrintPassword(page, printer, request, ask);
            });
        },
        [] { return mervin::job::stopped(); });
}

// Shows the password request in the current owner of the source tab once its queued tab
// changes are done. A window in the tray refuses it.
void MainWindow::showPrintPassword(QPointer<TabPage> page, const QString &printer,
                                   const mervin::printing::PasswordRequest &request,
                                   const std::shared_ptr<mervin::printing::PasswordAsk> &ask)
{
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window || ask->abandoned())
        return;
    // A moved tab survives its old window, whose pending queue is discarded.
    const auto discarded = connect(window, &QObject::destroyed, page, [page, printer, request, ask] {
        QTimer::singleShot(0, page, [page, printer, request, ask] {
            if (page)
                showPrintPassword(page, printer, request, ask);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), printer, request, ask,
                               discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current || ask->abandoned())
            return;
        if (current != owner) {
            showPrintPassword(page, printer, request, ask);
            return;
        }
        if (current->hiddenToTray_)
            return;
        const OperationScope operation(current);
        const QPointer<mervin::PrintPasswordDialog> dialog(
            new mervin::PrintPasswordDialog(printer, request, current));
        dialog->setWindowModality(Qt::WindowModal);
        const bool accepted = dialog->exec() == QDialog::Accepted;
        std::optional<mervin::printing::Credentials> credentials;
        if (accepted && dialog)
            credentials = dialog->takeCredentials();
        delete dialog.data(); // a Quit in another window may already have deleted its parent
        ask->give(std::move(credentials));
    });
}

// Reports terminal printer failure through the current owner after queued tab changes.
void MainWindow::deliverPrintFailure(TabPage *tab, const QString &message, const QString &printer)
{
    const QPointer<TabPage> page(tab);
    auto *window = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
    if (!window)
        return;
    const auto discarded = connect(window, &QObject::destroyed, tab, [page, message, printer] {
        QTimer::singleShot(0, page, [page, message, printer] {
            if (page)
                deliverPrintFailure(page, message, printer);
        });
    });
    window->whenTabsCanChange([page, owner = QPointer<MainWindow>(window), message, printer,
                               discarded] {
        disconnect(discarded);
        auto *current = page ? qobject_cast<MainWindow *>(page->window()) : nullptr;
        if (!current)
            return;
        if (current != owner) {
            deliverPrintFailure(page, message, printer);
            return;
        }
        //: Title of the print dialog and of messages about printing.
        const QString title = tr("Print");
        if (!current->hiddenToTray_)
            tellInWindow(current, QMessageBox::Warning, title, message, printer);
        else if (current->wm_)
            current->wm_->notifyInTray(title, printer.isEmpty() ? message
                : message.arg(QChar(0x2068) + printer + QChar(0x2069)));
    });
}

// ---- Detachable tabs (M9) --------------------------------------------------
