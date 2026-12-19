#pragma once

#include "render/ThumbnailCache.h"

#include <QSet>
#include <QWidget>

class QListView;
class QTimer;

namespace mervin {

class RenderEngine;
class Document;

// Collapsible page-thumbnails panel. Thumbnails are rendered lazily (only for
// rows scrolled into view) via the shared RenderEngine and cached, so even a
// thousand-page document opens instantly. Activating a thumbnail emits
// pageSelected; the window keeps the highlighted row in sync with the viewer.
class ThumbnailSidebar : public QWidget
{
    Q_OBJECT

public:
    explicit ThumbnailSidebar(RenderEngine *engine, QWidget *parent = nullptr);

    void setDocument(Document *doc); // rebuild for a new document (or clear)
    void setCurrentPage(int page);   // highlight without emitting
    // While its tab is busy, the panel keeps the thumbnails it has and renders no more,
    // as rendering reads the document.
    void setPaused(bool paused);

signals:
    void pageSelected(int page);

protected:
    void showEvent(QShowEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    bool event(QEvent *event) override;

private slots:
    void renderVisible(); // render thumbnails for currently-visible rows

private:
    RenderEngine *engine_ = nullptr;
    Document *doc_ = nullptr;
    QListView *list_ = nullptr;
    class Model;
    Model *model_ = nullptr;
    QTimer *renderTimer_ = nullptr;
    ThumbnailCache cache_;
    // Pages whose render failed, not tried again until the document or the display scale
    // changes.
    QSet<int> failed_;
    bool syncingSelection_ = false;
    bool paused_ = false;
    int pendingPage_ = -1; // selected while the sidebar was closed
};

} // namespace mervin
