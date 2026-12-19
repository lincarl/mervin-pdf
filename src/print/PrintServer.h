#pragma once

#include <QString>

#include <functional>
#include <optional>

namespace mervin::printing {

// Runs work on the calling thread with the print server's password requests refused
// without asking anyone, and returns whether one came. CUPS asks through a callback it
// keeps per thread, and Qt registers its password dialog only on the thread that loads
// its print support, the GUI thread. On other threads CUPS would prompt on the
// terminal, which can stop a process started in the background, or fail. Elsewhere
// than Linux it only runs work.
bool refusingPasswords(const std::function<void()> &work);

enum class QueueState {
    Exists,
    Gone,        // CUPS cannot find the printer and the print server has no such queue
    Unknown,     // the print server asked for a password, or could not be asked
    Unavailable, // no answer, as when the print service is stopped or out of reach
};

// The state the answers mean: whether CUPS found the printer, and when it did not, the
// IPP status of the print server's answer about its queue, or none when none came.
QueueState queueStateFrom(bool printerFound, std::optional<int> ippStatus,
                          bool passwordRequested);

// Asks CUPS about the printer a QPrinter names, on the calling thread with password
// requests refused. CUPS finds a printer it discovered on the network even when the
// print server has no queue for it, as after it removed the temporary queue it made for
// one, and Qt's lookup makes that queue again. Only when CUPS cannot find the printer
// does one request about its queue tell a printer that is gone from a server that does
// not answer, which Qt's lookup alone cannot.
QueueState queueState(const QString &printerName);

} // namespace mervin::printing
