#pragma once

#include <QObject>
#include <QString>
#include <QStringList>

#include <chrono>
#include <memory>
#include <functional>

typedef struct fz_context fz_context;

namespace mervin {

// Search recent files with a MuPDF context of its own, streaming the first matching page per
// file in path order. start()/cancel() supersede earlier work. Matching is a case-insensitive
// substring, independent of in-page find options. Searches run on one background::start task at
// a time, which takes the newest query waiting and ends when none is. It reads with up to three
// helper tasks and starts the next query only after they end. Nothing waits for them, so a file
// on a share that stopped answering cannot hold up the window. A search stuck in such a file
// keeps only the newest query waiting and starts it once the file answers, so stuck searches
// never collect threads. A read counts when it is stable: the file opened, its pages could be
// counted, and its stamp after the last page equals the one before the open. A read whose
// stamp changed, or an open that failed while the stamp changed, waits until the file has
// settled (two stamps in a row alike) and reads it again, up to twice. Without a stable read,
// the newest hit any read found counts, or a miss once the file no longer exists. A first open
// that fails with the stamp unchanged is a miss at once. It shares nothing with the render
// engine.
class ContentSearch : public QObject
{
    Q_OBJECT

public:
    explicit ContentSearch(QObject *parent = nullptr);
    // Cancels the search without waiting for it. One stuck in a file stops once the
    // file answers.
    ~ContentSearch() override;

    // Begin scanning `paths` for `query`. Cancels any running search first.
    // A blank query or empty path list is a no-op that emits finished().
    void start(const QStringList &paths, const QString &query);

    // Invalidate pending deliveries and stop the search without waiting for it.
    void cancel();

    bool isRunning() const { return running_; }

    struct testing {
        // PageRead follows the reading of one page of the file it names. HelperOpened
        // follows a helper's own open of a file it joins, once the stamp matched and
        // before it takes pages, and HelperDone follows its leaving that file. OpenFailed
        // comes before the stamp is read again after an open that failed. Settling starts
        // a wait for the file to settle, and Polling comes before each stamp it reads.
        enum class Phase { Started, Opening, PageRead, HelperOpened, HelperDone, OpenFailed,
                           Settling, Polling };
        // Observes actual worker phases. Set before start. Callbacks run off the UI thread,
        // on several worker threads at once.
        static void observe(ContentSearch &search,
                            std::function<void(Phase, const QString &)> observer);
        // The interval between stamps while a file settles, and how long one wait lasts at
        // most. Set before start.
        static void settleTiming(ContentSearch &search, std::chrono::milliseconds poll,
                                 std::chrono::milliseconds bound);
    };

signals:
    // The first page (1-based) of `path` that contains the query, together with
    // a short one-line snippet of surrounding text (the match included) so the
    // result row can preview where the term was found.
    void hit(const QString &path, int page, const QString &snippet);
    // Emitted periodically so the UI can show "scanned / total".
    void progress(int scanned, int total);
    // canceled is true if the scan was stopped early; matched is the hit count.
    void finished(bool canceled, int matched);

private:
    struct Shared; // the queue, shared with the task, which may outlive this
    struct Scan;   // one query's files, shared by the threads reading them
    // Runs the waiting queries, newest only, until none is left.
    static void drain(const std::shared_ptr<Shared> &shared);
    static void run(const std::shared_ptr<Shared> &shared, const QStringList &paths,
                    const QString &query, quint64 generation, fz_context *ctx);

    std::shared_ptr<Shared> shared_;
    bool running_ = false;
};

} // namespace mervin
