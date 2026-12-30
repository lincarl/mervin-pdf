#pragma once

#include "print/PrintLayout.h"

#include <QJsonObject>
#include <QPageLayout>
#include <QPageSize>
#include <QSizeF>
#include <QString>

namespace mervin::printing {

enum class PageSelection { All, Current, Range, Custom };
enum class DuplexMode { None, Auto, LongSide, ShortSide };

template <typename PageSize = QPageSize>
QPageSize restoreCustomMetricPaper(const QSizeF &millimeters)
{
    auto policy = PageSize::ExactMatch;
    if constexpr (requires { PageSize::MervinCustom; })
        policy = PageSize::MervinCustom;
    return QPageSize(millimeters, QPageSize::Millimeter, QString(), policy);
}

// Per-file dialog choices saved after Print, independent of automatic preview scale.
struct Preferences
{
    QString printerName;
    bool printToFile = false;
    QString paperKey;
    QSizeF paperPoints;
    QSizeF paperMillimeters;
    QString paperName;
    int paperWindowsId = 0;
    QPageLayout::Orientation orientation = QPageLayout::Portrait;
    PageSelection pageSelection = PageSelection::All;
    int fromPage = 1;
    int toPage = 1;
    QString customPages;
    int copies = 1;
    Settings settings;
    DuplexMode duplex = DuplexMode::None;

    bool operator==(const Preferences &) const = default;

    void setDestination(const QString &printer, bool toFile, const QPageSize &paper);
    QJsonObject toJson() const;
    // Keeps defaults for malformed fields. Document and printer constraints apply on restore.
    static Preferences fromJson(const QJsonObject &object);
};

} // namespace mervin::printing
