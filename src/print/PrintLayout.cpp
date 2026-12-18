#include "PrintLayout.h"

#include "render/RenderTypes.h"

#include <QPainter>

#include <algorithm>
#include <cmath>
#include <mutex>
#include <system_error>
#include <thread>
#include <vector>

namespace mervin::printing {

namespace testing {
namespace {
std::mutex hookMutex;
std::function<bool(const Event &, const PrinterCall &)> workerHook;
}

void setHook(std::function<bool(const Event &, const PrinterCall &)> hook)
{
    std::lock_guard lock(hookMutex);
    workerHook = std::move(hook);
}

bool checkpoint(const Event &event, const PrinterCall &call)
{
    std::function<bool(const Event &, const PrinterCall &)> hook;
    {
        std::lock_guard lock(hookMutex);
        hook = workerHook;
    }
    return hook ? hook(event, call) : !call || call();
}
} // namespace testing

namespace {

// The largest page raster MuPDF draws correctly (kMaxDevicePixel). Rendering each band
// at the device origin would not lift it, because an edge that reaches further from
// the band is still clamped, which moves its part inside the band.
constexpr double kMaxRasterSide = kMaxDevicePixel;
// fz_round_rect's tolerance, so rounding noise does not add a row or column.
constexpr double kRoundingSlack = 0.001;

} // namespace

QList<QRectF> sheetCells(const QRectF &printableRect, const Settings &settings)
{
    if (!std::isfinite(printableRect.x()) || !std::isfinite(printableRect.y())
        || !std::isfinite(printableRect.width()) || !std::isfinite(printableRect.height())
        || printableRect.isEmpty()) {
        return {};
    }
    if (settings.layoutMode == PageLayoutMode::Single)
        return {printableRect};
    if (settings.rows < 1 || settings.rows > 8 || settings.columns < 1 || settings.columns > 8)
        return {};

    const QSizeF size(printableRect.width() / settings.columns,
                      printableRect.height() / settings.rows);
    QList<QRectF> cells;
    cells.reserve(settings.rows * settings.columns);
    for (int row = 0; row < settings.rows; ++row)
        for (int column = 0; column < settings.columns; ++column)
            cells.append(QRectF(printableRect.topLeft()
                                    + QPointF(column * size.width(), row * size.height()), size));
    return cells;
}

int pageRotation(const QSizeF &unrotatedPagePoints, int viewerRotation, const Settings &settings)
{
    if (settings.layoutMode != PageLayoutMode::Repeat
        || settings.pageOrientation == PageOrientation::AsShown) {
        return viewerRotation;
    }
    QSizeF shown = unrotatedPagePoints;
    const int rotation = (viewerRotation % 360 + 360) % 360;
    if (rotation == 90 || rotation == 270)
        shown.transpose();
    const bool needsTurn = (settings.pageOrientation == PageOrientation::Portrait
                            && shown.width() > shown.height())
        || (settings.pageOrientation == PageOrientation::Landscape
            && shown.height() > shown.width());
    return needsTurn ? (rotation + 90) % 360 : viewerRotation;
}

QRectF destinationRect(const QSizeF &pagePoints, const QRectF &printableRect,
                      const Settings &settings)
{
    if (!std::isfinite(pagePoints.width()) || !std::isfinite(pagePoints.height())
        || !std::isfinite(printableRect.x()) || !std::isfinite(printableRect.y())
        || !std::isfinite(printableRect.width()) || !std::isfinite(printableRect.height())
        || pagePoints.isEmpty() || printableRect.isEmpty()) {
        return {};
    }

    qreal scale = 1.0;
    switch (settings.scaleMode) {
    case ScaleMode::FitToPage:
        scale = std::min(printableRect.width() / pagePoints.width(),
                         printableRect.height() / pagePoints.height());
        break;
    case ScaleMode::ActualSize:
        break;
    case ScaleMode::Custom:
        scale = settings.scalePercent / 100.0;
        break;
    }

    const QSizeF size = pagePoints * scale;
    if (size.isEmpty() || !std::isfinite(size.width()) || !std::isfinite(size.height()))
        return {};

    QPointF origin = printableRect.topLeft();
    if (settings.alignment == Alignment::Centered
        || settings.alignment == Alignment::CenteredHorizontally) {
        origin.rx() += (printableRect.width() - size.width()) / 2.0;
    }
    if (settings.alignment == Alignment::Centered
        || settings.alignment == Alignment::CenteredVertically) {
        origin.ry() += (printableRect.height() - size.height()) / 2.0;
    }
    return {origin, size};
}

RasterPlan rasterPlan(const QSizeF &pagePoints, const QRectF &printableRect,
                      const Settings &settings, double dpi)
{
    const QRectF destination = destinationRect(pagePoints, printableRect, settings);
    if (destination.isEmpty() || !std::isfinite(dpi) || dpi <= 0)
        return {};
    // Raster pixels per sheet point. The page's scale on the sheet then sets how
    // many raster pixels each page point needs.
    const double density = dpi / 72.0;
    const QSizeF full = destination.size() * density;
    if (!(full.width() <= kMaxRasterSide && full.height() <= kMaxRasterSide))
        return {};
    const QRectF visible = (destination & printableRect).translated(-destination.topLeft());
    if (visible.isEmpty())
        return {};
    const QPoint topLeft(int(std::floor(visible.left() * density + kRoundingSlack)),
                         int(std::floor(visible.top() * density + kRoundingSlack)));
    const QPoint end(int(std::ceil(visible.right() * density - kRoundingSlack)),
                     int(std::ceil(visible.bottom() * density - kRoundingSlack)));
    const QRect bounds(0, 0, int(std::ceil(full.width() - kRoundingSlack)),
                       int(std::ceil(full.height() - kRoundingSlack)));
    RasterPlan plan;
    plan.source = QRect(topLeft, end - QPoint(1, 1)) & bounds;
    if (plan.source.isEmpty())
        return {};
    plan.scale = density * destination.width() / pagePoints.width();
    plan.destination = destination;
    return plan;
}

QRectF rasterTarget(const QRectF &destination, const QSizeF &pagePoints, double scale,
                    const QRect &pixels)
{
    if (pagePoints.isEmpty() || !(scale > 0))
        return {};
    // Raster pixel p covers page point p / scale, which destination scales again.
    const double unit = destination.width() / pagePoints.width() / scale;
    return {destination.topLeft() + QPointF(pixels.topLeft()) * unit,
            QSizeF(pixels.size()) * unit};
}

QList<QRect> rasterBands(const QRect &source, qint64 maxPixels)
{
    if (source.isEmpty())
        return {};
    const qint64 height = source.height();
    const qint64 rows = std::clamp<qint64>(maxPixels / source.width(), 1, height);
    const qint64 count = (height + rows - 1) / rows;
    QList<QRect> bands;
    bands.reserve(count);
    int top = source.top();
    for (qint64 band = 1; band <= count; ++band) {
        const int bottom = source.top() + int(height * band / count);
        bands.append(QRect(source.left(), top, source.width(), bottom - top));
        top = bottom;
    }
    return bands;
}

QImage convertColour(const QImage &source, ColourMode mode)
{
    if (source.isNull() || mode == ColourMode::Colour)
        return source;

    // Work at the source raster size. The painter scales this raster directly,
    // avoiding a second image sized to the printer's output resolution. Renders
    // arrive as RGB888, which is read in place. Other formats are read as ARGB32.
    const bool rgb = source.format() == QImage::Format_RGB888;
    const QImage pixels = rgb || source.format() == QImage::Format_RGB32
            || source.format() == QImage::Format_ARGB32
        ? source : source.convertToFormat(QImage::Format_ARGB32);
    if (pixels.isNull())
        return {};

    QImage result(source.size(), QImage::Format_Grayscale8);
    if (result.isNull())
        return {};
    result.setDevicePixelRatio(source.devicePixelRatio());
    result.setDotsPerMeterX(source.dotsPerMeterX());
    result.setDotsPerMeterY(source.dotsPerMeterY());

    const auto gray = [mode](int red, int green, int blue) {
        const int value = qGray(red, green, blue);
        return uchar(mode == ColourMode::BlackAndWhite ? (value < 128 ? 0 : 255) : value);
    };
    uchar *const outputBits = result.bits();
    const qsizetype outputStride = result.bytesPerLine();
    const uchar *const inputBits = pixels.constBits();
    const qsizetype inputStride = pixels.bytesPerLine();
    const auto convertRows = [&](int first, int last) {
        for (int y = first; y < last; ++y) {
            uchar *output = outputBits + y * outputStride;
            if (rgb) {
                const uchar *input = inputBits + y * inputStride;
                for (int x = 0; x < pixels.width(); ++x, input += 3)
                    output[x] = gray(input[0], input[1], input[2]);
                continue;
            }
            const auto *input = reinterpret_cast<const QRgb *>(inputBits + y * inputStride);
            for (int x = 0; x < pixels.width(); ++x) {
                const QRgb pixel = input[x];
                const int alpha = qAlpha(pixel);
                const int white = 255 * (255 - alpha);
                output[x] = gray((qRed(pixel) * alpha + white + 127) / 255,
                                 (qGreen(pixel) * alpha + white + 127) / 255,
                                 (qBlue(pixel) * alpha + white + 127) / 255);
            }
        }
    };
    // A black-and-white preview raster has millions of pixels and is converted on the
    // GUI thread, so large images convert in row strips on up to four threads.
    const qint64 area = qint64(pixels.width()) * pixels.height();
    const int strips = area < (qint64(1) << 20) ? 1
        : std::clamp(int(std::thread::hardware_concurrency()), 1, std::min(4, pixels.height()));
    std::vector<std::thread> helpers;
    const auto boundary = [&](int strip) { return int(qint64(pixels.height()) * strip / strips); };
    for (int strip = 1; strip < strips; ++strip) {
        try {
            helpers.emplace_back(convertRows, boundary(strip), boundary(strip + 1));
        } catch (const std::system_error &) {
            convertRows(boundary(strip), boundary(strip + 1));
        }
    }
    convertRows(0, boundary(1));
    for (std::thread &helper : helpers)
        helper.join();
    return result;
}

QImage reduceToDevice(const QImage &image, const QSize &deviceSize)
{
    if (image.isNull() || deviceSize.isEmpty() || deviceSize.width() >= image.width()
        || deviceSize.height() >= image.height())
        return image;
    return image.scaled(deviceSize, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
}

void drawImage(QPainter &painter, const QImage &prepared, const QRectF &target,
               const QRectF &printableRect, ColourMode mode, bool smoothPreview)
{
    if (prepared.isNull() || target.isEmpty())
        return;
    painter.save();
    painter.setClipRect(printableRect, Qt::IntersectClip);
    painter.setRenderHint(QPainter::SmoothPixmapTransform,
                          smoothPreview || mode != ColourMode::BlackAndWhite);
    painter.drawImage(target, prepared, QRectF(prepared.rect()));
    painter.restore();
}

} // namespace mervin::printing
