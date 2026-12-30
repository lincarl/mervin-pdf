#pragma once

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

namespace mervin {

inline bool isPrintTimingApplication()
{
    static const bool enabled = [] {
        const QFileInfo app(QCoreApplication::applicationFilePath());
        return app.completeBaseName().compare(QStringLiteral("MervinPDF-Print-Timing"),
                                              Qt::CaseInsensitive) == 0
            || QFileInfo(app.dir(), QStringLiteral("print-timing.enabled")).isFile();
    }();
    return enabled;
}

}
