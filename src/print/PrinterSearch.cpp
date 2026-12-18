#include "print/PrinterSearch.h"

#include "io/Background.h"

#include <QPointer>
#include <QPrinter>
#include <QTimer>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>

namespace mervin::printing {

namespace {

// The printer QPrinter would choose: the default, else the first one found.
QString wantedPrinter(const QString &defaultName, const Printers &printers)
{
    if (!defaultName.isEmpty())
        return defaultName;
    return printers.isEmpty() ? QString() : printers.first().name;
}

const Printer *findPrinter(const Printers &printers, const QString &name)
{
    const auto found = std::ranges::find(printers, name, &Printer::name);
    return found != printers.cend() && !name.isEmpty() ? &*found : nullptr;
}

} // namespace

Printers printersFrom(const QList<QPrinterInfo> &infos)
{
    Printers printers;
    printers.reserve(infos.size());
    for (const QPrinterInfo &info : infos)
        printers.append({info.printerName(), info.description(), info});
    return printers;
}

// Shared with the search's thread, which fills it in two steps: the list, then the
// QPrinter for the next dialog.
struct PrinterSearch::Job
{
    std::mutex mutex;
    std::condition_variable changed;
    std::optional<PrinterList> list; // guarded by mutex
    bool listTaken = false;          // guarded by mutex
    std::unique_ptr<QPrinter> printer; // guarded by mutex
    QString printerFor;              // guarded by mutex
    bool done = false;               // guarded by mutex
    std::atomic<bool> abandoned{false};
};

PrinterSearch::Backend PrinterSearch::system()
{
    Backend backend;
    backend.defaultName = [] { return QPrinterInfo::defaultPrinterName(); };
    backend.search = [] {
        PrinterList list;
        list.defaultName = QPrinterInfo::defaultPrinterName();
        list.printers = printersFrom(QPrinterInfo::availablePrinters());
        return list;
    };
    backend.printer = [](const Printer *use) {
        return std::make_unique<QPrinter>(use ? use->info : QPrinterInfo(), QPrinter::HighResolution);
    };
    backend.now = [] {
        return qint64(std::chrono::duration_cast<std::chrono::milliseconds>(
                          std::chrono::steady_clock::now().time_since_epoch())
                          .count());
    };
    return backend;
}

PrinterSearch::PrinterSearch(Backend backend, QObject *parent)
    : QObject(parent)
    , backend_(std::move(backend))
    , timer_(new QTimer(this))
{
    timer_->setSingleShot(true);
    connect(timer_, &QTimer::timeout, this, &PrinterSearch::checkDue);
}

PrinterSearch::~PrinterSearch()
{
    if (job_)
        job_->abandoned = true;
}

void PrinterSearch::setShown(bool shown)
{
    shown_ = shown;
    checkDue();
}

void PrinterSearch::checkDue()
{
    if (shown_ && !job_ && (!lastStart_ || backend_.now() - *lastStart_ >= kIntervalMs))
        start();
    schedule();
}

std::optional<qint64> PrinterSearch::dueAt() const
{
    if (!timer_->isActive() || !lastStart_)
        return std::nullopt;
    return *lastStart_ + kIntervalMs;
}

void PrinterSearch::schedule()
{
    // A running search schedules the next one when it ends, so a search that never
    // returns starts no other.
    if (!shown_ || job_ || !lastStart_) {
        timer_->stop();
        return;
    }
    const qint64 wait = std::clamp<qint64>(*lastStart_ + kIntervalMs - backend_.now(), 0, kIntervalMs);
    timer_->start(int(wait));
}

void PrinterSearch::start()
{
    if (job_)
        return;
    if (!pluginLoaded_) {
        backend_.defaultName();
        pluginLoaded_ = true;
    }
    lastStart_ = backend_.now();
    auto job = std::make_shared<Job>();
    job_ = job;
    const QPointer<QObject> self(this);
    background::startUnawaited([job, self, search = backend_.search, printer = backend_.printer] {
        const PrinterList list = search();
        const QString wanted = wantedPrinter(list.defaultName, list.printers);
        // Its own copy, as the GUI thread takes the list before this thread is done.
        std::optional<Printer> use;
        if (const Printer *found = findPrinter(list.printers, wanted))
            use = *found;
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
            job->list = list;
        }
        job->changed.notify_all();
        const auto take = [self] {
            if (auto *owner = qobject_cast<PrinterSearch *>(self.data()))
                owner->take();
        };
        background::post(self, take);
        if (job->abandoned)
            return;
        auto prepared = printer(use ? &*use : nullptr);
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
            job->printer = std::move(prepared);
            job->printerFor = wanted;
            job->done = true;
        }
        background::post(self, take);
    });
}

void PrinterSearch::take()
{
    if (!job_)
        return;
    std::optional<PrinterList> list;
    std::unique_ptr<QPrinter> printer;
    QString printerFor;
    bool done = false;
    {
        const std::lock_guard<std::mutex> lock(job_->mutex);
        if (job_->list && !job_->listTaken) {
            list = job_->list;
            job_->listTaken = true;
        }
        if (job_->done) {
            printer = std::move(job_->printer);
            printerFor = job_->printerFor;
            done = true;
        }
    }
    if (done) {
        ready_ = std::move(printer);
        readyFor_ = printerFor;
        job_.reset();
    }
    if (list)
        list_ = std::move(*list);
    if (done)
        schedule();
    if (list)
        emit found(*list_);
}

PrinterSearch::Ready PrinterSearch::forDialog()
{
    take();
    const bool running = job_ != nullptr;
    start();
    if (running)
        lastStart_ = backend_.now();
    schedule();
    if (!list_) {
        auto printer = backend_.printer(nullptr);
        if (job_) {
            const std::shared_ptr<Job> job = job_;
            std::unique_lock<std::mutex> lock(job->mutex);
            job->changed.wait(lock, [&job] { return job->list.has_value(); });
        }
        take();
        return {*list_, std::move(printer)};
    }
    const QString wanted = wantedPrinter(backend_.defaultName(), list_->printers);
    if (ready_ && readyFor_ == wanted)
        return {*list_, std::move(ready_)};
    ready_.reset();
    // Outside the list, QPrinter chooses. It finds a default printer added since the
    // last search without a search, and searches only when there is no default.
    return {*list_, backend_.printer(findPrinter(list_->printers, wanted))};
}

} // namespace mervin::printing
