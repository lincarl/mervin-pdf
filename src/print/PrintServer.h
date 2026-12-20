#pragma once

#include "print/PrinterSearch.h"

#include <QByteArray>
#include <QString>

#include <functional>
#include <memory>
#include <optional>

namespace mervin::printing {

// Runs work on the calling thread with the print server's password requests refused
// without asking anyone, and returns whether one came. CUPS asks through a callback it
// keeps per thread, and Qt registers its password dialog only on the thread that loads
// its print support, the GUI thread. On other threads CUPS would prompt on the
// terminal, which can stop a process started in the background, or fail. Elsewhere
// than Linux it only runs work.
bool refusingPasswords(const std::function<void()> &work);

// A print server's request for a user name and password, as a print job meets it.
struct PasswordRequest
{
    QString user; // the name CUPS sends unless the answer gives another
    bool again = false; // the server did not accept an earlier answer of this job
    // The password would go unencrypted to the print server on another computer.
    bool insecure = false;
};

struct Credentials
{
    QString user;
    QByteArray password;
};

// Blocks until the request is answered. None refuses it.
using PasswordAnswer = std::function<std::optional<Credentials>(const PasswordRequest &)>;

// A password request a worker thread hands to the GUI thread, which answers it with give().
// Dropping the last copy of it unanswered refuses the request, so a request whose window is
// gone never leaves its worker waiting.
class PasswordAsk
{
public:
    PasswordAsk();
    ~PasswordAsk();
    PasswordAsk(const PasswordAsk &) = delete;
    PasswordAsk &operator=(const PasswordAsk &) = delete;

    // None refuses the request. Only the first answer counts.
    void give(std::optional<Credentials> credentials);
    // The worker stopped waiting, so an answer would go nowhere.
    bool abandoned() const;

    // Hands a request to `post`, which passes it on to the GUI thread, and waits for the
    // answer. With `stopped`, also gives up, with none, once it says so.
    static std::optional<Credentials> wait(
        const std::function<void(std::shared_ptr<PasswordAsk>)> &post,
        const std::function<bool()> &stopped = {});

private:
    struct Reply;
    std::shared_ptr<Reply> reply_;
};

// How the print server took the last request of some work.
enum class Submission {
    Accepted,
    Refused, // refused before it took anything, also when a password request got no answer
    Failed,  // any other failure, after which the server may have taken it
};

// The submission an IPP status of the last request means, or none for no status read.
// A password request that got no answer refuses it.
Submission submissionFrom(std::optional<int> ippStatus, bool passwordDeclined);

// Runs work on the calling thread with the print server's password requests passed to
// `answer` on that thread, and returns how the server took the last request work made, as
// Qt's CUPS engine does not say. After a request that got no answer, every further one is
// refused without asking. Each password stays in memory only until CUPS has sent it, and
// the thread forgets the user name and the connection that carries them afterwards, as
// later work on that thread, such as a printer search, must not use them. Elsewhere than
// Linux it only runs work and returns Accepted.
Submission answeringPasswords(const PasswordAnswer &answer, const std::function<void()> &work);

// The printers and the default printer, with their names, descriptions and default as Qt
// gives them and, on Linux, which ones the print server discovered on the network without a
// permanent queue, but without their details, which only a print device gives. Building
// one per printer, as QPrinterInfo::availablePrinters() does, makes the print server
// create a temporary queue for each printer it discovered on the network, which asks
// that printer. On Linux the list comes from libcups's destinations, which ask only the
// print server and the local DNS-SD service, and there is no list when the print server
// could not be asked, as when the print service is stopped, restarting or out of reach.
std::optional<PrinterList> listPrinters();

enum class QueueState {
    Exists,
    Gone,        // CUPS cannot find the printer and the print server has no such queue
    Unknown,     // the print server asked for a password, or could not be asked
    Unavailable, // no answer, as when the print service is stopped or out of reach
};

// The state the answers mean: the IPP status of the print server's answer about the
// queue, or none when none came, and when it has no such queue, whether CUPS still found
// the printer.
QueueState queueStateFrom(std::optional<int> ippStatus, bool passwordRequested,
                          bool printerFound);

// Asks the print server about the queue a QPrinter names, on the calling thread with
// password requests refused. One request tells a queue that exists from one that is gone,
// a server that does not answer and a password request, which Qt's lookup cannot. A
// printer CUPS discovered on the network has no queue while the print server has not made
// or has removed its temporary one, so when the server has no such queue, Qt's lookup
// decides: it finds such a printer, and makes that queue again.
QueueState queueState(const QString &printerName);

namespace testing {
// From work inside answeringPasswords(), passes a request for `user` to its answer, as
// CUPS would, and returns the answer.
std::optional<Credentials> requestPassword(const QString &user, bool insecure = false);
// From work inside answeringPasswords(), makes the server refuse the last request.
void refuseLastRequest();
// From work inside answeringPasswords(), gives the last request this IPP status.
void setLastStatus(int ippStatus);
} // namespace testing

} // namespace mervin::printing
