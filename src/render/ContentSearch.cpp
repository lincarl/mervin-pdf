#include "render/ContentSearch.h"

#include "io/Background.h"
#include "io/JobContext.h"
#include "io/SourceStamp.h"
#include "recent/PathKey.h"
#include "render/MuPdfLocks.h"

#include <mupdf/fitz.h>
#include <mupdf/pdf.h>

#include <QByteArray>
#include <QDateTime>
#include <QFileInfo>
#include <QPointer>
#include <QThread>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <limits>
#include <mutex>
#include <optional>
#include <utility>
#include <vector>

namespace mervin {

struct ContentSearch::Shared
{
    struct Request
    {
        QStringList paths;
        QString query;
        quint64 generation = 0;
    };
    std::function<void(testing::Phase, const QString &)> observer;
    std::mutex mutex;
    // Notified, with mutex taken, after each generation change, so a wait for a file
    // to settle ends at once.
    std::condition_variable wake;
    std::chrono::milliseconds poll{100};   // guarded by mutex
    std::chrono::milliseconds bound{1500}; // guarded by mutex
    std::chrono::milliseconds window{2000}; // guarded by mutex
    std::optional<Request> pending; // guarded by mutex: the newest query not started yet
    bool running = false;           // guarded by mutex: a task is running searches
    // Bumped on every start()/cancel(); a search whose generation is stale stops
    // without emitting (guards against a just-canceled run racing the next one).
    std::atomic<quint64> generation{0};
    // Set on the UI thread and only copied elsewhere: making a QPointer from the
    // object, or converting one, reads the object, which may be going.
    QPointer<QObject> owner;
};

namespace {

// Extract a page's plain text (lines separated by '\n'). Returns true on
// success; on a per-page MuPDF error or when `cookie` aborts the page, returns
// false so the caller can keep scanning the rest of the file.
bool extractPageText(fz_context *ctx, fz_document *doc, int pageNo, QString &out, fz_cookie *cookie)
{
    fz_page *page = nullptr;
    fz_stext_page *stext = nullptr;
    fz_var(page);
    fz_var(stext);
    bool ok = false;
    fz_try(ctx) {
        page = fz_load_page(ctx, doc, pageNo);
        fz_stext_options opts;
        std::memset(&opts, 0, sizeof(opts));
        stext = fz_new_stext_page_from_page_with_cookie(ctx, page, &opts, cookie);
        if (cookie->abort)
            fz_throw(ctx, FZ_ERROR_ABORT, "aborted");
        for (fz_stext_block *block = stext->first_block; block; block = block->next) {
            if (block->type != FZ_STEXT_BLOCK_TEXT)
                continue;
            for (fz_stext_line *line = block->u.t.first_line; line; line = line->next) {
                for (fz_stext_char *ch = line->first_char; ch; ch = ch->next) {
                    const int c = ch->c;
                    if (c < 0x20 && c != 0x09)
                        continue;
                    if (QChar::requiresSurrogates(c)) {
                        out.append(QChar(QChar::highSurrogate(c)));
                        out.append(QChar(QChar::lowSurrogate(c)));
                    } else {
                        out.append(QChar(c));
                    }
                }
                out.append(QLatin1Char('\n'));
            }
        }
        ok = true;
    }
    fz_always(ctx) {
        if (stext)
            fz_drop_stext_page(ctx, stext);
        if (page)
            fz_drop_page(ctx, page);
    }
    fz_catch(ctx) {
        ok = false;
    }
    return ok;
}

// Build a short, single-line preview of the first match in `text`: a window of
// surrounding characters with newlines/runs of whitespace collapsed to single
// spaces, bracketed by ellipses when text was trimmed off either end. The match
// itself is left intact so the UI can highlight it. Returns empty if not found.
QString makeSnippet(const QString &text, const QString &query)
{
    const int at = text.indexOf(query, 0, Qt::CaseInsensitive);
    if (at < 0)
        return QString();

    constexpr int kBefore = 32;  // context characters before the match
    constexpr int kAfter  = 96;  // and after it
    const int start = qMax(0, at - kBefore);
    const int end   = qMin(text.size(), at + query.size() + kAfter);

    QString snippet = text.mid(start, end - start).simplified();
    if (start > 0)
        snippet.prepend(QStringLiteral("… "));
    if (end < text.size())
        snippet.append(QStringLiteral(" …"));
    return snippet;
}

// Opens `utf8` on `ctx` and counts its pages, or returns null when MuPDF cannot do
// both, as for a file still being written.
fz_document *openDocument(fz_context *ctx, const QByteArray &utf8, int *pages)
{
    fz_document *doc = nullptr;
    fz_var(doc);
    fz_try(ctx) {
        doc = fz_open_document(ctx, utf8.constData());
        *pages = fz_count_pages(ctx, doc);
    }
    fz_catch(ctx) {
        fz_drop_document(ctx, doc);
        doc = nullptr;
    }
    return doc;
}

// The page that the page tree cache numbers first, when it is the leaf reached through
// the first kid of each /Pages node, as the cache classifies them. Null otherwise.
pdf_obj *firstKidLeaf(fz_context *ctx, pdf_document *pdf)
{
    pdf_obj *node = nullptr;
    pdf_obj *leaf = nullptr;
    pdf_mark_list visited;
    pdf_mark_list_init(ctx, &visited);
    fz_var(node);
    fz_var(leaf);
    fz_try(ctx) {
        node = pdf_dict_getp(ctx, pdf_trailer(ctx, pdf), "Root/Pages");
        while (pdf_name_eq(ctx, pdf_dict_get(ctx, node, PDF_NAME(Type)), PDF_NAME(Pages))
               && !pdf_mark_list_push(ctx, &visited, node))
            node = pdf_array_get(ctx, pdf_dict_get(ctx, node, PDF_NAME(Kids)), 0);
        if (pdf_name_eq(ctx, pdf_dict_get(ctx, node, PDF_NAME(Type)), PDF_NAME(Page)))
            leaf = node;
    }
    fz_always(ctx) {
        pdf_mark_list_free(ctx, &visited);
    }
    fz_catch(ctx) {
        leaf = nullptr;
    }
    return leaf;
}

// Looks up the first page without loading the whole page tree, which takes long in
// large files and is wasted when that page has the hit. Scan::readPages turns the tree
// back on after that page. The lookup without the tree trusts each /Pages node's
// /Count, so the tree stays on unless that lookup finds the page the tree would.
void skipPageTreeForFirstPage(fz_context *ctx, fz_document *doc)
{
    pdf_document *pdf = pdf_specifics(ctx, doc);
    if (!pdf)
        return;
    pdf_set_page_tree_cache(ctx, pdf, 0);
    bool same = false;
    fz_var(same);
    fz_try(ctx) {
        pdf_obj *found = pdf_lookup_page_obj(ctx, pdf, 0);
        pdf_obj *first = firstKidLeaf(ctx, pdf);
        same = found && first
            && (found == first
                || (pdf_is_indirect(ctx, found) && pdf_is_indirect(ctx, first)
                    && pdf_to_num(ctx, found) == pdf_to_num(ctx, first)));
    }
    fz_catch(ctx) {
        same = false;
    }
    if (!same)
        pdf_set_page_tree_cache(ctx, pdf, 1);
}

int workerCount()
{
    return std::clamp(QThread::idealThreadCount(), 1, 4);
}

// How often a file whose read was not stable is read again.
constexpr int kRereads = 2;

} // namespace

// Reads files in order on several threads. A thread that finds no unopened file helps
// read the pages of one already open, on a document of its own, since a MuPDF document
// serves one thread at a time. Hits and progress go out in path order, each file once
// it is complete, so the results match a scan of one file after another.
struct ContentSearch::Scan
{
    using Deliver = std::function<void(std::function<void(ContentSearch *)>)>;
    using Observer = std::function<void(testing::Phase, const QString &)>;

    struct File
    {
        QString path;
        int pages = -1; // until opened; 0 when skipped or unreadable
        int next = 0;   // the first page nobody has claimed
        int busy = 0;   // claimed pages still being read, and the opening
        bool started = false;
        // Helpers join after the first page missed: reading more pages beside it slows
        // the first page, which often has the hit.
        bool firstMissed = false;
        // The opening thread's key and its stamp from just before the open. A helper
        // reads pages only when the file still has that stamp after its own open.
        // Unset when helpers cannot join.
        QString key;
        std::optional<SourceStamp> version;
        // Whether the result is final: the file still had `version` once every page was
        // read, or no read was stable within the rereads. MuPDF reads pages on demand, so
        // a file rewritten in place meanwhile mixes both versions.
        bool checked = false;
        int rereads = 0;
        // The stamp at the end of the last wait for the file to settle.
        std::optional<SourceStamp> settled;
        int round = 0; // counts reads of the file, so a reader of an earlier one stops
        int match = std::numeric_limits<int>::max();
        QString snippet;
        // The newest hit any read of the file found, for when no read is stable.
        int lastMatch = std::numeric_limits<int>::max();
        QString lastSnippet;
        std::vector<std::pair<int, fz_cookie *>> reading; // pages being read and their cookies

        int end() const { return std::min(pages, match); }
        bool read() const { return started && pages >= 0 && busy == 0 && next >= end(); }
        bool complete() const { return read() && (checked || !version); }
    };

    Scan(std::shared_ptr<Shared> shared, const QStringList &paths, QString query,
         quint64 generation, Deliver deliver, std::chrono::milliseconds poll,
         std::chrono::milliseconds bound, std::chrono::milliseconds window)
        : shared(std::move(shared)), query(std::move(query)), generation(generation),
          deliver(std::move(deliver)), poll(poll), bound(bound), window(window)
    {
        files.reserve(paths.size());
        for (const QString &path : paths)
            files.push_back(File{path});
    }

    bool current() const { return shared->generation.load() == generation; }

    // Sends every file that is complete and has no incomplete file before it.
    void deliverReady()
    {
        while (delivered < files.size() && files[delivered].complete()) {
            const File &file = files[delivered++];
            if (file.match != std::numeric_limits<int>::max()) {
                ++matched;
                deliver([path = file.path, page = file.match + 1, snippet = file.snippet](ContentSearch *search) {
                    emit search->hit(path, page, snippet);
                });
            }
            deliver([scanned = int(delivered), total = int(files.size())](ContentSearch *search) {
                emit search->progress(scanned, total);
            });
        }
        if (delivered == files.size())
            finish(false);
        changed.notify_all();
    }

    void finish(bool canceled)
    {
        if (std::exchange(finished, true))
            return;
        deliver([canceled, matched = matched](ContentSearch *search) {
            search->running_ = false;
            emit search->finished(canceled, matched);
        });
    }

    // Whether file `index` may still get pages this thread could help with.
    bool mayNeedHelp(std::size_t index, const std::vector<bool> &visited) const
    {
        const File &file = files[index];
        if (visited[index] || file.complete())
            return false;
        if (file.pages < 0)
            return true;
        if (!file.version)
            return false;
        return file.firstMissed ? file.next < file.end() : file.match != 0 && file.pages > 1;
    }

    // Claims the next page of `index` worth reading in `round`, or returns -1.
    int claim(std::size_t index, int round, fz_cookie *cookie)
    {
        File &file = files[index];
        if (!current() || file.round != round || file.next >= file.end())
            return -1;
        ++file.busy;
        *cookie = {};
        file.reading.emplace_back(file.next, cookie);
        return file.next++;
    }

    void finishPage(std::size_t index, int page, bool hit, QString snippet)
    {
        File &file = files[index];
        std::erase_if(file.reading, [page](const auto &entry) { return entry.first == page; });
        if (page == 0 && !hit)
            file.firstMissed = true;
        if (hit && page < file.match) {
            file.match = page;
            file.snippet = std::move(snippet);
            // A hit on an earlier page makes the later ones irrelevant.
            for (const auto &[later, cookie] : file.reading) {
                if (later > page)
                    cookie->abort = 1;
            }
        }
        --file.busy;
        deliverReady();
    }

    // An attempt at reading a file that is not trusted yet: whether it opened the file, and
    // its stamps from before the open and after the last page or the failed open.
    struct Unsettled
    {
        bool opened = false;
        SourceStamp before;
        SourceStamp after;
    };

    // Reads pages of `index` on `doc`, opened for read `round`, until none is left.
    // Returns the attempt when this thread is to settle the file (settle()).
    std::optional<Unsettled> readPages(std::unique_lock<std::mutex> &lock, fz_context *ctx,
                                       fz_document *doc, std::size_t index, int round,
                                       const Observer &observer)
    {
        pdf_document *pdf = pdf_specifics(ctx, doc);
        bool first = true;
        fz_cookie cookie;
        for (int page = claim(index, round, &cookie); page >= 0; page = claim(index, round, &cookie)) {
            lock.unlock();
            QString text;
            bool hit = false;
            QString snippet;
            if (extractPageText(ctx, doc, page, text, &cookie) && text.contains(query, Qt::CaseInsensitive)) {
                hit = true;
                snippet = makeSnippet(text, query);
            }
            if (std::exchange(first, false) && pdf)
                pdf_set_page_tree_cache(ctx, pdf, 1);
            if (observer)
                observer(testing::Phase::PageRead, files[index].path);
            lock.lock();
            finishPage(index, page, hit, std::move(snippet));
        }
        return check(lock, index, round);
    }

    // Whether `stamp` was modified less than `window` from now, before or after it. A writer
    // may still be at such a file, file times can be coarse or rounded up, and a share's
    // clock can run ahead.
    bool recent(const SourceStamp &stamp) const
    {
        const qint64 now = QDateTime::currentMSecsSinceEpoch();
        return stamp.exists && std::abs(now - stamp.modified) < window.count();
    }

    // Whether a file read with `stamp` counts as settled at it: it is not recent, or a wait
    // for it to settle ended at that stamp.
    bool settledAt(const File &file, const SourceStamp &stamp) const
    {
        return !recent(stamp) || (file.settled && *file.settled == stamp);
    }

    // The thread that finds `index` read in `round` with no other reader reads its stamp
    // again. Returns the attempt when it is not trusted at once, holding the file.
    std::optional<Unsettled> check(std::unique_lock<std::mutex> &lock, std::size_t index, int round)
    {
        File &file = files[index];
        if (!current() || file.round != round || !file.read() || file.checked || !file.version)
            return std::nullopt;
        ++file.busy; // keeps the file incomplete without the lock
        const QString path = file.path;
        lock.unlock();
        const SourceStamp after = sourceStamp(path);
        lock.lock();
        --file.busy;
        if (file.match != std::numeric_limits<int>::max()) {
            file.lastMatch = file.match;
            file.lastSnippet = file.snippet;
        }
        if (!current() || (after == *file.version && settledAt(file, after))) {
            file.checked = true;
            deliverReady();
            return std::nullopt;
        }
        if (after.missing) {
            finalize(file, std::numeric_limits<int>::max(), QString());
            return std::nullopt;
        }
        file.busy = 1;
        return Unsettled{true, *file.version, after};
    }

    // Waits for the file of an attempt not trusted yet to settle. Then trusts an attempt
    // that opened the file and had the settled stamp throughout, or ends the file, or
    // prepares another read and returns true. Called and returns with `lock` held, while
    // this thread holds the file.
    bool settle(std::unique_lock<std::mutex> &lock, std::size_t index, const QString &key,
                const Unsettled &attempt, const Observer &observer)
    {
        const QString path = files[index].path;
        const std::optional<SourceStamp> earlier = files[index].settled;
        lock.unlock();
        const SourceStamp settled = waitUntilSettled(path, key, earlier, observer);
        lock.lock();
        File &file = files[index];
        file.busy = 0;
        file.settled = settled;
        if (!current() || settled.missing) {
            finalize(file, std::numeric_limits<int>::max(), QString());
            return false;
        }
        if (attempt.opened && attempt.before == attempt.after && attempt.after == settled) {
            file.checked = true;
            deliverReady();
            return false;
        }
        if (!startReread(file)) {
            conclude(file);
            return false;
        }
        file.busy = 1;
        return true;
    }

    // Prepares another read of `file`, unless its rereads are used up.
    bool startReread(File &file)
    {
        if (!current() || file.rereads >= kRereads)
            return false;
        ++file.rereads;
        ++file.round;
        file.pages = -1;
        file.next = 0;
        file.firstMissed = false;
        file.match = std::numeric_limits<int>::max();
        file.snippet.clear();
        return true;
    }

    // Ends `file` with the newest hit any read found, or a miss.
    void conclude(File &file)
    {
        finalize(file, file.lastMatch, file.lastSnippet);
    }

    void finalize(File &file, int match, QString snippet)
    {
        file.pages = 0;
        file.next = 0;
        file.match = match;
        file.snippet = std::move(snippet);
        file.checked = true;
        deliverReady();
    }

    // Waits until `path` has settled: two stamps in a row alike, `poll` apart, while no
    // writer of Mervin's has it, and the file is not recent or still has the stamp
    // `earlier`, at which an earlier wait ended. Gives up after `bound`, and at once when
    // this search is replaced or its service destroyed. Holds no lock of the scan
    // meanwhile. Returns the last stamp it read.
    SourceStamp waitUntilSettled(const QString &path, const QString &key,
                                 const std::optional<SourceStamp> &earlier, const Observer &observer)
    {
        if (observer)
            observer(testing::Phase::Settling, path);
        const auto deadline = std::chrono::steady_clock::now() + bound;
        SourceStamp last = sourceStamp(path);
        for (;;) {
            {
                std::unique_lock lock(shared->mutex);
                if (shared->wake.wait_for(lock, poll, [this] { return !current(); }))
                    return last;
            }
            if (observer)
                observer(testing::Phase::Polling, path);
            const SourceStamp now = sourceStamp(path);
            const bool quiet = now == last && (!recent(now) || (earlier && now == *earlier));
            if ((quiet && !job::destinationInUse(key)) || std::chrono::steady_clock::now() >= deadline)
                return now;
            last = now;
        }
    }

    // Opens the next file, or helps with an open one, until no work is left.
    void work(fz_context *ctx, const Observer &observer)
    {
        std::vector<bool> visited(files.size());
        std::unique_lock lock(mutex);
        while (current()) {
            if (nextFile < files.size()) {
                const std::size_t index = nextFile++;
                files[index].started = true;
                files[index].busy = 1;
                const QString path = files[index].path;
                lock.unlock();
                open(lock, ctx, index, path, std::nullopt, observer);
                continue;
            }
            std::size_t index = delivered;
            for (; index < files.size(); ++index) {
                const File &file = files[index];
                if (!visited[index] && file.version && file.firstMissed && file.next < file.end())
                    break;
            }
            if (index == files.size()) {
                bool wait = false;
                for (std::size_t i = delivered; i < files.size() && !wait; ++i)
                    wait = mayNeedHelp(i, visited);
                if (!wait)
                    break;
                changed.wait(lock);
                continue;
            }
            visited[index] = true; // one visit per file: it reads until no page is left
            const QString path = files[index].path;
            const QString key = files[index].key;
            const SourceStamp version = *files[index].version;
            // A read that starts while this thread opens the file is of another version.
            const int round = files[index].round;
            lock.unlock();
            // Like the opening thread, skip a file a writer has started on since.
            int pages = 0;
            fz_document *doc = job::destinationInUse(key) ? nullptr : openDocument(ctx, path.toUtf8(), &pages);
            // A file replaced or changed since the opening thread read it could give
            // different pages. Checked after the open, which fixes the version read.
            const bool same = doc && sourceStamp(path) == version;
            if (same && observer)
                observer(testing::Phase::HelperOpened, path);
            lock.lock();
            if (!doc)
                continue;
            const std::optional<Unsettled> pending =
                same ? readPages(lock, ctx, doc, index, round, observer) : std::nullopt;
            lock.unlock();
            fz_drop_document(ctx, doc);
            if (same && observer)
                observer(testing::Phase::HelperDone, path);
            if (pending)
                open(lock, ctx, index, path, pending, observer);
            else
                lock.lock();
        }
    }

    // Reads file `index`, which this thread holds, until an attempt is trusted or the
    // rereads are used up. `pending` is an attempt at the file to settle first. Called
    // without `lock`, returns with it held.
    void open(std::unique_lock<std::mutex> &lock, fz_context *ctx, std::size_t index,
              const QString &path, std::optional<Unsettled> pending, const Observer &observer)
    {
        // Resolve links on this worker. The query skips known writers without
        // reserving reads against a writer that starts afterward.
        const QString key = fileKey(QFileInfo(path));
        for (;;) {
            if (pending) {
                lock.lock();
                if (!settle(lock, index, key, *pending, observer))
                    return;
                lock.unlock();
                pending.reset();
            }
            fz_document *doc = nullptr;
            int pages = 0;
            SourceStamp before;
            SourceStamp after; // after a failed open, or of a file a writer of Mervin's has
            bool inUse = false;
            if (current()) {
                inUse = job::destinationInUse(key);
                if (inUse) {
                    after = sourceStamp(path);
                } else {
                    if (observer)
                        observer(testing::Phase::Opening, path);
                    // Before the open, so a version written meanwhile differs from it.
                    before = sourceStamp(path);
                    doc = openDocument(ctx, path.toUtf8(), &pages);
                    if (doc) {
                        skipPageTreeForFirstPage(ctx, doc);
                    } else if (before.exists) {
                        if (observer)
                            observer(testing::Phase::OpenFailed, path);
                        after = sourceStamp(path);
                    }
                }
            }
            lock.lock();
            File &file = files[index];
            file.key = key;
            if (!doc) {
                const bool reread = file.rereads > 0;
                const bool lookupFailed = !inUse && !before.exists && !before.missing;
                // An existing file that cannot be opened and that no writer is at.
                const bool unreadable = !inUse && before.exists && after == before && !recent(after);
                const bool missing = inUse ? after.missing : before.missing || after.missing;
                if (current() && !missing && !unreadable && !lookupFailed && (reread || !inUse)) {
                    pending = Unsettled{false, before, after}; // the file keeps this thread's hold
                    lock.unlock();
                    continue;
                }
                --file.busy;
                if (current() && reread && (lookupFailed || unreadable))
                    conclude(file);
                else
                    finalize(file, std::numeric_limits<int>::max(), QString());
                return;
            }
            file.pages = std::max(pages, 0);
            if (before.exists)
                file.version = before;
            --file.busy;
            deliverReady();
            pending = readPages(lock, ctx, doc, index, file.round, observer);
            lock.unlock();
            fz_drop_document(ctx, doc);
            if (!pending) {
                lock.lock();
                return;
            }
        }
    }

    const std::shared_ptr<Shared> shared;
    const QString query;
    const quint64 generation;
    const Deliver deliver;
    const std::chrono::milliseconds poll;
    const std::chrono::milliseconds bound;
    const std::chrono::milliseconds window;

    std::mutex mutex;
    std::condition_variable changed;
    std::vector<File> files;        // guarded by mutex
    std::size_t nextFile = 0;       // guarded by mutex
    std::size_t delivered = 0;      // guarded by mutex
    int matched = 0;                // guarded by mutex
    bool finished = false;          // guarded by mutex
    int workers = 0;                // guarded by mutex: helper threads still running
};

ContentSearch::ContentSearch(QObject *parent)
    : QObject(parent)
    , shared_(std::make_shared<Shared>())
{
    shared_->owner = this;
}

ContentSearch::~ContentSearch()
{
    shared_->generation.fetch_add(1);
    {
        std::lock_guard lock(shared_->mutex);
        shared_->pending.reset();
    }
    shared_->wake.notify_all();
}

void ContentSearch::testing::observe(
    ContentSearch &search, std::function<void(Phase, const QString &)> observer)
{
    std::lock_guard lock(search.shared_->mutex);
    search.shared_->observer = std::move(observer);
}

void ContentSearch::testing::settleTiming(ContentSearch &search, std::chrono::milliseconds poll,
                                          std::chrono::milliseconds bound,
                                          std::chrono::milliseconds window)
{
    std::lock_guard lock(search.shared_->mutex);
    search.shared_->poll = poll;
    search.shared_->bound = bound;
    search.shared_->window = window;
}

void ContentSearch::cancel()
{
    shared_->generation.fetch_add(1);
    {
        std::lock_guard lock(shared_->mutex);
        shared_->pending.reset();
    }
    shared_->wake.notify_all();
    if (std::exchange(running_, false))
        emit finished(true, 0);
}

void ContentSearch::start(const QStringList &paths, const QString &query)
{
    const quint64 generation = shared_->generation.fetch_add(1) + 1;
    const bool empty = query.trimmed().isEmpty() || paths.isEmpty();
    running_ = !empty;
    if (empty) {
        {
            std::lock_guard lock(shared_->mutex);
            shared_->pending.reset();
        }
        shared_->wake.notify_all();
        emit finished(false, 0);
        return;
    }
    bool startTask = false;
    {
        std::lock_guard lock(shared_->mutex);
        shared_->pending = Shared::Request{paths, query, generation};
        startTask = !std::exchange(shared_->running, true);
    }
    shared_->wake.notify_all();
    if (startTask)
        background::start([shared = shared_] { drain(shared); });
}

void ContentSearch::drain(const std::shared_ptr<Shared> &shared)
{
    // A context of its own, with a store of its own, so it does not depend on the
    // render engine. It shares the process's MuPDF locks, which guard MuPDF's
    // global state. Each file is dropped once scanned, so a small store is enough.
    fz_context *ctx = fz_new_context(nullptr, sharedMuPdfLocks(), 32 << 20);
    if (ctx) {
        fz_set_warning_callback(ctx, [](void *, const char *) {}, nullptr);
        fz_register_document_handlers(ctx);
        // Only text is kept, and text colours need no colour management.
        fz_disable_icc(ctx);
    }
    for (;;) {
        Shared::Request request;
        {
            std::lock_guard lock(shared->mutex);
            if (!shared->pending) {
                shared->running = false;
                break;
            }
            request = std::move(*shared->pending);
            shared->pending.reset();
        }
        run(shared, request.paths, request.query, request.generation, ctx);
    }
    if (ctx)
        fz_drop_context(ctx);
}

// Searches the current generation while excluding paths owned by active output writers.
void ContentSearch::run(const std::shared_ptr<Shared> &shared, const QStringList &paths,
                        const QString &query, quint64 generation, fz_context *ctx)
{
    std::function<void(testing::Phase, const QString &)> observer;
    std::chrono::milliseconds poll;
    std::chrono::milliseconds bound;
    std::chrono::milliseconds window;
    {
        std::lock_guard lock(shared->mutex);
        observer = shared->observer;
        poll = shared->poll;
        bound = shared->bound;
        window = shared->window;
    }
    if (observer)
        observer(testing::Phase::Started, query);

    const QPointer<QObject> owner = shared->owner; // set before any search starts
    // Runs `fn` on the owner's thread if the owner is still there and this run is
    // still the current one.
    const auto deliver = [owner, shared, generation](std::function<void(ContentSearch *)> fn) {
        background::post(owner, [owner, shared, generation, fn] {
            if (shared->generation.load() == generation)
                fn(static_cast<ContentSearch *>(owner.data()));
        });
    };

    auto scan = std::make_shared<Scan>(shared, paths, query, generation, deliver, poll, bound, window);
    if (ctx) {
        // Clone here, not on the helpers: cloning reads `ctx`, which this thread uses.
        std::vector<fz_context *> helpers;
        for (int i = 1; i < workerCount(); ++i) {
            if (fz_context *clone = fz_clone_context(ctx))
                helpers.push_back(clone);
        }
        {
            std::lock_guard lock(scan->mutex);
            scan->workers = int(helpers.size());
        }
        for (fz_context *clone : helpers) {
            background::start([scan, clone, observer] {
                scan->work(clone, observer);
                fz_drop_context(clone);
                std::lock_guard lock(scan->mutex);
                --scan->workers;
                scan->changed.notify_all();
            });
        }
        scan->work(ctx, observer);
    }

    std::unique_lock lock(scan->mutex);
    scan->changed.wait(lock, [&] { return scan->workers == 0 || scan->finished; });
    scan->finish(ctx != nullptr);
    // Helpers still opening a file whose pages were all taken finish before the next
    // query starts, so stuck searches keep holding only this query's threads.
    scan->changed.wait(lock, [&] { return scan->workers == 0; });
}

} // namespace mervin
