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
    // Its details, when read, which builds a print device. A search reads them before
    // it delivers its list for every printer with a permanent queue, and for a
    // discovered printer only when it prepares a QPrinter for it. Null for a printer a
    // test supplies by name only.
    std::optional<QPrinterInfo> info;
    // The print server discovered it on the network and has no permanent queue for it,
    // so reading its details makes the server create a temporary queue that asks the
    // printer.
    bool discovered = false;
};
using Printers = QList<Printer>;

// Leaves out records Qt could not resolve, which have no name.
Printers printersFrom(const QList<QPrinterInfo> &infos);

// Creates Qt's print support on the calling thread without asking the print server
// anything. Qt creates it lazily without a lock, and CUPS keeps the password prompt it
// registers per thread, so the GUI thread calls this before any other thread prints.
void loadPrintSupport();

// What one search found. An empty defaultName means no default printer.
struct PrinterList
{
    Printers printers;
    QString defaultName;
};

// Keeps a recent printer list, and a QPrinter for the next Print dialog, ready on the
// GUI thread. Searches run one at a time on a background thread: at the first
// setShown(true) after delayFirstSearch(), every kIntervalMs while a window is shown,
// and at each forDialog(). A search that never returns holds its thread and stops
// further searches. The GUI thread never asks the print server anything, except when
// forDialog() has no list or no prepared QPrinter to give. A search lists printers,
// then reads the details of every printer with a permanent queue, which asks only the
// print server, before it delivers the list with them. Of the printers the print server
// discovered on the network, it reads only the details of the one it prepares a QPrinter
// for, as reading them makes the server create a temporary queue that asks the printer.
// A QPrinter for a discovered printer is kept until a dialog takes it or the default
// printer changes, if it prints on that printer, and its details are then not read
// again; one for a printer with a permanent queue is built again by each search. When
// forDialog() comes while a search that has begun its listing runs, another search
// follows that one, so a listing starts after every forDialog() and a QPrinter is
// prepared for the next dialog. A search that has not begun lists afterwards anyway, and
// then prepares a new QPrinter rather than keep the one forDialog() took. A search refuses the print server's password requests, which only Qt's
// password dialog on the GUI thread can answer. When the latest search was refused a
// password while it made its list, that list is dropped and forDialog() searches on the
// GUI thread instead of starting one. Searches still run on their own, and the next one
// that makes its list without a request ends this. A QPrinter refused a password is
// dropped, so forDialog() builds the QPrinter for that list on the GUI thread. A search
// that could not ask the print server leaves the last list and the prepared QPrinter
// current.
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
        // GUI thread, once, before the first search.
        std::function<void()> loadSupport;
        // A background thread, or the GUI thread when none can start (see run). None
        // when the print server could not be asked.
        std::function<std::optional<PrinterList>()> search;
        // Any thread. Reads a printer's details, which builds a print device, and for a
        // printer the print server discovered on the network makes it create a temporary
        // queue that asks the printer. None when they could not be read, as while the
        // print server restarts.
        std::function<std::optional<QPrinterInfo>(const QString &name)> details;
        // Any thread. Without a printer to use, QPrinter chooses one itself, which
        // searches when there is no default printer.
        std::function<std::unique_ptr<QPrinter>(const Printer *use)> printer;
        // GUI thread. The printer QPrinter chooses when it is given none, with its
        // details: the default printer, else the first one found. None without printers.
        std::function<std::optional<Printer>()> chosen;
        // GUI thread, without asking the print server. Whether a QPrinter prepared for
        // the printer `name`, with the details read for it, prints on that printer.
        std::function<bool(const QPrinter &printer, const QString &name,
                           const QPrinterInfo &details)> usable;
        // Milliseconds on a clock that keeps counting while the computer is suspended.
        std::function<qint64()> now;
        // Starts work on a background thread, which may never start it.
        std::function<void(std::function<void()>)> run;
        // The search's thread. Runs work there with the print server's password requests
        // refused without asking anyone, and returns whether one came.
        std::function<bool(const std::function<void()> &work)> refusingPasswords;
    };
    static Backend system();

    explicit PrinterSearch(Backend backend, QObject *parent = nullptr);
    // Leaves a running search behind without waiting for it.
    ~PrinterSearch() override;

    // Whether any window is open and not minimized. Searches pause while none is.
    void setShown(bool shown);
    // No search starts on its own until `ms` from now. forDialog() still starts one.
    void delayFirstSearch(qint64 ms);

    struct Ready
    {
        PrinterList list;
        std::unique_ptr<QPrinter> printer; // configured as QPrinter(HighResolution) would be
        QPrinterInfo details; // of the printer the QPrinter is on, when read with it
    };
    // What a Print dialog opens with, for the default printer the last search found.
    // Starts a search unless one is running, and the interval starts again. Another
    // search follows a running one that has begun its listing. Waits only
    // while there is no list yet: builds the QPrinter here meanwhile on the printer
    // QPrinter chooses, with that printer's details, as Print did before searches ran
    // ahead, then waits for the search if it has begun, or else searches here itself. The QPrinter is for the default printer of the list it
    // returns, unless yet another list arrived while it was built.
    Ready forDialog();

    // Starts the periodic search if it is due. The interval timer calls this.
    void checkDue();

    bool searching() const { return job_ != nullptr; }
    const std::optional<PrinterList> &list() const { return list_; }
    // When the next search on its own is due, while one is scheduled.
    std::optional<qint64> dueAt() const;

signals:
    // A search has finished its list.
    void found(const mervin::printing::PrinterList &list);

private:
    struct Job;
    void start(bool keepPrepared = true);
    void take(); // takes what the running search has finished so far
    void schedule();
    void setList(PrinterList list);
    void searchHere();
    void followRunning();
    struct Prepared
    {
        std::unique_ptr<QPrinter> printer;
        QPrinterInfo details;
    };
    Prepared printerForList();
    bool readyFor(const QString &name) const;
    Prepared buildPrinter(const QString &name);
    Prepared printerQtChooses();

    Backend backend_;
    QTimer *timer_ = nullptr;
    bool shown_ = false;
    bool pluginLoaded_ = false;
    bool passwordNeeded_ = false; // the latest search was refused a password for its list
    bool followUp_ = false; // another search starts when the running one ends
    std::optional<qint64> lastStart_;
    std::optional<qint64> firstSearchAt_;
    std::optional<PrinterList> list_;
    std::unique_ptr<QPrinter> ready_;
    QString readyFor_; // the printer name ready_ was built for, "" for Print to file
    QPrinterInfo readyDetails_;
    std::shared_ptr<Job> job_;
};

} // namespace mervin::printing
