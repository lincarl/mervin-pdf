#pragma once

#include <QPrinter>

#include <optional>

class QWidget;

namespace mervin::printing {

struct PrintOutput
{
    QString path;
    bool pdf = false;

    QString stageName() const
    {
        return pdf ? QStringLiteral("printed.pdf") : QStringLiteral("printed.prn");
    }
};

std::optional<PrintOutput> systemPrintOutput(QWidget *parent, QPrinter::OutputFormat format,
                                            const QString &fileName, const QString &baseName);

}
