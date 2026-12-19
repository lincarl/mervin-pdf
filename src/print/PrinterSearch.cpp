#include "print/PrinterSearch.h"

#include "io/Background.h"
#include "print/PrintServer.h"

#include <QGuiApplication>
#include <QPointer>
#include <QPrinter>
#include <QTimer>

#ifdef Q_OS_LINUX
#include <qpa/qplatformprintplugin.h>
#include <time.h>
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <limits>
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
    for (const QPrinterInfo &info : infos) {
        if (!info.isNull() && !info.printerName().isEmpty())
            printers.append({info.printerName(), info.description(), info});
    }
    return printers;
}

void loadPrintSupport()
{
#ifdef Q_OS_LINUX
    QPlatformPrinterSupportPlugin::get();
#else
    // No public call creates it without asking the print server.
    QPrinterInfo::defaultPrinterName();
#endif
}

// Shared with the search's thread, which fills it in two steps: the list, then the
// QPrinter for the next dialog.
struct PrinterSearch::Job
{
    std::mutex mutex;
    std::condition_variable changed;
    bool begun = false;              // guarded by mutex
    bool takenOver = false;          // guarded by mutex: the GUI thread searched instead
    std::optional<PrinterList> list; // guarded by mutex
    bool listTaken = false;          // guarded by mutex
    // The printer a QPrinter prepared earlier is for, which is kept when the list
    // still wants it and the print server discovered it. Guarded by mutex until begun.
    std::optional<QString> keep;
    std::unique_ptr<QPrinter> printer; // guarded by mutex
    QPrinterInfo details;            // guarded by mutex
    QString printerFor;              // guarded by mutex
    bool kept = false;               // guarded by mutex
    bool passwordNeeded = false;     // guarded by mutex: the list was refused a password
    bool failed = false;             // guarded by mutex: the print server could not be asked
    bool done = false;               // guarded by mutex
    std::atomic<bool> abandoned{false};
};

PrinterSearch::Backend PrinterSearch::system()
{
    Backend backend;
    backend.loadSupport = loadPrintSupport;
    backend.search = listPrinters;
    backend.details = [](const QString &name) -> std::optional<QPrinterInfo> {
        QPrinterInfo info = QPrinterInfo::printerInfo(name);
        if (info.isNull())
            return std::nullopt;
        return info;
    };
    backend.printer = [](const Printer *use) {
        const QPrinterInfo info = !use ? QPrinterInfo()
            : use->info ? *use->info : QPrinterInfo::printerInfo(use->name);
        return std::make_unique<QPrinter>(info, QPrinter::HighResolution);
    };
    backend.chosen = []() -> std::optional<Printer> {
        // As QPrinter finds a printer when it is given none.
        QPrinterInfo info = QPrinterInfo::defaultPrinter();
        if (info.isNull()) {
            const QStringList names = QPrinterInfo::availablePrinterNames();
            if (!names.isEmpty())
                info = QPrinterInfo::printerInfo(names.first());
        }
        if (info.isNull())
            return std::nullopt;
        return Printer{info.printerName(), info.description(), info};
    };
    backend.usable = [](const QPrinter &printer, const QString &name, const QPrinterInfo &details) {
        return printer.outputFormat() == QPrinter::NativeFormat && printer.printerName() == name
               && !details.isNull();
    };
    backend.now = [] {
#ifdef Q_OS_LINUX
        // The steady clock stops while the computer is suspended.
        timespec now;
        if (clock_gettime(CLOCK_BOOTTIME, &now) == 0)
            return qint64(now.tv_sec) * 1000 + now.tv_nsec / 1000000;
#endif
        return qint64(std::chrono::duration_cast<std::chrono::milliseconds>(
                          std::chrono::steady_clock::now().time_since_epoch())
                          .count());
    };
    backend.run = background::startUnawaited;
    backend.refusingPasswords = refusingPasswords;
    return backend;
}

PrinterSearch::PrinterSearch(Backend backend, QObject *parent)
    : QObject(parent)
    , backend_(std::move(backend))
    , timer_(new QTimer(this))
{
    timer_->setSingleShot(true);
    connect(timer_, &QTimer::timeout, this, &PrinterSearch::checkDue);
    // The timer stops while the computer is suspended. The application usually becomes
    // active again afterwards, as when the screen is unlocked.
    if (auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        connect(app, &QGuiApplication::applicationStateChanged, this,
                [this](Qt::ApplicationState state) {
                    if (state == Qt::ApplicationActive)
                        checkDue();
                });
    }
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

void PrinterSearch::delayFirstSearch(qint64 ms)
{
    firstSearchAt_ = backend_.now() + ms;
    checkDue();
}

void PrinterSearch::checkDue()
{
    const qint64 now = backend_.now();
    const bool due = lastStart_ ? now - *lastStart_ >= kIntervalMs
                                : !firstSearchAt_ || now >= *firstSearchAt_;
    if (shown_ && !job_ && due)
        start();
    schedule();
}

std::optional<qint64> PrinterSearch::dueAt() const
{
    if (!timer_->isActive())
        return std::nullopt;
    return lastStart_ ? *lastStart_ + kIntervalMs : firstSearchAt_;
}

void PrinterSearch::schedule()
{
    // A running search schedules the next one when it ends, so a search that never
    // returns starts no other.
    const std::optional<qint64> at = lastStart_ ? *lastStart_ + kIntervalMs : firstSearchAt_;
    if (!shown_ || job_ || !at) {
        timer_->stop();
        return;
    }
    const qint64 wait = std::clamp<qint64>(*at - backend_.now(), 0,
                                           std::numeric_limits<int>::max());
    timer_->start(int(wait));
}

// A search Print starts prepares the next dialog's QPrinter, as Print takes this one.
void PrinterSearch::start(bool keepPrepared)
{
    if (job_)
        return;
    if (!pluginLoaded_) {
        backend_.loadSupport();
        pluginLoaded_ = true;
    }
    lastStart_ = backend_.now();
    auto job = std::make_shared<Job>();
    // Without its printer's details, as when the printer could not be found, a QPrinter
    // is on another printer or on PDF output.
    if (ready_ && keepPrepared && backend_.usable(*ready_, readyFor_, readyDetails_))
        job->keep = readyFor_;
    job_ = job;
    const QPointer<QObject> self(this);
    backend_.run([job, self, search = backend_.search, details = backend_.details,
                  printer = backend_.printer, refusing = backend_.refusingPasswords] {
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
            if (job->takenOver || job->abandoned)
                return;
            job->begun = true;
        }
        const auto take = [self] {
            if (auto *owner = qobject_cast<PrinterSearch *>(self.data()))
                owner->take();
        };
        // A list made while a password was refused may lack every printer.
        std::optional<PrinterList> found;
        const bool refused = refusing([&found, &search] { found = search(); });
        if (refused || !found) {
            {
                const std::lock_guard<std::mutex> lock(job->mutex);
                job->passwordNeeded = refused;
                job->failed = !refused;
                job->done = true;
            }
            job->changed.notify_all();
            background::post(self, take);
            return;
        }
        PrinterList &list = *found;
        const QString wanted = wantedPrinter(list.defaultName, list.printers);
        const Printer *chosen = findPrinter(list.printers, wanted);
        const bool keep = chosen && chosen->discovered && job->keep == wanted;
        // Reading a discovered printer's details makes the print server ask that printer,
        // so of those only the printer a QPrinter is prepared for is read. Details refused
        // a password or not read, as while the print server restarts, stay unread, and the
        // GUI thread, where Qt's dialog can answer, reads them when it needs them.
        for (Printer &each : list.printers) {
            if (each.discovered && (keep || each.name != wanted))
                continue;
            if (job->abandoned)
                return;
            std::optional<QPrinterInfo> read;
            if (!refusing([&read, &details, &each] { read = details(each.name); }))
                each.info = read;
        }
        // Its own copy, as the GUI thread takes the list before this thread is done. Found
        // again, as reading the details can detach the list from data it shared.
        std::optional<Printer> use;
        if (const Printer *read = findPrinter(list.printers, wanted))
            use = *read;
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
            job->list = list;
        }
        job->changed.notify_all();
        background::post(self, take);
        if (job->abandoned)
            return;
        if (keep) {
            {
                const std::lock_guard<std::mutex> lock(job->mutex);
                job->kept = true;
                job->done = true;
            }
            background::post(self, take);
            return;
        }
        std::unique_ptr<QPrinter> prepared;
        // A QPrinter made without the printer's details, or while a password was refused,
        // may lack them, so the GUI thread builds that one.
        if (!use || use->info) {
            if (refusing([&prepared, &printer, &use] { prepared = printer(use ? &*use : nullptr); }))
                prepared.reset();
        }
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
            job->details = prepared && use ? use->info.value_or(QPrinterInfo()) : QPrinterInfo();
            job->printer = std::move(prepared);
            job->printerFor = wanted;
            job->done = true;
        }
        background::post(self, take);
    });
}

void PrinterSearch::setList(PrinterList list)
{
    list_ = std::move(list);
    emit found(*list_);
}

// A Print came while a search runs. One that has begun its listing may have listed before
// this Print, and may keep the QPrinter this Print takes, so another search follows it.
// One that has not lists after this Print and prepares the next QPrinter instead.
void PrinterSearch::followRunning()
{
    if (!job_)
        return;
    const std::lock_guard<std::mutex> lock(job_->mutex);
    if (job_->begun)
        followUp_ = true;
    else
        job_->keep.reset();
}

// A listing that could not ask the print server keeps the last list.
void PrinterSearch::searchHere()
{
    if (std::optional<PrinterList> found = backend_.search())
        setList(std::move(*found));
}

void PrinterSearch::take()
{
    if (!job_)
        return;
    std::optional<PrinterList> list;
    std::unique_ptr<QPrinter> printer;
    QPrinterInfo details;
    QString printerFor;
    bool done = false;
    bool kept = false;
    bool passwordNeeded = false;
    bool failed = false;
    {
        const std::lock_guard<std::mutex> lock(job_->mutex);
        if (job_->list && !job_->listTaken) {
            list = job_->list;
            job_->listTaken = true;
        }
        if (job_->done) {
            printer = std::move(job_->printer);
            details = job_->details;
            printerFor = job_->printerFor;
            kept = job_->kept;
            passwordNeeded = job_->passwordNeeded;
            failed = job_->failed;
            done = true;
        }
    }
    if (done) {
        // A refused or failed list leaves the last one, and the QPrinter prepared for it,
        // current.
        if (passwordNeeded) {
            passwordNeeded_ = true;
        } else if (!kept && !failed) {
            ready_ = std::move(printer);
            readyFor_ = printerFor;
            readyDetails_ = details;
        }
        job_.reset();
        if (std::exchange(followUp_, false))
            start(false);
        schedule();
    }
    if (list) {
        passwordNeeded_ = false;
        setList(std::move(*list));
    }
}

PrinterSearch::Ready PrinterSearch::forDialog()
{
    take();
    if (passwordNeeded_) {
        // Here Qt's password dialog can answer the print server. A search on another
        // thread would be refused again, as CUPS keeps the answer on this thread's
        // connection, so this one counts as the search Print starts.
        lastStart_ = backend_.now();
        followRunning();
        schedule();
        searchHere();
        if (!list_) {
            auto prepared = printerQtChooses();
            return {PrinterList(), std::move(prepared.printer), prepared.details};
        }
        auto prepared = printerForList();
        return {*list_, std::move(prepared.printer), prepared.details};
    }
    if (job_) {
        followRunning();
        lastStart_ = backend_.now();
    } else {
        start(false);
    }
    schedule();
    if (!list_) {
        // Building a QPrinter can show Qt's password dialog for the print server, whose
        // event loop can take the search's result meanwhile, so read the state after it.
        auto prepared = printerQtChooses();
        if (!list_) {
            // Without a list, the search either still runs or ended needing a password or
            // without reaching the print server.
            const std::shared_ptr<Job> job = job_;
            bool takeOver = !job;
            if (job) {
                const std::lock_guard<std::mutex> lock(job->mutex);
                takeOver = !job->begun;
                job->takenOver = takeOver;
            }
            if (takeOver) {
                // Its thread has not begun even after the QPrinter was built, so it may
                // never begin.
                job_.reset();
                schedule();
                searchHere();
            } else {
                std::unique_lock<std::mutex> lock(job->mutex);
                job->changed.wait(lock, [&job] { return job->list || job->done; });
                // A list refused a password is asked for here, after this Print, so no
                // search follows on another thread, which would be refused again.
                const bool askHere = !job->list && job->passwordNeeded;
                lock.unlock();
                if (askHere)
                    followUp_ = false;
                take();
                // Here Qt's password dialog can answer the print server. A search that
                // could not ask the server is not repeated.
                if (askHere)
                    searchHere();
            }
        }
        return {list_.value_or(PrinterList()), std::move(prepared.printer), prepared.details};
    }
    // The list can change while the QPrinter is built, so read it after.
    auto prepared = printerForList();
    return {*list_, std::move(prepared.printer), prepared.details};
}

// A QPrinter for the printer the list wants, which may change while it is built.
PrinterSearch::Prepared PrinterSearch::printerForList()
{
    const QString wanted = wantedPrinter(list_->defaultName, list_->printers);
    if (readyFor(wanted))
        return {std::move(ready_), readyDetails_};
    ready_.reset();
    auto prepared = buildPrinter(wanted);
    // Building can show Qt's password dialog for the print server, whose event loop can
    // take a newer list and a QPrinter prepared for it meanwhile.
    const QString newest = wantedPrinter(list_->defaultName, list_->printers);
    if (newest == wanted)
        return prepared;
    if (readyFor(newest))
        return {std::move(ready_), readyDetails_};
    return buildPrinter(newest);
}

// Whether the prepared QPrinter is for `name` and prints on it. One for a printer the list
// lacks is on PDF output or on the printer QPrinter chose itself, as intended.
bool PrinterSearch::readyFor(const QString &name) const
{
    return ready_ && readyFor_ == name
           && (!findPrinter(list_->printers, name)
               || backend_.usable(*ready_, readyFor_, readyDetails_));
}

// A QPrinter on the printer it would choose itself, with that printer's details, so the
// dialog need not read them again for that QPrinter.
PrinterSearch::Prepared PrinterSearch::printerQtChooses()
{
    const std::optional<Printer> use = backend_.chosen();
    auto printer = backend_.printer(use ? &*use : nullptr);
    return {std::move(printer), use ? use->info.value_or(QPrinterInfo()) : QPrinterInfo()};
}

PrinterSearch::Prepared PrinterSearch::buildPrinter(const QString &name)
{
    std::optional<Printer> use;
    if (const Printer *found = findPrinter(list_->printers, name)) {
        use = *found;
        if (!use->info)
            use->info = backend_.details(name);
    }
    auto printer = backend_.printer(use ? &*use : nullptr);
    return {std::move(printer), use ? use->info.value_or(QPrinterInfo()) : QPrinterInfo()};
}

} // namespace mervin::printing
