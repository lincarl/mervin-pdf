#pragma once

#include "print/PrinterSearch.h"

#include <QPageSize>
#include <QPointer>
#include <QPrinter>

#include <deque>
#include <functional>
#include <memory>
#include <optional>

namespace mervin::printing {

struct PaperCapabilities
{
    QList<QPageSize> supported;
    bool custom = false;
    QPageSize minimum;
    QPageSize maximum;

    // Returns the driver's exact definition, valid custom paper, or invalid paper.
    // An empty list without custom support means metadata is unavailable. In that
    // case QPrinter::setPageSize validates changes to the current paper.
    QPageSize acceptedPaper(const QPageSize &paper) const;
    QPageSize defaultPaper(const QPageSize &reported, const QPageSize &previous = {}) const;

    bool operator==(const PaperCapabilities &) const = default;
};

// Qt's Windows print devices share an unlocked lookup table. Only one preparation,
// dialog or output job may own a device at a time, including its destruction. Native
// name lookups can run independently because they never enter Qt print support.
class PrinterPreparation : public QObject
{
    Q_OBJECT

public:
    struct Ready
    {
        std::unique_ptr<QPrinter> printer;
        QPageSize defaultPaper;
        PaperCapabilities paper;
    };
    using Device = std::shared_ptr<Ready>;
    struct Backend
    {
        std::function<std::optional<PrinterList>()> search;
        std::function<Ready(const QString &)> prepare;
        std::function<void(std::function<void()>)> run;
    };
    static Backend system();
    explicit PrinterPreparation(Backend backend);

    void start();
    const std::optional<PrinterList> &list() const { return list_; }
    void recheck(QObject *context, std::function<void(const std::optional<PrinterList> &)> done);
    // Replaces this dialog's previous request. An empty name requests PDF output.
    // Returns true if delivered immediately, before the dialog's first paint.
    bool request(QObject *context, const QString &name, std::function<void(Device)> done);
    void cancel(QObject *context);
    void whenDialogWaiting(QObject *context, std::function<void()> done);

signals:
    void listed();
    void dialogWaiting();

private:
    struct Request
    {
        QPointer<QObject> context;
        QString name;
        std::function<void(Device)> done;
    };
    void dispatch();

    Backend backend_;
    bool started_ = false;
    quint64 searchNumber_ = 0;
    std::optional<PrinterList> list_;
    std::deque<Request> requests_;
    bool busy_ = false;
    QString preparedName_;
    Device ready_;
};

}
