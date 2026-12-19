#include "render/DocumentSearch.h"
#include "render/Document.h"
#include "render/RenderEngine.h"

#include <QPointer>
#include <mutex>

namespace mervin {
namespace {
std::mutex observerMutex;
std::function<void(DocumentSearch::testing::Phase, const QString &)> searchObserver;

// Text matched on the calling thread at most, in UTF-16 code units, which keeps
// that work to a fraction of a millisecond.
constexpr qsizetype kInlineSearchLimit = 64 * 1024;
}

void DocumentSearch::testing::observe(std::function<void(Phase, const QString &)> observer)
{
    std::lock_guard lock(observerMutex);
    searchObserver = std::move(observer);
}

DocumentSearch::DocumentSearch(RenderEngine *engine) : engine_(engine)
{
}

DocumentSearch::~DocumentSearch()
{
    cancel();
}

void DocumentSearch::cancel()
{
    extraction_->stop();
    extraction_ = std::make_shared<job::State>();
    ++*generation_;
    searches_.clear();
}

void DocumentSearch::clear()
{
    cancel();
    index_.reset();
    forgotten_.reset();
    texts_.reset();
    textsUndecided_ = true;
    document_.reset();
}

void DocumentSearch::forgetPages(const std::vector<int> &pages)
{
    if (!index_)
        return;
    ++edits_;
    texts_.reset();
    textsUndecided_ = true;
    std::lock_guard lock(forgotten_->mutex);
    forgotten_->pages.insert(forgotten_->pages.end(), pages.begin(), pages.end());
}

void DocumentSearch::start(Document *document, const QString &query, bool matchCase,
                           bool wholeWord, std::function<void(std::vector<TextMatch>)> completed)
{
    cancel();
    if (!document || query.isEmpty())
        return;
    std::function<void(testing::Phase, const QString &)> observer;
    {
        std::lock_guard lock(observerMutex);
        observer = searchObserver;
    }
    if (observer)
        observer(testing::Phase::Requested, query);
    if (document_ != document->lifetime()) {
        document_ = document->lifetime();
        index_ = std::make_shared<TextIndex>(engine_->baseContext(), document, false);
        forgotten_ = std::make_shared<Forgotten>();
        texts_.reset();
        textsUndecided_ = true;
    }
    const quint64 generation = generation_->load();
    const QPointer<QObject> owner(this);
    if (texts_) {
        if (observer)
            observer(testing::Phase::Started, query);
        auto result = TextIndex::searchTexts(*texts_, query, matchCase, wholeWord);
        background::post(owner, [generations = generation_, generation, result = std::move(result),
                                 completed = std::move(completed)] {
            if (generations->load() == generation)
                completed(result);
        });
        if (observer)
            observer(testing::Phase::CompletionQueued, query);
        return;
    }
    searches_.add([owner, generations = generation_, index = index_, forgotten = forgotten_,
                   lifetime = document_, query, matchCase, wholeWord, generation, observer,
                   state = extraction_, undecided = textsUndecided_, edits = edits_,
                   completed = std::move(completed)] {
        const job::Scope scope(*state);
        if (observer)
            observer(testing::Phase::Started, query);
        std::vector<int> stale;
        {
            std::lock_guard lock(forgotten->mutex);
            stale.swap(forgotten->pages);
        }
        for (const int page : stale)
            index->discardPage(page);
        const auto canceled = [&generations, generation] { return generations->load() != generation; };
        auto result = index->search(query, matchCase, wholeWord, canceled);
        // Decided once every page is read. Longer text keeps searching on the worker.
        bool decided = false;
        std::shared_ptr<const std::vector<QString>> texts;
        if (undecided && !canceled()) {
            if (const auto length = index->textLength()) {
                decided = true;
                if (*length <= kInlineSearchLimit) {
                    if (auto all = index->pageTexts())
                        texts = std::make_shared<const std::vector<QString>>(std::move(*all));
                }
            }
        }
        background::post(owner, [owner, generations, generation, lifetime, decided, edits,
                                 texts = std::move(texts), result = std::move(result), completed] {
            auto *self = static_cast<DocumentSearch *>(owner.data());
            if (decided && self->document_ == lifetime && self->textsUndecided_
                && self->edits_ == edits) {
                self->textsUndecided_ = false;
                self->texts_ = texts;
            }
            if (generations->load() == generation)
                completed(result);
        });
        if (observer)
            observer(testing::Phase::CompletionQueued, query);
    });
}
}
