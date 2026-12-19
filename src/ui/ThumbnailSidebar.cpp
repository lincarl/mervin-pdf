#include "ui/ThumbnailSidebar.h"

#include "render/Document.h"
#include "render/RenderEngine.h"

#include <QAbstractListModel>
#include <QEvent>
#include <QHash>
#include <QIcon>
#include <QListView>
#include <QScrollBar>
#include <QTimer>
#include <QVBoxLayout>

namespace mervin {

namespace {
constexpr int kThumbW = 140; // device pixels
constexpr int kRenderDelayMs = 20;
// While a job holds the document, rows in view are tried again this often.
constexpr int kBusyRetryMs = 100;
} // namespace

// Rows derive from the page count, so switching documents costs the same at any length.
class ThumbnailSidebar::Model : public QAbstractListModel
{
public:
    using QAbstractListModel::QAbstractListModel;

    int rowCount(const QModelIndex &parent = {}) const override { return parent.isValid() ? 0 : pages_; }

    QVariant data(const QModelIndex &index, int role) const override
    {
        if (!index.isValid() || index.row() >= pages_)
            return {};
        switch (role) {
        case Qt::DisplayRole:
            return QString::number(index.row() + 1);
        case Qt::DecorationRole:
            if (const auto it = icons_.constFind(index.row()); it != icons_.constEnd())
                return it.value();
            return {};
        case Qt::SizeHintRole:
            return QSize(kThumbW + 16, kThumbW * 4 / 3 + 24);
        case Qt::TextAlignmentRole:
            return int(Qt::AlignHCenter | Qt::AlignBottom);
        default:
            return {};
        }
    }

    void reset(int pages)
    {
        beginResetModel();
        pages_ = pages;
        icons_.clear();
        endResetModel();
    }

    bool hasIcon(int row) const { return icons_.contains(row); }

    void setIcon(int row, const QPixmap &icon)
    {
        icons_.insert(row, QIcon(icon));
        emit dataChanged(index(row), index(row), {Qt::DecorationRole});
    }

private:
    int pages_ = 0;
    QHash<int, QIcon> icons_;
};

ThumbnailSidebar::ThumbnailSidebar(RenderEngine *engine, QWidget *parent)
    : QWidget(parent)
    , engine_(engine)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    list_ = new QListView(this);
    model_ = new Model(list_);
    list_->setModel(model_);
    list_->setViewMode(QListView::IconMode);
    list_->setFlow(QListView::TopToBottom);
    list_->setWrapping(false);
    list_->setResizeMode(QListView::Adjust);
    list_->setMovement(QListView::Static);
    list_->setIconSize(QSize(kThumbW, kThumbW * 4 / 3));
    list_->setUniformItemSizes(true);
    list_->setSpacing(4);
    layout->addWidget(list_);

    renderTimer_ = new QTimer(this);
    renderTimer_->setSingleShot(true);
    renderTimer_->setInterval(kRenderDelayMs);
    connect(renderTimer_, &QTimer::timeout, this, &ThumbnailSidebar::renderVisible);

    connect(list_->verticalScrollBar(), &QScrollBar::valueChanged, this,
            [this] { renderTimer_->start(); });
    connect(list_, &QListView::clicked, this, [this](const QModelIndex &index) {
        if (syncingSelection_)
            return;
        emit pageSelected(index.row());
    });
}

void ThumbnailSidebar::setDocument(Document *doc)
{
    doc_ = doc;
    cache_.clear();
    failed_.clear();
    pendingPage_ = -1;
    model_->reset(doc_ ? doc_->pageCount() : 0);
    if (doc_)
        renderTimer_->start();
}

void ThumbnailSidebar::setCurrentPage(int page)
{
    if (page < 0 || page >= model_->rowCount())
        return;
    // Centering a row lays out every row after a new document, about a millisecond
    // for 10,000 pages, so a closed sidebar selects the page once it is shown.
    if (!isVisible()) {
        pendingPage_ = page;
        return;
    }
    pendingPage_ = -1;
    syncingSelection_ = true;
    const QModelIndex index = model_->index(page);
    list_->setCurrentIndex(index);
    list_->scrollTo(index, QAbstractItemView::PositionAtCenter);
    syncingSelection_ = false;
    renderTimer_->start();
}

void ThumbnailSidebar::setPaused(bool paused)
{
    if (paused == paused_)
        return;
    paused_ = paused;
    if (paused_)
        renderTimer_->stop();
    else
        renderTimer_->start(); // the rows scrolled into view meanwhile
}

void ThumbnailSidebar::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    if (pendingPage_ >= 0)
        setCurrentPage(pendingPage_);
    renderTimer_->start();
}

bool ThumbnailSidebar::event(QEvent *event)
{
    if (renderTimer_
        && (event->type() == QEvent::DevicePixelRatioChange
            || event->type() == QEvent::ScreenChangeInternal)) {
        failed_.clear();
        renderTimer_->start();
    }
    return QWidget::event(event);
}

void ThumbnailSidebar::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    renderTimer_->start(); // rows that came into view without a scroll
}

void ThumbnailSidebar::renderVisible()
{
    renderTimer_->setInterval(kRenderDelayMs);
    // Thumbnails render on the UI thread under the document lock, which would delay
    // the page itself, so a closed sidebar renders none.
    if (!doc_ || !engine_ || paused_ || !isVisible())
        return;
    const QRect vp = list_->viewport()->rect();
    const int rows = model_->rowCount();
    // Rows run top to bottom, so the first visible one can be found by bisection.
    int first = 0;
    for (int count = rows; count > 0;) {
        const int half = count / 2;
        if (list_->visualRect(model_->index(first + half)).bottom() < vp.top()) {
            first += half + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    for (int page = first; page < rows; ++page) {
        const QRect r = list_->visualRect(model_->index(page));
        if (r.top() > vp.bottom())
            break;
        if (model_->hasIcon(page) || failed_.contains(page) || !r.intersects(vp))
            continue;
        if (cache_.contains(page)) {
            model_->setIcon(page, cache_.get(page));
            continue;
        }
        const double wPts = doc_->pageSize(page).width();
        const double scale = wPts > 0 ? kThumbW / wPts : 0.2;
        bool busy = false;
        const QImage img = engine_->renderPageImage(doc_, page, scale, 0, &busy);
        if (busy) {
            renderTimer_->start(kBusyRetryMs);
            return;
        }
        if (img.isNull()) {
            failed_.insert(page);
        } else {
            const QPixmap pm = QPixmap::fromImage(img);
            cache_.put(page, pm);
            model_->setIcon(page, pm);
        }
    }
}

} // namespace mervin
