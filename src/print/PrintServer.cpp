#include "print/PrintServer.h"

#include <QPrinterInfo>

#ifdef Q_OS_LINUX
#include <QByteArray>
#include <QScopeGuard>
#include <QUrl>
#include <dlfcn.h>
#endif

namespace mervin::printing {

namespace {

constexpr int kIppNotFound = 0x0406;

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

bool refusingPasswords(const std::function<void()> &work)
{
#ifdef Q_OS_LINUX
    using Callback = const char *(*)(const char *prompt, void *http, const char *method,
                                     const char *resource, void *userData);
    using SetCallback = void (*)(Callback callback, void *userData);
    static const auto setCallback = reinterpret_cast<SetCallback>(cupsSymbol("cupsSetPasswordCB2"));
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
#else
    work();
    return false;
#endif
}

QueueState queueStateFrom(bool printerFound, std::optional<int> ippStatus,
                          bool passwordRequested)
{
    if (printerFound)
        return QueueState::Exists;
    if (passwordRequested)
        return QueueState::Unknown;
    if (!ippStatus)
        return QueueState::Unavailable;
    if (*ippStatus >= 0 && *ippStatus <= 0x00ff) // the successful statuses
        return QueueState::Exists;
    return *ippStatus == kIppNotFound ? QueueState::Gone : QueueState::Unavailable;
}

QueueState queueState(const QString &printerName)
{
#ifdef Q_OS_LINUX
    bool found = false;
    const bool askedToFind = refusingPasswords([&printerName, &found] {
        found = !QPrinterInfo::printerInfo(printerName).isNull();
    });
    if (found || askedToFind)
        return queueStateFrom(found, std::nullopt, askedToFind);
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
    const bool asked = refusingPasswords([&] {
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
    return queueStateFrom(false, status, asked);
#else
    return QPrinterInfo::printerInfo(printerName).isNull() ? QueueState::Gone : QueueState::Exists;
#endif
}

} // namespace mervin::printing
