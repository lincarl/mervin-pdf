#include "print/PrintTiming.h"

#include <QFile>
#include <QFileInfo>

namespace mervin::printing {

namespace {
QString timingLogPath;
}

void PrintTiming::enable(const QString &logPath)
{
    timingLogPath = logPath;
}

PrintTiming::PrintTiming()
{
    if (timingLogPath.isEmpty())
        return;
    static quint64 nextOpening = 0;
    clock_.start();
    opening_ = ++nextOpening;
    recorded_.insert("print_action");
    samples_.append({"print_action", 0, 0});
}

void PrintTiming::mark(const char *event, qsizetype ordinal)
{
    if (!enabled())
        return;
    if (!ordinal) {
        if (dialogOpen_ && recorded_.contains(event))
            return;
        recorded_.insert(event);
    }
    samples_.append({event, clock_.nsecsElapsed() / 1000, ordinal});
}

void PrintTiming::dialogExec()
{
    mark("dialog_exec");
    dialogOpen_ = true;
}

std::optional<QString> PrintTiming::closed()
{
    if (!enabled())
        return std::nullopt;
    const qint64 closedUs = clock_.nsecsElapsed() / 1000;
    clock_.invalidate();
    const QByteArray prefix = "opening=" + QByteArray::number(opening_) + " elapsed_us=";
    QByteArray text;
    qint64 previous = 0;
    for (const Sample &sample : samples_) {
        text += prefix + QByteArray::number(sample.elapsedUs)
            + " step_us=" + QByteArray::number(sample.elapsedUs - previous)
            + " event=" + sample.event;
        if (sample.ordinal)
            text += " ordinal=" + QByteArray::number(qint64(sample.ordinal));
        text += '\n';
        previous = sample.elapsedUs;
    }
    text += prefix + QByteArray::number(closedUs) + " event=dialog_closed\n";
    const QFileInfo log(timingLogPath);
    if (log.isSymLink() || log.isJunction() || (log.exists() && !log.isFile()))
        return QString{};
    QFile file(timingLogPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Append)
        || file.write(text) != text.size() || !file.flush())
        return file.errorString();
    return std::nullopt;
}

}
