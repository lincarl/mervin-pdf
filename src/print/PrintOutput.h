#pragma once

#include "io/DestinationConsent.h"

#include <QPrinter>

#include <functional>
#include <memory>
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

class DriverOutput
{
public:
    explicit DriverOutput(const QString &temporaryRoot);
    ~DriverOutput();
    DriverOutput(const DriverOutput &) = delete;
    DriverOutput &operator=(const DriverOutput &) = delete;

    QString path() const;
    enum class Result { Published, Incomplete, Changed, WriteFailed };
    Result publish(const QString &destination, const DestinationConsent &approved, QString *error,
                   const std::function<void()> &pause = {}) const;
#ifdef Q_OS_WIN
    static void recover(const QString &temporaryRoot);
#endif

private:
    struct Stage;
    std::shared_ptr<Stage> stage_;
};

}
