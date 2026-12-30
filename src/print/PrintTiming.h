#pragma once

#include <QByteArrayView>
#include <QElapsedTimer>
#include <QList>
#include <QSet>
#include <QString>

#include <optional>

namespace mervin::printing {

class PrintTiming
{
public:
    static void enable(const QString &logPath);

    PrintTiming();
    bool enabled() const { return clock_.isValid(); }
    void mark(const char *event, qsizetype ordinal = 0);
    void dialogExec();
    std::optional<QString> closed();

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
    QSet<QByteArrayView> recorded_;
    QList<Sample> samples_;
};

}
