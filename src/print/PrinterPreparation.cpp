#include "print/PrinterPreparation.h"

#include "dialogs/PrintDialog.h"
#include "io/Background.h"
#include "print/PrintServer.h"

#include <algorithm>
#include <bit>
#include <utility>

#ifdef Q_OS_WIN
#  define WIN32_LEAN_AND_MEAN
#  define NOMINMAX
#  include <windows.h>
#endif

namespace mervin::printing {

#ifdef Q_OS_WIN
namespace {

std::function<bool()> watchPrinterSettings()
{
    HKEY key;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Printers", 0, KEY_NOTIFY, &key) != ERROR_SUCCESS)
        return {};
    const std::shared_ptr<void> changed(CreateEventW(nullptr, TRUE, FALSE, nullptr),
                                        [key](HANDLE event) {
        RegCloseKey(key);
        if (event)
            CloseHandle(event);
    });
    constexpr DWORD filter = REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET
        | REG_NOTIFY_THREAD_AGNOSTIC;
    if (!changed || RegNotifyChangeKeyValue(key, TRUE, filter, changed.get(), TRUE) != ERROR_SUCCESS)
        return {};
    return [changed] { return WaitForSingleObject(changed.get(), 0) != WAIT_TIMEOUT; };
}

}
#endif

PrinterPreparation::Backend PrinterPreparation::system()
{
#ifdef Q_OS_WIN
#  ifdef QT_DEBUG
    const auto module = GetModuleHandleW(L"Qt6PrintSupportd.dll");
#  else
    const auto module = GetModuleHandleW(L"Qt6PrintSupport.dll");
#  endif
    using ForgetPrinterForms = void (*)(const QString &);
    const auto forget = module ? GetProcAddress(module, "qt_mervinForgetPrinterForms") : nullptr;
    const auto forgetForms = forget ? std::bit_cast<ForgetPrinterForms>(forget) : nullptr;
#endif
    Backend backend{listPrinters, [=](const QString &name) {
        Ready ready;
        if (name.isEmpty()) {
            ready.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            ready.printer->setOutputFormat(QPrinter::PdfFormat);
            return ready;
        }
#ifdef Q_OS_WIN
        auto changed = watchPrinterSettings();
        if (forgetForms)
            forgetForms(name);
#endif
        const QPrinterInfo info = QPrinterInfo::printerInfo(name);
        if (info.isNull())
            return ready;
        const auto supported = info.supportedPageSizes();
#ifdef Q_OS_WIN
        // QPrinter copies cached modes at construction. Read them here so restoring
        // saved duplex settings can avoid a driver query on the GUI thread.
        if (forgetForms)
            (void)info.supportedDuplexModes();
#endif
        auto printer = std::make_unique<QPrinter>(info, QPrinter::HighResolution);
#ifdef Q_OS_WIN
        // Qt can retain the printer name even when creating the device context failed.
        if (printer->resolution() <= 0)
            return ready;
#endif
        if (printer->outputFormat() != QPrinter::NativeFormat || printer->printerName() != name)
            return ready;
        ready.defaultPaper = PrintDialog::initializePaper(*printer, info);
        ready.paper = {supported, info.supportsCustomPageSizes(),
                       info.minimumPhysicalPageSize(), info.maximumPhysicalPageSize()};
        ready.printer = std::move(printer);
#ifdef Q_OS_WIN
        ready.settingsChanged = std::move(changed);
#endif
        return ready;
    }, background::startUnawaited};
#ifdef Q_OS_WIN
    if (module) {
        if (const auto factory = GetProcAddress(module, "qt_mervinCreatePdfPrinter")) {
            using CreatePdfPrinter = QPrinter *(*)();
            backend.createPdf = [create = std::bit_cast<CreatePdfPrinter>(factory)] {
                Ready ready;
                ready.printer.reset(create());
                return ready;
            };
        }
    }
#endif
    return backend;
}

PrinterPreparation::PrinterPreparation(Backend backend)
    : backend_(std::move(backend))
{
}

void PrinterPreparation::start()
{
    if (std::exchange(started_, true))
        return;
    recheck(this, [this](const auto &) {
        if (!list_)
            list_.emplace();
        dispatch();
        emit listed();
    });
}

void PrinterPreparation::settingsChanged()
{
    invalidated_ = true;
}

void PrinterPreparation::recheck(QObject *context,
                                  std::function<void(const std::optional<PrinterList> &)> done)
{
    const QPointer<PrinterPreparation> self(this);
    backend_.run([self, context = QPointer<QObject>(context), done = std::move(done),
                  number = ++searchNumber_, search = backend_.search] {
        auto found = search();
        if (found && !std::ranges::any_of(found->printers, [&found](const Printer &printer) {
                return printer.name == found->defaultName;
            }))
            found->defaultName.clear();
        background::post(self, [self, context, number, found, done] {
            if (!context)
                return;
            if (self->searchNumber_ != number || !found) {
                done(std::nullopt);
                return;
            }
            self->list_ = found;
            done(found);
        });
    });
}

bool PrinterPreparation::request(QObject *context, const QString &name,
                                 std::function<void(Device)> done)
{
    cancel(context);
    if (name.isEmpty() && backend_.createPdf) {
        auto pdf = std::make_shared<Ready>(backend_.createPdf());
        pdf->independentPdf = true;
        done(std::move(pdf));
        return true;
    }
    requests_.push_back({context, name, std::move(done)});
    if (busy_)
        emit dialogWaiting();
    return dispatch();
}

void PrinterPreparation::cancel(QObject *context)
{
    std::erase_if(requests_, [context](const Request &entry) {
        return !entry.context || entry.context == context;
    });
}

void PrinterPreparation::whenDialogWaiting(QObject *context, std::function<void()> done)
{
    if (std::ranges::any_of(requests_, [](const Request &entry) { return !entry.context.isNull(); }))
        done();
    else
        connect(this, &PrinterPreparation::dialogWaiting, context, std::move(done), Qt::SingleShotConnection);
}

bool PrinterPreparation::reusable() const
{
    return preparedName_.isEmpty()
        || (!invalidated_ && !expires_.hasExpired()
            && (!ready_->settingsChanged || !ready_->settingsChanged()));
}

bool PrinterPreparation::dispatch(bool preparedOnRequest)
{
    if (busy_)
        return false;
    while (!requests_.empty() && !requests_.front().context)
        requests_.pop_front();
    if (requests_.empty() && !list_)
        return false;
    const QString name = !requests_.empty() ? requests_.front().name
        : !list_->defaultName.isEmpty() ? list_->defaultName
        : list_->printers.isEmpty() ? QString() : list_->printers.first().name;
    if (!ready_) {
        if (!name.isEmpty() || !backend_.createPdf)
            prepare(name);
        return false;
    }
    if (preparedName_ != name || (!requests_.empty() && !preparedOnRequest && !reusable())) {
        busy_ = true;
        ready_.reset();
        return false;
    }
    if (requests_.empty())
        return false;

    busy_ = true;
    auto done = std::move(requests_.front().done);
    requests_.pop_front();
    done(std::move(ready_));
    return true;
}

void PrinterPreparation::prepare(const QString &name)
{
    busy_ = true;
    preparedName_ = name;
    invalidated_ = false;
    const QPointer<PrinterPreparation> self(this);
    ready_ = Device(new Ready, [self, run = backend_.run](Ready *released) {
        const auto next = [self] {
            background::post(self, [self] {
                self->busy_ = false;
                if (self->setupSucceeded_ || !self->requests_.empty())
                    self->dispatch();
            });
        };
        if (!released->printer) {
            delete released;
            next();
            return;
        }
        // ClosePrinter can block. An unused printer must be destroyed
        // before another setup starts.
        run([next, device = std::shared_ptr<Ready>(released)] {
            device->printer.reset();
            next();
        });
    });
    const auto requester = requests_.empty() ? QPointer<QObject>() : requests_.front().context;
    backend_.run([self, name, requester, makePrinter = backend_.prepare, result = ready_] {
        *result = makePrinter(name);
        constexpr qint64 watchedLifetimeMs = 60 * 60 * 1000;
        const QDeadlineTimer expires(result->settingsChanged ? watchedLifetimeMs : PrinterSearch::kIntervalMs);
        // Queued callbacks may outlive printer cleanup at shutdown.
        background::post(self, [self, requester, expires] {
            const bool requested = requester && !self->requests_.empty()
                && requester == self->requests_.front().context;
            self->setupSucceeded_ = bool(self->ready_->printer);
            if (!self->setupSucceeded_ && !requested) {
                self->ready_.reset();
                return;
            }
            self->expires_ = expires;
            self->busy_ = false;
            self->dispatch(requested);
        });
    });
}

}
