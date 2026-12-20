#include "dialogs/LayoutMinimum.h"

#include <QEvent>
#include <QLayout>
#include <QScreen>
#include <QWidget>

namespace mervin {

namespace {

// Room for a native frame that the window manager has not reported yet.
constexpr QSize kFrameAllowance(40, 60);

// Refits the window's minimum whenever its layout changes. The window's layout
// handles a layout request before event filters see it, so the sizes read here
// are current. Show covers changes made before the window first opens, when
// Qt activates the layout without a request, and Move a new frame or screen.
class MinimumFollower final : public QObject
{
public:
    MinimumFollower(QWidget &window, QSize floor)
        : QObject(&window), window_(window), floor_(floor)
    {
        window.installEventFilter(this);
        fit();
    }

    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::LayoutRequest || event->type() == QEvent::Show
            || event->type() == QEvent::Move)
            fit();
        return QObject::eventFilter(watched, event);
    }

private:
    void fit()
    {
        window_.ensurePolished(); // stylesheet padding and fonts count
        QSize minimum = floorOnScreen().expandedTo(window_.minimumSizeHint());
        if (const QLayout *layout = window_.layout()) {
            // Preferred height includes a scroll area's full viewport hint.
            // Its minimum permits scrolling while still covering wrapped labels.
            const QMargins margins = window_.contentsMargins();
            const int height = layout->minimumHeightForWidth(
                minimum.width() - margins.left() - margins.right());
            if (height >= 0)
                minimum.setHeight(qMax(minimum.height(), height + margins.top() + margins.bottom()));
        }
        // A larger minimum also enlarges a window that is now smaller.
        window_.setMinimumSize(minimum);
    }

    // The floor is a comfortable size, so it gives way on a work area too small for
    // it. The layout's own minimum still applies.
    QSize floorOnScreen() const
    {
        const QScreen *screen = window_.screen();
        if (!screen)
            return floor_;
        QSize frame = window_.frameGeometry().size() - window_.size();
        if (frame.isNull())
            frame = kFrameAllowance;
        return floor_.boundedTo(screen->availableGeometry().size() - frame);
    }

    QWidget &window_;
    const QSize floor_;
};

} // namespace

void followLayoutMinimum(QWidget &window, QSize floor)
{
    new MinimumFollower(window, floor); // owned by the window
}

} // namespace mervin
