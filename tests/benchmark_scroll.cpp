#include "benchmark_scroll.h"
#include "ui/ViewerWidget.h"

#include <QElapsedTimer>
#include <QEvent>
#include <QEventLoop>
#include <QList>
#include <QPointer>
#include <QScrollBar>
#include <QTimer>
#include <algorithm>
#include <cstdlib>
#include <optional>
#include <stdexcept>

namespace {

constexpr qint64 kDurationNs = 960'000'000;

class ScrollRun : public QEventLoop
{
public:
    ScrollRun(mervin::ViewerWidget &viewer, int distance)
        : viewer_(&viewer), start_(viewer.verticalScrollBar()->value()),
          distance_(distance), lastPosition_(start_)
    {
    }

    QJsonObject measure()
    {
        viewer_->viewport()->installEventFilter(this);
        connect(viewer_, &QObject::destroyed, this, &QEventLoop::quit);
        QTimer::singleShot(60000, this, &QEventLoop::quit);
        QTimer tick;
        tick.setTimerType(Qt::PreciseTimer);
        connect(&tick, &QTimer::timeout, this, [&] {
            const qint64 elapsed = clock_.nsecsElapsed();
            if (elapsed >= kDurationNs) {
                tick.stop();
                finalInputNs_ = elapsed;
            }
            const int offset = int(distance_ * std::min(elapsed, kDurationNs) / kDurationNs);
            viewer_->verticalScrollBar()->setValue(start_ + offset);
        });
        clock_.start();
        tick.start(16);
        exec();
        if (!viewer_ || !viewer_->isVisible() || intervals_.isEmpty() || settledNs_ < 0
            || viewer_->verticalScrollBar()->value() != start_ + distance_)
            throw std::runtime_error("Scroll did not finish with a sharp destination view");

        std::sort(intervals_.begin(), intervals_.end());
        const int frames = int(intervals_.size());
        return {{"p95_frame_ms", intervals_[(frames * 95 - 1) / 100]},
                {"max_frame_ms", intervals_.last()}, {"settle_ms", settledNs_ / 1e6},
                {"frames", frames}, {"blank_frames", blankFrames_},
                {"distance_px", std::abs(distance_)}};
    }

private:
    bool eventFilter(QObject *, QEvent *event) override
    {
        if (event->type() == QEvent::Paint) {
            // A second paint can arrive before the first one's queued callback reads its counters.
            finishPaint();
            viewer_->resetPaintStats();
            pendingPosition_ = viewer_->verticalScrollBar()->value();
            QTimer::singleShot(0, this, &ScrollRun::finishPaint);
        }
        return false;
    }

    void finishPaint()
    {
        if (!pendingPosition_ || !viewer_)
            return;
        const qint64 now = clock_.nsecsElapsed();
        const int position = *pendingPosition_;
        pendingPosition_.reset();
        const auto stats = viewer_->paintStats();
        if (position != lastPosition_) {
            intervals_.append((now - lastPaintNs_) / 1e6);
            lastPosition_ = position;
            lastPaintNs_ = now;
            if (stats.blank > 0)
                ++blankFrames_;
        }
        if (finalInputNs_ >= 0 && position == start_ + distance_
            && stats.fresh > 0 && !stats.preview && !stats.blank && !stats.eased) {
            settledNs_ = now - finalInputNs_;
            quit();
        }
    }

    QPointer<mervin::ViewerWidget> viewer_;
    const int start_;
    const int distance_;
    int lastPosition_;
    std::optional<int> pendingPosition_;
    QElapsedTimer clock_;
    qint64 lastPaintNs_ = 0;
    qint64 finalInputNs_ = -1;
    qint64 settledNs_ = -1;
    QList<double> intervals_;
    int blankFrames_ = 0;
};

}

QJsonObject benchmarkScroll(mervin::ViewerWidget &viewer)
{
    if (!viewer.document() || !viewer.viewport()->isVisible() || viewer.viewport()->height() <= 0)
        throw std::runtime_error("Scroll needs a visible, loaded document");
    auto *bar = viewer.verticalScrollBar();
    if (bar->maximum() == bar->minimum())
        return {{"unsupported", "No vertical scroll range"}};
    const int limit = 3 * viewer.viewport()->height();
    const int distance = bar->value() == bar->maximum()
        ? -std::min(limit, bar->value() - bar->minimum())
        : std::min(limit, bar->maximum() - bar->value());
    return ScrollRun(viewer, distance).measure();
}
