#pragma once

#include "io/SourceStamp.h"

#include <QElapsedTimer>
#include <QPointer>
#include <QWidget>
#include "io/JobContext.h"
#include "recent/ViewState.h"
#include "session/StartupPlan.h"

#include <functional>
#include <memory>
#include <vector>

class QFontMetrics;
class QLabel;
class QTimer;

namespace mervin {

class RenderEngine;
class Document;
class DocumentOpener;
struct DocumentLifetime;
class ViewerWidget;
class MeasurePanel;
class AnnotPanel;
class FindCard;
class PanelStack;
class StillPicture;
class WaitBar;
class CloseFlow;

// One open document in a tab: owns the Document and contains its ViewerWidget.
// Created with the window's shared RenderEngine (which must outlive the page).
// Its find card floats over the viewer, so each tab keeps its own search.
class TabPage : public QWidget
{
    Q_OBJECT

public:
    // The author stamped on new comments: the configured name, or the OS user
    // name when it is empty. Settings shows the fallback as its placeholder.
    static QString resolvedAnnotAuthor(const QString &configured);

    // Builds the document viewer and tab controls using an engine that outlives the page.
    explicit TabPage(RenderEngine *engine, QWidget *parent = nullptr);
    // Never waits for the document: a load or render stuck on a drive that stopped
    // answering would hang the window. The document closes on a background thread.
    ~TabPage() override;

    // Open `path`. For an encrypted document, pass the user password; if one is
    // required but missing/wrong, returns false and sets *needsPassword so the
    // caller can prompt and retry. On success the password becomes password().
    bool open(const QString &path, const QString &password = QString(), QString *error = nullptr,
              bool *needsPassword = nullptr);

    // Create a tab without reading its PDF or touching the disk for it: `path` is
    // taken as the canonical path, as the session and Recent store it. A recovery
    // checkpoint takes precedence over disk.
    void initializeSuspended(const QString &path);
    void initializeSuspended(const QString &path, const ViewState &state, bool recover = true);
    // A new open keeps its placeholder on failure. Duplicate's failure can instead
    // remove its tab and close its empty window. Options travel with a moved tab.
    struct FreshOpen {
        bool allowDuplicate = false;
        bool closeOnFailure = false;
        std::optional<ViewState> view;
        OpenReason reason = OpenReason::User;
    };
    void initializeFresh(const QString &path, const FreshOpen &options);
    const std::optional<FreshOpen> &freshOpen() const { return freshOpen_; }
    quint64 loadGeneration() const { return loadGeneration_; }
    // Accepts the stored result only for this load attempt. Its owner first checks
    // canonical duplicates through the tab-change queue.
    bool acceptFreshLoad(quint64 generation);
    // Keeps Retry when a newly resolved output is still reserved for writing.
    // Its private result closes in the background, without becoming a document tab.
    void rejectFreshLoad(quint64 generation);
    bool isLoaded() const { return doc_ != nullptr; }
    /// Returns the source version captured by the last successful load or Save.
    SourceStamp source() const;
    /// Requires a fresh version check before reusing a loaded or edited tab for an open request.
    bool canReuseForOpen(const TabPage *fresh = nullptr) const;
    bool isLoading() const { return loading_; }
    bool isSuspended() const { return !doc_ && !loading_ && !busy_; }
    // A document operation freezes the tab, with or without a loaded document.
    bool isBusy() const { return busy_; }
    // Stop was chosen for the last operation. A new operation resets this flag.
    bool isOperationStopped() const { return operationStopped_; }
    // The document is loaded and no operation runs, so the window may use it.
    bool isUsable() const { return doc_ && !busy_; }
    // A clean document releases immediately. Edited documents schedule recovery
    // on a worker and remain resident until it finishes. True means released or
    // accepted, and unloadFinished reports an edited unload's eventual result.
    // False refuses scheduling.
    bool suspend(QString *error = nullptr);
    /// Identifies a housekeeping checkpoint owned by the current job slot.
    bool isUnloading() const;
    // Selection cancels an unload before its first document reservation. Once
    // reserved, the job finishes but keeps the live document instead of unloading.
    void selectForUse();
    // Close stops housekeeping without emitting the user's Stop waiting signal.
    void abandonUnloadForClose();
    // Memory-only observation of this tab's active, nonstopped Save or unload,
    // before its recovery manifest commits. Read on the GUI thread.
    bool hasPendingRecoveryWrite() const;
    bool resume(QString *error = nullptr, bool *needsPassword = nullptr);
    // Loads the document on a background thread, as when the tab is selected. Does
    // nothing after the user stopped waiting for its last load, until Retry.
    void resumeAsync();

    // An operation on the document's file, such as Rotate Pages, that runs on a
    // background thread while the tab waits for it.
    struct Operation
    {
        // The folder the operation writes to. The wait bar names it, also while the
        // job reads a file in it.
        QString destination;
        // The job, in a job::Scope on a background thread. It uses no widget. Live
        // document reads reserve job::beginHolding() and take Document::Hold using
        // a captured lifetime, then release both before independent file work.
        std::function<void()> work;
        // Runs on the screen thread once the job has returned and the tab is usable
        // again. Not after the user stopped waiting, nor once the tab is gone.
        std::function<void()> finished;
        // Runs after worker teardown even after Stop, while the tab still exists.
        // Only for reporting irreversible side effects, never adopting stale results.
        std::function<void(bool stopped)> settled;
        // Qt can unload its print support before ordinary tab workers settle on exit.
        bool settleBeforeAppExit = false;
    };
    // Runs `operation` while the tab waits for it. Only for a usable tab, on the
    // screen thread. The tab commits its editors, takes a still picture of its pages,
    // pauses the viewer and shows the picture in its place, so nothing reads the
    // document until the operation ends. After kSlowMs without progress a bar over
    // the picture names the folder or file the job waits for and offers Stop waiting.
    void startOperation(Operation operation);

    enum class SaveResult { Saved, Failed, Stopped, Canceled };
    // Describes one Save result and whether replacing the original already succeeded.
    struct SaveCompletion {
        SaveResult result = SaveResult::Failed;
        QString error;
        bool originalSaved = false;
        quint64 generation = 0;
    };
    // Queues changed-source approval and delivers the explicit terminal Save outcome.
    struct SaveCallbacks {
        // Queue the existing changed-file question in the current owner. Validate
        // again before showing it and after its nested event loop returns.
        std::function<void(std::function<bool()> valid, std::function<void(bool)> answer)> changed;
        // Also runs on Stop, which ordinary Operation completion suppresses.
        std::function<void(const SaveCompletion &)> finished;
    };
    // Captures editors and restore state here. All file work and document closing
    // runs on workers. Unloaded edits save directly from their recovery copy.
    void startSave(SaveCallbacks callbacks);
    // Identifies the latest Save attempt for completion ownership checks.
    quint64 saveGeneration() const { return saveGeneration_; }

    // Stop waiting without joining the worker. Its file call continues until the
    // drive answers. A held snapshot keeps the tab locked until document release;
    // otherwise the operation restores use immediately. Stop suppresses ordinary
    // operation completion and new commits. A rename already started may finish.
    // A fresh open closes its tab. A recovery load keeps its unloaded tab and copy with
    // Retry, which can take back the blocked read.
    void stopWaiting();
    // Retry. Takes back a stopped load that still reads, or starts a new one, which
    // waits for a stopped load that still closes what it read.
    void retryLoad();
    // Close abandons a housekeeping load without blocking or treating that
    // internal abandonment as the user pressing Stop waiting.
    void abandonLoadForClose();
    // Shows the current load or operation wait immediately for a pending close.
    // Close may offer Stop again while a chosen Save waits for a held document.
    void showWaitImmediately(bool offerStoppedStop = false);
    // Clears the close-specific wait state and defers any completion signals to the next turn.
    void clearCloseWait();
    // Returns the edit generation used to invalidate earlier close decisions.
    quint64 editGeneration() const { return editGeneration_; }
    // Reports whether a CloseFlow currently claims this tab.
    bool isClosing() const { return !closeOwner_.isNull(); }

    // How long a load or an operation waits without progress before the tab names
    // the file or folder it waits for and offers Stop waiting.
    static constexpr int kSlowMs = 2000;
    // Sets the delay before that notice, for tests. kSlowMs restores it.
    static void setSlowDelayForTesting(int ms);
    // For tests only.
    struct testing
    {
        // The document a finished load left for the tab, before the tab took it, or
        // null.
        static std::shared_ptr<DocumentLifetime> storedDocument(const TabPage &tab);
        // UI-thread inspection of the slow-load polling timer.
        static bool slowPolling(const TabPage &tab);
        // Process-wide waits for stopped loads to release their documents, on any thread.
        static int waitingForStoppedLoad();
        // The notice a slow load shows for `name` in `folder`, in a label `width` wide.
        static QString slowNotice(const QString &name, const QString &folder,
                                  const QFontMetrics &metrics, int width);
    };
    bool hasUnsavedEdits() const;
    ViewState capturedViewState() const;
    void setSavedViewState(const ViewState &state);
    bool sourceChangedOnDisk() const;
    QString recoveryPath() const { return recoveryPath_; }
    // A document with a recovery copy: the path it was opened with, and its
    // canonical path, which the session stores.
    struct RecoverableDocument
    {
        QString original;
        QString canonical;
    };
    // The documents with a recovery copy, duplicates included when independent
    // edited views have recoverable copies. Reads the recovery folder, which
    // startup does once; tabs restored lazily adopt the copies found then.
    static QList<RecoverableDocument> recoverableDocuments();
    // Their canonical paths, or original ones where no canonical path was recorded.
    static QStringList recoverablePaths();

    bool hasRecoverySnapshot() const { return !recoveryPath_.isEmpty(); }

    ViewerWidget *viewer() const { return viewer_; }
    MeasurePanel *measurePanel() const { return measurePanel_; }
    AnnotPanel *annotPanel() const { return annotPanel_; }
    FindCard *findCard() const { return findCard_; }
    QString path() const { return path_; }
    QString canonicalPath() const { return canonicalPath_; }
    // Claims a known path in memory before opening or installing a tab. False if
    // a page tool reserved it for an output. Canonicalization belongs to its caller.
    bool claimPath(const QString &path);
    static QString pathBeingWrittenError();
    QString tabTitle() const;      // file name
    QString documentTitle() const; // embedded PDF title, or file name

    // Verified password for this tab, reused by disk operations. Retain only in memory for the
    // tab lifetime; never persist or log it.
    QString password() const { return password_; }
    void setPassword(const QString &password) { password_ = password; }

signals:
    /// Requests the owning window's normal close flow for this tab.
    void closeRequested();
    void stateChanged();
    void resumeFinished(bool success, const QString &error, bool needsPassword);
    /// Reports whether recovery adoption released the document or left it resident.
    void unloadFinished(bool unloaded, const QString &error);
    void freshLoadReady(const QString &canonical, quint64 generation);
    void freshOpenStopped(quint64 generation);
    // The operation ended and the tab is usable: `completed` when its job returned,
    // false when the user stopped waiting.
    void operationFinished(bool completed);
    // The user stopped the current wait. Close distinguishes stopping an
    // existing operation from stopping a prerequisite of the chosen Save.
    void waitingStopped();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    friend class CloseFlow;
    struct SavedState;
    struct OpenResult;
    struct Job;
    struct Save;
    struct Unload;
    static std::shared_ptr<OpenResult> readDocument(DocumentOpener &opener, const QString &path,
                                                  const QString &password);
    // Shows the document `result` read. A document shown before closes on a background
    // thread, then `afterPrevious` runs there; without one, it runs here at once.
    void installDocument(const std::shared_ptr<OpenResult> &result,
                         std::function<void()> afterPrevious = {});
    bool finishResume(const std::shared_ptr<OpenResult> &result);
    // Which buttons the placeholder shows under its text.
    enum class PlaceholderButton { None, Retry, StopWaiting };
    void showPlaceholder(const QString &message, PlaceholderButton button);
    // Retires adopted recovery ownership and queues removal through the session outcome gate.
    void clearRecovery();
    bool adoptRecovery();
    // The tab's path and canonical path. `resolve` follows links on the disk;
    // without it `path` is taken as canonical.
    void setPath(const QString &path, bool resolve = true);
    // Starts a load in a new job, which first waits for the job `after` to end.
    void startLoad(std::shared_ptr<Job> after = {});
    void finishLoad(const std::shared_ptr<Job> &job);
    bool installLoad(const std::shared_ptr<Job> &job);
    // Lets go of `job` without waiting for it. The job ends once what it read is closed,
    // on its own thread or, for a result it already stored, on a background thread, and
    // `removeAfter` goes after that.
    static void abandon(const std::shared_ptr<Job> &job, const QString &removeAfter);
    // Queues recovery cleanup after all retained reader jobs end.
    static void removeAfterJobs(const QString &copy, std::vector<std::shared_ptr<Job>> jobs);
    // Drops the load in progress, or a stopped one that has not ended, waiting for it,
    // for the callers that read or replace the document's file on this thread next.
    void stopLoading();
    // Takes the result of the operation `job`, if it is still the tab's, and shows the
    // document again.
    void finishOperation(const std::shared_ptr<Job> &job);
    // Shows the viewer again in place of the still picture.
    void endOperation();
    // Detaches a stopped operation only once its document reservation is released.
    void finishStoppedOperation();
    // Resolves Save questions or adopts committed recovery before transferring the original.
    void saveCheckpoint(const std::shared_ptr<Job> &job);
    void finishSave(const std::shared_ptr<Job> &job);
    void completeSave(const SaveCompletion &completion);
    /// Starts worker-owned recovery for a hidden edited tab.
    void startUnload(std::shared_ptr<Unload> unload);
    /// Publishes durable recovery only when the tab remains eligible to unload.
    void finishUnload(const std::shared_ptr<Job> &job);
    // The slow clock. While a load or an operation runs, a poll reads what its job
    // reports, and after the slow delay without progress the placeholder or the wait
    // bar names what it waits for.
    void startSlowClock();
    void stopSlowClock();
    void pollJob();
    void updateSlowNotice();
    // Shows the wait bar, naming the step `now` of the operation's job.
    void showWaitBar(const job::State::Snapshot &now);
    // Places the wait bar over the still picture, up to the scroll bar's column.
    void placeWaitBar();
    // restoreResumeState from saved_, with what the find card shows as its search: none
    // while the card is closed, and the card's query and options otherwise, typing it has
    // not delivered yet included. A saved search with the same query and options keeps its
    // current match; a different query goes to the match nearest the view, as a new search
    // does. So the viewer runs one search.
    void restoreViewer();
    // Gives the viewer what the find card shows as its search. While an operation pauses the viewer, the
    // search waits for resumeAfterOperation(), so only that one search runs.
    void alignFindWithCard();

    RenderEngine *engine_;
    std::unique_ptr<Document> doc_;
    ViewerWidget *viewer_ = nullptr;
    MeasurePanel *measurePanel_ = nullptr;
    AnnotPanel *annotPanel_ = nullptr;
    FindCard *findCard_ = nullptr;
    PanelStack *panelStack_ = nullptr; // docks findCard_, measurePanel_ and annotPanel_
    QString path_;
    QString canonicalPath_;
    std::unique_ptr<job::OpenPath> openPath_;
    QString recoveryPath_;
    QString recoveryManifest_;
    QString password_; // see password()
    std::unique_ptr<SavedState> saved_;
    QWidget *placeholder_ = nullptr;
    ::QLabel *placeholderLabel_ = nullptr;
    QWidget *retryButton_ = nullptr;
    QWidget *closeButton_ = nullptr;
    QWidget *stopButton_ = nullptr;
    StillPicture *still_ = nullptr; // in the viewer's place while an operation runs
    WaitBar *waitBar_ = nullptr;    // over the still picture once the operation is slow
    bool loading_ = false;
    bool busy_ = false;             // see isBusy()
    bool operationStopped_ = false;
    QString destination_;           // the running operation's Operation::destination
    std::function<void()> finished_; // the running operation's Operation::finished
    int scrollColumn_ = 0;          // the width the viewer's vertical scroll bar took
    // The file the wait bar names, empty while the job saves, and its folder.
    QString barName_;
    QString barFolder_;
    bool barTrapped_ = false;
    bool barPrinting_ = false;
    bool retainedEdits_ = false;
    quint64 editGeneration_ = 0;
    QPointer<CloseFlow> closeOwner_;
    bool closeWaitStop_ = false;
    // A stopped load or fresh failure waits for an explicit Retry or password.
    // Selecting the tab does not start another read.
    bool loadStopped_ = false;
    std::optional<FreshOpen> freshOpen_;
    quint64 loadGeneration_ = 0;
    // Owns the current load, operation, Save or Unload, including a stopped load retained for Retry.
    // The tab adopts results only from its matching job. Abandon releases GUI ownership
    // without waiting; synchronous file callers use stopLoading only for loads.
    std::shared_ptr<Job> job_;
    // A stopped Save can still read its recovery input or finish a rename. A retry
    // waits on this job on its worker before replacing that recovery copy.
    std::shared_ptr<Job> previousSave_;
    // An unloaded Save abandoned this loader. Keep its input until the read ends,
    // even if that Save is stopped and a later Save succeeds.
    std::vector<std::shared_ptr<Job>> recoveryReaders_;
    SaveCallbacks saveCallbacks_;
    quint64 saveGeneration_ = 0;
    QTimer *slowPoll_ = nullptr;
    QElapsedTimer quiet_;        // since the job last made progress
    job::State::Snapshot seen_;  // what the job reported at the last poll
    QString slowFile_;           // the file the notice names; empty while it is hidden
};

} // namespace mervin
