#pragma once

#include <QObject>
#include <QPoint>
#include <QPointer>
#include <QRect>
#include <QVector>

class QWidget;

namespace mervin {

// Own floating tool-panel geometry without reparenting them. Visible panels stack in
// registration order near the viewport's top-right, right-aligned. nudge() moves the group and
// preserves that anchor on resize; all positions remain clamped to the viewport. Panels call relayout() after
// visibility/size changes; viewport resizes are watched here.
class PanelStack : public QObject
{
    Q_OBJECT

public:
    explicit PanelStack(QWidget *viewport, QObject *parent = nullptr);

    // Register a panel in stacking order (top first). The panel must be a child of
    // the viewport. Registering does not show it; visibility is the panel's own.
    void addPanel(QWidget *panel);

    // Reposition every visible panel from the current anchor. Safe to call often.
    void relayout();

    // Drag the whole stack by `delta` (viewport pixels) as `dragged` is dragged; pins the
    // user anchor. Dragging a panel that is aside puts it back in the stack where it is.
    void nudge(const QWidget *dragged, const QPoint &delta);

    // Show `panel` in the viewport's bottom-right corner instead of its place in the stack
    // while `cover` (viewport coordinates) lies under that place and clear of the corner,
    // and the corner is clear of the other panels. Otherwise, and for an empty `cover`, put
    // it back. The other panels keep their places either way.
    void keepClearOf(QWidget *panel, const QRectF &cover);
    // Whether keepClearOf() would show `panel` aside for `cover`.
    bool fitsAside(const QWidget *panel, const QRectF &cover) const;
    bool isAside(const QWidget *panel) const { return panel && aside_ == panel; }
    // Where the stack places `panel`, also while it is aside.
    QRect stackGeometry(const QWidget *panel) const;

signals:
    // A drag moved the stack, and with it the usual place of a panel that is aside.
    void stackDragged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void anchorTopRight(); // recompute the default top-right anchor
    QRect cornerGeometry(const QWidget *panel) const;
    bool overlapsOthers(const QRect &rect, const QWidget *panel) const;
    QVector<QPointer<QWidget>> panels_;
    QPointer<QWidget> viewport_;
    QPoint anchor_;          // top-right corner of the stack, in viewport coordinates
    bool userMoved_ = false; // once dragged, stop re-pinning to the top-right
    QPointer<QWidget> aside_;
    QRect asideHome_;
};

} // namespace mervin
