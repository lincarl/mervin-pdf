#pragma once

#include <QScrollArea>

namespace mervin {

// Holds a dialog's controls above its footer and scrolls them vertically when the
// window is shorter than they need, as on a small work area or with a large font.
// The content never scrolls sideways, so the minimum width covers the content and
// the vertical scroll bar. While the work area allows, the window grows when it
// opens and when the content itself needs more height, so the content scrolls
// only when it cannot fit or the user made the window smaller. A control that gains
// focus scrolls into view and stays there while the content's layout changes. While
// the content scrolls, the wheel scrolls past closed dropdowns and number fields in it
// without changing them.
class ContentScroll final : public QScrollArea
{
public:
    // Takes `content`, which needs a layout. `minimumLines` is the shortest view of the
    // content, in lines of text, that the user can make the window show.
    ContentScroll(QWidget *content, int minimumLines, QWidget *parent);
    ~ContentScroll() override;

    // The whole content, which QScrollArea's own hint limits to 24 lines of text.
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;
    // Grows the window toward its work area's height until the content needs no scrolling.
    void growWindowToFit();
    // Scrolls until all of `child`, a widget in the content, is in view where it fits.
    void reveal(const QWidget &child);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    // The content's minimum height at the width it has with or without the scroll bar.
    int contentMinimumHeight(bool besideScrollBar) const;
    int extraWidth() const;
    void revealFocus();
    void scheduleGrowth();

    const int minimumLines_;
    QMetaObject::Connection focusConnection_;
    int lastMinimumHeight_ = 0;
    int lastContentWidth_ = 0;
    bool growthPending_ = false;
};

} // namespace mervin
