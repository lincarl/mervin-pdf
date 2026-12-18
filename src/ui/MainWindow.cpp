#include "security/DocumentOutput.h"
#include <QTemporaryFile>
#include "ui/MainWindow.h"

#include "recent/PathKey.h"

#include "app/WindowManager.h"
#include "dialogs/CalibrationDialog.h"
#include "dialogs/ExportMeasureDialog.h"
#include "dialogs/ExtractDialog.h"
#include "dialogs/ManageLanguagesDialog.h"
#include "dialogs/MergeDialog.h"
#include "dialogs/OcrPopup.h"
#include "dialogs/PrintDialog.h"
#include "dialogs/SecurityDialog.h"
#include "dialogs/SettingsDialog.h"
#include "io/Background.h"
#include "ui/Icons.h"
#include "ui/MeasurePanel.h"
#include "ui/Theme.h"
#include "ui/ThemeTokens.h"
#include "ocr/TessdataManager.h"
#include "recent/RecentEntry.h"
#include "net/UrlOpen.h"
#include "net/UrlDownloadLocation.h"
#include "net/UrlDownload.h"
#include "render/ContentSearch.h"
#include "render/Document.h"
#include "render/FormModel.h"
#include "render/MeasureContent.h"
#include "render/MeasureMath.h"
#include "render/OcrService.h"
#include "render/RenderEngine.h"
#include "security/MeasureExport.h"
#include "update/Updater.h"
#include "security/PageOps.h"
#include "ui/AnnotPanel.h"
#include "ui/CommentsSidebar.h"
#include "ui/DetachableTabBar.h"
#include "ui/FileContextMenu.h"
#include "ui/FindCard.h"
#include "ui/OutlineSidebar.h"
#include "ui/OpenPdfDialog.h"
#include "ui/SidebarLayout.h"
#include "ui/RecentFilesPanel.h"
#include "ui/TabPage.h"
#include "ui/CloseFlow.h"
#include "ui/ThumbnailSidebar.h"

#include <QActionGroup>
#include <QApplication>
#include <QCloseEvent>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QDockWidget>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QTabBar>
#include <QMimeData>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QScopedValueRollback>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPrintDialog>
#include <QPrinter>
#include <QAbstractButton>
#include <QPointer>
#include <QPushButton>
#include <QProxyStyle>
#include <QProgressDialog>
#include <QStyleOptionToolButton>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QWindow>
#include <QSet>
#include <QToolButton>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyle>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QToolBar>
#include <QUrl>
#include <QVBoxLayout>
#include <QWidgetAction>

#include <limits>

#include <array>
#include <functional>
#include <unordered_map>
#include <vector>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

using mervin::ViewLayout;

using mervin::RecentFilesPanel;
using mervin::TabPage;
using mervin::ViewerWidget;

using mervin::Document;
using mervin::ExportMeasureDialog;
using mervin::Measurement;
using mervin::MeasureDoc;
using mervin::MeasureExport;
using mervin::MeasureModel;
using mervin::MeasureScale;
using mervin::RenderMeasurement;

namespace {
// Uses a wrapping label because QStatusBar's painted temporary messages cannot wrap.
void showStatusNotice(QStatusBar *bar, QLabel *normal, const QString &text, int timeout)
{
    if (auto *previous = bar->findChild<QLabel *>(QStringLiteral("statusNotice"),
                                                 Qt::FindDirectChildrenOnly)) {
        bar->removeWidget(previous);
        delete previous;
    }
    auto *notice = new QLabel(text, bar);
    notice->setObjectName(QStringLiteral("statusNotice"));
    notice->setWordWrap(true);
    notice->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    normal->hide();
    bar->addWidget(notice, 1);
    QTimer::singleShot(timeout, notice, [bar, normal, notice] {
        bar->removeWidget(notice);
        delete notice;
        normal->show();
    });
}

// Use a cosmetic pen for exactly one device pixel at fractional scaling. applyControlStyle
// supplies lineColor.
class ToolSeparator : public QWidget
{
public:
    explicit ToolSeparator(QWidget *parent = nullptr) : QWidget(parent)
    {
        setObjectName(QStringLiteral("toolSep"));
        // A few px wide so the centered cosmetic line is always well inside the
        // widget's clip rect. A 1px-wide widget put the line on the very edge,
        // where fractional scaling (125%) clipped it away for some dividers.
        setFixedSize(5, 20);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QColor c = property("lineColor").value<QColor>();
        if (!c.isValid())
            c = mervin::theme::chrome(palette()).hairline;
        QPainter p(this);
        p.setPen(QPen(c, 0)); // width 0 == cosmetic pen: always 1 device pixel
        const int x = width() / 2; // centered: clears the clip edges at any DPI
        p.drawLine(x, 0, x, height());
    }
};

// Draw the Lucide chevron in the split-button menu strip; QSS suppresses the native arrow and
// defines the matching strip width.
class SplitToolButton : public QToolButton
{
public:
    using QToolButton::QToolButton;

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QToolButton::paintEvent(event);
        if (menu() == nullptr)
            return;
        QStyleOptionToolButton option;
        initStyleOption(&option);
        const QRect arrow = style()->subControlRect(
            QStyle::CC_ToolButton, &option, QStyle::SC_ToolButtonMenu, this);
        const QColor ink = mervin::Theme::iconInk(palette());
        QPainter p(this);
        const int px = qMax(8, height() * 40 / 100);
        // At this button's own pixel ratio: the application's is the highest of all
        // screens, and a larger pixmap shrunk unsmoothed onto a lower-DPI screen
        // loses half its line.
        const QPixmap chevron = mervin::icons::glyphPixmap(
            mervin::icons::Glyph::ChevronDown, ink, px, 0, QColor(), devicePixelRatio());
        p.drawPixmap(arrow.center().x() - px / 2, arrow.center().y() - px / 2, chevron);
    }
};

// Native menus reserve check space in every item, so Qt can size each column.
// Dark menus use the matching item padding in Theme.cpp because Qt's stylesheet
// style computes those item sizes without asking its proxy base style.
class MenuCheckStyle final : public QProxyStyle
{
public:
    explicit MenuCheckStyle(int reserve) : reserve_(reserve) {}

    QSize sizeFromContents(ContentsType type, const QStyleOption *option, const QSize &contents,
                           const QWidget *widget) const override
    {
        QSize size = QProxyStyle::sizeFromContents(type, option, contents, widget);
        if (type == CT_MenuItem && !mervin::theme::isDark(QApplication::palette()))
            size.rwidth() += reserve_;
        return size;
    }

private:
    int reserve_;
};

// Paint accent checks opposite the icons for actions tagged "rightCheck". Qt
// shares one column between icons and checks, so icon-bearing toggles need their
// own mark and reserved space. Resolve the accent on every popup.
class RightCheckMenu : public QMenu
{
public:
    explicit RightCheckMenu(QWidget *parent = nullptr)
        : QMenu(parent)
    {
        setProperty("separateChecks", true);
        auto *menuStyle = new MenuCheckStyle(kCheckColumn);
        menuStyle->setParent(this);
        setStyle(menuStyle);
    }

protected:
    void showEvent(QShowEvent *event) override
    {
        // Resolve against the APPLICATION palette, not the menu's own: a popup
        // receives no PaletteChange while unshown (and the Win11 style polishes
        // popups with its own palette), so palette() goes stale across theme
        // switches. qApp's palette is what Theme::applyApp() keeps current.
        const QPalette appPal = QApplication::palette();
        checkColor_ = mervin::Theme::accentColor(mervin::Settings::load().accentColor,
                                                 appPal);
        QMenu::showEvent(event);
    }

    void paintEvent(QPaintEvent *event) override
    {
        QMenu::paintEvent(event);
        const QColor color = checkColor_.isValid()
                                 ? checkColor_
                                 : palette().color(QPalette::Accent);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        constexpr int sz = kCheckSize;
        p.setPen(QPen(color, sz / 7.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        for (QAction *a : actions()) {
            if (!a->isChecked() || !a->property("rightCheck").toBool())
                continue;
            const QRect r = actionGeometry(a);
            if (!r.isValid())
                continue;
            // The trailing edge is opposite the icon in either reading direction.
            const double x = isRightToLeft() ? r.left() + kCheckInset
                                             : r.right() - kCheckInset - sz;
            const QPointF org(x, r.top() + (r.height() - sz) / 2.0);
            const double s = sz / 16.0;
            QPainterPath check(org + QPointF(3.2 * s, 8.6 * s));
            check.lineTo(org + QPointF(6.6 * s, 12.0 * s));
            check.lineTo(org + QPointF(12.8 * s, 4.8 * s));
            p.drawPath(check);
        }
    }

private:
    static constexpr int kCheckSize = 15;  // matches the QSS QMenu::indicator size
    static constexpr int kCheckInset = 10; // the row's edge padding, from the QSS
    // Item space for the check and its gap, also reserved by Theme.cpp.
    static constexpr int kCheckColumn = kCheckSize + 8;

    QColor checkColor_; // refreshed in showEvent; falls back to QPalette::Accent
};

// Hide menu shortcut hints while retaining QAction bindings and window registration. Shortcuts
// remain listed on the Keyboard shortcuts page in Settings. Qt applies this flag only to context-menu
// chains; these popups do not originate from a QMenuBar.
void hideShortcutHints(QMenu *menu)
{
    for (QAction *a : menu->actions()) {
        if (QMenu *sub = a->menu())
            hideShortcutHints(sub);
        a->setShortcutVisibleInContextMenu(false);
    }
}
} // namespace

MainWindow::MainWindow(mervin::RenderEngine *engine, mervin::WindowManager *wm, QWidget *parent)
    : QMainWindow(parent)
    , engine_(engine)
    , wm_(wm)
{
    settings_ = mervin::Settings::load();

    // The QTabWidget hosts the live TabPage content; its own tab bar is hidden
    // (docTabBar_ below is the visible bar and the actual drag-detach/merge
    // surface - see further down). The drag-out-to-detach / drop-to-merge
    // gestures (M9) are wired on docTabBar_, not here.
    auto *tabWidget = new mervin::DetachableTabWidget;
    tabs_ = tabWidget;
    tabs_->setTabsClosable(true);
    tabs_->setMovable(true);
    tabs_->setDocumentMode(true);
    connect(tabs_, &QTabWidget::tabCloseRequested, this, &MainWindow::closeTab);
    connect(tabs_, &QTabWidget::currentChanged, this, &MainWindow::onCurrentTabChanged);

    // Start page (recent files) shown when the window holds no document.
    recentPanel_ = new RecentFilesPanel;
    recentPanel_->setVisibleCount(settings_.recentVisibleCount);
    recentPanel_->setDefaultScope(
        mervin::RecentSearchField::scopeFromSetting(settings_.recentSearchScope));
    connect(recentPanel_, &RecentFilesPanel::openRequested, this,
            [this](const QString &path) { openFile(path); });
    connect(recentPanel_, &RecentFilesPanel::openInNewWindowRequested, this,
            [this](const QString &path) {
                if (wm_)
                    wm_->openPaths({path}, QStringLiteral("new-window"));
            });
    connect(recentPanel_, &RecentFilesPanel::removeRequested, this, [this](const QString &path) {
        if (wm_)
            wm_->removeRecent(path);
    });
    connect(recentPanel_, &RecentFilesPanel::clearMissingRequested,
            this, [this](const QStringList &paths) {
                if (wm_)
                    wm_->clearMissingRecent(paths);
            });
    connect(recentPanel_, &RecentFilesPanel::favoriteToggled,
            this, [this](const QString &path, bool isFav) {
                if (wm_)
                    wm_->setFavorite(path, isFav);
            });
    if (wm_) {
        connect(wm_, &mervin::WindowManager::recentListChanged, this,
                [this](const QList<mervin::RecentEntry> &entries) {
                    recentPanel_->setEntries(entries);
                });
        recentPanel_->setFileProbe(wm_->fileProbe());
        recentPanel_->setEntries(wm_->recentEntries()); // seed from the cached snapshot
    }

    // On-demand content search over the recent history (M7). The panel is a pure
    // view; this window owns the MuPDF-backed search and routes hits back to it.
    contentSearch_ = new mervin::ContentSearch(this);
    connect(recentPanel_, &RecentFilesPanel::contentSearchRequested, this,
            [this](const QString &query, const QStringList &paths) {
                contentSearch_->start(paths, query);
            });
    connect(recentPanel_, &RecentFilesPanel::contentSearchCanceled,
            contentSearch_, &mervin::ContentSearch::cancel);
    connect(contentSearch_, &mervin::ContentSearch::hit,
            recentPanel_, &RecentFilesPanel::addContentHit);
    connect(contentSearch_, &mervin::ContentSearch::progress,
            recentPanel_, &RecentFilesPanel::setContentProgress);
    connect(contentSearch_, &mervin::ContentSearch::finished, this,
            [this](bool canceled, int matched) { recentPanel_->endContentSearch(canceled, matched); });

    stack_ = new QStackedWidget(this);
    stack_->addWidget(recentPanel_); // index 0
    stack_->addWidget(tabs_);        // index 1

    // The recent listing's one-line summary ("Your last N opened documents")
    // lives in the status bar - the same place that shows the open file's path.
    // Only reflect it there while the Recent view is the active page.
    connect(recentPanel_, &mervin::RecentFilesPanel::statusSummaryChanged, this,
            [this](const QString &text) {
                if (statusInfo_ && recentActive_)
                    statusInfo_->setText(text);
            });

    // Permanent document tab row.
    // This row stays visible at all times (Recent view or document view).
    // The QTabWidget's own built-in tab bar is hidden so it does not double up.
    tabRow_ = new QWidget(this);
    tabRow_->setObjectName(QStringLiteral("tabRowWidget"));
    tabRow_->setMinimumHeight(46);
    tabRow_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    auto *tabRowLayout = new QHBoxLayout(tabRow_);
    tabRowLayout->setSizeConstraint(QLayout::SetMinimumSize);
    tabRowLayout->setContentsMargins(8, 6, 8, 6);
    tabRowLayout->setSpacing(0);

    // The visible bar IS a DetachableTabBar (M9): dragging a tab out of it
    // detaches to a new window, and dropping it on another window's bar merges
    // it there - i.e. tabs can be dragged between windows. The QTabWidget's own
    // (hidden) bar is just the content host; this is the surface the user drags.
    docTabBar_ = new mervin::DetachableTabBar(tabRow_);
    docTabBar_->setObjectName(QStringLiteral("docTabBar"));
    docTabBar_->setTabsClosable(true);
    docTabBar_->setMovable(true);
    docTabBar_->setExpanding(false);
    docTabBar_->setDocumentMode(true);
    docTabBar_->setDrawBase(false);
    connect(docTabBar_, &mervin::DetachableTabBar::detachRequested, this,
            &MainWindow::onTabDetachRequested);
    connect(docTabBar_, &mervin::DetachableTabBar::mergeRequested, this,
            &MainWindow::onTabMergeRequested);
    docTabBar_->installEventFilter(this); // middle-click to close
    // Built-in in-bar reordering moves only the visible bar; mirror it onto the
    // real tab widget so their indices stay aligned (tabs_ is the source of
    // truth).
    connect(docTabBar_, &QTabBar::tabMoved, this, [this](int from, int to) {
        if (from < 0 || to < 0 || from == to)
            return;
        {
            QSignalBlocker bd(docTabBar_);
            QSignalBlocker bt(tabs_);
            // Keep the internal tab-bar signal active: QTabWidget needs it to reorder its pages.
            // Block only the mirrored visible bar to avoid duplicate moves.
            tabs_->tabBar()->moveTab(from, to);
            tabs_->setCurrentIndex(docTabBar_->currentIndex());
        }
        // QTabBar emits currentChanged AND tabMoved during an interactive move;
        // if currentChanged ran first it wired the toolbar to a stale index
        // (tabs_ was not yet reordered). Reconcile from the now-correct state so
        // the current viewer / sidebars match the tab actually shown.
        updateForCurrentTab();
        scheduleCurrentResume();
        if (wm_)
            wm_->updateSession();
    });
    connect(docTabBar_, &QTabBar::currentChanged, this, [this](int idx) {
        if (idx < 0) return;
        recentActive_ = false;
        QSignalBlocker b(tabs_);
        tabs_->setCurrentIndex(idx);
        updateForCurrentTab();
        // The host's currentChanged signal is blocked, so resume from the visible bar.
        scheduleCurrentResume();
    });
    // tabBarClicked fires even when the already-selected tab is clicked, which
    // handles the case where the user switches to Recent and then clicks the same
    // tab that was active before - currentChanged won't fire in that case.
    connect(docTabBar_, &QTabBar::tabBarClicked, this, [this](int idx) {
        if (idx < 0) return;
        if (!recentActive_) {
            scheduleCurrentResume();
            return;
        }
        recentActive_ = false;
        QSignalBlocker b(tabs_);
        tabs_->setCurrentIndex(idx);
        scheduleCurrentResume();
        updateForCurrentTab();
    });
    connect(docTabBar_, &QTabBar::tabCloseRequested, this, &MainWindow::closeTab);
    docTabBar_->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(docTabBar_, &QTabBar::customContextMenuRequested, this, [this](const QPoint &pos) {
        const int idx = docTabBar_->tabAt(pos);
        if (idx < 0) return;
        auto *t = qobject_cast<TabPage *>(tabs_->widget(idx));
        if (!t) return;
        const QString dupPath = t->path();
        const QString dupPassword = t->password(); // the copy opens without asking
        const mervin::ViewState dupState = t->capturedViewState();
        const QColor ink = mervin::Theme::iconInk(palette());
        // The menu runs its own event loop, in which tabs can arrive or go, so a
        // command finds the clicked tab again rather than trusting idx.
        const QPointer<TabPage> clicked(t);
        mervin::showFileContextMenu(
            this, t->path(), docTabBar_->mapToGlobal(pos),
            {{tr("Duplicate to new window"),
              [this, dupPath, dupPassword, dupState] {
                  if (wm_)
                      wm_->duplicateToNewWindow(dupPath, dupPassword, dupState,
                                                this->pos() + QPoint(40, 40));
              },
              // A duplicate opens the file, which a busy tab's operation may replace.
              !t->isBusy(),
              mervin::icons::glyph(mervin::icons::Glyph::ShowAllWindows, ink)},
             {tr("Move to new window"),
              [this, clicked] {
                  if (const int i = clicked ? tabs_->indexOf(clicked) : -1; i >= 0)
                      onTabDetachRequested(i, this->pos() + QPoint(40, 40));
              },
              tabs_->count() > 1,
              mervin::icons::glyph(mervin::icons::Glyph::OpenInNewWindow, ink)},
             {tr("Close all tabs"),
              [this] { closeAllTabs(); },
              tabs_->count() > 0,
              mervin::icons::glyph(mervin::icons::Glyph::Close, ink)}});
    });
    tabRowLayout->addWidget(docTabBar_, 1);

    // Hide the QTabWidget's internal tab bar; docTabBar_ is the visible one.
    tabs_->tabBar()->hide();
    tabs_->tabBar()->setMaximumHeight(0);

    auto *centralContainer = new QWidget(this);
    auto *centralLayout = new QVBoxLayout(centralContainer);
    centralLayout->setContentsMargins(0, 0, 0, 0);
    centralLayout->setSpacing(0);
    centralLayout->addWidget(tabRow_);   // tab row is always visible
    centralLayout->addWidget(stack_, 1);
    setCentralWidget(centralContainer);

    createSidebars(); // before createMenus so their toggle actions exist
    createActions();
    createToolBar();
    createMenus();
    applyControlStyle();

    updateToolBarLayout();

    statusInfo_ = new QLabel(this);
    statusBar()->addWidget(statusInfo_);

    setAcceptDrops(true); // drag-and-drop to open (M11)

    if (wm_) {
        connect(wm_, &mervin::WindowManager::colorSchemeChanged, this,
                [this](const QString &scheme) {
                    settings_.colorScheme = scheme;
                    // Defer icon and document-theme refresh until the application palette and stylesheet settle.
                    QTimer::singleShot(0, this, [this] {
                        applyControlStyle();
                        applyDocumentThemeToViewers();
                    });
                });
        connect(wm_, &mervin::WindowManager::documentThemeChanged, this,
                [this](const QString &theme) {
                    settings_.documentTheme = theme;
                    syncComfortButton(); // moon <-> sun on the toolbar toggle
                    applyDocumentThemeToViewers();
                });
        connect(wm_, &mervin::WindowManager::memorySettingsChanged, this,
                &MainWindow::applyMemorySettings);
        // Another window changed automatic updates. Keep this copy current
        // so a later save does not undo the change.
        connect(wm_, &mervin::WindowManager::autoUpdateChanged, this,
                [this](bool on) { settings_.autoUpdate = on; });
        connect(wm_, &mervin::WindowManager::recentVisibleCountChanged, this, [this](int count) {
            settings_.recentVisibleCount = count;
            recentPanel_->setVisibleCount(count);
        });
        connect(wm_, &mervin::WindowManager::recentSearchScopeChanged, this,
                [this](const QString &scope) {
                    settings_.recentSearchScope = scope;
                    recentPanel_->setDefaultScope(
                        mervin::RecentSearchField::scopeFromSetting(scope));
                });
        connect(wm_, &mervin::WindowManager::annotationDefaultsChanged, this,
                [this](const QString &color, const QString &author) {
                    settings_.annotationColor = color;
                    settings_.annotationAuthor = author;
                    applyAnnotationDefaultsToTabs();
                });
    }

    //: Window title while no document is open. The product name.
    setWindowTitle(tr("Mervin PDF"));
    if (!settings_.windowGeometry.isEmpty())
        restoreGeometry(settings_.windowGeometry);
    else {
        // Leave room for the taskbar and native frame on a smaller first-run desktop.
        const QSize available = screen()->availableGeometry().size() * 0.9;
        resize(QSize(1100, 820).boundedTo(available));
    }
    if (!settings_.windowState.isEmpty()) {
        restoreState(settings_.windowState);
        // Earlier versions let the toolbar be hidden, and their saved state keeps it so.
        mainToolBar_->show();
    }
    mervin::dockSidebarsOnLeft(*this, {thumbnailDock_, outlineDock_, commentsDock_});
    updateForCurrentTab();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (!closeConfirmed_ && wm_ && wm_->canCloseToTray(this)) {
        event->ignore();
        hideToTray();
        return;
    }
    if (!closeConfirmed_) {
        event->ignore();
        mervin::CloseFlow::request(this, mervin::CloseFlow::Intent::Window);
        return;
    }
    saveAllViewStates(); // resume works after a clean window close, not just per-tab

    // A closing window takes its tabs with it as plain child widgets, never
    // through closeTab(), so record them for Ctrl+Shift+T here: pressing it in a
    // surviving window brings them back one at a time. When this is the last
    // window the process exits and the history goes with it, which is correct -
    // restoring THAT is what the session file is for.
    rememberOpenTabs();

    // Don't persist the temporary fullscreen geometry.
    if (!isFullScreen()) {
        mervin::dockSidebarsOnLeft(*this, {thumbnailDock_, outlineDock_, commentsDock_});
        settings_.windowGeometry = saveGeometry();
        settings_.windowState = saveState();
    }
    settings_.save();
    QMainWindow::closeEvent(event);
}

MainWindow::~MainWindow()
{
    // QObject deletes children after our members. Disconnect callbacks that use those members.
    const auto pages = tabConnections_.keys();
    for (TabPage *tab : pages)
        unwireTabLifecycle(tab);
}
// The engine is owned by WindowManager (process-level) and outlives every
// window. Tabs are destroyed here as ordinary child widgets, and their Documents
// close on background threads (see TabPage).

mervin::TabPage *MainWindow::currentTab() const
{
    return tabs_ ? qobject_cast<TabPage *>(tabs_->currentWidget()) : nullptr;
}

ViewerWidget *MainWindow::currentViewer() const
{
    // A busy tab's document is not usable until its operation ends.
    TabPage *t = currentTab();
    return t && t->isUsable() ? t->viewer() : nullptr;
}

int MainWindow::indexOfPath(const QString &canonicalPath, const TabPage *except, bool verifySource) const
{
    const QString key = mervin::normalizePathKey(canonicalPath);
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *t = qobject_cast<TabPage *>(tabs_->widget(i)))
            if (t != except && mervin::normalizePathKey(t->canonicalPath()) == key
                && (!verifySource || t->canReuseForOpen(except)))
                return i;
    return -1;
}

bool MainWindow::focusTabIfOpen(const QString &canonicalPath, bool verifySource, const TabPage *fresh)
{
    const int idx = indexOfPath(canonicalPath, fresh, verifySource);
    if (idx < 0)
        return false;
    recentActive_ = false;       // showing a document leaves the Recent view
    tabs_->setCurrentIndex(idx); // switch content (no signal if idx is unchanged)
    syncDocTabBar();             // keep the visible tab bar's selection in sync
    updateForCurrentTab();       // refresh even when the index did not change
    scheduleCurrentResume();
    return true;
}

int MainWindow::tabCount() const
{
    return tabs_ ? tabs_->count() : 0;
}

QString MainWindow::currentTabPath() const
{
    TabPage *t = currentTab();
    return t ? t->canonicalPath() : QString();
}

QStringList MainWindow::tabPaths() const
{
    QStringList paths;
    if (!tabs_)
        return paths;
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *t = qobject_cast<TabPage *>(tabs_->widget(i)))
            paths << t->canonicalPath();
    return paths;
}

void MainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    const QMimeData *mime = event->mimeData();
    if (!mime->hasUrls())
        return;
    for (const QUrl &url : mime->urls()) {
        if (url.isLocalFile() && url.toLocalFile().endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive)) {
            event->acceptProposedAction();
            return;
        }
    }
}

void MainWindow::dropEvent(QDropEvent *event)
{
    const QMimeData *mime = event->mimeData();
    if (!mime->hasUrls())
        return;
    bool opened = false;
    for (const QUrl &url : mime->urls()) {
        if (!url.isLocalFile())
            continue;
        const QString path = url.toLocalFile();
        if (path.endsWith(QStringLiteral(".pdf"), Qt::CaseInsensitive)) {
            openFile(path);
            opened = true;
        }
    }
    if (opened)
        event->acceptProposedAction();
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::ActivationChange && isActiveWindow() && wm_)
        wm_->notifyActivated(this);
    if (event->type() == QEvent::PaletteChange) {
        applyControlStyle();
        // A "follow-ui" document theme tracks the UI theme; the palette has now
        // settled, so this is where the page tint follows a light/dark switch.
        applyDocumentThemeToViewers();
    }
    QMainWindow::changeEvent(event);
    if (event->type() == QEvent::FontChange || event->type() == QEvent::StyleChange
        || event->type() == QEvent::LayoutDirectionChange)
        QTimer::singleShot(0, this, &MainWindow::updateToolBarLayout);
    if (event->type() == QEvent::WindowStateChange) {
        if (wm_)
            wm_->checkDocumentActivity();
        if (!isMinimized())
            scheduleCurrentResume();
    }
}

void MainWindow::createActions()
{
    // The text has no '&' mnemonic. The action sits only on the Open tool button, which
    // shows no mnemonic, and a CJK translation's "(&O)" suffix would appear there as text.
    //: Toolbar button (verb): open a PDF file in a new tab.
    openAction_ = new QAction(tr("Open"), this);
    openAction_->setShortcut(QKeySequence::Open); // Ctrl+O
    connect(openAction_, &QAction::triggered, this, &MainWindow::onOpen);

    // Dropdown variant on the split Open button: pick a file, open in a new window.
    openInNewWindowAction_ = new QAction(tr("Open in New Window"), this);
    connect(openInNewWindowAction_, &QAction::triggered, this, &MainWindow::onOpenInNewWindow);

    // Dropdown items on the split Save button (created in createToolBar).
    saveEditsAction_ = new QAction(tr("Save edits"), this);
    saveEditsAction_->setShortcut(QKeySequence::Save); // Ctrl+S
    saveEditsAction_->setToolTip(
        tr("Save measurements, annotations and filled form fields into this file"));
    connect(saveEditsAction_, &QAction::triggered, this, &MainWindow::saveMeasurements);
    // The action lives only in the Save button's popup menu; register it on the
    // window too so Ctrl+S fires even while that menu is closed.
    addAction(saveEditsAction_);

    saveAsCopyAction_ = new QAction(tr("Save as copy…"), this);
    saveAsCopyAction_->setToolTip(tr("Save the document with its edits to a new file"));
    connect(saveAsCopyAction_, &QAction::triggered, this, &MainWindow::saveAsCopy);

    exportMeasurementsAction_ = new QAction(tr("Export with measurements…"), this);
    exportMeasurementsAction_->setToolTip(
        tr("Export a copy with the measurements burned in as non-editable marks"));
    connect(exportMeasurementsAction_, &QAction::triggered, this, &MainWindow::exportMeasuredCopy);

    newWindowAction_ = new QAction(tr("New &Window"), this);
    newWindowAction_->setShortcut(QKeySequence::New); // Ctrl+N
    connect(newWindowAction_, &QAction::triggered, this, [this] {
        if (wm_)
            wm_->newWindow();
    });

    newTabAction_ = new QAction(tr("&New Tab"), this);
    newTabAction_->setShortcut(QKeySequence::AddTab); // Ctrl+T
    connect(newTabAction_, &QAction::triggered, this, &MainWindow::onOpen);

    closeTabAction_ = new QAction(tr("&Close Tab"), this);
    // Bind Ctrl+W explicitly (QKeySequence::Close is Ctrl+F4 on Windows); keep
    // Ctrl+F4 too. The spec lists Ctrl+W for close.
    closeTabAction_->setShortcuts({QKeySequence(Qt::CTRL | Qt::Key_W),
                                   QKeySequence(Qt::CTRL | Qt::Key_F4)});
    connect(closeTabAction_, &QAction::triggered, this, [this] {
        if (tabs_->currentIndex() >= 0)
            closeTab(tabs_->currentIndex());
    });

    // Ctrl+Shift+T restores the newest closed document from the process-wide history.
    reopenTabAction_ = new QAction(tr("Reopen Closed &Tab"), this);
    reopenTabAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_T));
    connect(reopenTabAction_, &QAction::triggered, this, &MainWindow::reopenClosedTab);
    addAction(reopenTabAction_);

    nextTabAction_ = new QAction(tr("Next Tab"), this);
    nextTabAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Tab));
    connect(nextTabAction_, &QAction::triggered, this, [this] {
        const int n = tabs_->count();
        if (n > 1)
            tabs_->setCurrentIndex((tabs_->currentIndex() + 1) % n);
    });

    prevTabAction_ = new QAction(tr("Previous Tab"), this);
    prevTabAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Tab));
    connect(prevTabAction_, &QAction::triggered, this, [this] {
        const int n = tabs_->count();
        if (n > 1)
            tabs_->setCurrentIndex((tabs_->currentIndex() - 1 + n) % n);
    });
    // No longer in a menu, so register on the window to keep the shortcuts live.
    addAction(nextTabAction_);
    addAction(prevTabAction_);

    //: Toolbar button: go to the previous page.
    prevPageAction_ = new QAction(tr("Previous"), this);
    prevPageAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Up));
    connect(prevPageAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->prevPage();
    });

    //: Toolbar button: go to the next page.
    nextPageAction_ = new QAction(tr("Next"), this);
    nextPageAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Down));
    connect(nextPageAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->nextPage();
    });

    //: Verb: search the document's text.
    findAction_ = new QAction(tr("&Find"), this);
    findAction_->setShortcut(QKeySequence::Find); // Ctrl+F
    connect(findAction_, &QAction::triggered, this, [this] {
        // Recent focuses its search field. A document opens its find card, seeded
        // from the current selection.
        if (recentActive_) {
            recentPanel_->focusSearch();
            return;
        }
        TabPage *t = currentTab();
        if (!t || !t->isUsable())
            return;
        t->findCard()->open();
        const quint64 revision = t->findCard()->inputRevision();
        const QPointer<TabPage> tab(t);
        const QPointer<MainWindow> window(this);
        t->viewer()->requestFindPreset([window, tab, revision](QString preset) {
            if (window && tab && tab == window->currentTab() && tab->isUsable() && tab->findCard()->isOpen()
                && tab->findCard()->inputRevision() == revision && !preset.isEmpty())
                tab->findCard()->open(preset);
        });
    });

    // F3 and Shift+F3 step through the matches. With the card closed they open it
    // first, which searches its kept query again.
    findNextAction_ = new QAction(tr("Find &Next"), this);
    findNextAction_->setShortcut(QKeySequence::FindNext); // F3
    connect(findNextAction_, &QAction::triggered, this, [this] {
        TabPage *t = currentTab();
        if (recentActive_ || !t || !t->isUsable())
            return;
        if (t->findCard()->isOpen())
            t->findCard()->next();
        else
            t->findCard()->open();
    });

    findPrevAction_ = new QAction(tr("Find &Previous"), this);
    findPrevAction_->setShortcut(QKeySequence::FindPrevious); // Shift+F3
    connect(findPrevAction_, &QAction::triggered, this, [this] {
        TabPage *t = currentTab();
        if (recentActive_ || !t || !t->isUsable())
            return;
        if (t->findCard()->isOpen())
            t->findCard()->prev();
        else
            t->findCard()->open();
    });

    // The toolbar's search button opens and closes the current tab's find card.
    // wireCurrentViewer keeps its checked state in step with the card.
    //: Toolbar button (verb): open the find field over the document.
    findCardAction_ = new QAction(tr("Find"), this);
    findCardAction_->setCheckable(true);
    //: Tooltip of the toolbar's find button. %1 is its keyboard shortcut, such as Ctrl+F.
    findCardAction_->setToolTip(tr("Find (%1)").arg(
        findAction_->shortcut().toString(QKeySequence::NativeText)));
    connect(findCardAction_, &QAction::triggered, this, [this](bool open) {
        TabPage *t = currentTab();
        if (!t || !t->isUsable())
            return;
        if (open)
            t->findCard()->open();
        else
            t->findCard()->dismiss();
    });

    //: Verb: copy the selected text.
    copyAction_ = new QAction(tr("&Copy"), this);
    copyAction_->setShortcut(QKeySequence::Copy); // Ctrl+C
    connect(copyAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->copySelection();
    });

    selectAllAction_ = new QAction(tr("Select &All"), this);
    selectAllAction_->setShortcut(QKeySequence::SelectAll); // Ctrl+A
    connect(selectAllAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->selectAll();
    });

    //: OCR is optical character recognition: turning an image of text into text.
    //: This tool recognises the text in a region the user selects.
    ocrAction_ = new QAction(tr("&OCR Selection"), this);
    ocrAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_O));
    ocrAction_->setToolTip(tr("OCR Selection: drag a region to recognise its text"));
    ocrAction_->setCheckable(true);
    connect(ocrAction_, &QAction::triggered, this, [this](bool on) {
        if (auto *v = currentViewer(); v && !recentActive_)
            v->setOcrMode(on); // next drag rubber-bands a region to OCR
        else
            syncOcrAction();
    });

    //: Turns the measuring tool on or off, for distances, paths, areas and angles on the
    //: page. Measure is the verb, so use the verb or the word for measuring, not a noun
    //: for a step, a unit or a size.
    measureAction_ = new QAction(tr("&Measure"), this);
    // The toolbar button needs its own tooltip. The default one is the menu text with
    // only the '&' removed, so a CJK mnemonic suffix such as "(M)" would show.
    //: Tooltip of the toolbar's measuring tool button. Use the verb or the word for
    //: measuring, in the form that reads naturally in a tooltip.
    measureAction_->setToolTip(tr("Measure"));
    measureAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_M));
    measureAction_->setCheckable(true);
    connect(measureAction_, &QAction::toggled, this, &MainWindow::toggleMeasure);

    // Ctrl+Shift+F (consistent with Measure / OCR; avoids the AltGr = Ctrl+Alt
    // collision on European keyboards). Enabled only for documents with fields.
    formAction_ = new QAction(tr("Fill &Forms"), this);
    formAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_F));
    formAction_->setCheckable(true);
    connect(formAction_, &QAction::toggled, this, &MainWindow::toggleForms);

    // Comment tool: a single command-bar button that opens the floating Comment
    // window (which docks beside the measure panel). The window carries the
    // highlight (markup style + colour) and sticky-note (colour) settings and a
    // mode selector. Ctrl+Shift+N keeps the Ctrl+Shift tool family and avoids the
    // AltGr = Ctrl+Alt collision.
    //: Toggles the comment tool, which highlights text and adds sticky-note comments.
    commentAction_ = new QAction(tr("Comme&nt"), this);
    commentAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_N));
    commentAction_->setCheckable(true);
    commentAction_->setToolTip(tr("Comment: highlight text and add sticky-note comments"));
    connect(commentAction_, &QAction::toggled, this, &MainWindow::toggleComment);
    addAction(commentAction_); // keep the shortcut live even outside any menu

    //: Menu toggle: tint the fillable form fields of the document.
    highlightFormFieldsAction_ = new QAction(tr("Highlight Form Fields"), this);
    highlightFormFieldsAction_->setCheckable(true);
    highlightFormFieldsAction_->setProperty("rightCheck", true); // see RightCheckMenu
    highlightFormFieldsAction_->setChecked(settings_.highlightFormFields);
    connect(highlightFormFieldsAction_, &QAction::toggled, this, [this](bool on) {
        settings_.highlightFormFields = on;
        settings_.save();
        // Apply to every open viewer (the setting is window/app-wide).
        for (int i = 0; i < tabs_->count(); ++i)
            if (auto *t = qobject_cast<TabPage *>(tabs_->widget(i)))
                t->viewer()->setHighlightFormFields(on);
    });

    zoomInAction_ = new QAction(tr("Zoom In"), this);
    zoomInAction_->setShortcuts({QKeySequence(Qt::CTRL | Qt::Key_Equal),
                                 QKeySequence(Qt::CTRL | Qt::Key_Plus)});
    connect(zoomInAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->zoomIn();
    });

    zoomOutAction_ = new QAction(tr("Zoom Out"), this);
    zoomOutAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Minus));
    connect(zoomOutAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->zoomOut();
    });

    // Separate toolbar actions keep the chosen fit mode. The Home shortcut
    // below still toggles between the two.
    //: Toolbar command that fits the whole page in the window.
    fitPageAction_ = new QAction(tr("Fit Page"), this);
    //: Zoom choice: scale the page so the whole page fits the window.
    fitPageAction_->setToolTip(tr("Fit Page"));
    fitPageAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_1));
    connect(fitPageAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->setZoomMode(ViewerWidget::ZoomMode::FitPage);
    });
    //: Toolbar command that fits the page width in the window.
    fitWidthAction_ = new QAction(tr("Fit Width"), this);
    //: Zoom choice: scale the page so its width fits the window.
    fitWidthAction_->setToolTip(tr("Fit Width"));
    fitWidthAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_2));
    connect(fitWidthAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
    });

    // Any custom zoom snaps to Fit Page first when Home is pressed.
    //: Keyboard command that switches between fitting the whole page and the
    //: page width to the window.
    fitModeAction_ = new QAction(tr("Fit Page / Fit Width"), this);
    // Home toggles the two fit modes. (The viewer's bare-Home "go to first page"
    // moved to Ctrl+Home; this window-level shortcut intercepts the plain key.)
    fitModeAction_->setShortcut(QKeySequence(Qt::Key_Home));
    connect(fitModeAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->setZoomMode(v->zoomMode() == ViewerWidget::ZoomMode::FitPage
                               ? ViewerWidget::ZoomMode::FitWidth
                               : ViewerWidget::ZoomMode::FitPage);
    });
    addAction(fitModeAction_); // Keep Home active without a toolbar or menu entry.

    rotateLeftAction_ = new QAction(tr("Rotate Left"), this);
    rotateLeftAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_L));
    connect(rotateLeftAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->rotateLeft();
    });

    rotateRightAction_ = new QAction(tr("Rotate Right"), this);
    rotateRightAction_->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_R));
    connect(rotateRightAction_, &QAction::triggered, this, [this] {
        if (auto *v = currentViewer())
            v->rotateRight();
    });

    // How the reader moves through the document (mutually exclusive) and whether
    // pages are shown in facing pairs (an independent toggle). These are two
    // separate questions: asking for a spread must not throw away the scrolling
    // choice, and every one of the four combinations is a real reading mode.
    auto *scrollGroup = new QActionGroup(this);
    continuousAction_ = new QAction(tr("&Continuous Scroll"), scrollGroup);
    singleAction_ = new QAction(tr("&Single Page Scroll"), scrollGroup);
    continuousAction_->setData(static_cast<int>(ViewLayout::Scroll::Continuous));
    singleAction_->setData(static_cast<int>(ViewLayout::Scroll::Single));
    for (QAction *a : {continuousAction_, singleAction_}) {
        a->setCheckable(true);
        // These carry a glyph icon, so the menu marks the active mode with
        // a check on the opposite edge instead of the icon-suppressed indicator.
        a->setProperty("rightCheck", true);
        connect(a, &QAction::triggered, this, [this, a] {
            if (auto *v = currentViewer())
                v->setScrollMode(static_cast<ViewLayout::Scroll>(a->data().toInt()));
        });
    }
    continuousAction_->setChecked(true);

    twoPageAction_ = new QAction(tr("&Two-Page Spread"), this);
    twoPageAction_->setCheckable(true);
    twoPageAction_->setProperty("rightCheck", true);
    // triggered(), not toggled(), so syncViewActions can set the check state
    // without firing back into the viewer.
    connect(twoPageAction_, &QAction::triggered, this, [this](bool on) {
        if (auto *v = currentViewer())
            v->setSpread(on);
    });

    fullScreenAction_ = new QAction(tr("&Full Screen"), this);
    fullScreenAction_->setShortcut(QKeySequence(Qt::Key_F11));
    fullScreenAction_->setCheckable(true);
    connect(fullScreenAction_, &QAction::toggled, this, &MainWindow::toggleFullScreen);

    alwaysOnTopAction_ = new QAction(tr("Always on &Top"), this);
    alwaysOnTopAction_->setCheckable(true);
    alwaysOnTopAction_->setProperty("rightCheck", true); // icon-bearing, no shortcut
    connect(alwaysOnTopAction_, &QAction::toggled, this, &MainWindow::toggleAlwaysOnTop);

    settingsAction_ = new QAction(tr("&Settings"), this);
    settingsAction_->setShortcut(QKeySequence::Preferences);
    connect(settingsAction_, &QAction::triggered, this, [this] { openSettings(); });

    //: Verb: print the document.
    printAction_ = new QAction(tr("&Print"), this);
    // Own tooltip for the toolbar button, for the same reason as measureAction_.
    //: Tooltip of the toolbar's print button (verb).
    printAction_->setToolTip(tr("Print"));
    printAction_->setShortcut(QKeySequence::Print); // Ctrl+P
    connect(printAction_, &QAction::triggered, this, &MainWindow::printDocument);
}

void MainWindow::createToolBar()
{
    //: Name of the main toolbar, which screen readers announce.
    QToolBar *bar = addToolBar(tr("Main"));
    mainToolBar_ = bar;
    bar->setObjectName(QStringLiteral("mainToolBar")); // for saveState/restoreState
    bar->setMovable(false);
    // The toolbar holds the main menu, so it stays shown. Its entry in the window's
    // right-click menu would hide it with nothing left to bring it back.
    bar->toggleViewAction()->setVisible(false);
    // Most buttons are icon-only. File commands keep their labels beside the icons.
    bar->setToolButtonStyle(Qt::ToolButtonIconOnly);
    bar->setIconSize(QSize(20, 20));

    // Keep the menu outside a scrollable command row. QToolBar's menu overflow
    // cannot host the existing page/zoom editors or composite document controls.
    // QScrollArea also scrolls focused children into view during keyboard traversal.
    commandScroll_ = new QScrollArea(bar);
    commandScroll_->setObjectName(QStringLiteral("commandScroll"));
    commandScroll_->setFrameShape(QFrame::NoFrame);
    commandScroll_->setWidgetResizable(true);
    // Keep physical scroll coordinates left-to-right. The content keeps the UI's
    // reading direction, avoiding Qt's mirrored ensureWidgetVisible calculation.
    commandScroll_->setLayoutDirection(Qt::LeftToRight);
    commandScroll_->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    commandScroll_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    commandScroll_->setMinimumWidth(0);
    auto *commands = new QWidget(commandScroll_);
    commands->setLayoutDirection(layoutDirection());
    auto *commandLayout = new QHBoxLayout(commands);
    commandLayout->setContentsMargins(0, 0, 0, 0);
    commandLayout->setSpacing(4);
    commandLayout->setSizeConstraint(QLayout::SetMinimumSize);
    commandScroll_->setWidget(commands);
    bar->addWidget(commandScroll_);
    commandScroll_->viewport()->installEventFilter(this);
    // Also covers direct focus changes from accessibility clients. QScrollArea's
    // own traversal only scrolls when it handles focusNextPrevChild itself.
    connect(qApp, &QApplication::focusChanged, this, [this](QWidget *, QWidget *focused) {
        if (focused && commandScroll_->widget()->isAncestorOf(focused))
            commandScroll_->ensureWidgetVisible(focused);
    });

    // One consistent vertical divider used everywhere on the bar. ToolSeparator
    // paints a cosmetic 1px line so every divider stays crisp and identical even
    // at fractional display scaling (125% etc.); its colour is set in
    // applyControlStyle(). Earlier approaches (QFrame::VLine, then a stylesheet
    // background fill) rendered inconsistently under fractional scaling.
    auto makeToolSep = [](QWidget *parent) -> QWidget * {
        return new ToolSeparator(parent);
    };

    recentBtn_ = new QToolButton(this);
    recentBtn_->setObjectName(QStringLiteral("recentButton"));
    //: Toolbar button left of Open that shows the recently opened files.
    recentBtn_->setText(tr("Recent"));
    recentBtn_->setToolTip(recentBtn_->text());
    recentBtn_->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    recentBtn_->setIconSize(QSize(20, 20));
    recentBtn_->setCheckable(true);
    connect(recentBtn_, &QToolButton::clicked, this, &MainWindow::showRecentPanel);
    commandLayout->addWidget(recentBtn_);

    // Open keeps its text label. Clicking the main part opens a file as a new tab in this
    // window (openAction_); the dropdown arrow offers "Open in New Window".
    openButton_ = new SplitToolButton(this);
    openButton_->setObjectName(QStringLiteral("openButton")); // scopes the menu-section QSS
    openButton_->setDefaultAction(openAction_);
    openButton_->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    openButton_->setIconSize(QSize(20, 20));
    openButton_->setPopupMode(QToolButton::MenuButtonPopup);
    auto *openMenu = new QMenu(openButton_);
    openMenu->addAction(openInNewWindowAction_);
    openButton_->setMenu(openMenu);
    commandLayout->addWidget(openButton_);

    // Save sits immediately right of Open and mirrors its split-button look, but is
    // dropdown-only: it carries no default action, so a click anywhere (main area or
    // chevron) just opens the menu - nothing is ever written by clicking the button
    // itself. The chevron is painted by SplitToolButton; the ::menu-button QSS
    // reserves the 18px strip for it, exactly as on Open.
    saveButton_ = new SplitToolButton(this);
    saveButton_->setObjectName(QStringLiteral("saveButton")); // scopes the menu-section QSS
    //: Toolbar button (verb) that opens a menu of ways to save.
    saveButton_->setText(tr("Save"));
    saveButton_->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    saveButton_->setIconSize(QSize(20, 20));
    saveButton_->setPopupMode(QToolButton::MenuButtonPopup);
    saveButton_->setToolTip(tr("Save edits, save a copy, or export with measurements"));
    saveMenu_ = new QMenu(saveButton_);
    saveMenu_->addAction(saveEditsAction_);
    saveMenu_->addAction(saveAsCopyAction_);
    saveMenu_->addAction(exportMeasurementsAction_);
    hideShortcutHints(saveMenu_); // "Save edits" keeps Ctrl+S, just not on the row
    saveButton_->setMenu(saveMenu_);
    // A bare click on the main section opens the menu too (rather than triggering a
    // default action), so the whole button reads as "open the Save menu".
    connect(saveButton_, &QToolButton::clicked, saveButton_, &QToolButton::showMenu);
    // "Export with measurements" is only meaningful when the current document
    // actually carries measurements; hide it otherwise.
    connect(saveMenu_, &QMenu::aboutToShow, this, [this] {
        ViewerWidget *v = currentViewer();
        exportMeasurementsAction_->setVisible(v && v->hasMeasurements());
    });
    commandLayout->addWidget(saveButton_);

    // Document sits immediately right of Save and mirrors its dropdown-only
    // split-button look. It opens the Document popover (page operations +
    // Security) - the design promotes these from a buried submenu to a first-
    // class toolbar button. createDocumentMenu() builds and attaches the menu.
    documentButton_ = new SplitToolButton(this);
    documentButton_->setObjectName(QStringLiteral("documentButton")); // scopes the menu-section QSS
    //: Toolbar button (noun) that opens a menu of page operations and document security.
    documentButton_->setText(tr("Document"));
    documentButton_->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    documentButton_->setIconSize(QSize(20, 20));
    documentButton_->setPopupMode(QToolButton::MenuButtonPopup);
    documentButton_->setToolTip(tr("Rotate, delete, extract, split or merge pages; document security"));
    createDocumentMenu(); // populates documentMenu_ and calls setMenu()
    // A bare click on the main section opens the menu too (like Save).
    connect(documentButton_, &QToolButton::clicked, documentButton_, &QToolButton::showMenu);
    commandLayout->addWidget(documentButton_);

    // Document-only controls: page nav + zoom + rotate.
    docControls_ = new QWidget(this);
    // Keep the group at its natural width so the toolbar never stretches it
    // (which would let the zoom combo expand and push the later buttons off-screen).
    docControls_->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Preferred);
    auto *dcLayout = new QHBoxLayout(docControls_);
    dcLayout->setContentsMargins(0, 0, 0, 0);
    dcLayout->setSpacing(4);

    auto addSep = [&]() { dcLayout->addWidget(makeToolSep(docControls_)); };

    auto addDocAction = [&](QAction *a) -> QToolButton * {
        auto *btn = new QToolButton(docControls_);
        btn->setDefaultAction(a);
        btn->setToolButtonStyle(Qt::ToolButtonIconOnly);
        btn->setIconSize(QSize(20, 20));
        dcLayout->addWidget(btn);
        return btn;
    };

    addSep();
    addDocAction(prevPageAction_);

    pageEdit_ = new QLineEdit(docControls_);
    pageEdit_->setFixedWidth(48);
    pageEdit_->setAlignment(Qt::AlignCenter);
    pageEdit_->setValidator(new QIntValidator(1, 9999999, pageEdit_));
    connect(pageEdit_, &QLineEdit::returnPressed, this, &MainWindow::onPageEditReturn);
    dcLayout->addWidget(pageEdit_);

    pageCountLabel_ = new QLabel(QStringLiteral(" / 0 "), docControls_);
    dcLayout->addWidget(pageCountLabel_);

    addDocAction(nextPageAction_);
    addSep();
    addDocAction(zoomOutAction_);

    zoomCombo_ = new QComboBox(docControls_);
    // Named so the theme can trim this combo's padding-right (see Theme.cpp);
    // the shared 24px reserve is additive with the ::drop-down and made the box
    // needlessly wide.
    zoomCombo_->setObjectName(QStringLiteral("zoomCombo"));
    zoomCombo_->setEditable(true);
    zoomCombo_->setInsertPolicy(QComboBox::NoInsert);
    // Fixed width: never expand to eat the rest of the toolbar. This stays a
    // *minimum* rather than a fixed width so the box still grows with a larger
    // system font instead of clipping "Fit Width".
    zoomCombo_->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    zoomCombo_->setMinimumWidth(96);
    // The fit modes carry their mode as item data, so picking one never depends
    // on comparing translated text. The percentages need none: their text parses.
    //: Zoom choice: scale the page so the whole page fits the window.
    zoomCombo_->addItem(tr("Fit Page"), QStringLiteral("fit-page"));
    //: Zoom choice: scale the page so its width fits the window.
    zoomCombo_->addItem(tr("Fit Width"), QStringLiteral("fit-width"));
    for (const char *percent : {"50%", "75%", "100%", "125%", "150%", "200%"})
        zoomCombo_->addItem(QString::fromLatin1(percent));
    zoomCombo_->setCurrentIndex(zoomCombo_->findData(QStringLiteral("fit-width")));
    connect(zoomCombo_, &QComboBox::activated, this, &MainWindow::onZoomComboActivated);
    connect(zoomCombo_->lineEdit(), &QLineEdit::returnPressed,
            this, &MainWindow::onZoomComboActivated);
    // Centre the value. An editable combo paints its text through the embedded
    // line edit, which is left-aligned by default - that left "75%" hugging the
    // left border with a wide gap before the chevron. The line edit's rect
    // already excludes the ::drop-down subcontrol, so centring here centres the
    // text in the well it actually occupies and never slides under the arrow.
    zoomCombo_->lineEdit()->setAlignment(Qt::AlignCenter);
    // Keep the zoom editor read-only while unfocused: Qt otherwise retains its caret for
    // popup/window focus loss. eventFilter enables typing on focus.
    zoomCombo_->lineEdit()->setReadOnly(true);
    zoomCombo_->lineEdit()->installEventFilter(this);
    dcLayout->addWidget(zoomCombo_);

    addDocAction(zoomInAction_);
    addSep();
    addDocAction(fitPageAction_);
    addDocAction(fitWidthAction_);
    addDocAction(rotateLeftAction_);
    addDocAction(rotateRightAction_);
    addSep();
    addDocAction(ocrAction_); // rubber-band a region and recognise its text
    addDocAction(measureAction_);
    addDocAction(commentAction_); // opens the Comment window (highlight + comment)
    addDocAction(printAction_);
    addDocAction(findCardAction_);
    addSep();

    // Comfort document-theme toggle: one button, two faces. A crescent moon
    // while pages show as authored (click -> the Comfort dark theme), a sun
    // while Comfort is active (click -> back to Traditional).
    // syncComfortButton() keeps the glyph and tooltip current.
    comfortButton_ = new QToolButton(docControls_);
    comfortButton_->setToolButtonStyle(Qt::ToolButtonIconOnly);
    comfortButton_->setIconSize(QSize(20, 20));
    connect(comfortButton_, &QToolButton::clicked, this, [this] {
        if (!wm_)
            return;
        const bool comfort = settings_.documentTheme == QLatin1String("comfort");
        wm_->setDocumentTheme(comfort ? QStringLiteral("light")
                                      : QStringLiteral("comfort"));
    });
    dcLayout->addWidget(comfortButton_);
    syncComfortButton();

    // Fill Forms is intentionally NOT on the command bar - it lives only in the
    // ⋯ menu (and Ctrl+Shift+F). The toolbar stays focused on the common actions.

    commandLayout->addWidget(docControls_);

    commandLayout->addStretch();
    // The menu remains reachable even when commands scroll horizontally.
    moreButton_ = new QToolButton(this);
    moreButton_->setObjectName(QStringLiteral("menuButton")); // scopes the arrow-hiding QSS
    moreButton_->setToolButtonStyle(Qt::ToolButtonIconOnly);
    moreButton_->setIconSize(QSize(20, 20));
    moreButton_->setPopupMode(QToolButton::InstantPopup);
    //: Tooltip of the toolbar button that opens the main menu.
    moreButton_->setToolTip(tr("Menu"));
    bar->addWidget(moreButton_);
    for (QToolButton *button : bar->findChildren<QToolButton *>())
        button->setFocusPolicy(Qt::StrongFocus);
}

void MainWindow::createMenus()
{
    // The former menu bar (File / Edit / View / Document / Help) now lives in the
    // toolbar's ⋯ popup. Build it as that button's menu and hide the classic bar.
    // RightCheckMenu (not a plain QMenu) so the scroll-mode items can show their
    // active check opposite their glyph icons in either reading direction.
    QMenu *mainMenu = new RightCheckMenu(this);
    moreButton_->setMenu(mainMenu);
    mainMenu->installEventFilter(this); // lines the popup up with the button, see eventFilter
    menuBar()->hide();

    // Flat overflow menu: actions sit directly on the popup, grouped by
    // separators. This used to mirror a classic File/Edit/View/Document/Help
    // menu bar, but a single menu button reads better as one flat list than as
    // five hover-to-open submenus. Only Color Scheme and Document remain
    // submenus - a small radio group and a deep set of dialog-driven page ops.

    // Layout mirrors the design's Main Menu popover: a flat list grouped by
    // section headers (addSectionHeader), with an icon on every
    // command and a check on the toggle/layout items. Icons are assigned in
    // applyActionIcons() so they re-tint with the theme. Page operations are no
    // longer here - they moved to the toolbar's Document button. Nor are the
    // commands that have a toolbar button: Print, Fit Page, Fit Width, Comment,
    // OCR Selection and Measure.

    // View - full screen, the spread toggle and Always on Top.
    //: Section heading in the main menu (noun): how the document is shown.
    addSectionHeader(mainMenu, tr("View"));
    mainMenu->addAction(fullScreenAction_);
    // Two-Page Spread belongs here and not in Scroll: it is an on/off view of the
    // document that composes with either scrolling mode, so it is a toggle rather
    // than a third row of the Scroll radio group.
    mainMenu->addAction(twoPageAction_);
    mainMenu->addAction(alwaysOnTopAction_);
    mainMenu->addSeparator();

    // Scroll - how pages advance, independent of the spread toggle above.
    //: Section heading in the main menu (noun): how the pages scroll, continuously or
    //: one page at a time.
    addSectionHeader(mainMenu, tr("Scroll"));
    mainMenu->addAction(continuousAction_);
    mainMenu->addAction(singleAction_);
    mainMenu->addSeparator();

    // Panels - the navigation docks (icon and a separate check when shown).
    //: Section heading in the main menu: the side panels (outline, thumbnails, comments).
    addSectionHeader(mainMenu, tr("Panels"));
    for (QDockWidget *d : {outlineDock_, thumbnailDock_, commentsDock_}) {
        if (!d)
            continue;
        QAction *a = d->toggleViewAction();
        a->setProperty("rightCheck", true); // icon-bearing, no shortcut
        mainMenu->addAction(a);
    }
    mainMenu->addSeparator();

    // Text & Forms - Select All plus the form tools.
    //: Section heading in the main menu (nouns). Its items select all of the document's
    //: text and fill in or highlight form fields. The ampersand means "and", not a
    //: keyboard mnemonic.
    addSectionHeader(mainMenu, tr("Text & Forms"));
    mainMenu->addAction(selectAllAction_);
    mainMenu->addAction(formAction_);
    mainMenu->addAction(highlightFormFieldsAction_);
    mainMenu->addSeparator();

    // Document-theme defaults live in Settings; the toolbar toggles Traditional/Comfort. The
    // colour_scheme setting still controls chrome.
    mainMenu->addAction(settingsAction_);

    // The classic menu bar is hidden, so the ⋯ popup is the only home for these
    // actions. A popup menu is not a visible widget, so its actions' shortcuts
    // would be inactive while it is closed - register them with the window too.
    std::function<void(QMenu *)> registerShortcuts = [&](QMenu *m) {
        for (QAction *a : m->actions()) {
            if (a->menu())
                registerShortcuts(a->menu());
            else if (!a->isSeparator() && !a->shortcut().isEmpty())
                addAction(a);
        }
    };
    registerShortcuts(mainMenu);

    // ...and only then drop the hints, so the walk above still sees the (intact)
    // key sequences it registers on the window.
    hideShortcutHints(mainMenu);

    // Register shortcut actions on the window even when they are absent from the menu.
    // A toolbar button passes on its shortcut only while it is enabled, and Recent
    // disables the whole document group.
    for (QAction *a : {newTabAction_, newWindowAction_, closeTabAction_, findAction_,
                       findNextAction_, findPrevAction_, copyAction_, zoomInAction_,
                       zoomOutAction_, fitPageAction_, fitWidthAction_, rotateLeftAction_,
                       rotateRightAction_, ocrAction_, measureAction_, printAction_})
        addAction(a);
}

mervin::PageTheme MainWindow::computeDocumentPageTheme() const
{
    // "light"/"dark"/"comfort" are the values Settings > Viewing offers
    // (Traditional / Inverted / Comfort). A legacy "follow-ui" config resolves
    // against the live palette, so those pages still render correctly.
    const QString &t = settings_.documentTheme;
    if (t == QLatin1String("light"))
        return mervin::PageTheme::Light;
    if (t == QLatin1String("dark"))
        return mervin::PageTheme::Inverted;
    if (t == QLatin1String("comfort"))
        return mervin::PageTheme::Comfort;
    // "follow-ui" (and any unrecognised value): invert only when the UI is dark.
    return mervin::theme::isDark(palette()) ? mervin::PageTheme::Inverted
                                            : mervin::PageTheme::Light;
}

void MainWindow::applyDocumentThemeToViewers()
{
    if (!tabs_)
        return;
    const mervin::PageTheme theme = computeDocumentPageTheme();
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *t = qobject_cast<TabPage *>(tabs_->widget(i)))
            if (auto *v = t->viewer())
                v->setPageTheme(theme);
}

void MainWindow::syncComfortButton()
{
    // Same button, two faces: a crescent moon while a light page is shown
    // (click to switch to the Comfort dark document theme), a sun while
    // Comfort is active (click to return to the Traditional theme).
    if (!comfortButton_)
        return;
    const bool comfort = settings_.documentTheme == QLatin1String("comfort");
    const QColor ink = mervin::Theme::iconInk(palette()); // same ink as the other toolbar glyphs
    comfortButton_->setIcon(mervin::icons::glyph(
        comfort ? mervin::icons::Glyph::Sun : mervin::icons::Glyph::UiTheme, ink));
    // Separate statements: lupdate before Qt 6.11 drops a //: comment placed in
    // front of the ':' branch of a ternary.
    if (comfort) {
        //: Traditional and Comfort are the document theme names in Settings > Appearance.
        comfortButton_->setToolTip(tr("Switch to the traditional document theme"));
    } else {
        //: Traditional and Comfort are the document theme names in Settings > Appearance.
        comfortButton_->setToolTip(tr("Switch to the comfort (dark) document theme"));
    }
}

void MainWindow::applyControlStyle()
{
    // The window chrome is styled centrally by mervin::Theme (built into the
    // app-wide stylesheet on qApp), so this per-window hook only refreshes what
    // QSS cannot express and what must track the active palette: the custom-
    // painted toolbar dividers (below) and the Lucide glyph icons, plus the
    // Recent button and document tab selection states.
    const mervin::theme::Chrome t = mervin::theme::chrome(palette());

    // Colour the custom-painted toolbar dividers with the hairline token: a faint
    // wash of the theme's ink between toolbar groups (subtle, but visible on the
    // chrome in both themes).
    for (QWidget *sep : findChildren<QWidget *>(QStringLiteral("toolSep"))) {
        sep->setProperty("lineColor", t.hairline);
        sep->update();
    }

    applyTitleBarTheme(); // system caption colours on Windows 11 (no-op elsewhere)
    updateRecentButton(); // refresh selection states with the updated palette
    applyActionIcons();   // re-draw icons with the current text colour

    // Reapplying the stylesheet can remove WA_Hover; restore it on toolbar controls.
    QTimer::singleShot(0, this, [this] { reassertHoverAttributes(); });
}

// Fits the command row without making its full content the window minimum.
void MainWindow::updateToolBarLayout()
{
    if (!mainToolBar_ || !recentBtn_ || !openButton_ || !saveButton_ || !documentButton_)
        return;
    const QList<QToolButton *> fileButtons{recentBtn_, openButton_, saveButton_, documentButton_};
    const auto setButtonStyle = [&](Qt::ToolButtonStyle style) {
        for (QToolButton *button : fileButtons) {
            button->setToolButtonStyle(style);
            const QString menuSide = style == Qt::ToolButtonIconOnly
                ? (button->isRightToLeft() ? QStringLiteral("left") : QStringLiteral("right"))
                : QString();
            if (button->property("compactMenuSide").toString() != menuSide) {
                button->setProperty("compactMenuSide", menuSide);
                button->style()->unpolish(button);
                button->style()->polish(button);
                button->updateGeometry();
            }
        }
        mainToolBar_->ensurePolished();
        mainToolBar_->layout()->invalidate();
    };
    connect(screen(), &QScreen::availableGeometryChanged,
            this, &MainWindow::updateToolBarLayout, Qt::UniqueConnection);
    const int frameWidth = qMax(0, frameGeometry().width() - width());
    const int availableWidth = qMin(width(), screen()->availableGeometry().width() - frameWidth);
    setButtonStyle(Qt::ToolButtonTextBesideIcon);
    if (commandScroll_->widget()->sizeHint().width() + moreButton_->sizeHint().width() + 24 > availableWidth)
        setButtonStyle(Qt::ToolButtonIconOnly);
    commandScroll_->widget()->setLayoutDirection(layoutDirection());
    commandScroll_->widget()->layout()->activate();
    const int contentHeight = commandScroll_->widget()->sizeHint().height();
    const bool scrolls = commandScroll_->widget()->minimumSizeHint().width()
        > commandScroll_->viewport()->width();
    commandScroll_->setFixedHeight(contentHeight
        + (scrolls ? commandScroll_->horizontalScrollBar()->sizeHint().height() : 0));
    setMinimumWidth(480);
}

void MainWindow::reassertHoverAttributes()
{
    // Re-establish hover for the chrome buttons after a theme switch. Fully
    // re-polish each button rather than just flipping WA_Hover: that re-runs the
    // stylesheet style's polish, which re-registers the widget's :hover rule AND
    // re-sets WA_Hover - restoring the hover repaint that the app-wide
    // setStyleSheet() re-application can otherwise leave stale.
    const auto refresh = [](QWidget *w) {
        if (!w)
            return;
        w->setAttribute(Qt::WA_Hover, true);
        w->style()->unpolish(w);
        w->style()->polish(w);
        w->update();
    };
    if (mainToolBar_)
        for (QAbstractButton *b : mainToolBar_->findChildren<QAbstractButton *>())
            refresh(b);
    refresh(recentBtn_);
}

void MainWindow::applyTitleBarTheme()
{
#ifdef Q_OS_WIN
    // Leave the native caption and its text to Windows in both UI themes.
    // These attributes need Windows 11; older Windows rejects them harmlessly.
    if (!windowHandle())
        return; // no native window yet; showEvent re-applies once created
    constexpr DWORD kCaptionColor = 35;        // DWMWA_CAPTION_COLOR (Win11+)
    constexpr DWORD kCaptionTextColor = 36;    // DWMWA_TEXT_COLOR (Win11+)
    constexpr COLORREF kColorDefault = 0xFFFFFFFF; // DWMWA_COLOR_DEFAULT (an OS
                                                   // sentinel, not a colour)
    HWND hwnd = reinterpret_cast<HWND>(winId());
    DwmSetWindowAttribute(hwnd, kCaptionColor, &kColorDefault, sizeof(kColorDefault));
    DwmSetWindowAttribute(hwnd, kCaptionTextColor, &kColorDefault, sizeof(kColorDefault));
#endif
}

void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    if (windowHandle())
        connect(windowHandle(), &QWindow::screenChanged,
                this, &MainWindow::updateToolBarLayout, Qt::UniqueConnection);
    updateToolBarLayout();
    applyTitleBarTheme(); // the native window handle exists by now
    hiddenToTray_ = false;
    scheduleCurrentResume();
}

void MainWindow::applyActionIcons()
{
    // Use bundled Lucide glyphs across toolbar and menus, tinted from the current theme.
    using mervin::icons::Glyph;
    const QColor col = mervin::Theme::iconInk(palette());
    if (copyAction_)
        copyAction_->setIcon(mervin::icons::glyph(Glyph::Copy, col));
    if (ocrAction_)
        ocrAction_->setIcon(mervin::icons::glyph(Glyph::Ocr, col));
    recentBtn_->setIcon(mervin::icons::glyph(Glyph::Recent, col));
    openAction_->setIcon(mervin::icons::glyph(Glyph::Open, col));
    prevPageAction_->setIcon(mervin::icons::glyph(Glyph::PrevPage, col));
    nextPageAction_->setIcon(mervin::icons::glyph(Glyph::NextPage, col));
    zoomOutAction_->setIcon(mervin::icons::glyph(Glyph::ZoomOut, col));
    zoomInAction_->setIcon(mervin::icons::glyph(Glyph::ZoomIn, col));
    rotateLeftAction_->setIcon(mervin::icons::glyph(Glyph::RotateLeft, col));
    rotateRightAction_->setIcon(mervin::icons::glyph(Glyph::RotateRight, col));
    printAction_->setIcon(mervin::icons::glyph(Glyph::Print, col));
    findCardAction_->setIcon(mervin::icons::glyph(Glyph::Search, col));
    if (measureAction_)
        measureAction_->setIcon(mervin::icons::glyph(Glyph::Measure, col));
    if (formAction_)
        formAction_->setIcon(mervin::icons::glyph(Glyph::FillForm, col));
    if (commentAction_)
        commentAction_->setIcon(mervin::icons::glyph(Glyph::Comments, col));
    if (saveButton_)
        saveButton_->setIcon(mervin::icons::glyph(Glyph::Save, col));
    if (moreButton_)
        moreButton_->setIcon(mervin::icons::glyph(Glyph::Menu, col));

    // ── Menu icons ──────────────────────────────────────────────────────────
    // Every menu takes the same neutral toolbar ink set above, the Document
    // popover included.
    auto setGlyph = [&col](QAction *a, Glyph g) {
        if (a)
            a->setIcon(mervin::icons::glyph(g, col));
    };
    setGlyph(fitPageAction_, Glyph::FitPage);
    setGlyph(fitWidthAction_, Glyph::FitWidth);
    setGlyph(fullScreenAction_, Glyph::FullScreen);
    setGlyph(continuousAction_, Glyph::ContinuousScroll);
    setGlyph(singleAction_, Glyph::SinglePage);
    setGlyph(twoPageAction_, Glyph::TwoPageSpread);
    setGlyph(selectAllAction_, Glyph::SelectAll);
    setGlyph(highlightFormFieldsAction_, Glyph::HighlightFields);
    setGlyph(alwaysOnTopAction_, Glyph::AlwaysOnTop);
    setGlyph(settingsAction_, Glyph::Settings);
    if (outlineDock_)
        setGlyph(outlineDock_->toggleViewAction(), Glyph::Outline);
    if (thumbnailDock_)
        setGlyph(thumbnailDock_->toggleViewAction(), Glyph::Thumbnails);
    if (commentsDock_)
        setGlyph(commentsDock_->toggleViewAction(), Glyph::Comments);
    // The toolbar's comfort toggle picks moon/sun by the active document theme.
    syncComfortButton();

    if (documentButton_)
        documentButton_->setIcon(mervin::icons::glyph(Glyph::Document, col));
    if (documentMenu_) {
        // Fixed order: Rotate, Delete, Extract, Split, Merge, (sep), Security -
        // the separator is skipped. Same neutral ink as every other menu.
        static const Glyph docGlyphs[] = {
            Glyph::RotateRight, Glyph::Delete, Glyph::ExtractPages,
            Glyph::SplitPages, Glyph::MergePages, Glyph::Security,
        };
        constexpr int docGlyphCount = int(sizeof(docGlyphs) / sizeof(docGlyphs[0]));
        int gi = 0;
        for (QAction *a : documentMenu_->actions()) {
            if (a->isSeparator())
                continue;
            if (gi < docGlyphCount)
                a->setIcon(mervin::icons::glyph(docGlyphs[gi++], col));
        }
    }
}

void MainWindow::syncDocTabBar()
{
    if (!docTabBar_)
        return;
    QSignalBlocker blocker(docTabBar_);
    // Remove extra tabs or add missing ones to match tabs_->count().
    while (docTabBar_->count() > tabs_->count())
        docTabBar_->removeTab(docTabBar_->count() - 1);
    while (docTabBar_->count() < tabs_->count())
        docTabBar_->addTab(QString());
    // Sync titles, tooltips and the page each tab shows, which a tab drag follows
    // (DetachableTabBar). The per-tab glyphs are (re)tinted in updateTabGlyphs()
    // so the active document's tab can carry the accent colour.
    for (int i = 0; i < tabs_->count(); ++i) {
        docTabBar_->setTabText(i, tabs_->tabText(i));
        docTabBar_->setTabToolTip(i, tabs_->tabToolTip(i));
        docTabBar_->setTabData(i, QVariant::fromValue<QObject *>(tabs_->widget(i)));
    }
    if (tabs_->currentIndex() >= 0)
        docTabBar_->setCurrentIndex(tabs_->currentIndex());
    updateTabGlyphs();
}

void MainWindow::updateTabGlyphs()
{
    // Each open tab shows a document glyph (Segoe "Page", U+E8A5). It is drawn in
    // the neutral icon ink, except the tab of the document currently on screen,
    // whose glyph takes the app accent - the same blue used for selection and
    // focus elsewhere - so the active tab reads as active at a glance. While the
    // Recent view is up no document is "current", so every glyph stays neutral.
    if (!docTabBar_)
        return;
    const QColor neutral = mervin::Theme::iconInk(palette());
    // The applied accent, not this window's copy of the setting, which a Settings
    // change in another window leaves behind.
    QColor accent = mervin::Theme::appliedAccent();
    if (!accent.isValid())
        accent = mervin::Theme::accentColor(settings_.accentColor, palette());
    const int active = recentActive_ ? -1 : docTabBar_->currentIndex();
    for (int i = 0; i < docTabBar_->count(); ++i)
        docTabBar_->setTabIcon(i, mervin::icons::glyph(mervin::icons::Glyph::Document,
                                            i == active ? accent : neutral));
}

void MainWindow::setUiEnabled(bool enabled)
{
    // Disable document actions and their shortcuts while no PDF or the Recent view is active.
    // setCommandBarMode separately styles the visible controls.
    const bool docEnabled = enabled && !recentActive_;
    for (QAction *a : {prevPageAction_, nextPageAction_, zoomInAction_, zoomOutAction_,
                       fitPageAction_, fitWidthAction_, fitModeAction_,
                       rotateLeftAction_, rotateRightAction_, printAction_,
                       findCardAction_})
        a->setEnabled(docEnabled);
    pageEdit_->setEnabled(docEnabled);
    zoomCombo_->setEnabled(docEnabled);
    // Save acts on the current document; dead with no document or on the Recent view.
    // Ctrl+S follows the button.
    if (saveButton_)
        saveButton_->setEnabled(docEnabled);
    saveEditsAction_->setEnabled(docEnabled);
    // Document tools (page operations + security) likewise need an open document.
    if (documentButton_)
        documentButton_->setEnabled(docEnabled);

    closeTabAction_->setEnabled(currentTab() != nullptr);
    // Selection, find and the tools also need the document on screen. Find itself
    // stays enabled: it focuses the Recent search field, also with no document
    // open, and its handler ignores a tab that is not loaded.
    findAction_->setEnabled(true);
    for (QAction *a : {findNextAction_, findPrevAction_,
                       copyAction_, selectAllAction_, measureAction_})
        a->setEnabled(docEnabled);
    syncOcrAction();
    // Fill Forms is additionally gated on the document actually having fields.
    ViewerWidget *v = currentViewer();
    if (formAction_)
        formAction_->setEnabled(docEnabled && v && v->hasFormFields());
    // Highlight / Comment are available for any PDF document (any PDF can carry
    // annotations); disabled for non-PDF formats and when no document is open.
    const bool annot = docEnabled && v && v->hasAnnotationSupport();
    if (commentAction_)
        commentAction_->setEnabled(annot);
    // The page layout of the document shown.
    syncViewActions(docEnabled ? v : nullptr);
}

bool MainWindow::openFile(const QString &path, bool allowDuplicate, int atIndex, bool makeCurrent,
                          const QString &knownPassword, bool lazy,
                          const std::optional<mervin::ViewState> &initialView, bool closeOnFailure,
                          mervin::OpenReason reason)
{
    if (closeConfirmed_ || (wm_ && wm_->isClosing()))
        return false;
    // This key reads no disk. The worker resolves links before accepting its result.
    const QString key = QDir::cleanPath(QFileInfo(path).absoluteFilePath());
    if (!allowDuplicate) {
        if (!makeCurrent) {
            if (indexOfPath(key, nullptr, !lazy) >= 0 || (wm_ && wm_->isOpenAnywhere(key, nullptr, !lazy)))
                return true;
        } else if (wm_) {
            if (wm_->focusExistingTab(key, nullptr, reason))
                return true;
        } else if (focusTabIfOpen(key, !lazy)) {
            return true;
        }
    }

    auto *page = new TabPage(
        engine_, tabs_->findChild<QStackedWidget *>(QString(), Qt::FindDirectChildrenOnly));
    wireTabLifecycle(page);
    applySettingsToViewer(page->viewer());
    if (lazy)
        page->initializeSuspended(key);
    else
        page->initializeFresh(key, {allowDuplicate, closeOnFailure, initialView, reason});
    const bool admitted = page->claimPath(key);
    page->setPassword(knownPassword);
    const bool takeView = makeCurrent || tabs_->count() == 0;
    if (takeView)
        recentActive_ = false;
    const int index = atIndex >= 0 && atIndex <= tabs_->count()
                          ? tabs_->insertTab(atIndex, page, page->tabTitle())
                          : tabs_->addTab(page, page->tabTitle());
    tabs_->setTabToolTip(index, QDir::toNativeSeparators(page->path()));
    if (takeView)
        tabs_->setCurrentIndex(index);
    syncDocTabBar();
    if (!lazy)
        page->resumeAsync();
    else if (takeView)
        scheduleCurrentResume();
    if (wm_) {
        if (lazy && admitted)
            wm_->recordOpen(page->canonicalPath(), !allowDuplicate && !page->hasRecoverySnapshot(),
                            0, reason);
        wm_->updateSession(); // fresh placeholders belong to the session, not Recent yet
    }
    return true;
}

QStringList MainWindow::askForPdfs()
{
    mervin::OpenPdfDialog dialog(this);
    if (dialog.exec() != QDialog::Accepted)
        return {};
    if (!dialog.internetUrl().isEmpty())
        return {dialog.internetUrl()};
    return dialog.selectedFiles();
}

/// Captures accepted picker choices and queues them in this surviving window.
void MainWindow::onOpen()
{
    const QPointer<MainWindow> self(this);
    const QStringList paths = askForPdfs();
    if (self && !paths.isEmpty())
        queueOpenPaths(paths, false);
}

/// Keeps accepted picker choices or completed downloads until their tabs or window can open.
void MainWindow::queueOpenPaths(const QStringList &paths, bool inNewWindow)
{
    const QPointer<MainWindow> self(this);
    whenTabsCanChange([self, paths, inNewWindow] {
        if (!self || self->closeConfirmed_ || (self->wm_ && self->wm_->isClosing()))
            return;
        QStringList localPaths;
        for (qsizetype index = 0; index < paths.size(); ++index) {
            const QString &path = paths[index];
            if (const auto url = mervin::urlopen::fromUserInput(path))
                self->openUrl(*url, inNewWindow);
            else if (inNewWindow)
                localPaths.append(path);
            else
                self->openFile(path);
            // Opening can process events. Retain the rest if session end or a
            // newly opened modal blocks delivery, without repeating this URL.
            if (!self)
                return;
            if (!self->canChangeTabs()) {
                localPaths.append(paths.mid(index + 1));
                if (!localPaths.isEmpty())
                    self->queueOpenPaths(localPaths, inNewWindow);
                return;
            }
        }
        if (localPaths.isEmpty())
            return;
        if (self->wm_)
            self->wm_->openPaths(localPaths, QStringLiteral("new-window"));
        else {
            for (const QString &path : localPaths)
                self->openFile(path);
        }
    });
}

/// Keeps download storage work off the UI thread until its local PDF can open.
void MainWindow::openUrl(const QUrl &url, bool inNewWindow)
{
    const QString fileName = mervin::urlopen::suggestedFileName(url);
    const QString destination = QDir(mervin::urlopen::downloadDirectory()).filePath(
        mervin::urlopen::cachedFileName(url));

    //: %1 is the name of the file being downloaded.
    const QString downloading = tr("Downloading %1...").arg(fileName);
    auto *progress = new QProgressDialog(downloading, tr("Cancel"), 0, 0, this);
    progress->setWindowTitle(tr("Open from URL"));
    progress->setWindowModality(Qt::WindowModal);
    progress->setMinimumWidth(420);
    progress->setMinimumDuration(0);
    progress->setAutoClose(false);
    progress->setAutoReset(false); // the final commit may still be waiting for storage

    using Download = mervin::urlopen::UrlDownload;
    auto *download = new Download(progress);
    connect(progress, &QProgressDialog::canceled, download, &Download::cancel);
    connect(download, &Download::downloadProgress, progress,
            [progress](qint64 received, qint64 total) {
                if (total > 0 && total <= std::numeric_limits<int>::max()) {
                    progress->setRange(0, static_cast<int>(total));
                    progress->setValue(static_cast<int>(received));
                }
            });
    connect(download, &Download::finished, this,
            [this, progress, destination, inNewWindow](Download::Error error,
                                                      const QString &message) {
                progress->hide(); // completion must not emit canceled()
                progress->deleteLater();
                if (error == Download::Error::None) {
                    queueOpenPaths({destination}, inNewWindow);
                } else if (error != Download::Error::Canceled) {
                    QMessageBox::warning(this, tr("Open from URL"),
                                         error == Download::Error::Directory
                                             ? tr("Could not create the download folder.")
                                             : message);
                }
            });
    download->start(mervin::urlopen::makeRequest(url), destination);
    progress->show();
}

/// Captures accepted picker choices and queues the new-window open mode.
void MainWindow::onOpenInNewWindow()
{
    const QPointer<MainWindow> self(this);
    const QStringList paths = askForPdfs();
    if (self && !paths.isEmpty())
        queueOpenPaths(paths, true);
}

void MainWindow::showAbout()
{
    openSettings(SettingsDialog::Page::About);
}

void MainWindow::showShortcuts()
{
    openSettings(SettingsDialog::Page::Shortcuts);
}

/// Refreshes selection and protects the document before its posted resume runs.
void MainWindow::onCurrentTabChanged(int)
{
    syncDocTabBar();
    // Clicking a tab exits the Recent view and returns to the document. Closing a
    // tab does not, even when another tab becomes current.
    if (tabCount() > 0 && !removingTab_)
        recentActive_ = false;
    scheduleCurrentResume();
    updateForCurrentTab();
}

void MainWindow::closeTab(int index)
{
    closeTabAt(index, /*remember=*/true);
}

void MainWindow::closeTabAt(int index, bool remember)
{
    if (auto *tab = qobject_cast<TabPage *>(tabs_->widget(index)))
        mervin::CloseFlow::request(this, mervin::CloseFlow::Intent::Tab, tab, remember);
}

void MainWindow::removeTabAt(int index)
{
    QWidget *w = tabs_->widget(index);
    {
        const QScopedValueRollback<bool> removing(removingTab_, true);
        tabs_->removeTab(index);
    }
    syncDocTabBar();
    if (auto *tab = qobject_cast<TabPage *>(w))
        unwireTabLifecycle(tab);
    delete w; // its Document closes on a background thread
    if (wm_)
        wm_->updateSession();
}

bool MainWindow::closeRemovedTabs(const QString &canonicalPath, const TabPage *only)
{
    if (hiddenToTray_)
        return true;
    // Closing a tab shifts the positions that a nested dialog or menu, a document
    // operation or a tab drag may still hold. Tab changes queued earlier go first.
    const bool busy = !canChangeTabs() || !tabChanges_.empty();
    for (int i = tabs_->count() - 1; i >= 0; --i) {
        auto *tab = qobject_cast<TabPage *>(tabs_->widget(i));
        // A tab that is loading stays. If its file is gone, the failed load
        // starts another check.
        if (!tab || (only && tab != only) || tab->freshOpen()
            || mervin::normalizePathKey(tab->canonicalPath()) != mervin::normalizePathKey(canonicalPath)
            || tab->isLoading() || tab->isBusy() || tab->isClosing()
            || tab->hasUnsavedEdits())
            continue;
        if (busy)
            return false;
        if (tab->isLoaded()) {
            const QPointer<MainWindow> self(this);
            const QPointer<TabPage> page(tab);
            // Inline editors may hold changes that their models do not know yet.
            // Capture them as an explicit close would, before judging the tab clean.
            tab->viewer()->commitActiveFormEditor();
            if (!self || !page)
                return true;
            tab->viewer()->commitActiveAnnotEditor();
            if (!self || !page)
                return true;
            if (tab->window() != this || tabs_->indexOf(tab) != i
                || mervin::normalizePathKey(tab->canonicalPath()) != mervin::normalizePathKey(canonicalPath)
                || tab->isBusy() || tab->isClosing() || tab->hasUnsavedEdits()
                || !tab->viewer()->captureResumeState().inProgress.empty())
                continue;
            if (!canChangeTabs() || !tabChanges_.empty())
                return false;
        }
        removeTabAt(i);
        //: Status bar notice after automatic cleanup closes an unedited document tab
        //: because its file is confirmed deleted. This action does not delete any file.
        showStatusNotice(statusBar(), statusInfo_, tr("Tab closed. The file was deleted."), 5000);
    }
    return true;
}

void MainWindow::rememberClosedTab(TabPage *tab, int index)
{
    if (wm_ && tab && !tab->freshOpen())
        wm_->rememberClosedTab(tab->path(), tab->canonicalPath(), tabPaths(), index);
}

void MainWindow::rememberOpenTabs()
{
    if (!wm_ || !tabs_)
        return;
    // Record original tab positions before removing any tabs. Record the active tab last so it reopens first.
    const int cur = tabs_->currentIndex();
    for (int i = 0; i < tabs_->count(); ++i)
        if (i != cur)
            rememberClosedTab(qobject_cast<TabPage *>(tabs_->widget(i)), i);
    if (cur >= 0)
        rememberClosedTab(qobject_cast<TabPage *>(tabs_->widget(cur)), cur);
}

void MainWindow::closeAllTabs()
{
    mervin::CloseFlow::request(this, mervin::CloseFlow::Intent::AllTabs);
}

void MainWindow::reopenClosedTab()
{
    if (!wm_)
        return;
    // Show a status message only for an empty history; open failures already report their own error.
    wm_->reopenClosedTab(this, [window = QPointer<MainWindow>(this)](mervin::WindowManager::Reopen r) {
        if (window && r == mervin::WindowManager::Reopen::NothingToReopen)
            showStatusNotice(window->statusBar(), window->statusInfo_,
                             tr("No recently closed tab to reopen"), 3000);
    });
}

void MainWindow::showRecentPanel()
{
    recentActive_ = true;
    if (stack_)
        stack_->setCurrentIndex(0);
    if (wm_) {
        recentPanel_->setEntries(wm_->recentEntries());
        wm_->refreshRecent();
    }
    statusInfo_->setText(recentPanel_->statusSummary());
    updateRecentButton();
    setCommandBarMode(true);
    // Turn off the document shortcuts too, such as Ctrl+P and Ctrl+S, which would
    // otherwise act on the hidden document.
    setUiEnabled(currentViewer() != nullptr);
    recentPanel_->focusSearch();
}

void MainWindow::updateRecentButton()
{
    // Keep the toolbar selection and document tab appearance in sync.
    const auto setRecentActive = [this](QWidget *w) {
        if (!w || w->property("recentActive").toBool() == recentActive_)
            return;
        w->setProperty("recentActive", recentActive_);
        w->style()->unpolish(w);
        w->style()->polish(w);
        w->update();
    };
    setRecentActive(docTabBar_);
    if (recentBtn_)
        recentBtn_->setChecked(recentActive_);
    // The active-tab accent glyph depends on the same recent/document state, so
    // refresh it here too (covers switching to Recent, where no tab is active).
    updateTabGlyphs();
}

void MainWindow::setCommandBarMode(bool recentActive)
{
    // Keep document controls visible but disabled on Recent; action shortcuts are disabled separately.
    if (docControls_)
        docControls_->setEnabled(!recentActive);
    // The fit actions also own window shortcuts, which disabling their toolbar
    // parent alone does not disable.
    const bool fitEnabled = !recentActive && currentViewer() != nullptr;
    for (QAction *action : {fitPageAction_, fitWidthAction_, fitModeAction_})
        action->setEnabled(fitEnabled);
    syncFindToggle();
    syncOcrAction();
}

void MainWindow::syncOcrAction()
{
    if (!ocrAction_)
        return;
    ViewerWidget *v = recentActive_ ? nullptr : currentViewer();
    QSignalBlocker block(ocrAction_);
    ocrAction_->setEnabled(v != nullptr);
    ocrAction_->setChecked(v && v->ocrMode());
}

void MainWindow::syncFindToggle()
{
    // Checked while the current tab's find card is open. Recent has its own
    // search row, and the disabled button there must not look pressed.
    if (!findCardAction_)
        return;
    TabPage *t = currentTab();
    QSignalBlocker block(findCardAction_);
    findCardAction_->setChecked(!recentActive_ && t && t->findCard()->isOpen());
}

void MainWindow::updateStartPage()
{
    if (!stack_)
        return;
    const bool empty = tabCount() == 0;
    if (empty) {
        // No tabs - must show Recent.
        recentActive_ = true;
    }
    // If tabs exist and the user didn't explicitly click Recent, show the tab content.
    stack_->setCurrentIndex(recentActive_ ? 0 : 1);

    if (recentActive_) {
        if (wm_) {
            recentPanel_->setEntries(wm_->recentEntries());
            wm_->refreshRecent();
        }
    } else {
        if (contentSearch_)
            contentSearch_->cancel();
    }
    updateRecentButton();
    setCommandBarMode(recentActive_);
}

void MainWindow::updateForCurrentTab()
{
    // Record the active document after each tab change, once the window has tabs.
    if (wm_ && tabCount() > 0)
        wm_->updateSession();

    updateStartPage();

    // A busy tab's document is not usable until its operation ends, so nothing here
    // may read it. A tab that became busy while its sidebars showed it keeps them,
    // paused, and its page number and zoom show where the viewer stopped, disabled.
    if (TabPage *t = currentTab(); t && t->isBusy()) {
        ViewerWidget *v = t->viewer();
        wireCurrentViewer(nullptr);
        if (sidebarDoc_ != v->document())
            clearDocumentSidebars();
        if (thumbnailSidebar_)
            thumbnailSidebar_->setPaused(true);
        setUiEnabled(false);
        setWindowTitle(tr("%1 - Mervin PDF").arg(t->tabTitle()));
        if (recentActive_ && recentPanel_)
            statusInfo_->setText(recentPanel_->statusSummary());
        else
            statusInfo_->setText(QDir::toNativeSeparators(t->path()));
        updatePageLabels(v->currentPage() + 1, v->pageCount());
        syncZoomCombo(v);
        return;
    }
    if (thumbnailSidebar_)
        thumbnailSidebar_->setPaused(false);

    ViewerWidget *v = currentViewer();
    wireCurrentViewer(v);
    updateSidebars();
    refreshCommentsSidebar(); // reflect the current tab's annotations (if shown)
    setUiEnabled(v != nullptr);

    if (!v) {
        //: Window title. %1 is the name of the document shown.
        setWindowTitle(currentTab() ? tr("%1 - Mervin PDF").arg(currentTab()->tabTitle())
                                    : tr("Mervin PDF"));
        // No document: show the recent listing summary while the Recent view is
        // active, otherwise leave the status bar empty.
        if (recentActive_ && recentPanel_)
            statusInfo_->setText(recentPanel_->statusSummary());
        else
            statusInfo_->clear();
        if (pageEdit_)
            pageEdit_->clear();
        setPageCountText(QStringLiteral(" / 0 "));
        return;
    }

    updatePageLabels(v->currentPage() + 1, v->pageCount());
    syncZoomCombo(v);

    TabPage *t = currentTab();
    //: Window title. %1 is the name of the document shown.
    setWindowTitle(tr("%1 - Mervin PDF").arg(t->tabTitle()));
    statusInfo_->setText(QDir::toNativeSeparators(t->path()));
    v->setFocus();
}

void MainWindow::updatePageLabels(int current, int total)
{
    if (pageEdit_) {
        QSignalBlocker blocker(pageEdit_);
        pageEdit_->setText(current > 0 ? QString::number(current) : QString());
    }
    setPageCountText(QStringLiteral(" / %1 ").arg(total));
}

void MainWindow::setPageCountText(const QString &text)
{
    if (!pageCountLabel_ || pageCountLabel_->text() == text)
        return;
    const int width = pageCountLabel_->sizeHint().width();
    pageCountLabel_->setText(text);
    // A longer count can require horizontal scrolling in the command row.
    if (pageCountLabel_->sizeHint().width() != width)
        QTimer::singleShot(0, this, &MainWindow::updateToolBarLayout);
}

void MainWindow::syncZoomCombo(ViewerWidget *viewer)
{
    if (!zoomCombo_ || !viewer)
        return;
    QSignalBlocker blocker(zoomCombo_);
    switch (viewer->zoomMode()) {
    case ViewerWidget::ZoomMode::FitPage:
        zoomCombo_->setCurrentIndex(zoomCombo_->findData(QStringLiteral("fit-page")));
        break;
    case ViewerWidget::ZoomMode::FitWidth:
        zoomCombo_->setCurrentIndex(zoomCombo_->findData(QStringLiteral("fit-width")));
        break;
    case ViewerWidget::ZoomMode::Custom:
        zoomCombo_->setCurrentText(QStringLiteral("%1%").arg(qRound(viewer->scale() * 100)));
        break;
    }
}

void MainWindow::onPageEditReturn()
{
    bool ok = false;
    const int page = pageEdit_->text().toInt(&ok);
    if (ok)
        if (auto *v = currentViewer())
            v->goToPage(page - 1);
}

void MainWindow::onZoomComboActivated()
{
    ViewerWidget *v = currentViewer();
    if (!v)
        return;
    // Typed text that names an item (in any case) counts as that item. The current
    // index alone can't tell: typing a percentage leaves it on the previous item.
    const QString text = zoomCombo_->currentText().trimmed();
    const int item = zoomCombo_->findText(text, Qt::MatchFixedString);
    const QString mode = item >= 0 ? zoomCombo_->itemData(item).toString() : QString();
    if (mode == QLatin1String("fit-page")) {
        v->setZoomMode(ViewerWidget::ZoomMode::FitPage);
    } else if (mode == QLatin1String("fit-width")) {
        v->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
    } else {
        QString num = text;
        num.remove(QLatin1Char('%'));
        bool ok = false;
        const double pct = num.toDouble(&ok);
        if (ok && pct > 0)
            v->setScale(pct / 100.0);
    }
    // Hand focus back to the document so the zoom box does not keep a caret after
    // the value is committed (as the find card returns focus on Esc).
    v->setFocus();
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (commandScroll_ && watched == commandScroll_->viewport()
        && event->type() == QEvent::Resize)
        QTimer::singleShot(0, this, &MainWindow::updateToolBarLayout);
    // Zoom box: only allow editing (and thus a caret) while it actually holds
    // focus. See createDocControls for why this suppresses the stray blink.
    if (zoomCombo_ && watched == zoomCombo_->lineEdit()) {
        if (event->type() == QEvent::FocusIn) {
            zoomCombo_->lineEdit()->setReadOnly(false);
        } else if (event->type() == QEvent::FocusOut) {
            QLineEdit *le = zoomCombo_->lineEdit();
            le->deselect();
            le->setReadOnly(true);
        }
    }

    // Qt opens a tool button's menu from the button's near edge, so the main menu
    // would hang past the far end of a window that is not maximized. Line its far
    // edge up with the button instead, as browsers do with their menus, and keep it
    // on the button's screen, which for a window across two monitors need not be
    // the window's. The show event comes before the popup appears.
    if (moreButton_ && watched == moreButton_->menu() && event->type() == QEvent::Show) {
        auto *menu = static_cast<QWidget *>(watched);
        const QRect button(moreButton_->mapToGlobal(QPoint()), moreButton_->size());
        QScreen *screen = moreButton_->screen()->virtualSiblingAt(button.center());
        if (!screen)
            screen = moreButton_->screen();
        const QRect area = screen->availableGeometry();
        const int x = isRightToLeft() ? button.left() : button.right() + 1 - menu->width();
        menu->move(qMax(area.left(), qMin(x, area.right() + 1 - menu->width())), menu->y());
    }

    if (watched == docTabBar_ && event->type() == QEvent::MouseButtonRelease) {
        auto *me = static_cast<QMouseEvent *>(event);
        if (me->button() == Qt::MiddleButton) {
            const int idx = docTabBar_->tabAt(me->position().toPoint());
            if (idx >= 0) {
                closeTab(idx);
                return true;
            }
        }
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::toggleFullScreen(bool on)
{
    // The menu bar is hidden permanently (its entries live in the ⋯ toolbar
    // button), so only the window state changes here.
    if (on)
        showFullScreen();
    else
        showNormal();
}

void MainWindow::toggleAlwaysOnTop(bool on)
{
    setWindowFlag(Qt::WindowStaysOnTopHint, on);
    show(); // re-show is required after changing window flags
}

void MainWindow::openSettings(SettingsDialog::Page page)
{
    settings_ = mervin::Settings::load();

    SettingsDialog::UpdateInfo updates;
    mervin::Updater *updater = mervin::Updater::instance();
    if (updater) {
        updates.checkAvailable = true;
        updates.ready = updater->ready();
        updates.canSelfUpdate = updater->canSelfUpdate();
        updates.storeManaged = updater->storeManaged();
        updates.lastCheck = mervin::Updater::lastCheck();
    }
    SettingsDialog dlg(settings_, updates, page, this);
    const QPointer<MainWindow> self(this);
    settingsDialog_ = &dlg;
    if (updater) {
        connect(&dlg, &SettingsDialog::checkForUpdatesRequested, updater,
                &mervin::Updater::checkNow);
        // Also when the date is read at start, which a dialog opened right away misses.
        connect(updater, &mervin::Updater::lastCheckChanged, &dlg,
                &SettingsDialog::setLastUpdateCheck);
        connect(updater, &mervin::Updater::initialized, &dlg, [&dlg, updater] {
            SettingsDialog::UpdateInfo info;
            info.checkAvailable = true;
            info.ready = updater->ready();
            info.canSelfUpdate = updater->canSelfUpdate();
            info.storeManaged = updater->storeManaged();
            info.lastCheck = mervin::Updater::lastCheck();
            dlg.setUpdateInfo(info);
        });
    }
    // Another window can change automatic updates while this dialog is open.
    // Keep the checkbox current so OK does not write the old value back.
    if (wm_)
        connect(wm_, &mervin::WindowManager::autoUpdateChanged, &dlg, &SettingsDialog::setAutoUpdate);
    // Apply and OK both arrive here. Cancel keeps what an earlier Apply changed.
    // A failed save keeps the dialog open, so it can't restart into a language
    // that wasn't stored.
    connect(&dlg, &SettingsDialog::applyRequested, this,
            [this, &dlg](const mervin::Settings &next) {
                QString error;
                if (!applySettings(next, &error))
                    dlg.reportSaveFailure(error);
            });
    dlg.exec();
    if (!self)
        return;
    // A native close request can dismiss Settings inside its event loop. Keep
    // ordinary close operations queued until this call has unwound the dialog.
    settingsDialog_.clear();
    postTabChanges();
    // A new UI language takes effect at startup, so OK or Apply with one restarts
    // Mervin. Queued: the restart closes this window, which is still in this call.
    if (dlg.result() == QDialog::Accepted && dlg.restartNeeded() && wm_) {
        mervin::WindowManager *wm = wm_;
        QMetaObject::invokeMethod(wm, [wm] { wm->restart(); }, Qt::QueuedConnection);
    }
}

bool MainWindow::applySettings(const mervin::Settings &next, QString *saveError)
{
    // settings_ follows broadcasts and earlier Apply actions while Settings is
    // open, so it holds the values in effect now.
    const mervin::Settings before = settings_;
    // Keep this window's save baseline: `next` carries the one from when Settings
    // opened, and a value set back after an earlier Apply would not be written.
    settings_.assignValues(next);
    if (!settings_.save(saveError)) {
        // Nothing changes until the save works. Settings stays open with the
        // change pending, and a later save of this copy must not write it.
        settings_ = before;
        return false;
    }
    if (wm_)
        wm_->applyMemorySettings(settings_.unloadInactiveMinutes, settings_.closeToTray);
    else
        applyMemorySettings(settings_.unloadInactiveMinutes, settings_.closeToTray);
    // Keep the More-menu toggle in sync and push the highlight setting to every
    // open tab (it is window/app-wide, like the menu toggle does).
    if (highlightFormFieldsAction_) {
        QSignalBlocker block(highlightFormFieldsAction_);
        highlightFormFieldsAction_->setChecked(settings_.highlightFormFields);
    }
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *tp = qobject_cast<TabPage *>(tabs_->widget(i)))
            tp->viewer()->setHighlightFormFields(settings_.highlightFormFields);
    // New marks in every window's open tabs take the new colour and author.
    if (settings_.annotationColor != before.annotationColor
        || settings_.annotationAuthor != before.annotationAuthor) {
        if (wm_)
            wm_->setAnnotationDefaults(settings_.annotationColor, settings_.annotationAuthor);
        else
            applyAnnotationDefaultsToTabs();
    }
    // Apply global theme changes through WindowManager; its scheduled refresh reads the saved accent.
    if (settings_.colorScheme != before.colorScheme && wm_)
        wm_->setColorScheme(settings_.colorScheme);
    else if (settings_.accentColor != before.accentColor)
        mervin::Theme::applyApp(); // rebuild the app-wide sheet for every window + dialog
    // Document theme is global: route a change through the WindowManager so every
    // window re-applies it (the broadcast also re-tints this window's tabs).
    if (settings_.documentTheme != before.documentTheme) {
        if (wm_) {
            wm_->setDocumentTheme(settings_.documentTheme);
        } else {
            syncComfortButton();
            applyDocumentThemeToViewers();
        }
    }
    // Auto update too: the other windows' settings copies and the Updater (which
    // drops a downloaded update when switched off) follow the broadcast.
    if (settings_.autoUpdate != before.autoUpdate && wm_)
        wm_->setAutoUpdate(settings_.autoUpdate);
    if (wm_
        && (settings_.recentVisibleCount != before.recentVisibleCount
            || settings_.recentRetention != before.recentRetention
            || settings_.recentKeepMissing != before.recentKeepMissing))
        wm_->applyRecentSettings(settings_.recentVisibleCount, settings_.recentRetention,
                                 settings_.recentKeepMissing);
    // The default search scope applies to every window's Recent page now.
    if (settings_.recentSearchScope != before.recentSearchScope) {
        if (wm_)
            wm_->setRecentSearchScope(settings_.recentSearchScope);
        else
            recentPanel_->setDefaultScope(
                mervin::RecentSearchField::scopeFromSetting(settings_.recentSearchScope));
    }

    // The current document takes the new defaults, but only those that changed:
    // re-applying an unchanged default zoom would throw away the zoom the user
    // set on this document whenever another setting is applied.
    if (auto *v = currentViewer()) {
        if (settings_.pageMode != before.pageMode || settings_.twoPageSpread != before.twoPageSpread) {
            ViewLayout::Mode lm;
            lm.scroll = (settings_.pageMode == QLatin1String("single")) ? ViewLayout::Scroll::Single
                                                                        : ViewLayout::Scroll::Continuous;
            lm.spread = settings_.twoPageSpread;
            v->setLayoutMode(lm);
        }
        if (settings_.defaultZoom != before.defaultZoom)
            applyZoom(v, settings_.defaultZoom);
        v->setMeasureSnap(settings_.measurementSnap);
        v->setAutoFormFill(settings_.autoFormFill);
    }
    return true;
}

void MainWindow::applyAnnotationDefaultsToTabs()
{
    const QColor color(settings_.annotationColor);
    const QString author = TabPage::resolvedAnnotAuthor(settings_.annotationAuthor);
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *tp = qobject_cast<TabPage *>(tabs_->widget(i))) {
            if (color.isValid())
                tp->viewer()->setMarkupColor(color); // new default for new marks/notes
            tp->viewer()->setAnnotAuthor(author);    // who new comments are from
        }
}

void MainWindow::applyZoom(ViewerWidget *viewer, const QString &zoom)
{
    if (zoom == QLatin1String("fit-width")) {
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
    } else if (zoom == QLatin1String("fit-page")) {
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
    } else {
        bool ok = false;
        const double pct = zoom.toDouble(&ok);
        if (ok && pct > 0)
            viewer->setScale(pct / 100.0);
        else
            viewer->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
    }
}

void MainWindow::applySettingsToViewer(ViewerWidget *viewer)
{
    if (!viewer)
        return;
    ViewLayout::Mode lm;
    lm.scroll = (settings_.pageMode == QLatin1String("single")) ? ViewLayout::Scroll::Single
                                                                : ViewLayout::Scroll::Continuous;
    lm.spread = settings_.twoPageSpread;
    viewer->setLayoutMode(lm);
    viewer->setPageTheme(computeDocumentPageTheme());
    viewer->setMeasureSnap(settings_.measurementSnap);
    viewer->setHighlightFormFields(settings_.highlightFormFields);
    viewer->setAutoFormFill(settings_.autoFormFill);
    applyZoom(viewer, settings_.defaultZoom);
}

mervin::ViewState MainWindow::captureViewState(ViewerWidget *viewer) const
{
    mervin::ViewState st;
    if (!viewer)
        return st;
    const ViewerWidget::ScrollAnchor anchor = viewer->scrollAnchor();
    st.page = anchor.page; // page under the viewport top-left - the resume anchor
    st.rotation = viewer->rotation();
    st.scale = viewer->scale();
    st.offsetX = anchor.fracX; // exact spot within that page
    st.offsetY = anchor.fracY;
    switch (viewer->zoomMode()) {
    case ViewerWidget::ZoomMode::FitPage:
        st.zoomMode = QStringLiteral("fit-page");
        break;
    case ViewerWidget::ZoomMode::Custom:
        st.zoomMode = QStringLiteral("custom");
        break;
    case ViewerWidget::ZoomMode::FitWidth:
        st.zoomMode = QStringLiteral("fit-width");
        break;
    }
    return st;
}

void MainWindow::applyViewStateToViewer(ViewerWidget *viewer, const mervin::ViewState &state)
{
    if (!viewer)
        return;
    viewer->setRotation(state.rotation);
    if (state.zoomMode == QLatin1String("fit-page"))
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
    else if (state.zoomMode == QLatin1String("custom"))
        viewer->setScale(state.scale);
    else
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
    // Last, so it anchors within the final layout. Restores the exact scroll spot
    // (page + within-page fraction) and stays sticky across the open-time re-fit.
    viewer->restorePageScrollFraction(state.page, state.offsetX, state.offsetY);
}

bool MainWindow::applyViewState(const QString &canonicalPath, const mervin::ViewState &state)
{
    const int idx = indexOfPath(canonicalPath);
    if (idx < 0)
        return false;
    auto *t = qobject_cast<TabPage *>(tabs_->widget(idx));
    if (!t || !t->viewer())
        return false;
    t->setSavedViewState(state);
    return true;
}

void MainWindow::saveTabViewState(TabPage *tab)
{
    if (!wm_ || !tab || !tab->viewer() || tab->freshOpen())
        return;
    wm_->saveViewState(tab->canonicalPath(), tab->capturedViewState());
}

void MainWindow::saveAllViewStates()
{
    if (!wm_ || !tabs_)
        return;
    QList<QPair<QString, mervin::ViewState>> states;
    for (int i = 0; i < tabs_->count(); ++i)
        if (auto *t = qobject_cast<TabPage *>(tabs_->widget(i)); t && !t->freshOpen())
            states.append({t->canonicalPath(), t->capturedViewState()});
    wm_->saveViewStates(states);
}

void MainWindow::wireCurrentViewer(ViewerWidget *v)
{
    // Connect only the current viewer, so a tab moved to another window stops
    // updating this window's toolbar and starts updating its new home's.
    for (const QMetaObject::Connection &c : viewerConns_)
        QObject::disconnect(c);
    viewerConns_.clear();
    // The toolbar's search button shows whether this tab's find card is open.
    syncFindToggle();
    if (TabPage *t = currentTab())
        viewerConns_ << connect(t->findCard(), &mervin::FindCard::openChanged, this,
                                &MainWindow::syncFindToggle);
    syncOcrAction();
    if (!v)
        return;
    viewerConns_ << connect(v, &ViewerWidget::ocrModeChanged, this, &MainWindow::syncOcrAction);
    viewerConns_ << connect(v, &ViewerWidget::pageChanged, this,
                            [this](int current, int total) { updatePageLabels(current, total); });
    viewerConns_ << connect(v, &ViewerWidget::scaleChanged, this,
                            [this, v](double) { syncZoomCombo(v); });
    viewerConns_ << connect(v, &ViewerWidget::zoomModeChanged, this,
                            [this, v](ViewerWidget::ZoomMode) { syncZoomCombo(v); });
    // Track live layout changes as well as tab switches: newly applied defaults arrive after
    // updateForCurrentTab.
    viewerConns_ << connect(v, &ViewerWidget::layoutModeChanged, this,
                            [this, v](ViewLayout::Mode) { syncViewActions(v); });
    viewerConns_ << connect(v, &ViewerWidget::ocrRegionSelected, this,
                            &MainWindow::onOcrRegionSelected);
    // Measuring tool: handle calibration, keep the action's check + status bar in
    // sync with the viewer (e.g. when Esc exits measure mode).
    viewerConns_ << connect(v, &ViewerWidget::calibrationLineDrawn, this,
                            &MainWindow::onCalibrationLineDrawn);
    viewerConns_ << connect(v, &ViewerWidget::setScaleRequested, this,
                            &MainWindow::onSetScaleRequested);
    viewerConns_ << connect(v, &ViewerWidget::measureModeChanged, this, [this](bool on) {
        if (measureAction_ && measureAction_->isChecked() != on) {
            QSignalBlocker block(measureAction_);
            measureAction_->setChecked(on);
        }
        if (!on && statusInfo_)
            updateForCurrentTab(); // restore the path text in the status bar
    });
    // Switching to the standard pointer (Esc or the panel's cursor toggle) leaves
    // a stale measurement readout in the status bar; restore the document path.
    // (Disabling the tool entirely is handled by measureModeChanged above.)
    viewerConns_ << connect(v, &ViewerWidget::measureCursorActiveChanged, this, [this](bool active) {
        if (!active && statusInfo_) {
            if (TabPage *t = currentTab())
                statusInfo_->setText(QDir::toNativeSeparators(t->path()));
        }
    });
    viewerConns_ << connect(v, &ViewerWidget::measurementReadout, this, [this](const QString &t) {
        if (statusInfo_ && !t.isEmpty())
            statusInfo_->setText(t);
    });
    // Form filling: keep the Fill-Forms toggle in sync (e.g. Esc leaves the tool),
    // and refresh the Save button's enabled state when a field is filled.
    viewerConns_ << connect(v, &ViewerWidget::formModeChanged, this, [this](bool on) {
        if (formAction_ && formAction_->isChecked() != on) {
            QSignalBlocker block(formAction_);
            formAction_->setChecked(on);
        }
    });
    viewerConns_ << connect(v, &ViewerWidget::formEditsChanged, this,
                            [this] { updateForCurrentTab(); });
    // Annotations: keep the Highlight / Comment toggles in sync (e.g. Esc leaves
    // the tool), refresh the Save state when a mark is added/edited, and refresh
    // the comments list when the annotation set changes.
    viewerConns_ << connect(v, &ViewerWidget::commentToolEnabledChanged, this, [this](bool on) {
        if (commentAction_ && commentAction_->isChecked() != on) {
            QSignalBlocker block(commentAction_);
            commentAction_->setChecked(on);
        }
    });
    viewerConns_ << connect(v, &ViewerWidget::annotEditsChanged, this,
                            [this] { updateForCurrentTab(); });
    viewerConns_ << connect(v, &ViewerWidget::queryDataChanged, this, [this] { updateSidebars(); });
    viewerConns_ << connect(v, &ViewerWidget::outlineChanged, this, [this, v] {
        if (outlineSidebar_) outlineSidebar_->setOutline(v->outline());
    });
    viewerConns_ << connect(v, &ViewerWidget::annotationsChanged, this,
                            [this] { refreshCommentsSidebar(); });
    // Persist the last-used markup style when the user picks it in the Comment
    // panel (mirrors highlightFormFieldsAction_ - settings_ is the authoritative
    // in-memory copy, so a later closeEvent save won't clobber it). The default
    // colour is no longer a panel control; it lives in Settings.
    if (TabPage *tab = currentTab()) {
        if (mervin::AnnotPanel *ap = tab->annotPanel()) {
            viewerConns_ << connect(ap, &mervin::AnnotPanel::highlightStyleChanged, this,
                                    [this](mervin::AnnotType t) {
                                        settings_.annotationStyle =
                                            t == mervin::AnnotType::Underline
                                                ? QStringLiteral("underline")
                                            : t == mervin::AnnotType::StrikeOut
                                                ? QStringLiteral("strikeout")
                                                : QStringLiteral("highlight");
                                        settings_.save();
                                    });
        }
    }
    viewerConns_ << connect(v, &ViewerWidget::contextMenuRequested, this,
                            [this](const QPoint &globalPos, int page) {
                                QMenu menu(this);
                                // Copy appears only when text is selected.
                                ViewerWidget *vw = currentViewer();
                                if (vw && vw->hasSelection()) {
                                    menu.addAction(copyAction_);
                                    menu.addSeparator();
                                }
                                if (vw && vw->hasAnnotationSupport())
                                    menu.addAction(commentAction_);
                                menu.addAction(ocrAction_);
                                menu.addAction(measureAction_);
                                if (vw && vw->hasFormFields())
                                    menu.addAction(formAction_);
                                menu.addSeparator();
                                menu.addAction(rotateLeftAction_);
                                menu.addAction(rotateRightAction_);
                                // The clicked page alone, through Extract Pages
                                // so the name, overwrite and password handling
                                // are the dialog's own.
                                QAction *savePage = nullptr;
                                if (page >= 0) {
                                    menu.addSeparator();
                                    savePage = menu.addAction(
                                        mervin::icons::glyph(mervin::icons::Glyph::ExtractPages,
                                                             mervin::Theme::iconInk(palette())),
                                        //: Context menu item: save the clicked page as a new PDF.
                                        tr("Save Page As"));
                                }
                                // Four of these rows are the ☰ menu's own actions
                                // and are already hint-less; without this the two
                                // Rotate rows would be the only ones still
                                // carrying a "Ctrl+Shift+…" column.
                                hideShortcutHints(&menu);
                                // The menu runs its own event loop, in which another
                                // document can take the view. The menu then closes,
                                // since its rows act on the document on screen and its
                                // page belongs to the document clicked.
                                const QPointer<TabPage> clicked(currentTab());
                                connect(tabs_, &QTabWidget::currentChanged, &menu,
                                        [this, &menu, clicked] {
                                            if (currentTab() != clicked)
                                                menu.close();
                                        });
                                QAction *chosen = menu.exec(globalPos);
                                // Opened once the menu has closed, not from inside it.
                                if (savePage && chosen == savePage && clicked
                                    && currentTab() == clicked)
                                    pagesDialog(mervin::ExtractPlan::Mode::Extract, page);
                            });
    // Reflect this viewer's current measure state in the toolbar toggle.
    if (measureAction_) {
        QSignalBlocker block(measureAction_);
        measureAction_->setChecked(v->measureToolEnabled());
    }
    // Reflect this viewer's form-fill state (and seed its highlight setting).
    v->setHighlightFormFields(settings_.highlightFormFields);
    if (formAction_) {
        QSignalBlocker block(formAction_);
        formAction_->setChecked(v->formMode());
    }
    if (commentAction_) {
        QSignalBlocker block(commentAction_);
        commentAction_->setChecked(v->commentToolEnabled());
    }
    viewerConns_ << connect(v, &ViewerWidget::pageChanged, this, [this](int current, int) {
        if (thumbnailSidebar_)
            thumbnailSidebar_->setCurrentPage(current - 1); // current is 1-based
    });
}

void MainWindow::createSidebars()
{
    // Qt puts tabified dock switchers along the bottom by default. Keep the
    // navigation panels aligned with other app tabs by placing their tab strip
    // above the active sidebar instead.
    setTabPosition(Qt::LeftDockWidgetArea, QTabWidget::North);

    // Sidebars stay in the left panel. Omitting DockWidgetMovable and
    // DockWidgetFloatable prevents moving them over the document or detaching
    // them, while the close button remains available.
    const QDockWidget::DockWidgetFeatures sidebarFeatures =
        QDockWidget::DockWidgetClosable;

    outlineSidebar_ = new mervin::OutlineSidebar(this);
    //: Side panel title: the document's table of contents (bookmarks).
    outlineDock_ = new QDockWidget(tr("Outline"), this);
    outlineDock_->setObjectName(QStringLiteral("outlineDock")); // for saveState/restoreState
    outlineDock_->setAllowedAreas(Qt::LeftDockWidgetArea);
    outlineDock_->setFeatures(sidebarFeatures);
    outlineDock_->setWidget(outlineSidebar_);
    addDockWidget(Qt::LeftDockWidgetArea, outlineDock_);
    outlineDock_->hide(); // collapsible; off by default
    connect(outlineSidebar_, &mervin::OutlineSidebar::pageSelected, this, [this](int p) {
        if (auto *v = currentViewer())
            v->goToPage(p);
    });

    thumbnailSidebar_ = new mervin::ThumbnailSidebar(engine_, this);
    //: Side panel title: small page previews.
    thumbnailDock_ = new QDockWidget(tr("Thumbnails"), this);
    thumbnailDock_->setObjectName(QStringLiteral("thumbnailDock"));
    thumbnailDock_->setAllowedAreas(Qt::LeftDockWidgetArea);
    thumbnailDock_->setFeatures(sidebarFeatures);
    thumbnailDock_->setWidget(thumbnailSidebar_);
    addDockWidget(Qt::LeftDockWidgetArea, thumbnailDock_);
    thumbnailDock_->hide();
    tabifyDockWidget(thumbnailDock_, outlineDock_); // stack the two as tabs
    connect(thumbnailSidebar_, &mervin::ThumbnailSidebar::pageSelected, this, [this](int p) {
        if (auto *v = currentViewer())
            v->goToPage(p);
    });

    commentsSidebar_ = new mervin::CommentsSidebar(this);
    //: Side panel title (noun, plural): the list of the document's comments.
    commentsDock_ = new QDockWidget(tr("Comments"), this);
    commentsDock_->setObjectName(QStringLiteral("commentsDock")); // for saveState/restoreState
    commentsDock_->setAllowedAreas(Qt::LeftDockWidgetArea);
    commentsDock_->setFeatures(sidebarFeatures);
    commentsDock_->setWidget(commentsSidebar_);
    addDockWidget(Qt::LeftDockWidgetArea, commentsDock_);
    commentsDock_->hide(); // collapsible; off by default
    tabifyDockWidget(outlineDock_, commentsDock_); // stack with outline/thumbnails
    connect(commentsSidebar_, &mervin::CommentsSidebar::annotationActivated, this,
            [this](int page, int id) {
                if (auto *v = currentViewer())
                    v->revealAnnotation(page, id);
            });
    // Populate the list the moment the dock is shown (it's kept empty while hidden
    // to avoid enumerating every page's annotations on open).
    connect(commentsDock_, &QDockWidget::visibilityChanged, this, [this](bool visible) {
        if (visible)
            refreshCommentsSidebar();
        else if (auto *viewer = currentViewer())
            viewer->stopAnnotationListing();
    });
}

void MainWindow::refreshCommentsSidebar()
{
    if (!commentsSidebar_ || !commentsDock_ || !commentsDock_->isVisible())
        return; // only enumerate when the panel is actually shown
    // A busy tab's list stays as it is, or empty after a switch to the tab.
    if (TabPage *t = currentTab(); t && t->isBusy())
        return;
    ViewerWidget *v = currentViewer();
    commentsSidebar_->setAnnotations(v ? v->allAnnotations() : std::vector<mervin::Annotation>{});
}

void MainWindow::updateSidebars()
{
    ViewerWidget *v = currentViewer();
    mervin::Document *doc = v ? v->document() : nullptr;
    const auto outline = v ? &v->outline() : nullptr;
    if (doc != sidebarDoc_) { // only rebuild when the document actually changes
        sidebarDoc_ = doc;
        if (outlineSidebar_)
            outlineSidebar_->setOutline(outline ? *outline : std::vector<mervin::OutlineItem>{});
        if (thumbnailSidebar_)
            thumbnailSidebar_->setDocument(doc);
    }
    if (v && thumbnailSidebar_)
        thumbnailSidebar_->setCurrentPage(v->currentPage());
}

namespace {
QStringList languageCodes(const QList<mervin::TessdataManager::Model> &models)
{
    QStringList codes;
    for (const mervin::TessdataManager::Model &model : models)
        codes << model.code;
    return codes;
}
} // namespace

void MainWindow::onOcrRegionSelected(int pageNo, const QRectF &pageRect)
{
    listThenRecognize(pageNo, pageRect, /*offered=*/false);
}

void MainWindow::listThenRecognize(int pageNo, const QRectF &pageRect, bool offered)
{
    // The installed languages are read off the UI thread, as the profile can be on
    // a share that stopped answering. OCR goes on once they are known, for the
    // newest request only, if its document is still the one shown and the answer
    // came soon enough that the user still waits for it.
    const quint64 request = ++ocrRequest_;
    QElapsedTimer asked;
    asked.start();
    mervin::TessdataManager::listModels(
        this, [this, viewer = QPointer<ViewerWidget>(currentViewer()), pageNo, pageRect, request,
               asked, offered](const QList<mervin::TessdataManager::Model> &models) {
            if (request == ocrRequest_ && asked.elapsed() < kOcrLanguagesWaitMs && viewer
                && !recentActive_ && viewer == currentViewer() && viewer->document())
                recognizeRegion(pageNo, pageRect, languageCodes(models), offered);
        });
}

void MainWindow::recognizeRegion(int pageNo, const QRectF &pageRect, const QStringList &installed,
                                 bool offered)
{
    const OperationScope operation(this);
    ViewerWidget *v = currentViewer();
    if (!v || !v->document())
        return;

    // Settings in another window may have changed the default since this window
    // loaded its copy.
    settings_.ocrDefaultLanguage = mervin::Settings::load().ocrDefaultLanguage;

    if (installed.isEmpty()) {
        if (offered)
            return; // the language manager was open and none was added
        const auto choice = QMessageBox::question(
            //: Message box title. OCR is optical character recognition.
            this, tr("OCR Selection"),
            tr("No OCR language data is installed.\n\nOpen the language manager to add a "
               "language (e.g. English)?"),
            QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
        if (choice != QMessageBox::Yes)
            return;

        mervin::ManageLanguagesDialog manager(settings_.ocrDefaultLanguage, this);
        manager.exec();
        settings_.ocrDefaultLanguage = manager.defaultLanguage();
        settings_.save();
        listThenRecognize(pageNo, pageRect, /*offered=*/true);
        return;
    }

    // Shared with the recognition, which nothing waits for: closing the popup leaves
    // one stuck reading a page from a drive that stopped answering behind.
    const auto ocr = std::make_shared<mervin::OcrService>(engine_);
    mervin::OcrPopup popup(installed, settings_.ocrDefaultLanguage, this);

    mervin::background::SerialQueue worker;
    std::shared_ptr<std::atomic<bool>> canceled;
    const auto lifetime = v->document()->lifetime();
    const QString tessdata = mervin::TessdataManager::directory();
    auto recognize = [&](const QStringList &langs) {
        if (canceled)
            canceled->store(true);
        worker.clear();
        canceled = std::make_shared<std::atomic<bool>>(false);
        popup.setRawText(tr("Recognizing…"));
        worker.add([ocr, target = QPointer<QObject>(&popup), token = canceled, langs, lifetime,
                    tessdata, pageNo, pageRect] {
            if (token->load())
                return;
            QString error;
            const QString text = ocr->recognize(lifetime, pageNo, pageRect, langs,
                                                tessdata, &error, token.get());
            mervin::background::post(target, [target, token, text, error] {
                //: Shown in place of the recognised text. %1 is the error message.
                const QString failed = tr("[OCR failed: %1]");
                if (!token->load())
                    static_cast<mervin::OcrPopup *>(target.data())
                        ->setRawText(error.isEmpty() ? text : failed.arg(error));
            });
        });
    };

    connect(&popup, &mervin::OcrPopup::recognizeRequested, this,
            [&](const QStringList &langs) { recognize(langs); });
    connect(&popup, &mervin::OcrPopup::manageLanguagesRequested, this,
            [this, &popup] {
                const QString selected = popup.selectedLanguages().value(0);
                const QString previousDefault = settings_.ocrDefaultLanguage;
                mervin::ManageLanguagesDialog manager(previousDefault, this);
                manager.exec();

                settings_.ocrDefaultLanguage = manager.defaultLanguage();
                settings_.save();
                mervin::TessdataManager::listModels(
                    &popup, [this, &popup, selected, previousDefault](
                                const QList<mervin::TessdataManager::Model> &models) {
                        const QStringList refreshed = languageCodes(models);
                        const QString preferred = settings_.ocrDefaultLanguage != previousDefault
                                || !refreshed.contains(selected)
                            ? settings_.ocrDefaultLanguage
                            : selected;
                        popup.refreshLanguages(refreshed, preferred);
                    });
            });

    recognize(popup.selectedLanguages());
    popup.exec();
    if (canceled)
        canceled->store(true);
}

void MainWindow::toggleMeasure(bool on)
{
    auto *t = currentTab();
    if (!t || t->isBusy()) {
        if (measureAction_ && measureAction_->isChecked()) {
            QSignalBlocker block(measureAction_);
            measureAction_->setChecked(false);
        }
        return;
    }
    ViewerWidget *v = t->viewer();
    if (on && v->document() && v->document()->measurementsUnreadable()) {
        // Saves keep measurements Mervin could not read, so it offers no new ones.
        if (measureAction_) {
            QSignalBlocker block(measureAction_);
            measureAction_->setChecked(false);
        }
        const QString title = tr("Measure");
        //: Shown when the user chooses Measure on a PDF whose saved measurements Mervin
        //: cannot read, because they are too large or stored in a form it does not
        //: accept. Mervin keeps them unchanged when it saves, so it offers no measuring.
        const QString text = tr("Mervin cannot read this file's measurements. Measuring is "
                                "off so that they stay unchanged.");
        const QPointer<QMessageBox> box(
            new QMessageBox(QMessageBox::Information, title, text, QMessageBox::Ok, this));
        box->setObjectName(QStringLiteral("measureUnreadable"));
        box->setWindowModality(Qt::WindowModal); // other windows stay usable
        box->exec();
        delete box.data(); // a Quit in another window may already have deleted its parent
        return;
    }
    if (on)
        v->setOcrMode(false); // measure and OCR are mutually exclusive
    v->setMeasureMode(on);    // emits measureModeChanged -> panel show/hide + action sync
}

void MainWindow::toggleForms(bool on)
{
    auto *t = currentTab();
    if (!t || t->isBusy()) {
        if (formAction_ && formAction_->isChecked()) {
            QSignalBlocker block(formAction_);
            formAction_->setChecked(false);
        }
        return;
    }
    ViewerWidget *v = t->viewer();
    if (on) {
        v->setOcrMode(false);     // forms, measure and OCR are mutually exclusive
        v->setMeasureMode(false);
    }
    v->setFormMode(on); // emits formModeChanged -> action sync
}

void MainWindow::toggleComment(bool on)
{
    ViewerWidget *v = currentViewer();
    if (!v) {
        if (commentAction_ && commentAction_->isChecked()) {
            QSignalBlocker block(commentAction_);
            commentAction_->setChecked(false);
        }
        return;
    }
    // Opens/closes the Comment window; it docks beside the measure panel and both
    // can be open at once (only the single active gesture is exclusive).
    v->setCommentToolEnabled(on);
}

void MainWindow::onCalibrationLineDrawn(int pageNo, double lengthPoints)
{
    auto *t = currentTab();
    ViewerWidget *v = currentViewer();
    if (!t || !v)
        return;
    const mervin::MeasurePanel *panel = t->measurePanel();
    const mervin::MeasureUnit unit =
        panel ? panel->unit() : mervin::MeasureUnit::Millimeter;
    mervin::CalibrationDialog dlg(mervin::CalibrationDialog::Mode::Calibrate, lengthPoints, unit,
                                  this);
    if (dlg.exec() == QDialog::Accepted) {
        const mervin::MeasureScale s = dlg.result();
        if (s.valid())
            v->setPageScaleOverride(pageNo, s);
    } else if (!v->pageHasScale(pageNo)) {
        // Cancelled with still no usable scale: the drawn line is discarded and no
        // measurement is kept (a measurement without a scale isn't valid). Re-arm
        // calibration so the next drawn line prompts for the scale again.
        v->beginCalibration();
    } else {
        // Cancelled a manual recalibration on an already-scaled page: just resume
        // measuring with the existing scale.
        v->cancelCalibration();
    }
}

void MainWindow::onSetScaleRequested(int pageNo)
{
    auto *t = currentTab();
    ViewerWidget *v = currentViewer();
    if (!t || !v)
        return;
    const mervin::MeasurePanel *panel = t->measurePanel();
    const mervin::MeasureUnit unit = panel ? panel->unit() : mervin::MeasureUnit::Millimeter;
    mervin::CalibrationDialog dlg(mervin::CalibrationDialog::Mode::SetScale, 0.0, unit, this);
    if (dlg.exec() == QDialog::Accepted) {
        const mervin::MeasureScale s = dlg.result();
        if (s.valid())
            v->setPageScaleOverride(pageNo, s);
    }
    // Cancel is a no-op: the page keeps whatever scale it already had.
}

mervin::TabPage *MainWindow::releaseTab(int index)
{
    auto *t = qobject_cast<TabPage *>(tabs_->widget(index));
    if (!t)
        return nullptr;
    unwireTabLifecycle(t);
    {
        const QScopedValueRollback<bool> removing(removingTab_, true);
        tabs_->removeTab(index); // does NOT delete the page; fires currentChanged
    }
    syncDocTabBar();
    t->setParent(nullptr);   // detach from the old tab widget before re-homing
    updateForCurrentTab();   // re-wire to the new current tab / show start page
    if (wm_)
        wm_->updateSession();
    return t;
}

void MainWindow::adoptTab(mervin::TabPage *page, int atIndex)
{
    if (!page)
        return;
    wireTabLifecycle(page);
    recentActive_ = false;
    scheduleCurrentResume();
    const int idx = (atIndex >= 0 && atIndex <= tabs_->count())
                        ? tabs_->insertTab(atIndex, page, page->tabTitle())
                        : tabs_->addTab(page, page->tabTitle());
    tabs_->setTabToolTip(idx, QDir::toNativeSeparators(page->path()));
    tabs_->setCurrentIndex(idx); // fires currentChanged -> wires viewer here
    syncDocTabBar();
    updateForCurrentTab();
    if (wm_)
        wm_->updateSession();
}

void MainWindow::onTabDetachRequested(int index, const QPoint &globalPos)
{
    if (wm_)
        wm_->detachTab(this, index, globalPos);
}

void MainWindow::onTabMergeRequested(mervin::DetachableTabBar *source, int sourceIndex,
                                     int targetIndex)
{
    if (!source)
        return;
    auto *srcWin = qobject_cast<MainWindow *>(source->window());
    if (srcWin == this) {
        // Dropped back onto its own bar: a reorder. The insertion index counts
        // the dragged tab, so shift the destination when moving rightwards.
        int dest = (sourceIndex < targetIndex) ? targetIndex - 1 : targetIndex;
        dest = qBound(0, dest, tabs_->count() - 1);
        if (sourceIndex >= 0 && dest != sourceIndex) {
            tabs_->tabBar()->moveTab(sourceIndex, dest);
            syncDocTabBar(); // the QDrag path didn't move the visible bar - refresh it
        }
        return;
    }
    if (wm_)
        wm_->mergeTab(srcWin, sourceIndex, this, targetIndex);
}

void MainWindow::syncViewActions(ViewerWidget *viewer)
{
    // Off on the Recent view too, also when the hidden document's layout changes.
    const bool has = viewer != nullptr && !recentActive_;
    // The document theme is a global radio group (always available); only the
    // per-document page-layout actions hinge on having an open viewer here.
    for (QAction *a : {continuousAction_, singleAction_, twoPageAction_})
        a->setEnabled(has);
    if (!has)
        return;

    // Mode actions use triggered() (not toggled()), so setChecked won't re-fire.
    // The two axes are set independently - the spread check never disturbs the
    // scroll radio group, which is the whole point of keeping them apart.
    const ViewLayout::Mode lm = viewer->layoutMode();
    if (lm.scroll == ViewLayout::Scroll::Single)
        singleAction_->setChecked(true);
    else
        continuousAction_->setChecked(true);
    twoPageAction_->setChecked(lm.spread);
}
