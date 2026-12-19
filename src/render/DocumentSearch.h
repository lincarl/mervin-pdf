#pragma once

#include "io/Background.h"
#include "io/JobContext.h"
#include "render/TextIndex.h"
#include <QObject>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>

namespace mervin {
class RenderEngine;
struct DocumentLifetime;

// One serial worker per viewer; replacing a query never waits for extraction.
class DocumentSearch : public QObject
{
public:
    explicit DocumentSearch(RenderEngine *engine);
    // Cancels the search without waiting for it. One stuck reading a page from a
    // drive that stopped answering ends once the read returns.
    ~DocumentSearch() override;
    // `completed` runs later on this object's thread, never within start(). Once a search
    // has read every page of the document, later small searches match that text on the
    // calling thread instead of the worker, so their results come before the next paint.
    void start(Document *document, const QString &query, bool matchCase, bool wholeWord,
               std::function<void(std::vector<TextMatch>)> completed);
    void cancel();
    // Cancel extraction and release its retained text index when the document unloads.
    void clear();
    // The next search reads these pages of the document again, after an edit changed them.
    void forgetPages(const std::vector<int> &pages);

    struct testing {
        enum class Phase { Requested, Started, CompletionQueued };
        // Observes search phases: Requested on the thread calling start(), for every
        // search start() takes on; Started on the worker or, for text already read, on the
        // thread calling start(). Copied when start() runs.
        static void observe(std::function<void(Phase, const QString &)> observer);
    };

private:
    RenderEngine *engine_;
    background::SerialQueue searches_;
    std::shared_ptr<job::State> extraction_ = std::make_shared<job::State>();
    // Shared with the searches, which may outlive this.
    std::shared_ptr<std::atomic<quint64>> generation_ = std::make_shared<std::atomic<quint64>>(0);
    std::shared_ptr<DocumentLifetime> document_;
    std::shared_ptr<TextIndex> index_;
    // Pages of index_ to read again, dropped by the next search before it reads any.
    struct Forgotten
    {
        std::mutex mutex;
        std::vector<int> pages;
    };
    std::shared_ptr<Forgotten> forgotten_;
    // Every page's text of document_, once a search has read them all, when it is short
    // enough to match on the calling thread.
    std::shared_ptr<const std::vector<QString>> texts_;
    // Whether a search has yet to find out if texts_ applies to document_.
    bool textsUndecided_ = true;
    // Counts forgetPages() calls, so a search that read a page before an edit does not
    // keep its text in texts_.
    quint64 edits_ = 0;
};
}
