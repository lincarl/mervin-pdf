#include "PrintPreferences.h"

#include <cmath>
#include <initializer_list>
#include <limits>
#include <utility>

namespace mervin::printing {
namespace {

// Resolves an enum from its stable JSON name, retaining the default for unknown names.
template <typename Enum>
Enum readEnum(const QJsonValue &value, Enum fallback,
              std::initializer_list<std::pair<Enum, const char *>> names)
{
    const QString name = value.toString();
    for (const auto &[candidate, text] : names) {
        if (name == QLatin1String(text))
            return candidate;
    }
    return fallback;
}

// Writes semantic enum names so adding a UI choice does not change stored meanings.
template <typename Enum>
QString enumName(Enum value, std::initializer_list<std::pair<Enum, const char *>> names)
{
    for (const auto &[candidate, text] : names) {
        if (value == candidate)
            return QString::fromLatin1(text);
    }
    return {};
}

// Rejects fractional, out-of-range or wrongly typed input instead of coercing it.
int readInteger(const QJsonValue &value, int fallback, int minimum, int maximum)
{
    if (!value.isDouble())
        return fallback;
    const double number = value.toDouble();
    if (!std::isfinite(number) || number < minimum || number > maximum
        || std::floor(number) != number)
        return fallback;
    return static_cast<int>(number);
}

// Bounds saved identifiers and custom page input before passing them to widgets or drivers.
QString readText(const QJsonValue &value, qsizetype maximum = 4096)
{
    const QString text = value.toString();
    return text.size() <= maximum && !text.contains(QChar::Null) ? text : QString();
}

QSizeF readDimensions(const QJsonValue &width, const QJsonValue &height)
{
    const QSizeF size(width.toDouble(), height.toDouble());
    if (size.width() > 0 && size.height() > 0
        && size.width() <= 1000000 && size.height() <= 1000000)
        return size;
    return {};
}

constexpr std::initializer_list<std::pair<ScaleMode, const char *>> scaleNames{
    {ScaleMode::FitToPage, "fit"}, {ScaleMode::ActualSize, "actual"},
    {ScaleMode::Custom, "custom"}};
constexpr std::initializer_list<std::pair<Alignment, const char *>> alignmentNames{
    {Alignment::Centered, "centered"}, {Alignment::CenteredVertically, "centered-vertically"},
    {Alignment::CenteredHorizontally, "centered-horizontally"}, {Alignment::TopLeft, "top-left"}};
constexpr std::initializer_list<std::pair<ColourMode, const char *>> colourNames{
    {ColourMode::Colour, "colour"}, {ColourMode::Grayscale, "grayscale"},
    {ColourMode::BlackAndWhite, "black-and-white"}};
constexpr std::initializer_list<std::pair<PageSelection, const char *>> selectionNames{
    {PageSelection::All, "all"}, {PageSelection::Current, "current"},
    {PageSelection::Range, "range"}, {PageSelection::Custom, "custom"}};
constexpr std::initializer_list<std::pair<QPageLayout::Orientation, const char *>> orientationNames{
    {QPageLayout::Portrait, "portrait"}, {QPageLayout::Landscape, "landscape"}};
constexpr std::initializer_list<std::pair<DuplexMode, const char *>> duplexNames{
    {DuplexMode::None, "none"}, {DuplexMode::Auto, "auto"},
    {DuplexMode::LongSide, "long-side"}, {DuplexMode::ShortSide, "short-side"}};
constexpr std::initializer_list<std::pair<PageLayoutMode, const char *>> layoutNames{
    {PageLayoutMode::Single, "single"}, {PageLayoutMode::Repeat, "repeat"}};
constexpr std::initializer_list<std::pair<PageOrientation, const char *>> pageOrientationNames{
    {PageOrientation::AsShown, "as-shown"}, {PageOrientation::Portrait, "portrait"},
    {PageOrientation::Landscape, "landscape"}};

} // namespace

void Preferences::setDestination(const QString &printer, bool toFile, const QPageSize &paper)
{
    printerName = printer;
    printToFile = toFile;
    paperKey = paper.key();
    paperPoints = paper.size(QPageSize::Point);
    // Qt rounds metric paper to whole points. Keep the original definition for custom stock.
    paperMillimeters = paper.id() == QPageSize::Custom
        && paper.definitionUnits() == QPageSize::Millimeter
        ? paper.definitionSize() : QSizeF();
    const bool native = !toFile && !printer.isEmpty();
    paperName = native ? paper.name() : QString();
    paperWindowsId = native ? qMax(0, paper.windowsId()) : 0;
}

QJsonObject Preferences::toJson() const
{
    QJsonObject object{
        {QStringLiteral("printerName"), printerName},
        {QStringLiteral("printToFile"), printToFile},
        {QStringLiteral("orientation"), enumName(orientation, orientationNames)},
        {QStringLiteral("pageSelection"), enumName(pageSelection, selectionNames)},
        {QStringLiteral("fromPage"), fromPage},
        {QStringLiteral("toPage"), toPage},
        {QStringLiteral("customPages"), customPages},
        {QStringLiteral("copies"), copies},
        {QStringLiteral("scaleMode"), enumName(settings.scaleMode, scaleNames)},
        {QStringLiteral("scalePercent"), settings.scalePercent},
        {QStringLiteral("alignment"), enumName(settings.alignment, alignmentNames)},
        {QStringLiteral("colourMode"), enumName(settings.colourMode, colourNames)},
        {QStringLiteral("qualityDpi"), settings.qualityDpi},
        {QStringLiteral("duplex"), enumName(duplex, duplexNames)},
        {QStringLiteral("layoutMode"), enumName(settings.layoutMode, layoutNames)},
        {QStringLiteral("rows"), settings.rows},
        {QStringLiteral("columns"), settings.columns},
        {QStringLiteral("pageOrientation"), enumName(settings.pageOrientation, pageOrientationNames)},
    };
    if (!paperPoints.isEmpty()) {
        QJsonObject paper{
            {QStringLiteral("key"), paperKey},
            {QStringLiteral("widthPoints"), paperPoints.width()},
            {QStringLiteral("heightPoints"), paperPoints.height()},
        };
        if (!paperMillimeters.isEmpty()) {
            paper.insert(QStringLiteral("widthMillimeters"), paperMillimeters.width());
            paper.insert(QStringLiteral("heightMillimeters"), paperMillimeters.height());
        }
        if (!printToFile && !printerName.isEmpty()) {
            if (!paperName.isEmpty())
                paper.insert(QStringLiteral("name"), paperName);
            if (paperWindowsId > 0)
                paper.insert(QStringLiteral("windowsId"), paperWindowsId);
        }
        object.insert(QStringLiteral("paper"), paper);
    }
    return object;
}

Preferences Preferences::fromJson(const QJsonObject &object)
{
    Preferences preferences;
    preferences.printerName = readText(object.value(QStringLiteral("printerName")));
    preferences.printToFile = object.value(QStringLiteral("printToFile")).toBool(false);
    preferences.orientation = readEnum(object.value(QStringLiteral("orientation")),
                                       preferences.orientation, orientationNames);
    preferences.pageSelection = readEnum(object.value(QStringLiteral("pageSelection")),
                                         preferences.pageSelection, selectionNames);
    preferences.fromPage = readInteger(object.value(QStringLiteral("fromPage")), 1, 1,
                                       std::numeric_limits<int>::max());
    preferences.toPage = readInteger(object.value(QStringLiteral("toPage")), 1, 1,
                                     std::numeric_limits<int>::max());
    preferences.toPage = qMax(preferences.fromPage, preferences.toPage);
    // Match QLineEdit's default maximum so every accepted custom specification survives.
    preferences.customPages = readText(object.value(QStringLiteral("customPages")), 32767);
    preferences.copies = readInteger(object.value(QStringLiteral("copies")), 1, 1, 999);
    preferences.settings.scaleMode = readEnum(object.value(QStringLiteral("scaleMode")),
                                              preferences.settings.scaleMode, scaleNames);
    preferences.settings.scalePercent = readInteger(object.value(QStringLiteral("scalePercent")),
                                                     100, 10, 400);
    preferences.settings.alignment = readEnum(object.value(QStringLiteral("alignment")),
                                              preferences.settings.alignment, alignmentNames);
    preferences.settings.colourMode = readEnum(object.value(QStringLiteral("colourMode")),
                                               preferences.settings.colourMode, colourNames);
    const int quality = readInteger(object.value(QStringLiteral("qualityDpi")), 300, 150, 600);
    if (quality == 150 || quality == 300 || quality == 600)
        preferences.settings.qualityDpi = quality;
    const DuplexMode fallbackDuplex = object.value(QStringLiteral("twoSided")).toBool(false)
        ? DuplexMode::LongSide : DuplexMode::None;
    preferences.duplex = readEnum(object.value(QStringLiteral("duplex")), fallbackDuplex,
                                  duplexNames);
    preferences.settings.layoutMode = readEnum(object.value(QStringLiteral("layoutMode")),
                                               preferences.settings.layoutMode, layoutNames);
    preferences.settings.rows = readInteger(object.value(QStringLiteral("rows")), 2, 1, 8);
    preferences.settings.columns = readInteger(object.value(QStringLiteral("columns")), 4, 1, 8);
    preferences.settings.pageOrientation = readEnum(object.value(QStringLiteral("pageOrientation")),
                                                    preferences.settings.pageOrientation,
                                                    pageOrientationNames);

    const QJsonObject paper = object.value(QStringLiteral("paper")).toObject();
    preferences.paperPoints = readDimensions(paper.value(QStringLiteral("widthPoints")),
                                             paper.value(QStringLiteral("heightPoints")));
    if (!preferences.paperPoints.isEmpty()) {
        preferences.paperKey = readText(paper.value(QStringLiteral("key")));
        const QSizeF mm = readDimensions(paper.value(QStringLiteral("widthMillimeters")),
                                         paper.value(QStringLiteral("heightMillimeters")));
        if (!mm.isEmpty()) {
            const QPageSize metric(mm, QPageSize::Millimeter, QString(), QPageSize::ExactMatch);
            if (metric.id() == QPageSize::Custom && metric.key() == preferences.paperKey
                && metric.size(QPageSize::Point) == preferences.paperPoints)
                preferences.paperMillimeters = mm;
        }
        if (!preferences.printToFile && !preferences.printerName.isEmpty()) {
            preferences.paperName = readText(paper.value(QStringLiteral("name")));
            preferences.paperWindowsId = readInteger(paper.value(QStringLiteral("windowsId")),
                                                     0, 1, std::numeric_limits<quint16>::max());
        }
    }
    return preferences;
}

} // namespace mervin::printing
