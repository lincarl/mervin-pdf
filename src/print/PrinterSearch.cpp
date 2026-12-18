#include "print/PrinterSearch.h"

#include "io/Background.h"

#include <QGuiApplication>
#include <QPointer>
#include <QPrinter>
#include <QTimer>

#ifdef Q_OS_LINUX
#include <QScopeGuard>
#include <qpa/qplatformprintplugin.h>
#include <dlfcn.h>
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

#ifdef Q_OS_LINUX
// CUPS asks for passwords through a callback it keeps per thread. Qt registers its
// password dialog on the thread that loads its print support, the GUI thread, so on
// other threads CUPS prompts on the terminal, which can stop a process started in the
// background, or fails. libcups comes with Qt's print support, which loadPrintSupport()
// loaded first, so its headers and library are not needed to build. Qt loads plugins
// without making their libraries' symbols global, so ask libcups itself.
bool refusePasswords(const std::function<void()> &work)
{
    using Callback = const char *(*)(const char *prompt, void *http, const char *method,
                                     const char *resource, void *userData);
    using SetCallback = void (*)(Callback callback, void *userData);
    static const auto setCallback = [] {
        void *cups = dlopen("libcups.so.2", RTLD_NOW | RTLD_NOLOAD);
        return cups ? reinterpret_cast<SetCallback>(dlsym(cups, "cupsSetPasswordCB2")) : nullptr;
    }();
    if (!setCallback) {
        work();
        return false;
    }
    bool asked = false;
    setCallback([](const char *, void *, const char *, const char *, void *userData)
                    -> const char * {
        *static_cast<bool *>(userData) = true;
        return nullptr;
    }, &asked);
    // CUPS cannot report the callback it had. On these threads it is its own default,
    // which null restores.
    const auto restore = qScopeGuard([] { setCallback(nullptr, nullptr); });
    work();
    return asked;
}
#endif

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
    std::unique_ptr<QPrinter> printer; // guarded by mutex
    QString printerFor;              // guarded by mutex
    bool passwordNeeded = false;     // guarded by mutex: the list was refused a password
    bool done = false;               // guarded by mutex
    std::atomic<bool> abandoned{false};
};

PrinterSearch::Backend PrinterSearch::system()
{
    Backend backend;
    backend.loadSupport = loadPrintSupport;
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
#ifdef Q_OS_LINUX
    backend.refusingPasswords = refusePasswords;
#else
    backend.refusingPasswords = [](const std::function<void()> &work) {
        work();
        return false;
    };
#endif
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

void PrinterSearch::start()
{
    if (job_)
        return;
    if (!pluginLoaded_) {
        backend_.loadSupport();
        pluginLoaded_ = true;
    }
    lastStart_ = backend_.now();
    auto job = std::make_shared<Job>();
    job_ = job;
    const QPointer<QObject> self(this);
    backend_.run([job, self, search = backend_.search, printer = backend_.printer,
                  refusing = backend_.refusingPasswords] {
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
        PrinterList list;
        if (refusing([&list, &search] { list = search(); })) {
            {
                const std::lock_guard<std::mutex> lock(job->mutex);
                job->passwordNeeded = true;
                job->done = true;
            }
            job->changed.notify_all();
            background::post(self, take);
            return;
        }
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
        background::post(self, take);
        if (job->abandoned)
            return;
        std::unique_ptr<QPrinter> prepared;
        // A QPrinter made while a password was refused may lack the printer's details,
        // so the GUI thread builds that one, where Qt's dialog can answer.
        if (refusing([&prepared, &printer, &use] { prepared = printer(use ? &*use : nullptr); }))
            prepared.reset();
        {
            const std::lock_guard<std::mutex> lock(job->mutex);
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

void PrinterSearch::take()
{
    if (!job_)
        return;
    std::optional<PrinterList> list;
    std::unique_ptr<QPrinter> printer;
    QString printerFor;
    bool done = false;
    bool passwordNeeded = false;
    {
        const std::lock_guard<std::mutex> lock(job_->mutex);
        if (job_->list && !job_->listTaken) {
            list = job_->list;
            job_->listTaken = true;
        }
        if (job_->done) {
            printer = std::move(job_->printer);
            printerFor = job_->printerFor;
            passwordNeeded = job_->passwordNeeded;
            done = true;
        }
    }
    if (done) {
        // A refused list leaves the last one, and the QPrinter prepared for it, current.
        if (passwordNeeded) {
            passwordNeeded_ = true;
        } else {
            ready_ = std::move(printer);
            readyFor_ = printerFor;
        }
        job_.reset();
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
        schedule();
        setList(backend_.search());
        auto printer = printerForList();
        return {*list_, std::move(printer)};
    }
    const bool running = job_ != nullptr;
    start();
    if (running)
        lastStart_ = backend_.now();
    schedule();
    if (!list_) {
        // Building a QPrinter can show Qt's password dialog for the print server, whose
        // event loop can take the search's result meanwhile, so read the state after it.
        auto printer = backend_.printer(nullptr);
        if (!list_) {
            // Without a list, the search either still runs or ended needing a password.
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
                setList(backend_.search());
            } else {
                std::unique_lock<std::mutex> lock(job->mutex);
                job->changed.wait(lock, [&job] { return job->list || job->done; });
                lock.unlock();
                take();
                if (!list_)
                    setList(backend_.search());
            }
        }
        return {*list_, std::move(printer)};
    }
    // The list can change while the QPrinter is built, so read it after.
    auto printer = printerForList();
    return {*list_, std::move(printer)};
}

// A QPrinter for the printer the list wants, which may change while it is built.
std::unique_ptr<QPrinter> PrinterSearch::printerForList()
{
    const QString wanted = wantedPrinter(list_->defaultName, list_->printers);
    if (ready_ && readyFor_ == wanted)
        return std::move(ready_);
    ready_.reset();
    auto printer = buildPrinter(wanted);
    // Building can show Qt's password dialog for the print server, whose event loop can
    // take a newer list and a QPrinter prepared for it meanwhile.
    const QString newest = wantedPrinter(list_->defaultName, list_->printers);
    if (newest == wanted)
        return printer;
    if (ready_ && readyFor_ == newest)
        return std::move(ready_);
    return buildPrinter(newest);
}

std::unique_ptr<QPrinter> PrinterSearch::buildPrinter(const QString &name)
{
    std::optional<Printer> use;
    if (const Printer *found = findPrinter(list_->printers, name))
        use = *found;
    return backend_.printer(use ? &*use : nullptr);
}

} // namespace mervin::printing
