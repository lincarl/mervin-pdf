#include "ui/PanelStack.h"

#include <QEvent>
#include <QWidget>

#include <algorithm>

namespace mervin {

namespace {
constexpr int kMargin = 12; // gap from the viewport edges
constexpr int kGap = 8;     // vertical gap between stacked panels
} // namespace

PanelStack::PanelStack(QWidget *viewport, QObject *parent)
    : QObject(parent), viewport_(viewport)
{
    if (viewport_)
        viewport_->installEventFilter(this); // re-anchor / clamp on viewport resize
}

void PanelStack::addPanel(QWidget *panel)
{
    if (panel && !panels_.contains(panel))
        panels_.append(panel);
}

void PanelStack::anchorTopRight()
{
    if (viewport_)
        anchor_ = QPoint(viewport_->width() - kMargin, kMargin);
}

void PanelStack::relayout()
{
    if (!viewport_)
        return;
    // Default placement re-pins to the top-right (so the stack tracks a resizing
    // window); a user drag switches to a fixed anchor that we only clamp.
    if (!userMoved_)
        anchorTopRight();

    // Total height of the visible stack, to clamp the whole group into view.
    int totalH = 0;
    int count = 0;
    for (const QPointer<QWidget> &p : panels_) {
        if (!p || !p->isVisible())
            continue;
        p->adjustSize();
        totalH += p->height();
        ++count;
    }
    if (count > 0)
        totalH += (count - 1) * kGap;

    const int vw = viewport_->width();
    const int vh = viewport_->height();
    int x = anchor_.x(); // the stack's right edge
    int y = anchor_.y();
    // Keep the stack on-screen: clamp the anchor so the group fits (or, if it's
    // taller/wider than the viewport, pin to the top-left margin).
    int maxW = 0;
    for (const QPointer<QWidget> &p : panels_)
        if (p && p->isVisible())
            maxW = std::max(maxW, p->width());
    x = std::clamp(x, kMargin + maxW, std::max(kMargin + maxW, vw - kMargin));
    y = std::clamp(y, kMargin, std::max(kMargin, vh - totalH - kMargin));
    anchor_ = QPoint(x, y);

    // Right-aligned, so a panel keeps its place when a wider one opens above it.
    int cy = y;
    for (const QPointer<QWidget> &p : panels_) {
        if (!p || !p->isVisible())
            continue;
        if (p == aside_)
            asideHome_ = QRect(QPoint(x - p->width(), cy), p->size());
        else
            p->move(x - p->width(), cy);
        p->raise();
        cy += p->height() + kGap;
    }
    if (aside_ && (aside_->isHidden() || overlapsOthers(cornerGeometry(aside_), aside_))) {
        QWidget *back = aside_;
        aside_ = nullptr;
        back->move(asideHome_.topLeft());
    } else if (aside_) {
        aside_->move(cornerGeometry(aside_).topLeft());
    }
}

QRect PanelStack::cornerGeometry(const QWidget *panel) const
{
    const QPoint at(std::max(kMargin, viewport_->width() - kMargin - panel->width()),
                    std::max(kMargin, viewport_->height() - kMargin - panel->height()));
    return QRect(at, panel->size());
}

bool PanelStack::overlapsOthers(const QRect &rect, const QWidget *panel) const
{
    return std::any_of(panels_.begin(), panels_.end(), [&](const QPointer<QWidget> &p) {
        return p && p != panel && p->isVisible() && p->geometry().intersects(rect);
    });
}

QRect PanelStack::stackGeometry(const QWidget *panel) const
{
    if (!panel)
        return {};
    return isAside(panel) ? asideHome_ : panel->geometry();
}

bool PanelStack::fitsAside(const QWidget *panel, const QRectF &cover) const
{
    if (!viewport_ || !panel || !panels_.contains(panel) || panel->isHidden() || cover.isEmpty())
        return false;
    const QRect corner = cornerGeometry(panel);
    return cover.intersects(QRectF(stackGeometry(panel))) && !cover.intersects(QRectF(corner))
           && !overlapsOthers(corner, panel);
}

void PanelStack::keepClearOf(QWidget *panel, const QRectF &cover)
{
    if (!viewport_ || !panel || !panels_.contains(panel))
        return;
    const QRect home = stackGeometry(panel);
    const bool aside = fitsAside(panel, cover);
    if (aside == isAside(panel))
        return;
    if (aside) {
        aside_ = panel;
        asideHome_ = home;
    } else {
        aside_ = nullptr;
    }
    relayout();
}

void PanelStack::nudge(const QWidget *dragged, const QPoint &delta)
{
    userMoved_ = true;
    if (isAside(dragged)) {
        anchor_ += aside_->pos() - asideHome_.topLeft();
        aside_ = nullptr;
    }
    anchor_ += delta;
    relayout();
    emit stackDragged();
}

bool PanelStack::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == viewport_ && event->type() == QEvent::Resize)
        relayout();
    // A widget the viewport gains later, such as a form field editor, starts above its
    // siblings and would cover the panels.
    if (watched == viewport_ && event->type() == QEvent::ChildAdded) {
        for (const QPointer<QWidget> &p : panels_)
            if (p && p->isVisible())
                p->raise();
    }
    return QObject::eventFilter(watched, event);
}

} // namespace mervin
