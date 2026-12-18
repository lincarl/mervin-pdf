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
    Gone,        // the print server answered that it has no such queue
    Unknown,     // the print server asked for a password, or could not be asked
    Unavailable, // no answer, as when the print service is stopped or out of reach
};

// The state an answer means: its IPP status, or none when no answer came.
QueueState queueStateFrom(std::optional<int> ippStatus, bool passwordRequested);

// Asks the print server about the queue a QPrinter names, with one request on the
// calling thread and password requests refused. Qt's own lookup cannot tell a queue
// that is gone from a server that does not answer.
QueueState queueState(const QString &printerName);

} // namespace mervin::printing
