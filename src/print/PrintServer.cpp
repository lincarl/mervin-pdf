#include "print/PrintServer.h"

#include <QPrinterInfo>
#include <QScopeGuard>

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <utility>

#ifdef Q_OS_LINUX
#include <QByteArray>
#include <QUrl>
#include <dlfcn.h>
#elif defined(Q_OS_WIN)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <winspool.h>

#include <algorithm>
#include <vector>
#endif

namespace mervin::printing {

namespace {

constexpr int kIppNotFound = 0x0406;

#ifdef Q_OS_WIN
std::optional<Printers> windowsPrinters()
{
    constexpr DWORD flags = PRINTER_ENUM_LOCAL | PRINTER_ENUM_CONNECTIONS;
    DWORD size = 0;
    DWORD count = 0;
    if (EnumPrintersW(flags, nullptr, 4, nullptr, 0, &size, &count))
        return Printers{};
    if (GetLastError() != ERROR_INSUFFICIENT_BUFFER)
        return std::nullopt;
    std::vector<BYTE> buffer(size);
    if (!EnumPrintersW(flags, nullptr, 4, buffer.data(), size, &size, &count))
        return std::nullopt;
    const auto *entries = reinterpret_cast<const PRINTER_INFO_4W *>(buffer.data());
    Printers printers;
    for (DWORD i = 0; i < count; ++i) {
        const QString name = QString::fromWCharArray(entries[i].pPrinterName);
        if (!name.isEmpty())
            printers.append({name, {}, std::nullopt});
    }
    return printers;
}
#endif

#ifdef Q_OS_LINUX
// libcups comes with Qt's print support, which loadPrintSupport() loads first, so its
// headers and library are not needed to build. Qt loads plugins without making their
// libraries' symbols global, so ask libcups itself.
void *cupsSymbol(const char *name)
{
    static void *const cups = dlopen("libcups.so.2", RTLD_NOW | RTLD_NOLOAD);
    return cups ? dlsym(cups, name) : nullptr;
}
#endif

} // namespace

namespace {

// What answeringPasswords() keeps while its work runs.
struct Answering
{
    const PasswordAnswer &answer;
    QByteArray password; // the last one given, which CUPS reads after the callback returns
    bool answered = false;
    bool userChanged = false;
    bool declined = false; // a request got no answer, so later ones get none either
    bool refused = false; // by a test
    std::optional<int> status; // set by a test

    void forgetPassword()
    {
        password.fill('\0');
        password.clear();
    }

    // Null refuses the request. Once one request got no answer, as after Cancel, the rest
    // of the work refuses every further one without asking again.
    const char *ask(const QString &user, bool insecure,
                    std::optional<Credentials> *given = nullptr)
    {
        forgetPassword();
        if (declined)
            return nullptr;
        std::optional<Credentials> credentials = answer({user, answered, insecure});
        if (given && credentials)
            *given = credentials;
        if (!credentials) {
            declined = true;
            return nullptr;
        }
        answered = true;
        if (credentials->user != user) {
            setUser(credentials->user.toLocal8Bit());
            userChanged = true;
        }
        password = std::move(credentials->password);
        return password.constData();
    }

    static void setUser(const QByteArray &user);
};

thread_local Answering *answering = nullptr;

#ifdef Q_OS_LINUX
using Callback = const char *(*)(const char *prompt, void *http, const char *method,
                                 const char *resource, void *userData);
using SetCallback = void (*)(Callback callback, void *userData);
using UserName = const char *(*)();

SetCallback setCallback()
{
    static const auto set = reinterpret_cast<SetCallback>(cupsSymbol("cupsSetPasswordCB2"));
    return set;
}

UserName userName()
{
    static const auto name = reinterpret_cast<UserName>(cupsSymbol("cupsUser"));
    return name;
}

// Whether CUPS would send a password over `http` unencrypted to another computer. A
// connection over the local socket or the loopback address stays on this one. Unknown,
// and so not reported, without these functions.
bool insecure(void *http)
{
    using IsEncrypted = int (*)(void *http);
    using GetAddress = const void *(*)(void *http);
    using IsLocal = int (*)(const void *address);
    static const auto isEncrypted = reinterpret_cast<IsEncrypted>(cupsSymbol("httpIsEncrypted"));
    static const auto getAddress = reinterpret_cast<GetAddress>(cupsSymbol("httpGetAddress"));
    static const auto isLocal = reinterpret_cast<IsLocal>(cupsSymbol("httpAddrLocalhost"));
    if (!http || !isEncrypted || !getAddress || !isLocal)
        return false;
    if (isEncrypted(http))
        return false;
    const void *address = getAddress(http);
    return address && !isLocal(address);
}

// Sets the callback of the innermost answeringPasswords() on this thread, or else CUPS's
// own, its default on these threads, which null restores.
void restoreCallback()
{
    if (answering && userName()) {
        setCallback()([](const char *, void *http, const char *, const char *, void *userData)
                          -> const char * {
            return static_cast<Answering *>(userData)->ask(QString::fromLocal8Bit(userName()()),
                                                           insecure(http));
        }, answering);
    } else {
        setCallback()(nullptr, nullptr);
    }
}
#endif

} // namespace

bool refusingPasswords(const std::function<void()> &work)
{
#ifdef Q_OS_LINUX
    if (!setCallback()) {
        work();
        return false;
    }
    bool asked = false;
    setCallback()([](const char *, void *, const char *, const char *, void *userData)
                      -> const char * {
        *static_cast<bool *>(userData) = true;
        return nullptr;
    }, &asked);
    // CUPS cannot report the callback it had, which is answeringPasswords()'s or its own.
    const auto restore = qScopeGuard([] { restoreCallback(); });
    work();
    return asked;
#else
    work();
    return false;
#endif
}

void Answering::setUser(const QByteArray &user)
{
#ifdef Q_OS_LINUX
    using SetUser = void (*)(const char *user);
    static const auto set = reinterpret_cast<SetUser>(cupsSymbol("cupsSetUser"));
    if (set)
        set(user.isNull() ? nullptr : user.constData());
#else
    Q_UNUSED(user);
#endif
}

struct PasswordAsk::Reply
{
    std::mutex mutex;
    std::condition_variable changed;
    bool done = false;
    bool abandoned = false;
    std::optional<Credentials> credentials;
};

PasswordAsk::PasswordAsk()
    : reply_(std::make_shared<Reply>())
{
}

PasswordAsk::~PasswordAsk()
{
    give(std::nullopt);
}

void PasswordAsk::give(std::optional<Credentials> credentials)
{
    std::lock_guard<std::mutex> lock(reply_->mutex);
    if (reply_->done || reply_->abandoned) {
        if (credentials)
            credentials->password.fill('\0');
        return;
    }
    reply_->credentials = std::move(credentials);
    reply_->done = true;
    reply_->changed.notify_all();
}

bool PasswordAsk::abandoned() const
{
    std::lock_guard<std::mutex> lock(reply_->mutex);
    return reply_->abandoned;
}

std::optional<Credentials> PasswordAsk::wait(
    const std::function<void(std::shared_ptr<PasswordAsk>)> &post,
    const std::function<bool()> &stopped)
{
    auto ask = std::make_shared<PasswordAsk>();
    const std::shared_ptr<Reply> reply = ask->reply_;
    post(std::move(ask));
    std::unique_lock<std::mutex> lock(reply->mutex);
    // A stop sets no signal this wait could see, so look for it now and then.
    while (!reply->done && !(stopped && stopped())) {
        if (stopped)
            reply->changed.wait_for(lock, std::chrono::milliseconds(100));
        else
            reply->changed.wait(lock);
    }
    if (!reply->done) {
        reply->abandoned = true;
        return std::nullopt;
    }
    return std::exchange(reply->credentials, std::nullopt);
}

Submission submissionFrom(std::optional<int> ippStatus, bool passwordDeclined)
{
    if (passwordDeclined)
        return Submission::Refused;
    // Only successful-ok. cupsPrintFiles2() cancels a job whose document got another
    // successful status, such as successful-ok-ignored-or-substituted-attributes, and then
    // leaves that status as the last one, after the document was sent.
    if (!ippStatus || *ippStatus == 0x0000)
        return Submission::Accepted;
    if (*ippStatus <= 0x00ff)
        return Submission::Failed;
    // The client errors, such as bad-request, forbidden, not-authenticated and
    // not-authorized, and CUPS's own authentication-canceled, PKI and upgrade-required,
    // come before the server takes the request. Server errors and CUPS's internal error,
    // which it also gives when it could not read an answer, may come after.
    if ((*ippStatus >= 0x0400 && *ippStatus <= 0x04ff)
        || (*ippStatus >= 0x1000 && *ippStatus <= 0x10ff))
        return Submission::Refused;
    return Submission::Failed;
}

Submission answeringPasswords(const PasswordAnswer &answer, const std::function<void()> &work)
{
    Answering state{answer};
    Answering *const outer = std::exchange(answering, &state);
    const auto restore = qScopeGuard([&state, outer] {
        state.forgetPassword();
        answering = outer;
    });
#ifdef Q_OS_LINUX
    using LastError = int (*)();
    using SetError = void (*)(int status, const char *message, int localize);
    using SetServer = void (*)(const char *server);
    static const auto lastError = reinterpret_cast<LastError>(cupsSymbol("cupsLastError"));
    static const auto setError = reinterpret_cast<SetError>(cupsSymbol("_cupsSetError"));
    static const auto setServer = reinterpret_cast<SetServer>(cupsSymbol("cupsSetServer"));
    if (setCallback())
        restoreCallback();
    // An error left by an earlier request on this thread is not this work's.
    if (setError)
        setError(0, nullptr, 0);
    const auto forget = qScopeGuard([&state, outer] {
        answering = outer;
        if (setCallback())
            restoreCallback();
        // The thread's connection keeps the credentials CUPS sent, and the user name
        // given stays this thread's, so later work on the thread would use them.
        if (state.answered && setServer)
            setServer(nullptr);
        if (state.userChanged)
            Answering::setUser(QByteArray());
    });
    work();
    if (state.refused)
        return Submission::Refused;
    std::optional<int> status = state.status;
    // Without clearing an earlier error, the last one may not be this work's.
    if (!status && lastError && setError)
        status = lastError();
    return submissionFrom(status, state.declined);
#else
    work();
    if (state.refused)
        return Submission::Refused;
    return submissionFrom(state.status, state.declined);
#endif
}

namespace testing {

std::optional<Credentials> requestPassword(const QString &user, bool insecure)
{
    Q_ASSERT(answering);
    std::optional<Credentials> given;
    answering->ask(user, insecure, &given);
    return given;
}

void refuseLastRequest()
{
    Q_ASSERT(answering);
    answering->refused = true;
}

void setLastStatus(int ippStatus)
{
    Q_ASSERT(answering);
    answering->status = ippStatus;
}

} // namespace testing

std::optional<PrinterList> listPrinters()
{
    PrinterList list;
#ifdef Q_OS_LINUX
    struct Option
    {
        char *name;
        char *value;
    };
    struct Destination
    {
        char *name;
        char *instance;
        int isDefault;
        int optionCount;
        Option *options;
    };
    using GetDestinations = int (*)(Destination **destinations);
    using FreeDestinations = void (*)(int count, Destination *destinations);
    static const auto getDestinations =
        reinterpret_cast<GetDestinations>(cupsSymbol("cupsGetDests"));
    static const auto freeDestinations =
        reinterpret_cast<FreeDestinations>(cupsSymbol("cupsFreeDests"));
    using LastError = int (*)();
    static const auto lastError = reinterpret_cast<LastError>(cupsSymbol("cupsLastError"));
    if (getDestinations && freeDestinations) {
        Destination *destinations = nullptr;
        const int count = getDestinations(&destinations);
        // A print server without printers answers that it found none. Any other failure,
        // as from a stopped or unreachable server, leaves no list.
        if (count == 0 && lastError) {
            const int status = lastError();
            if (status > 0x00ff && status != kIppNotFound) {
                freeDestinations(count, destinations);
                return std::nullopt;
            }
        }
        for (int i = 0; i < count; ++i) {
            const Destination &destination = destinations[i];
            // Qt names a destination and its instance as QCupsPrinterSupport does.
            QString name = QString::fromLocal8Bit(destination.name);
            if (destination.instance)
                name += QLatin1Char('/') + QString::fromLocal8Bit(destination.instance);
            QString description;
            // A printer found through DNS-SD comes without the print server's queue URI.
            bool queued = false;
            bool temporary = false;
            for (int j = 0; j < destination.optionCount; ++j) {
                const Option &option = destination.options[j];
                if (qstrcmp(option.name, "printer-info") == 0)
                    description = QString::fromLocal8Bit(option.value);
                else if (qstrcmp(option.name, "printer-uri-supported") == 0)
                    queued = true;
                else if (qstrcmp(option.name, "printer-is-temporary") == 0)
                    temporary = qstrcmp(option.value, "true") == 0;
            }
            list.printers.append({name, description, std::nullopt, !queued || temporary});
        }
        freeDestinations(count, destinations);
        // cupsGetDests() marks no default when lpoptions has options for the server's
        // default printer, or when PRINTER names an instance, while Qt still finds one.
        // QPrinter and the print dialogs use Qt's.
        list.defaultName = QPrinterInfo::defaultPrinterName();
        return list;
    }
    for (const QString &name : QPrinterInfo::availablePrinterNames())
        list.printers.append({name, QString(), std::nullopt});
    list.defaultName = QPrinterInfo::defaultPrinterName();
#elif defined(Q_OS_WIN)
    auto printers = windowsPrinters();
    if (!printers)
        return std::nullopt;
    list.printers = std::move(*printers);
    if (list.printers.isEmpty())
        return list;
    DWORD length = 0;
    GetDefaultPrinterW(nullptr, &length);
    if (!length && GetLastError() != ERROR_FILE_NOT_FOUND)
        return std::nullopt;
    if (length) {
        std::vector<wchar_t> name(length);
        if (!GetDefaultPrinterW(name.data(), &length))
            return std::nullopt;
        const QString current = QString::fromWCharArray(name.data());
        for (const Printer &printer : std::as_const(list.printers)) {
            if (printer.name.compare(current, Qt::CaseInsensitive) == 0) {
                list.defaultName = printer.name;
                break;
            }
        }
    }
#else
    list.defaultName = QPrinterInfo::defaultPrinterName();
    list.printers = printersFrom(QPrinterInfo::availablePrinters());
#endif
    return list;
}

QueueState queueStateFrom(std::optional<int> ippStatus, bool passwordRequested,
                          bool printerFound)
{
    if (passwordRequested)
        return QueueState::Unknown;
    if (!ippStatus)
        return QueueState::Unavailable;
    if (*ippStatus >= 0 && *ippStatus <= 0x00ff) // the successful statuses
        return QueueState::Exists;
    if (*ippStatus != kIppNotFound)
        return QueueState::Unavailable;
    return printerFound ? QueueState::Exists : QueueState::Gone;
}

QueueState queueState(const QString &printerName)
{
#ifdef Q_OS_LINUX
    using NewRequest = void *(*)(int operation);
    using AddString = void *(*)(void *ipp, int group, int valueTag, const char *name,
                                const char *language, const char *value);
    using DoRequest = void *(*)(void *http, void *request, const char *resource);
    using StatusCode = int (*)(void *ipp);
    using Delete = void (*)(void *ipp);
    static const auto newRequest = reinterpret_cast<NewRequest>(cupsSymbol("ippNewRequest"));
    static const auto addString = reinterpret_cast<AddString>(cupsSymbol("ippAddString"));
    static const auto doRequest = reinterpret_cast<DoRequest>(cupsSymbol("cupsDoRequest"));
    static const auto statusCode = reinterpret_cast<StatusCode>(cupsSymbol("ippGetStatusCode"));
    static const auto deleteIpp = reinterpret_cast<Delete>(cupsSymbol("ippDelete"));
    if (!newRequest || !addString || !doRequest || !statusCode || !deleteIpp)
        return QueueState::Unknown;
    constexpr int kGetPrinterAttributes = 0x000b;
    constexpr int kOperationGroup = 0x01;
    constexpr int kUriTag = 0x45;
    constexpr int kKeywordTag = 0x44;
    // Qt names an instance of a queue "queue/instance". CUPS finds classes at this
    // path too, and needs only the path, as lpstat does.
    const QString queue = printerName.section(QLatin1Char('/'), 0, 0);
    const QByteArray uri = "ipp://localhost/printers/" + QUrl::toPercentEncoding(queue);
    std::optional<int> status;
    bool asked = refusingPasswords([&] {
        void *request = newRequest(kGetPrinterAttributes);
        addString(request, kOperationGroup, kUriTag, "printer-uri", nullptr, uri.constData());
        addString(request, kOperationGroup, kKeywordTag, "requested-attributes", nullptr,
                  "printer-name");
        // cupsDoRequest() frees the request, and a null response means no answer came.
        if (void *response = doRequest(nullptr, request, "/")) {
            status = statusCode(response);
            deleteIpp(response);
        }
    });
    bool found = false;
    if (!asked && status == kIppNotFound) {
        asked = refusingPasswords([&printerName, &found] {
            found = !QPrinterInfo::printerInfo(printerName).isNull();
        });
    }
    return queueStateFrom(status, asked, found);
#elif defined(Q_OS_WIN)
    const auto printers = windowsPrinters();
    if (!printers)
        return QueueState::Unavailable;
    return std::ranges::any_of(*printers, [&printerName](const Printer &printer) {
        return printer.name.compare(printerName, Qt::CaseInsensitive) == 0;
    }) ? QueueState::Exists : QueueState::Gone;
#else
    return QPrinterInfo::printerInfo(printerName).isNull() ? QueueState::Gone : QueueState::Exists;
#endif
}

} // namespace mervin::printing
