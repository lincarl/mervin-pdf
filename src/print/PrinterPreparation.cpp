#include "print/PrinterPreparation.h"

#include "dialogs/PrintDialog.h"
#include "io/Background.h"
#include "print/PrintServer.h"

#include <algorithm>
#include <utility>

namespace mervin::printing {

PrinterPreparation::Backend PrinterPreparation::system()
{
    return {listPrinters, [](const QString &name) {
        Ready ready;
        if (name.isEmpty()) {
            ready.printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            ready.printer->setOutputFormat(QPrinter::PdfFormat);
            return ready;
        }
        const QPrinterInfo info = QPrinterInfo::printerInfo(name);
        if (info.isNull())
            return ready;
        auto printer = std::make_unique<QPrinter>(info, QPrinter::HighResolution);
        if (printer->outputFormat() != QPrinter::NativeFormat || printer->printerName() != name)
            return ready;
        ready.defaultPaper = PrintDialog::initializePaper(*printer, info);
        ready.paper = {info.supportedPageSizes(), info.supportsCustomPageSizes(),
                       info.minimumPhysicalPageSize(), info.maximumPhysicalPageSize()};
        ready.printer = std::move(printer);
        return ready;
    }, background::startUnawaited};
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
    const bool cached = !busy_ && ready_ && preparedName_ == name;
    requests_.push_back({context, name, std::move(done)});
    if (busy_)
        emit dialogWaiting();
    dispatch();
    return cached;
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

void PrinterPreparation::dispatch()
{
    if (busy_)
        return;
    while (!requests_.empty() && !requests_.front().context)
        requests_.pop_front();
    if (requests_.empty() && !list_)
        return;
    const QString name = !requests_.empty() ? requests_.front().name
        : !list_->defaultName.isEmpty() ? list_->defaultName
        : list_->printers.isEmpty() ? QString() : list_->printers.first().name;
    const QPointer<PrinterPreparation> self(this);
    if (ready_ && preparedName_ != name) {
        busy_ = true;
        ready_.reset();
        return;
    }
    if (!ready_) {
        busy_ = true;
        preparedName_ = name;
        // ClosePrinter can block too. The next owner waits until the current device
        // has been destroyed, even when a dialog goes away or a stopped job lingers.
        ready_ = Device(new Ready, [self, run = backend_.run](Ready *released) {
            const auto next = [self] {
                background::post(self, [self] {
                    self->busy_ = false;
                    self->dispatch();
                });
            };
            if (!released->printer) {
                delete released;
                next();
                return;
            }
            run([next, device = std::shared_ptr<Ready>(released)] {
                device->printer.reset();
                next();
            });
        });
        backend_.run([self, name, prepare = backend_.prepare, result = ready_] {
            *result = prepare(name);
            background::post(self, [self] {
                self->busy_ = false;
                self->dispatch();
            });
        });
        return;
    }
    if (requests_.empty())
        return;

    busy_ = true;
    auto done = std::move(requests_.front().done);
    requests_.pop_front();
    done(std::move(ready_));
}

}
