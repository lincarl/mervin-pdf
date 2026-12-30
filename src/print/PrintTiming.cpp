#include "print/PrintTiming.h"

#include <QFile>

#include <algorithm>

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
    samples_.append({"print_action", 0, 0});
}

void PrintTiming::mark(const char *event, qsizetype ordinal)
{
    if (!enabled())
        return;
    if (dialogOpen_ && std::ranges::any_of(samples_, [event](const Sample &sample) {
            return qstrcmp(sample.event, event) == 0;
        }))
        return;
    samples_.append({event, clock_.nsecsElapsed() / 1000, ordinal});
}

void PrintTiming::dialogExec()
{
    mark("dialog_exec");
    dialogOpen_ = true;
}

void PrintTiming::closed()
{
    if (!enabled())
        return;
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
    QFile file(timingLogPath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Append))
        file.write(text);
}

}
