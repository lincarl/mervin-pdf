#include "dialogs/ContentScroll.h"

#include <QAbstractSpinBox>
#include <QApplication>
#include <QComboBox>
#include <QEvent>
#include <QLayout>
#include <QScreen>
#include <QScrollBar>
#include <QShowEvent>
#include <QTimer>
#include <QVBoxLayout>

namespace mervin {

namespace {

// QScrollArea keeps wrapping content at its preferred height for the width, so a
// list would keep its preferred height and the content would scroll first. This
// holder asks for the content's minimum height, so the list gives up space before
// anything scrolls.
class Holder final : public QWidget
{
public:
    using QWidget::QWidget;

    int heightForWidth(int width) const override
    {
        return layout()->totalMinimumHeightForWidth(width);
    }
};

} // namespace

ContentScroll::ContentScroll(QWidget *content, int minimumLines, QWidget *parent)
    : QScrollArea(parent)
    , minimumLines_(minimumLines)
{
    setFrameShape(QFrame::NoFrame);
    setWidgetResizable(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFocusPolicy(Qt::NoFocus); // Tab goes straight to the content's controls
    auto *holder = new Holder(this);
    auto *layout = new QVBoxLayout(holder);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(content);
    setWidget(holder);
    // setWidget turns on autoFillBackground, which paints the palette's Window
    // colour over the dialog background (visible in light mode).
    holder->setAutoFillBackground(false);
    viewport()->setAutoFillBackground(false);
    // QScrollArea reveals a control only when Tab moves between its own children,
    // not when focus comes from the footer or from code.
    focusConnection_ = connect(qApp, &QApplication::focusChanged, this, [this] { revealFocus(); });
}

// QWidget's destructor deletes the content after this one has run, which moves focus.
// The connection would otherwise last until QObject's destructor and call into a
// partly destroyed object.
ContentScroll::~ContentScroll()
{
    disconnect(focusConnection_);
}

QSize ContentScroll::sizeHint() const
{
    const QSize content = widget()->sizeHint().expandedTo(widget()->minimumSizeHint());
    return content + QSize(extraWidth(), 2 * frameWidth());
}

QSize ContentScroll::minimumSizeHint() const
{
    const int height = qMin(contentMinimumHeight(true), fontMetrics().lineSpacing() * minimumLines_);
    return QSize(widget()->minimumSizeHint().width() + extraWidth(), height + 2 * frameWidth());
}

void ContentScroll::growWindowToFit()
{
    QWidget *window = this->window();
    if (!window->isVisible() || window->isMaximized() || window->isFullScreen()
        || window->isMinimized() || !window->screen())
        return;
    if (widget()->layout())
        widget()->layout()->activate();
    if (window->layout())
        window->layout()->activate();
    lastMinimumHeight_ = contentMinimumHeight(true);
    lastContentWidth_ = widget()->width();
    const int required = window->height() + contentMinimumHeight(false) - viewport()->height();
    const int frameHeight = window->frameGeometry().height() - window->height();
    const int availableHeight = window->screen()->availableGeometry().height() - frameHeight;
    const int preferredHeight = qMin(required, availableHeight);
    if (preferredHeight > window->height())
        window->resize(window->width(), preferredHeight);
}

bool ContentScroll::eventFilter(QObject *watched, QEvent *event)
{
    // The content's own layout has handled the request, so its sizes are current.
    // Only a change of the content grows the window. Text that wraps further because
    // the window became narrower, or because the scroll bar appeared, scrolls instead.
    if (watched == widget() && event->type() == QEvent::LayoutRequest) {
        updateGeometry();
        if (isVisible()) {
            const int minimum = contentMinimumHeight(true);
            if (minimum > lastMinimumHeight_ && widget()->width() == lastContentWidth_)
                scheduleGrowth();
            lastMinimumHeight_ = minimum;
            lastContentWidth_ = widget()->width();
        }
        revealFocus();
    }
    // While the content scrolls, the wheel scrolls it instead of changing a closed
    // dropdown or a number field under the pointer, as in Settings. An opened list
    // keeps its own scrolling.
    if (event->type() == QEvent::Wheel && verticalScrollBar()->maximum() > 0
        && (qobject_cast<QComboBox *>(watched) || qobject_cast<QAbstractSpinBox *>(watched))) {
        event->ignore();
        return true;
    }
    return QScrollArea::eventFilter(watched, event);
}

void ContentScroll::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
    revealFocus();
}

void ContentScroll::showEvent(QShowEvent *event)
{
    QScrollArea::showEvent(event);
    for (QComboBox *combo : widget()->findChildren<QComboBox *>())
        combo->installEventFilter(this);
    for (QAbstractSpinBox *spin : widget()->findChildren<QAbstractSpinBox *>())
        spin->installEventFilter(this);
    // Restoring a minimized window keeps the size the user chose.
    if (!event->spontaneous())
        scheduleGrowth();
}

// ensureWidgetVisible() shows only a line edit's cursor, which can leave its frame cut off.
void ContentScroll::reveal(const QWidget &child)
{
    const QRect bounds(child.mapTo(widget(), QPoint()), child.size());
    ensureVisible(bounds.center().x(), bounds.center().y(), bounds.width() / 2, bounds.height() / 2);
}

// A focused control stays in view as the content's layout or the view changes, as
// when the field to correct grows for its text.
void ContentScroll::revealFocus()
{
    if (QWidget *focus = window()->focusWidget(); focus && widget()->isAncestorOf(focus))
        reveal(*focus);
}

int ContentScroll::contentMinimumHeight(bool besideScrollBar) const
{
    const QLayout *layout = widget()->layout();
    if (!layout)
        return widget()->minimumSizeHint().height();
    const int bar = besideScrollBar ? verticalScrollBar()->sizeHint().width() : 0;
    const int width = qMax(contentsRect().width() - bar, widget()->minimumSizeHint().width());
    return layout->hasHeightForWidth() ? layout->totalMinimumHeightForWidth(width)
                                       : layout->totalMinimumSize().height();
}

int ContentScroll::extraWidth() const
{
    return verticalScrollBar()->sizeHint().width() + 2 * frameWidth();
}

// Measures after pending layout requests and show events have settled the geometry.
void ContentScroll::scheduleGrowth()
{
    if (growthPending_)
        return;
    growthPending_ = true;
    QTimer::singleShot(0, this, [this] {
        growthPending_ = false;
        growWindowToFit();
    });
}

} // namespace mervin
