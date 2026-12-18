#pragma once

#include <QList>
#include <QObject>
#include <QPrinterInfo>
#include <QString>

#include <functional>
#include <memory>
#include <optional>

class QPrinter;
class QTimer;

namespace mervin::printing {

struct Printer
{
    QString name;
    QString description;
    QPrinterInfo info; // null for a printer a test supplies by name only
};
using Printers = QList<Printer>;

Printers printersFrom(const QList<QPrinterInfo> &infos);

// What one search found. An empty defaultName means no default printer.
struct PrinterList
{
    Printers printers;
    QString defaultName;
};

// Keeps a recent printer list, and a QPrinter for the next Print dialog, ready on the
// GUI thread. Searches run one at a time on a background thread: at the first
// setShown(true), every kIntervalMs while a window is shown, and at each forDialog().
// A search that never returns holds its thread and stops further searches.
//
// Use it only where Qt's print devices may be searched for on another thread while
// the GUI thread uses its own, as with CUPS on Linux.
class PrinterSearch : public QObject
{
    Q_OBJECT

public:
    static constexpr qint64 kIntervalMs = 5 * 60 * 1000;

    struct Backend
    {
        // GUI thread. The first call also loads Qt's print plugin, which Qt does
        // without a lock, so it runs before any search starts.
        std::function<QString()> defaultName;
        // Background thread.
        std::function<PrinterList()> search;
        // Any thread. Without a printer to use, QPrinter chooses one itself, which
        // searches when there is no default printer.
        std::function<std::unique_ptr<QPrinter>(const Printer *use)> printer;
        // Milliseconds on a monotonic clock.
        std::function<qint64()> now;
    };
    static Backend system();

    explicit PrinterSearch(Backend backend, QObject *parent = nullptr);
    // Leaves a running search behind without waiting for it.
    ~PrinterSearch() override;

    // Whether any window is open and not minimized. Searches pause while none is.
    void setShown(bool shown);

    struct Ready
    {
        PrinterList list;
        std::unique_ptr<QPrinter> printer; // configured as QPrinter(HighResolution) would be
    };
    // What a Print dialog opens with. Starts a search unless one is running, and the
    // interval starts again. Waits only while there is no list yet, then also builds
    // the QPrinter here as the search runs, as Print did before searches ran ahead.
    Ready forDialog();

    // Starts the periodic search if it is due. The interval timer calls this.
    void checkDue();

    bool searching() const { return job_ != nullptr; }
    const std::optional<PrinterList> &list() const { return list_; }
    // When the next periodic search is due, while one is scheduled.
    std::optional<qint64> dueAt() const;

signals:
    // A search has finished its list.
    void found(const mervin::printing::PrinterList &list);

private:
    struct Job;
    void start();
    void take(); // takes what the running search has finished so far
    void schedule();

    Backend backend_;
    QTimer *timer_ = nullptr;
    bool shown_ = false;
    bool pluginLoaded_ = false;
    std::optional<qint64> lastStart_;
    std::optional<PrinterList> list_;
    std::unique_ptr<QPrinter> ready_;
    QString readyFor_; // the printer name ready_ was built for, "" for Print to file
    std::shared_ptr<Job> job_;
};

} // namespace mervin::printing
