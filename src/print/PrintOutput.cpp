#include "print/PrintOutput.h"

#include "io/Background.h"
#include "io/JobContext.h"
#include "io/SourceStamp.h"
#include "security/DocumentOutput.h"

#include <QDeadlineTimer>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTemporaryDir>
#include <QThread>

#ifdef Q_OS_WIN
#include "ipc/Handoff.h"
#include <qt_windows.h>
#include <aclapi.h>
#endif

namespace mervin::printing {
namespace {

const QString prefix = QStringLiteral("MervinPDF-print-");

#ifdef Q_OS_WIN
class Handle
{
public:
    Handle() = default;
    Handle(const Handle &) = delete;
    Handle &operator=(const Handle &) = delete;
    ~Handle() { close(); }

    bool open(const QString &path, DWORD access, DWORD share, DWORD mode = OPEN_EXISTING,
              DWORD flags = 0)
    {
        const QString native = QDir::toNativeSeparators(path);
        file_ = CreateFileW(reinterpret_cast<LPCWSTR>(native.utf16()),
                            access | READ_CONTROL | FILE_READ_ATTRIBUTES, share, nullptr, mode,
                            flags | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
        if (file_ == INVALID_HANDLE_VALUE)
            error = GetLastError();
        return file_ != INVALID_HANDLE_VALUE;
    }

    enum class Kind { Directory, Marker, Output };
    bool owned(Kind kind, BY_HANDLE_FILE_INFORMATION &info) const
    {
        const bool directory = kind == Kind::Directory;
        if (!GetFileInformationByHandle(file_, &info)
            || (info.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)
            || bool(info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != directory
            || (!directory && info.nNumberOfLinks != 1))
            return false;
        const QByteArray user = ipc::currentUser();
        PSECURITY_DESCRIPTOR descriptor = nullptr;
        PSID owner = nullptr;
        if (user.isEmpty() || GetSecurityInfo(file_, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION,
                                              &owner, nullptr, nullptr, nullptr,
                                              &descriptor) != ERROR_SUCCESS)
            return false;
        const bool trusted = owner
            && (EqualSid(owner, const_cast<char *>(user.constData()))
                || (kind == Kind::Output && IsWellKnownSid(owner, WinLocalSystemSid)));
        LocalFree(descriptor);
        return trusted;
    }

    bool remove()
    {
        FILE_DISPOSITION_INFO disposition{TRUE};
        if (!SetFileInformationByHandle(file_, FileDispositionInfo, &disposition, sizeof(disposition)))
            return false;
        close();
        return true;
    }

    DWORD error = ERROR_SUCCESS;

private:
    void close()
    {
        if (file_ != INVALID_HANDLE_VALUE)
            CloseHandle(file_);
        file_ = INVALID_HANDLE_VALUE;
    }

    HANDLE file_ = INVALID_HANDLE_VALUE;
};
#endif

}

struct DriverOutput::Stage
{
    explicit Stage(const QString &folder)
        : file(QDir::toNativeSeparators(QDir(folder).filePath(PrintOutput{}.stageName())))
    {
    }

    QString file;
#ifdef Q_OS_WIN
    Handle directory;
    Handle marker;

    bool claim(const QString &folder, bool create)
    {
        BY_HANDLE_FILE_INFORMATION info{};
        if (!directory.open(folder, DELETE, FILE_SHARE_READ | FILE_SHARE_WRITE, OPEN_EXISTING,
                            FILE_FLAG_BACKUP_SEMANTICS)
            || !directory.owned(Handle::Kind::Directory, info))
            return false;
        // Keep the exclusive marker beside the directory until even a late writer
        // can no longer create a file there. Bind it to this directory's identity.
        const QString name = folder + QStringLiteral(".%1-%2-%3.job")
                                          .arg(info.dwVolumeSerialNumber)
                                          .arg(info.nFileIndexHigh)
                                          .arg(info.nFileIndexLow);
        if (marker.open(name, DELETE, 0, create ? CREATE_NEW : OPEN_EXISTING)
            && marker.owned(Handle::Kind::Marker, info) && !info.nFileSizeHigh && !info.nFileSizeLow)
            return true;
        if (create)
            directory.remove();
        return false;
    }

    enum class Cleanup { Done, Busy, Unsafe };
    Cleanup discard()
    {
        Handle output;
        if (output.open(file, DELETE, 0)) {
            BY_HANDLE_FILE_INFORMATION info{};
            if (!output.owned(Handle::Kind::Output, info))
                return Cleanup::Unsafe;
            if (!output.remove())
                return Cleanup::Busy;
        } else if (output.error != ERROR_FILE_NOT_FOUND) {
            return Cleanup::Busy;
        }
        if (!directory.remove())
            return Cleanup::Busy;
        marker.remove();
        return Cleanup::Done;
    }
#else
    ~Stage()
    {
        QFile::remove(file);
        QDir().rmdir(QFileInfo(file).absolutePath());
    }
#endif
};

DriverOutput::DriverOutput(const QString &temporaryRoot)
{
    QTemporaryDir directory(QDir(temporaryRoot).filePath(prefix + QStringLiteral("XXXXXX")));
    if (!directory.isValid())
        return;
    directory.setAutoRemove(false);
    auto stage = std::make_shared<Stage>(directory.path());
#ifdef Q_OS_WIN
    if (!stage->claim(directory.path(), true))
        return;
#endif
    stage_ = std::move(stage);
}

DriverOutput::~DriverOutput()
{
#ifdef Q_OS_WIN
    if (stage_ && stage_->discard() == Stage::Cleanup::Busy) {
        background::startUnawaited([stage = std::move(stage_)] {
            for (int attempt = 0; attempt < 120; ++attempt) {
                QThread::msleep(500);
                if (stage->discard() != Stage::Cleanup::Busy)
                    break;
            }
        });
    }
#endif
}

#ifdef Q_OS_WIN
void DriverOutput::recover(const QString &temporaryRoot)
{
    const QDir root(temporaryRoot);
    const auto folders = root.entryList({prefix + QStringLiteral("??????")},
                                        QDir::Dirs | QDir::NoSymLinks, QDir::Unsorted);
    for (const QString &name : folders) {
        const QString folder = root.filePath(name);
        Stage stage(folder);
        if (stage.claim(folder, false))
            stage.discard();
    }
}
#endif

QString DriverOutput::path() const
{
    return stage_ ? stage_->file : QString();
}

DriverOutput::Result DriverOutput::publish(const QString &destination, QString *error,
                                           const std::function<void()> &pause) const
{
    constexpr int pollMs = 50;
    constexpr int timeoutMs = 30000;
    constexpr int maxWaits = timeoutMs / pollMs;
    QDeadlineTimer deadline(pause ? -1 : timeoutMs);
    SourceStamp previous;
    int stableMs = 0;
    const QString file = path();
    for (int waits = 0; !file.isEmpty() && !job::stopped() && !deadline.hasExpired(); ++waits) {
        const auto current = sourceStamp(file);
        stableMs = current.exists && current.size > 0 && current == previous ? stableMs + pollMs : 0;
        previous = current;
        // Allow a driver to close and reopen between chunks. Only deny writes for the final copy.
        if (stableMs >= 250) {
#ifdef Q_OS_WIN
            Handle guard;
            BY_HANDLE_FILE_INFORMATION info{};
            const bool ready = guard.open(file, GENERIC_READ, FILE_SHARE_READ)
                && guard.owned(Handle::Kind::Output, info) && sourceStamp(file) == current;
#else
            const bool ready = true;
#endif
            if (ready && !job::stopped())
                return DocumentOutput::replace(file, destination, error)
                    ? Result::Published : Result::WriteFailed;
            stableMs = 0;
        }
        if (waits >= maxWaits || job::stopped())
            break;
        if (pause)
            pause();
        else
            QThread::msleep(pollMs);
    }
    return Result::Incomplete;
}

}
