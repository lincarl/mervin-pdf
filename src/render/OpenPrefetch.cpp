#include "render/OpenPrefetch.h"

#include "io/Background.h"
#include "io/JobContext.h"
#include "io/SourceStamp.h"
#include "render/Document.h"
#include "render/RenderEngine.h"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <utility>

namespace mervin::openprefetch {

namespace {

struct Prefetch
{
    const fz_context *base = nullptr;
    QString path;
    job::State state;
    std::mutex mutex;
    std::condition_variable finished;
    bool done = false;      // guarded by mutex
    bool abandoned = false; // guarded by mutex
    std::unique_ptr<Document> document; // guarded by mutex
    SourceStamp stamp;                  // guarded by mutex
};

std::mutex pendingMutex;
std::shared_ptr<Prefetch> pending; // guarded by pendingMutex

thread_local bool prefetching = false;

void abandon(const std::shared_ptr<Prefetch> &prefetch)
{
    std::unique_ptr<Document> document;
    {
        std::lock_guard lock(prefetch->mutex);
        prefetch->abandoned = true;
        document = std::move(prefetch->document);
    }
    prefetch->state.stop();
    Document::closeInBackground(std::move(document));
}

} // namespace

void start(std::shared_ptr<DocumentOpener> opener, const fz_context *base, const QString &path)
{
    auto prefetch = std::make_shared<Prefetch>();
    prefetch->base = base;
    prefetch->path = path;
    std::shared_ptr<Prefetch> previous;
    {
        std::lock_guard lock(pendingMutex);
        previous = std::exchange(pending, prefetch);
    }
    if (previous)
        abandon(previous);
    background::start([prefetch, opener = std::move(opener)] {
        std::unique_ptr<Document> document;
        SourceStamp before;
        bool unchanged = false;
        {
            const job::Scope scope(prefetch->state);
            prefetching = true;
            before = sourceStamp(prefetch->path);
            document = opener->open(prefetch->path, QString(), nullptr, nullptr);
            unchanged = document && before == sourceStamp(prefetch->path);
            prefetching = false;
        }
        {
            std::lock_guard lock(prefetch->mutex);
            prefetch->done = true;
            if (!prefetch->abandoned && unchanged) {
                prefetch->document = std::move(document);
                prefetch->stamp = before;
            }
        }
        prefetch->finished.notify_all();
    });
}

std::unique_ptr<Document> take(const fz_context *base, const QString &path, const QString &password)
{
    if (prefetching || !password.isEmpty())
        return nullptr;
    std::shared_ptr<Prefetch> prefetch;
    {
        std::lock_guard lock(pendingMutex);
        if (!pending || pending->base != base || pending->path != path)
            return nullptr;
        prefetch = std::exchange(pending, nullptr);
    }
    std::unique_lock lock(prefetch->mutex);
    quint64 ticks = 0;
    while (!prefetch->done) {
        if (job::stopped()) {
            lock.unlock();
            abandon(prefetch);
            return nullptr;
        }
        prefetch->finished.wait_for(lock, std::chrono::milliseconds(20));
        if (const quint64 now = prefetch->state.snapshot().ticks; now != ticks) {
            ticks = now;
            job::progressed();
        }
    }
    std::unique_ptr<Document> document = std::move(prefetch->document);
    const SourceStamp stamp = prefetch->stamp;
    lock.unlock();
    if (document && !(sourceStamp(path) == stamp))
        document.reset();
    return document;
}

void discard()
{
    std::shared_ptr<Prefetch> prefetch;
    {
        std::lock_guard lock(pendingMutex);
        prefetch = std::exchange(pending, nullptr);
    }
    if (prefetch)
        abandon(prefetch);
}

} // namespace mervin::openprefetch
