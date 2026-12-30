#pragma once

#include <QElapsedTimer>
#include <QList>
#include <QString>

namespace mervin::printing {

class PrintTiming
{
public:
    static void enable(const QString &logPath);

    PrintTiming();
    bool enabled() const { return clock_.isValid(); }
    void mark(const char *event, qsizetype ordinal = 0);
    void dialogExec();
    void closed();

private:
    struct Sample
    {
        const char *event;
        qint64 elapsedUs;
        qsizetype ordinal;
    };

    QElapsedTimer clock_;
    quint64 opening_ = 0;
    bool dialogOpen_ = false;
    QList<Sample> samples_;
};

}
