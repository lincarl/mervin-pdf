#pragma once

#include "print/PrintLayout.h"

#include <QElapsedTimer>
#include <QImage>
#include <QPageLayout>
#include <QTimer>
#include <QWidget>

namespace mervin {

class Document;
class RenderEngine;
namespace printing {
class PrintTiming;
}

// Shows one output sheet fitted to the widget. The caller keeps the engine and
// print document alive until this widget is destroyed. Rendering uses the
// engine's worker pool and ignores results from superseded requests.
class PrintPreviewWidget : public QWidget
{
    Q_OBJECT

public:
    PrintPreviewWidget(RenderEngine *engine, Document *document, int rotation,
                       QWidget *parent = nullptr, printing::PrintTiming *timing = nullptr);
    ~PrintPreviewWidget() override;

    void setPage(int zeroBasedPage, const QPageLayout &layout,
                 const printing::Settings &settings);
    void clear(const QString &message);
    // Requests a render that is waiting for the widget to settle without further delay.
    void renderNow();
    // The selected page's scale on paper, or zero when there is no valid placement.
    double scale() const;
    bool isReady() const { return !image_.isNull() && message_.isEmpty(); }
    // The text shown instead of a page, if any.
    QString message() const { return message_; }
    // How many times painting converted a render's colour mode, and how many times it
    // reduced a conversion to the device size, for tests.
    int conversions() const { return conversions_; }
    int reductions() const { return reductions_; }
    // The size and scale of the render the widget accepted and paints, for tests.
    QSize imageSize() const { return image_.size(); }
    double imageScale() const { return imageScale_; }

signals:
    void previewReady();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    QRectF sheetRect() const;
    void requestImage();
    const QImage &preparedImage(const QSize &deviceSize);

    printing::PrintTiming *timing_;
    qsizetype requestOrdinal_ = 0;
    qsizetype imageOrdinal_ = 0;
    RenderEngine *engine_;
    Document *document_;
    int rotation_;
    int pageRotation_ = 0;
    quint64 requester_;
    quint64 generation_ = 0;
    int page_ = -1;
    QSizeF pagePoints_;
    QPageLayout layout_;
    printing::Settings settings_;
    QImage image_;       // pixels of the page's full raster at imageScale_
    double imageScale_ = 0;
    QPoint imageOrigin_; // image_'s top-left pixel in that full raster
    QString message_;
    double requestedScale_ = 0;
    QRect requestedSource_;
    bool requestedMonochrome_ = false;
    QTimer renderTimer_;
    bool renderPending_ = false;
    QElapsedTimer lastChange_;
    // The prepare step's results for image_, kept between paints: the colour
    // conversion, then its reduction to the device size.
    QImage converted_;
    qint64 convertedKey_ = 0;
    printing::ColourMode convertedMode_ = printing::ColourMode::Colour;
    QImage prepared_;
    qint64 preparedKey_ = 0;
    QSize preparedSize_;
    int conversions_ = 0;
    int reductions_ = 0;
};

} // namespace mervin
