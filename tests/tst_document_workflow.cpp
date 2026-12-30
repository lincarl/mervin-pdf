#include "TestWaits.h"
#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "io/AppFiles.h"
#include "io/Background.h"
#include "ocr/TessdataManager.h"
#include "dialogs/ExtractDialog.h"
#include "dialogs/SettingsDialog.h"
#include "render/AnnotModel.h"
#include "render/FormModel.h"
#include "render/MeasureContent.h"
#include "recent/RecentStore.h"
#include "render/RenderEngine.h"
#include "render/DocumentSearch.h"
#include "security/MeasureExport.h"
#include "session/SessionStore.h"
#include "ui/DetachableTabBar.h"
#include "ui/MainWindow.h"
#include "ui/MeasurePanel.h"
#include "ui/TabPage.h"
#include "ui/FindCard.h"
#include "ui/ThemeTokens.h"
#include "ui/Theme.h"
#include "ui/ViewerWidget.h"

#include <QAction>
#include <QComboBox>
#include <QCheckBox>
#include <QContextMenuEvent>
#include <QDateTime>
#include <QDialog>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMap>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPointer>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScopeGuard>
#include <QScreen>
#include <QStyleOptionToolButton>
#include <QSignalSpy>
#include <QSignalBlocker>
#include <QScrollBar>
#include <QSemaphore>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QWindow>
#include <QtTest>

#include <algorithm>
#include <atomic>
#include <functional>
#include <memory>
#include <optional>

using namespace mervin;

namespace {

// Wait for this suite's search results without dispatching their queued GUI callbacks.
class SearchDeliveries
{
public:
    SearchDeliveries()
    {
        DocumentSearch::testing::observe([queued = queued_](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::CompletionQueued)
                queued->release();
        });
    }
    ~SearchDeliveries() { DocumentSearch::testing::observe({}); }
    bool wait() { return queued_->tryAcquire(1, 10000); }
private:
    std::shared_ptr<QSemaphore> queued_ = std::make_shared<QSemaphore>();
};

// The viewer's editor of the form field showing `value`, once it has one.
QLineEdit *fieldEditor(ViewerWidget &viewer, const QString &value)
{
    QLineEdit *field = nullptr;
    const bool shown = QTest::qWaitFor([&] {
        for (auto *line : viewer.viewport()->findChildren<QLineEdit *>(Qt::FindDirectChildrenOnly)) {
            if (line->text() == value)
                field = line;
        }
        return field != nullptr;
    }, 5000);
    return shown ? field : nullptr;
}

// Writes a one-page PDF (300 x 300 points unless `mediaBox` says otherwise) with Helvetica as /F1, the page content
// `content`, the annotations `annots` written into the page's /Annots array, and the form
// fields `fields`. `objects` follow as objects 6 on, such as widgets and appearance streams.
bool writeFormPdf(const QString &path, const QByteArray &content, const QByteArray &annots,
                  const QByteArray &fields, const QList<QByteArray> &objects,
                  const QByteArray &mediaBox = "[0 0 300 300]")
{
    const auto stream = [](const QByteArray &dictionary, const QByteArray &data) {
        return "<< " + dictionary + " /Length " + QByteArray::number(data.size()) + " >>\nstream\n"
               + data + "\nendstream";
    };
    QList<QByteArray> bodies;
    bodies << "<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [" + fields + "] /DA (/F1 12 Tf 0 g) "
              "/DR << /Font << /F1 3 0 R >> >> >> >>";
    bodies << "<< /Type /Pages /Kids [4 0 R] /Count 1 >>";
    bodies << "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>";
    bodies << "<< /Type /Page /Parent 2 0 R /MediaBox " + mediaBox + " /Resources << /Font << /F1 3 0 R >> >> "
              "/Contents 5 0 R /Annots [" + annots + "] >>";
    bodies << stream("", content);
    bodies += objects;
    QByteArray pdf = "%PDF-1.7\n";
    QList<qsizetype> offsets;
    for (int i = 0; i < bodies.size(); ++i) {
        offsets << pdf.size();
        pdf += QByteArray::number(i + 1) + " 0 obj\n" + bodies[i] + "\nendobj\n";
    }
    const qsizetype xref = pdf.size();
    pdf += "xref\n0 " + QByteArray::number(bodies.size() + 1) + "\n0000000000 65535 f \n";
    for (const qsizetype offset : offsets)
        pdf += QByteArray::number(offset).rightJustified(10, '0') + " 00000 n \n";
    pdf += "trailer\n<< /Size " + QByteArray::number(bodies.size() + 1) + " /Root 1 0 R >>\nstartxref\n"
           + QByteArray::number(xref) + "\n%%EOF\n";
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(pdf) == pdf.size();
}

// An appearance stream for a field `width` points wide that shows `text` at 2 points in.
QByteArray fieldAppearance(const QByteArray &text, int width)
{
    const QByteArray data = "/Tx BMC BT /F1 12 Tf 2 5 Td (" + text + ") Tj ET EMC";
    return "<< /Type /XObject /Subtype /Form /BBox [0 0 " + QByteArray::number(width)
           + " 20] /Resources << /Font << /F1 3 0 R >> >> /Length " + QByteArray::number(data.size())
           + " >>\nstream\n" + data + "\nendstream";
}

// What the viewer paints itself, without its form editors.
QImage ownPaint(ViewerWidget &viewer)
{
    QWidget *viewport = viewer.viewport();
    const qreal ratio = viewport->devicePixelRatioF();
    QImage image(viewport->size() * ratio, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(ratio);
    image.fill(Qt::black);
    viewport->render(&image, QPoint(), QRegion(), QWidget::DrawWindowBackground);
    return image;
}

// A Letter page with "Cedar" printed at its bottom left and a 20-point high field at its
// top right, whose top edge is `fieldTop` points up the page and whose value is "Cedar":
// match 1 is the printed word, match 2 the field's.
bool writeCornersPdf(const QString &path, int fieldTop = 760)
{
    const QByteArray rect = "/Rect [470 " + QByteArray::number(fieldTop - 20) + " 590 "
                            + QByteArray::number(fieldTop) + "]";
    return writeFormPdf(path, "BT /F1 12 Tf 40 40 Td (Cedar) Tj ET", "6 0 R", "6 0 R",
                        {"<< /Type /Annot /Subtype /Widget /FT /Tx /T (corner) /V (Cedar) /F 4 "
                         + rect + " /AP << /N 7 0 R >> >>",
                         fieldAppearance("Cedar", 120)},
                        "[0 0 612 792]");
}

// The bounds of what `step` changes in the viewer's own paint within `area`, such as a
// highlight that Next turns from the current match's colour to the others'.
QRect paintChange(ViewerWidget &viewer, const QRect &area, const std::function<void()> &step)
{
    const QImage before = ownPaint(viewer);
    step();
    const QImage after = ownPaint(viewer);
    const qreal ratio = before.devicePixelRatio();
    QRect bounds;
    for (int y = 0; y < before.height(); ++y) {
        for (int x = 0; x < before.width(); ++x) {
            const QPoint at(static_cast<int>(x / ratio), static_cast<int>(y / ratio));
            if (area.contains(at) && before.pixel(x, y) != after.pixel(x, y))
                bounds |= QRect(at, QSize(1, 1));
        }
    }
    return bounds;
}

// The find card sits in the viewport's bottom-right corner, with the insets of `usual`.
bool cardInTheCorner(const QWidget *card, const QRect &usual)
{
    const QRect at = card->geometry();
    return at.right() == usual.right()
           && card->parentWidget()->height() - 1 - at.bottom() == usual.top();
}

// Steps with Next until match `number` (1-based) is current.
bool goToMatch(ViewerWidget &viewer, int number)
{
    for (int step = 0; step < viewer.matchCount() && viewer.currentMatchNumber() != number; ++step)
        viewer.findNext();
    return viewer.currentMatchNumber() == number;
}

// Loads what the app saved, once its background writes are done.
bool loadSaved(SessionStore &store)
{
    return mervin::appfiles::flush(10000) && store.load();
}

bool loadSaved(RecentStore &store, const QString &file)
{
    return mervin::appfiles::flush(10000) && store.load(file);
}

// The files of a window's tabs, in tab order.
QStringList tabFiles(const MainWindow &window)
{
    QStringList files;
    for (const QString &path : window.tabPaths())
        files << QFileInfo(path).fileName();
    return files;
}

// Unload every tab of `window` except the one on screen, as after half an hour
// in the background.
void unloadBackgroundTabs(MainWindow &window)
{
    window.updateDocumentActivity(0, 30);
    window.updateDocumentActivity(31 * 60 * 1000, 30);
    QVERIFY(QTest::qWaitFor([&] {
        for (const auto *tab : window.findChildren<TabPage *>())
            if (tab->isUnloading())
                return false;
        return true;
    }, 10000));
}

// The documents WindowManager::restoreSession decides to reopen, once it calls back.
QStringList restoredSession(WindowManager &manager)
{
    std::optional<QStringList> restored;
    manager.restoreSession([&restored](const QStringList &paths) { restored = paths; });
    // A share that does not answer is given up on after kRestoreWaitMs.
    if (!QTest::qWaitFor([&] { return restored.has_value(); }, 30000))
        return {QStringLiteral("restoreSession did not call back")};
    return *restored;
}

// The outcome of a Ctrl+Shift+T press, once its file check has answered.
WindowManager::Reopen reopened(WindowManager &manager, MainWindow *into)
{
    std::optional<WindowManager::Reopen> outcome;
    manager.reopenClosedTab(into, [&outcome](WindowManager::Reopen r) { outcome = r; });
    if (!QTest::qWaitFor([&] { return outcome.has_value(); }, 30000))
        qWarning("reopenClosedTab did not answer");
    return outcome.value_or(WindowManager::Reopen::Failed);
}

// Counts the events of one type sent to qApp while it is installed as a filter.
class EventCounter : public QObject
{
public:
    EventCounter(QEvent::Type type, int *count) : type_(type), count_(count) {}

    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == type_ && watched == qApp)
            ++*count_;
        return false;
    }

private:
    QEvent::Type type_;
    int *count_;
};

} // namespace

// Checks window commands, tab ownership, session persistence and retained document edits.
class TstDocumentWorkflow : public QObject
{
    Q_OBJECT
public:
    TstDocumentWorkflow()
    {
        // Native file dialogs cannot be driven from a test, and on Windows they do
        // not run its timers.
        QApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
        connect(&dialogs_, &QTimer::timeout, this, [this] {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box)
                return;
            if (answers_.isEmpty()) {
                unexpectedDialogs_.append(box->windowTitle() + ": " + box->text());
                box->reject();
            } else if (auto *button = box->button(answers_.takeFirst())) {
                clicked_.append(button->text());
                button->click();
            } else {
                unexpectedDialogs_.append("Missing expected button: " + box->text());
                box->reject();
            }
        });
    }

private slots:
    void init()
    {
        QVERIFY(mervin::appfiles::flush(10000)); // the previous test's writes land first
        profile_ = std::make_unique<QTemporaryDir>();
        QVERIFY(profile_->isValid());
        ConfigPaths::setOverrideDir(profile_->path());
        Settings settings;
        settings.autoUpdate = false;
        QVERIFY(settings.save());
        answers_.clear();
        clicked_.clear();
        unexpectedDialogs_.clear();
        dialogs_.start(10);
    }
    void cleanup()
    {
        dialogs_.stop();
        QVERIFY(mervin::appfiles::flush(10000));
        ConfigPaths::setOverrideDir({});
        QVERIFY2(unexpectedDialogs_.isEmpty(), qPrintable(unexpectedDialogs_.join('\n')));
        QVERIFY(answers_.isEmpty());
    }
    // An OS accent change arrives as QEvent::ThemeChange, with no scheme change.
    // The manager reapplies the theme, so the new accent reaches the stylesheet.
    void themeChangeReappliesTheTheme()
    {
        WindowManager manager;
        const auto clearSheet = qScopeGuard([] { qApp->setStyleSheet(QString()); });
        QVERIFY(!qApp->styleSheet().isEmpty());
        qApp->setStyleSheet(QString());
        QEvent change(QEvent::ThemeChange);
        QCoreApplication::sendEvent(qApp, &change);
        QTRY_VERIFY(!qApp->styleSheet().isEmpty());
    }
    // Plasma's platform theme reports an accent change by replacing the whole
    // application palette. The manager puts its own palette back, once.
    void foreignPaletteIsReplaced()
    {
        WindowManager manager;
        const auto clearSheet = qScopeGuard([] { qApp->setStyleSheet(QString()); });
        const QPalette applied = qApp->palette();
        const QColor foreign = theme::isDark(applied) ? QColor(0x20, 0x20, 0x20) : QColor(0xee, 0xee, 0xee);
        qApp->setPalette(QPalette(foreign));
        QTRY_COMPARE(qApp->palette().color(QPalette::Window), applied.color(QPalette::Window));

        // Its own palette changes must not schedule another round.
        int changes = 0;
        const auto counter = std::make_unique<EventCounter>(QEvent::ApplicationPaletteChange, &changes);
        qApp->installEventFilter(counter.get());
        QTest::qWait(300);
        QCOMPARE(changes, 0);
    }
    // About and Keyboard Shortcuts open Settings on their own page, and OK only
    // re-applies the viewing defaults that changed: OK on About must not throw
    // away the zoom the user set on the open document.
    void settingsOkKeepsTheViewUnlessItsDefaultsChanged()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        ViewerWidget *viewer = window.findChild<TabPage *>()->viewer();
        viewer->setScale(1.75);
        QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::Custom);

        SettingsDialog::Page seen = SettingsDialog::Page::General;
        auto acceptSettings = [&](std::function<void(SettingsDialog *)> edit) {
            QTimer::singleShot(0, this, [&seen, edit] {
                auto *dialog = qobject_cast<SettingsDialog *>(QApplication::activeModalWidget());
                QVERIFY(dialog);
                seen = dialog->currentPage();
                edit(dialog);
                dialog->accept();
            });
        };

        acceptSettings([](SettingsDialog *) {});
        QVERIFY(QMetaObject::invokeMethod(&window, "showAbout"));
        QCOMPARE(seen, SettingsDialog::Page::About);
        QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::Custom);
        QCOMPARE(viewer->scale(), 1.75);

        acceptSettings([](SettingsDialog *) {});
        QVERIFY(QMetaObject::invokeMethod(&window, "showShortcuts"));
        QCOMPARE(seen, SettingsDialog::Page::Shortcuts);
        QCOMPARE(viewer->scale(), 1.75);

        // A changed default zoom does reach the open document.
        acceptSettings([](SettingsDialog *dialog) {
            for (QComboBox *combo : dialog->findChildren<QComboBox *>())
                if (const int fitPage = combo->findData(QStringLiteral("fit-page")); fitPage >= 0)
                    combo->setCurrentIndex(fitPage);
        });
        QVERIFY(QMetaObject::invokeMethod(&window, "openSettings"));
        QCOMPARE(seen, SettingsDialog::Page::General);
        QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::FitPage);
        QCOMPARE(Settings::load().defaultZoom, QStringLiteral("fit-page"));
    }

    void compactOpenButtonKeepsSeparateClickTargets_data()
    {
        QTest::addColumn<QString>("scheme");
        QTest::addColumn<bool>("rightToLeft");
        QTest::newRow("light-ltr") << QStringLiteral("light") << false;
        QTest::newRow("dark-ltr") << QStringLiteral("dark") << false;
        QTest::newRow("light-rtl") << QStringLiteral("light") << true;
        QTest::newRow("dark-rtl") << QStringLiteral("dark") << true;
    }

    // A click on the icon opens the file picker, while its separate arrow opens the menu.
    void compactOpenButtonKeepsSeparateClickTargets()
    {
        QFETCH(QString, scheme);
        QFETCH(bool, rightToLeft);
        const QString originalSheet = qApp->styleSheet();
        const QPalette originalPalette = qApp->palette();
        const auto restoreTheme = qScopeGuard([&] {
            qApp->setPalette(originalPalette);
            qApp->setStyleSheet(originalSheet);
        });
        Settings settings = Settings::load();
        settings.colorScheme = scheme;
        QVERIFY(settings.save());
        QVERIFY(mervin::appfiles::flush(10000));
        Theme::applyApp();
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setLayoutDirection(rightToLeft ? Qt::RightToLeft : Qt::LeftToRight);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        auto *open = window.findChild<QToolButton *>(QStringLiteral("openButton"));
        auto *recent = window.findChild<QToolButton *>(QStringLiteral("recentButton"));
        QVERIFY(open && recent);
        QAction *action = open->defaultAction();
        QVERIFY(action && open->menu());
        // Exercise the width fallback independently of the test machine's desktop size.
        action->setText(QString(window.screen()->availableGeometry().width(), QLatin1Char('W')));
        QEvent changed(QEvent::FontChange);
        QCoreApplication::sendEvent(&window, &changed);
        QTRY_COMPARE(open->toolButtonStyle(), Qt::ToolButtonIconOnly);
        QCoreApplication::processEvents();
        // Observe dispatch without opening a platform-owned file picker in this test.
        QObject::disconnect(action, nullptr, &window, nullptr);
        QSignalSpy opened(action, &QAction::triggered);
        QSignalSpy menus(open->menu(), &QMenu::aboutToShow);
        QStyleOptionToolButton option;
        option.initFrom(open);
        option.features = QStyleOptionToolButton::MenuButtonPopup | QStyleOptionToolButton::HasMenu;
        const QRect menu = open->style()->subControlRect(
            QStyle::CC_ToolButton, &option, QStyle::SC_ToolButtonMenu, open);
        const int iconEdge = recent->width() / 2 + open->iconSize().width() / 2 - 1
                           + (rightToLeft ? menu.width() : 0);
        // Also close an incorrectly opened menu so a regression reports a failure instead of hanging.
        QTimer::singleShot(50, open->menu(), &QMenu::hide);
        QTest::mouseClick(open, Qt::LeftButton, Qt::NoModifier,
                          QPoint(iconEdge, open->height() / 2));
        QCOMPARE(opened.count(), 1);
        QCOMPARE(menus.count(), 0);
        QTimer::singleShot(50, open->menu(), &QMenu::hide);
        QTest::mouseClick(open, Qt::LeftButton, Qt::NoModifier, menu.center());
        QCOMPARE(opened.count(), 1);
        QCOMPARE(menus.count(), 1);
    }

    // Each fit button always selects its own preset. Home keeps the keyboard toggle.
    void fitButtonsSelectTheirOwnModes()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(1000, 800);
        window.show();

        const auto actionFor = [&window](QKeySequence shortcut) -> QAction * {
            for (QAction *action : window.findChildren<QAction *>())
                if (action->shortcut() == shortcut)
                    return action;
            return nullptr;
        };
        const auto buttonFor = [&window](QAction *action) -> QToolButton * {
            for (QToolButton *button : window.findChildren<QToolButton *>())
                if (button->defaultAction() == action)
                    return button;
            return nullptr;
        };
        QAction *page = actionFor(QKeySequence(Qt::CTRL | Qt::Key_1));
        QAction *width = actionFor(QKeySequence(Qt::CTRL | Qt::Key_2));
        QAction *toggle = actionFor(QKeySequence(Qt::Key_Home));
        QVERIFY(page);
        QVERIFY(width);
        QVERIFY(toggle);
        QToolButton *pageButton = buttonFor(page);
        QToolButton *widthButton = buttonFor(width);
        QVERIFY(pageButton);
        QVERIFY(widthButton);
        QVERIFY(pageButton != widthButton);
        QVERIFY(!buttonFor(toggle));
        for (QAction *action : {page, width, toggle}) {
            QVERIFY(window.actions().contains(action));
            QVERIFY(!action->isEnabled());
        }
        QVERIFY(!pageButton->isEnabled());
        QVERIFY(!widthButton->isEnabled());

        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        auto *viewer = tab->viewer();
        viewer->setZoomEaseMs(0);
        for (QToolButton *button : {pageButton, widthButton}) {
            QVERIFY(button->isEnabled());
            viewer->setScale(1.75);
            QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::Custom);
            const auto mode = button == pageButton ? ViewerWidget::ZoomMode::FitPage
                                                   : ViewerWidget::ZoomMode::FitWidth;
            QTest::mouseClick(button, Qt::LeftButton);
            QCOMPARE(viewer->zoomMode(), mode);
            const double scale = viewer->scale();
            QTest::mouseClick(button, Qt::LeftButton);
            QCOMPARE(viewer->zoomMode(), mode);
            QCOMPARE(viewer->scale(), scale);
        }
        toggle->trigger();
        QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::FitPage);
        toggle->trigger();
        QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::FitWidth);

        auto *recent = window.findChild<QToolButton *>(QStringLiteral("recentButton"));
        auto *bar = window.findChild<QTabBar *>(QStringLiteral("docTabBar"));
        QVERIFY(recent);
        QVERIFY(bar);
        QTest::mouseClick(recent, Qt::LeftButton);
        QVERIFY(recent->isChecked());
        for (QAction *action : {page, width, toggle}) {
            QVERIFY(!action->isEnabled());
            action->trigger();
            QCOMPARE(viewer->zoomMode(), ViewerWidget::ZoomMode::FitWidth);
        }
        QVERIFY(!pageButton->isEnabled());
        QVERIFY(!widthButton->isEnabled());
        QTest::mouseClick(bar, Qt::LeftButton, Qt::NoModifier, bar->tabRect(0).center());
        QVERIFY(!recent->isChecked());
        QVERIFY(pageButton->isEnabled());
        QVERIFY(widthButton->isEnabled());
        QVERIFY(toggle->isEnabled());
    }

    void fillFormsButtonReflectsTheVisibleDocument()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FORM_PDF)));
        auto *viewer = window.findChild<ViewerWidget *>();
        auto *recent = window.findChild<QToolButton *>(QStringLiteral("recentButton"));
        auto *bar = window.findChild<QTabBar *>(QStringLiteral("docTabBar"));
        QToolButton *fill = nullptr;
        const QKeySequence shortcut(Qt::CTRL | Qt::SHIFT | Qt::Key_F);
        for (auto *button : window.findChildren<QToolButton *>())
            if (button->defaultAction() && button->defaultAction()->shortcut() == shortcut)
                fill = button;
        QVERIFY(viewer && recent && bar && fill);
        QVERIFY(fill->isChecked());
        QTest::mouseClick(fill, Qt::LeftButton);
        QVERIFY(!viewer->formMode());
        QTest::mouseClick(fill, Qt::LeftButton);
        QVERIFY(viewer->formMode());

        QTest::mouseClick(recent, Qt::LeftButton);
        QVERIFY(recent->isChecked());
        QVERIFY(!fill->isEnabled());
        QVERIFY(!fill->isChecked());

        QTest::mouseClick(bar, Qt::LeftButton, Qt::NoModifier, bar->tabRect(0).center());
        QVERIFY(viewer->formMode());
        QVERIFY(fill->isEnabled());
        QVERIFY(fill->isChecked());

        QTest::mouseClick(bar, Qt::MiddleButton, Qt::NoModifier, bar->tabRect(0).center());
        QTRY_COMPARE(window.tabCount(), 0);
        QVERIFY(recent->isChecked());
        QVERIFY(!fill->isEnabled());
        QVERIFY(!fill->isChecked());
    }

    // Save Page As in a page's right-click menu opens Extract Pages with the
    // clicked page as its one row. The gaps between pages offer no such item.
    void savePageAsSeedsExtractWithTheClickedPage()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(900, 700);
        window.show(); // laid out, but never on screen
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF))); // 4 pages
        ViewerWidget *viewer = window.findChild<TabPage *>()->viewer();
        QTRY_VERIFY(viewer->viewport()->height() > 200);
        viewer->setScale(0.3); // several pages on screen at once

        // A point on a page other than the current one, and one in the gap
        // around the pages.
        QMap<int, QPoint> pointOn;
        QPoint offPage(-1, -1);
        const QSize area = viewer->viewport()->size();
        for (int y = 0; y < area.height(); y += 4)
            for (int x = 0; x < area.width(); x += 4) {
                const int page = viewer->pageUnder({x, y});
                if (page >= 0 && !pointOn.contains(page))
                    pointOn.insert(page, {x, y});
                if (page < 0 && offPage.x() < 0)
                    offPage = {x, y};
            }
        QVERIFY(offPage.x() >= 0);
        int target = -1;
        for (auto it = pointOn.cbegin(); it != pointOn.cend(); ++it)
            if (it.key() != viewer->currentPage())
                target = it.key();
        QVERIFY2(target >= 0, "only the current page is on screen");

        // Answer the menu, then the Extract dialog, as they appear.
        QStringList menuItems;
        QString seeded;
        bool choose = false;
        QTimer driver;
        connect(&driver, &QTimer::timeout, this, [&] {
            if (auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget())) {
                menuItems.clear();
                QAction *savePage = nullptr;
                for (QAction *a : menu->actions()) {
                    menuItems << a->text();
                    if (a->text() == QStringLiteral("Save Page As"))
                        savePage = a;
                }
                if (choose && savePage) {
                    menu->setActiveAction(savePage);
                    QTest::keyClick(menu, Qt::Key_Return);
                } else {
                    menu->close();
                }
            } else if (auto *dialog = qobject_cast<ExtractDialog *>(QApplication::activeModalWidget())) {
                const auto rows = dialog->findChildren<QLineEdit *>(QStringLiteral("extractRowSpec"));
                seeded = rows.size() == 1 ? rows.first()->text() : QStringLiteral("rows: %1").arg(rows.size());
                dialog->reject();
            }
        });
        driver.start(10);

        auto rightClick = [&](QPoint at) {
            QContextMenuEvent event(QContextMenuEvent::Mouse, at, viewer->viewport()->mapToGlobal(at));
            QApplication::sendEvent(viewer->viewport(), &event);
        };

        rightClick(offPage);
        QVERIFY(!menuItems.isEmpty());
        QVERIFY(!menuItems.contains(QStringLiteral("Save Page As")));

        // The row holds the clicked page, not the one the toolbar shows.
        choose = true;
        rightClick(pointOn.value(target));
        QVERIFY(menuItems.contains(QStringLiteral("Save Page As")));
        QTRY_COMPARE(seeded, QString::number(target + 1));
        driver.stop();
    }

    // A page's right-click menu closes when another document takes the view while
    // it is open, as when another instance opens a file. Its rows would act on the
    // document on screen, and Save Page As would save a page of that document.
    void pageMenuClosesWhenAnotherDocumentTakesTheView()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString clicked = root.filePath(QStringLiteral("clicked.pdf"));
        const QString other = root.filePath(QStringLiteral("other.pdf"));
        for (const QString &path : {clicked, other})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.resize(900, 700);
        window.show(); // laid out, but never on screen
        QVERIFY(mervin::testing::openAndWait(window, clicked));
        ViewerWidget *viewer = window.findChild<TabPage *>()->viewer();
        QTRY_VERIFY(viewer->viewport()->height() > 200);
        QPoint onPage(-1, -1);
        const QSize area = viewer->viewport()->size();
        for (int y = 0; y < area.height() && onPage.x() < 0; y += 4)
            for (int x = 0; x < area.width() && onPage.x() < 0; x += 4)
                if (viewer->pageUnder({x, y}) >= 0)
                    onPage = {x, y};
        QVERIFY(onPage.x() >= 0);

        // Open the other file while the menu is up, then choose Save Page As if the
        // menu is still there.
        bool chooseFirst = false;
        bool opened = false;
        bool menuStayed = false;
        QString extractFor;
        const auto choose = [](QMenu *menu) {
            for (QAction *a : menu->actions())
                if (a->text() == QStringLiteral("Save Page As"))
                    menu->setActiveAction(a);
            QTest::keyClick(menu, Qt::Key_Return);
        };
        QTimer driver;
        connect(&driver, &QTimer::timeout, this, [&] {
            if (auto *dialog = qobject_cast<ExtractDialog *>(QApplication::activeModalWidget())) {
                extractFor = QFileInfo(window.currentTabPath()).fileName();
                dialog->reject();
                return;
            }
            auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (!menu || opened)
                return;
            if (chooseFirst)
                choose(menu);
            opened = window.openFile(other);
            menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            menuStayed = menu != nullptr;
            if (menu)
                choose(menu);
        });
        driver.start(10);
        const auto rightClick = [&] {
            QContextMenuEvent event(QContextMenuEvent::Mouse, onPage, viewer->viewport()->mapToGlobal(onPage));
            QApplication::sendEvent(viewer->viewport(), &event);
        };
        rightClick();
        QVERIFY(opened);
        QVERIFY(!menuStayed);
        QCOMPARE(extractFor, QString());
        QCOMPARE(QFileInfo(window.currentTabPath()).fileName(), QStringLiteral("other.pdf"));

        // The other document can also take the view after Save Page As is chosen,
        // before the menu's event loop has ended.
        QVERIFY(window.focusTabIfOpen(clicked));
        chooseFirst = true;
        opened = false;
        rightClick();
        driver.stop();
        QVERIFY(opened);
        QCOMPARE(extractFor, QString());
        QCOMPARE(QFileInfo(window.currentTabPath()).fileName(), QStringLiteral("other.pdf"));
    }

    // Extract and Delete copy pages from the file on disk. Their window says that
    // unsaved changes are left out, also for edits that a document kept while it
    // was unloaded, which the viewer no longer counts once it is reloaded.
    void pageToolsNoteEditsKeptWhileUnloaded()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("edited.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);

        QStringList summaries;
        QPointer<ExtractDialog> answered;
        QTimer driver;
        connect(&driver, &QTimer::timeout, this, [&] {
            if (auto *dialog = qobject_cast<ExtractDialog *>(QApplication::activeModalWidget())) {
                if (answered == dialog)
                    return;
                answered = dialog;
                summaries << dialog->findChild<QLabel *>(QStringLiteral("extractSummary"))->text();
                dialog->reject();
            }
        });
        driver.start(10);
        const QString note = QStringLiteral("Unsaved changes are not included.");
        QVERIFY(QMetaObject::invokeMethod(&window, "extractPagesOp"));
        QTRY_COMPARE(summaries.size(), 1);
        QVERIFY(!summaries.last().contains(note));

        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("Kept edit")) >= 0); }));
        QVERIFY(mervin::testing::suspendAndWait(*tab));
        QString error;
        QVERIFY2(tab->resume(&error), qPrintable(error));
        QVERIFY(!tab->viewer()->hasUnsavedEdits());
        QVERIFY(tab->hasUnsavedEdits());
        for (const char *op : {"extractPagesOp", "deletePagesOp"}) {
            const qsizetype before = summaries.size();
            QVERIFY(QMetaObject::invokeMethod(&window, op));
            QTRY_COMPARE(summaries.size(), before + 1);
            QVERIFY2(summaries.last().contains(note), qPrintable(summaries.last()));
        }
        QCOMPARE(summaries.size(), 3);
        driver.stop();
    }

    // A tab whose original was deleted reloads its edits from the recovery copy.
    // Save as Copy rescues them under a new name, and still refuses the
    // original's own name, also when it is spelled through a linked folder.
    void saveAsCopyWorksAfterTheOriginalIsDeleted()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        QVERIFY(root.mkpath(QStringLiteral("real")));
#ifdef Q_OS_WIN
        const QString folder = root.filePath(QStringLiteral("real"));
#else
        const QString folder = root.filePath(QStringLiteral("link"));
        QVERIFY(QFile::link(root.filePath(QStringLiteral("real")), folder));
#endif
        const QString original = folder + QStringLiteral("/attachment.pdf"); // as opened
        const QString resolved = root.filePath(QStringLiteral("real/attachment.pdf"));
        const QString copy = root.filePath(QStringLiteral("rescued.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), resolved));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, original));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("Rescued edit")) >= 0); }));
        QVERIFY(mervin::testing::suspendAndWait(*tab));
        QVERIFY(QFile::remove(original));
        QString error;
        QVERIFY2(tab->resume(&error), qPrintable(error));

        // Type the name into the save dialog, as a user would.
        QString chosen;
        QTimer picker;
        connect(&picker, &QTimer::timeout, this, [&] {
            auto *dialog = qobject_cast<QFileDialog *>(QApplication::activeModalWidget());
            auto *name = dialog ? dialog->findChild<QLineEdit *>(QStringLiteral("fileNameEdit")) : nullptr;
            if (!name)
                return;
            name->setText(QDir::toNativeSeparators(chosen));
            QMetaObject::invokeMethod(dialog, "accept", Qt::DirectConnection);
        });
        picker.start(10);

        chosen = copy;
        answers_.append(QMessageBox::No); // "Open it now?"
        QVERIFY(QMetaObject::invokeMethod(&window, "saveAsCopy"));
        QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && answers_.isEmpty(), 10000);
        auto saved = engine.openDocument(copy);
        QVERIFY(saved);
        const auto notes = AnnotModel(*saved).pageAnnots(0);
        QCOMPARE(notes.size(), 1u);
        QCOMPARE(notes.front().contents, QStringLiteral("Rescued edit"));

        for (const QString &name : {original, resolved}) {
            chosen = name;
            answers_.append(QMessageBox::Ok); // "Choose a different file name"
            QVERIFY(QMetaObject::invokeMethod(&window, "saveAsCopy"));
            QTRY_VERIFY_WITH_TIMEOUT(tab->isUsable() && answers_.isEmpty(), 10000);
            QVERIFY2(!QFileInfo::exists(resolved), qPrintable(name));
        }
        picker.stop();
        QCOMPARE(clicked_.size(), 3);
    }

    // Document actions and their shortcuts, such as Ctrl+S, Ctrl+P and Ctrl+A, are
    // off on the Recent view, and Ctrl+S also on a tab whose document is not loaded.
    // Saving such a tab without edits does nothing, even when its file is gone.
    void documentShortcutsNeedTheDocumentOnScreen()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        const auto action = [&](QKeySequence::StandardKey key) -> QAction * {
            for (QAction *a : window.findChildren<QAction *>())
                if (a->shortcuts().contains(QKeySequence(key)))
                    return a;
            return nullptr;
        };
        QAction *save = action(QKeySequence::Save);
        QAction *print = action(QKeySequence::Print);
        QAction *selectAll = action(QKeySequence::SelectAll);
        QAction *measure = nullptr;
        QAction *singlePage = nullptr;
        for (QAction *a : window.findChildren<QAction *>()) {
            if (a->shortcut() == QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_M))
                measure = a;
            if (a->text().remove(QLatin1Char('&')) == QStringLiteral("Single Page Scroll"))
                singlePage = a;
        }
        const QList<QAction *> documentActions{save, print, selectAll, measure, singlePage};
        for (QAction *a : documentActions) {
            QVERIFY(a);
            QVERIFY2(a->isEnabled(), qPrintable(a->text()));
        }

        auto *recent = window.findChild<QToolButton *>(QStringLiteral("recentButton"));
        auto *bar = window.findChild<QTabBar *>(QStringLiteral("docTabBar"));
        QVERIFY(recent);
        QVERIFY(bar);
        QTest::mouseClick(recent, Qt::LeftButton);
        for (QAction *a : documentActions)
            QVERIFY2(!a->isEnabled(), qPrintable(a->text()));
        // A layout change of the hidden document, as from Settings, keeps them off.
        tab->viewer()->setLayoutMode({ViewLayout::Scroll::Single, true});
        QVERIFY(!singlePage->isEnabled());
        QTest::mouseClick(bar, Qt::LeftButton, Qt::NoModifier, bar->tabRect(0).center());
        for (QAction *a : documentActions)
            QVERIFY2(a->isEnabled(), qPrintable(a->text()));

        QVERIFY(tab->suspend());
        QVERIFY(QFile::remove(path));
        QSignalSpy resumed(tab, &TabPage::resumeFinished);
        tab->resumeAsync();
        QTRY_COMPARE_WITH_TIMEOUT(resumed.size(), 1, 10000);
        QVERIFY(tab->isSuspended());
        QVERIFY(!save->isEnabled());
        // No "cannot open" box, which the dialog handler would report.
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QVERIFY(tab->isSuspended());
    }

    // OCR goes on once the installed languages are listed, but not after the user
    // switched to the Recent view meanwhile. With no language installed, it would
    // ask to add one, which the dialog handler reports.
    void ocrDoesNotGoOnOverTheRecentView()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("ocr.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        window.setAttribute(Qt::WA_DontShowOnScreen);
        window.show();
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto entered = std::make_shared<QSemaphore>();
        auto release = std::make_shared<QSemaphore>();
        mervin::TessdataManager::runInFolder([entered, release] {
            entered->release();
            release->tryAcquire(1, 10000);
        });
        const auto unblock = qScopeGuard([release] { release->release(); });
        QVERIFY(entered->tryAcquire(1, 5000));
        QVERIFY(QMetaObject::invokeMethod(&window, "onOcrRegionSelected", Q_ARG(int, 0),
                                          Q_ARG(QRectF, QRectF(10, 10, 100, 40))));
        auto *recent = window.findChild<QToolButton *>(QStringLiteral("recentButton"));
        QVERIFY(recent);
        QTest::mouseClick(recent, Qt::LeftButton);
        release->release();
        QTRY_VERIFY(!mervin::TessdataManager::busy());
        QCoreApplication::processEvents();
    }

    // Checks that Cancel retains an edited tab and Don't save closes it through the queued flow.
    void closingDirtyTabCanBeCanceled()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        auto *model = tab->viewer()->annotModel();
        QVERIFY(model->addTextNote(0, {50, 50}, Qt::yellow, {}, "pending") >= 0);
        answers_.append(QMessageBox::Cancel);
        QVERIFY(QMetaObject::invokeMethod(&window, "closeTab", Q_ARG(int, 0)));
        QTRY_VERIFY(answers_.isEmpty());
        QCOMPARE(window.tabCount(), 1);
        QVERIFY(tab->viewer()->hasUnsavedEdits());
        answers_.append(QMessageBox::Discard);
        QVERIFY(QMetaObject::invokeMethod(&window, "closeTab", Q_ARG(int, 0)));
        QTRY_COMPARE(window.tabCount(), 0);
        // The app's own text, not the platform's "Discard", so every catalog has it.
        QCOMPARE(clicked_.last(), QStringLiteral("Don't save"));
    }

    // The unsaved-changes question runs its own event loop, in which a session
    // restore can insert tabs before the one being closed. The answer still
    // closes the tab it was about.
    void closingAfterTheQuestionClosesTheSameTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString edited = root.filePath(QStringLiteral("edited.pdf"));
        const QString other = root.filePath(QStringLiteral("other.pdf"));
        for (const QString &path : {edited, other})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, edited));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(0, {50, 50}, Qt::yellow, {}, "pending") >= 0); }));

        // Answer the question here, after a tab arrives in front of the edited one.
        dialogs_.stop();
        bool inserted = false;
        QTimer answer;
        connect(&answer, &QTimer::timeout, this, [&] {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box || inserted)
                return;
            inserted = window.openFile(other, false, 0, /*makeCurrent=*/false);
            box->button(QMessageBox::Discard)->click();
        });
        answer.start(5);
        QVERIFY(QMetaObject::invokeMethod(&window, "closeTab", Q_ARG(int, 0)));
        QTRY_COMPARE(tabFiles(window), QStringList{QStringLiteral("other.pdf")});
        answer.stop();
        QVERIFY(inserted);
        QCOMPARE(tabFiles(window), QStringList{QStringLiteral("other.pdf")});
    }

    // Close all tabs closes every tab it recorded, also when a session restore
    // inserts a tab during the first question. The tab that arrived stays, since
    // the user did not ask to close it.
    void closeAllTabsClosesEveryRecordedTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString edited = root.filePath(QStringLiteral("edited.pdf"));
        const QString second = root.filePath(QStringLiteral("second.pdf"));
        const QString third = root.filePath(QStringLiteral("third.pdf"));
        const QString arrived = root.filePath(QStringLiteral("arrived.pdf"));
        for (const QString &path : {edited, second, third, arrived})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, edited));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(0, {50, 50}, Qt::yellow, {}, "pending") >= 0); }));
        QVERIFY(mervin::testing::openAndWait(window, second));
        QVERIFY(mervin::testing::openAndWait(window, third));

        // A staged restore opens its tabs lazily, in their saved place.
        dialogs_.stop();
        int questions = 0;
        bool inserted = false;
        QTimer answer;
        connect(&answer, &QTimer::timeout, this, [&] {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box)
                return;
            if (++questions == 1)
                inserted = window.openFile(arrived, false, 0, /*makeCurrent=*/false, {}, /*lazy=*/true);
            box->button(QMessageBox::Discard)->click();
        });
        answer.start(5);
        QVERIFY(QMetaObject::invokeMethod(&window, "closeAllTabs"));
        QTRY_COMPARE(tabFiles(window), QStringList{QStringLiteral("arrived.pdf")});
        answer.stop();
        QVERIFY(inserted);
        QCOMPARE(questions, 1);
        QCOMPARE(tabFiles(window), QStringList{QStringLiteral("arrived.pdf")});
    }

    // Closing a window asks about each tab once, also when a tab arrives in front
    // of the one asked about during its question. Don't save leaves the edits in
    // the tab, so asking by position would ask about it again.
    void closingAWindowAsksAboutEachTabOnce()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString edited = root.filePath(QStringLiteral("edited.pdf"));
        const QString other = root.filePath(QStringLiteral("other.pdf"));
        const QString arrived = root.filePath(QStringLiteral("arrived.pdf"));
        for (const QString &path : {edited, other, arrived})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, edited));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(0, {50, 50}, Qt::yellow, {}, "pending") >= 0); }));
        QVERIFY(mervin::testing::openAndWait(window, other));

        dialogs_.stop();
        QStringList asked;
        bool inserted = false;
        QTimer answer;
        connect(&answer, &QTimer::timeout, this, [&] {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box)
                return;
            asked << box->text();
            if (!inserted)
                inserted = window.openFile(arrived, false, 0, /*makeCurrent=*/false, {}, /*lazy=*/true);
            box->button(QMessageBox::Discard)->click();
        });
        answer.start(5);
        QVERIFY(!window.close());
        QTRY_VERIFY(inserted && !tab->isClosing());
        answer.stop();
        QVERIFY(inserted);
        QCOMPARE(asked, QStringList{QStringLiteral("Save changes to edited.pdf?")});
    }

    // Move to new window in a tab's menu moves the tab that was right-clicked,
    // also when a session restore inserts a tab in front of it while the menu is
    // open.
    void moveToNewWindowMovesTheClickedTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString first = root.filePath(QStringLiteral("first.pdf"));
        const QString clicked = root.filePath(QStringLiteral("clicked.pdf"));
        const QString arrived = root.filePath(QStringLiteral("arrived.pdf"));
        for (const QString &path : {first, clicked, arrived})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, first));
        QVERIFY(mervin::testing::openAndWait(*window, clicked));
        auto *bar = window->findChild<QTabBar *>(QStringLiteral("docTabBar"));
        QVERIFY(bar);
        QCOMPARE(bar->tabText(1), QStringLiteral("clicked.pdf"));

        bool inserted = false;
        QTimer driver;
        connect(&driver, &QTimer::timeout, this, [&] {
            auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (!menu || inserted)
                return;
            inserted = window->openFile(arrived, false, 0, /*makeCurrent=*/false, {}, /*lazy=*/true);
            for (QAction *action : menu->actions())
                if (action->text() == QStringLiteral("Move to new window"))
                    menu->setActiveAction(action);
            QTest::keyClick(menu, Qt::Key_Return);
        });
        driver.start(10);
        const QPoint at = bar->tabRect(1).center();
        QContextMenuEvent event(QContextMenuEvent::Mouse, at, bar->mapToGlobal(at));
        QApplication::sendEvent(bar, &event);
        driver.stop();
        QVERIFY(inserted);

        QCOMPARE(tabFiles(*window),
                 (QStringList{QStringLiteral("arrived.pdf"), QStringLiteral("first.pdf")}));
        MainWindow *moved = nullptr;
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *candidate = qobject_cast<MainWindow *>(w); candidate && candidate != window)
                moved = candidate;
        QVERIFY(moved);
        QCOMPARE(tabFiles(*moved), QStringList{QStringLiteral("clicked.pdf")});
    }

    // Dragging a tab out of the bar moves the tab that was pressed, also when a
    // session restore inserts a tab in front of it while the button is held. Tab
    // changes wait until the drag has ended, also once the button is up.
    void draggingATabOutMovesThePressedTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString first = root.filePath(QStringLiteral("first.pdf"));
        const QString dragged = root.filePath(QStringLiteral("dragged.pdf"));
        const QString arrived = root.filePath(QStringLiteral("arrived.pdf"));
        for (const QString &path : {first, dragged, arrived})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, first));
        QVERIFY(mervin::testing::openAndWait(*window, dragged));
        QVERIFY(QTest::qWaitForWindowExposed(window));
        auto *bar = window->findChild<DetachableTabBar *>(QStringLiteral("docTabBar"));
        QVERIFY(bar);
        QWindow *handle = window->windowHandle();
        const QPoint at = bar->mapTo(window, bar->tabRect(1).center());
        const QPoint below = at + QPoint(0, 200); // well outside the bar

        // The offscreen platform ends a drag at once, as dropped on nothing. On a
        // platform whose drag runs its own event loop, release the button there.
        QTimer release;
        connect(&release, &QTimer::timeout, this, [&] {
            if (DetachableTabBar::dragInProgress())
                QTest::mouseRelease(handle, Qt::LeftButton, {}, below);
        });
        release.start(5);
        // The drag still runs when the bar asks to detach the tab.
        std::optional<bool> couldChangeTabs;
        connect(bar, &DetachableTabBar::detachRequested, this, [&] {
            if (QApplication::mouseButtons() != Qt::NoButton)
                QTest::mouseRelease(handle, Qt::LeftButton, {}, below);
            couldChangeTabs = window->canChangeTabs();
        });
        QTest::mousePress(handle, Qt::LeftButton, {}, at);
        QVERIFY(window->openFile(arrived, false, 0, /*makeCurrent=*/false, {}, /*lazy=*/true));
        QTest::mouseMove(handle, below);
        release.stop();
        if (QApplication::mouseButtons() != Qt::NoButton)
            QTest::mouseRelease(handle, Qt::LeftButton, {}, below);
        QVERIFY(couldChangeTabs.has_value());
        QVERIFY(!*couldChangeTabs);
        QVERIFY(window->canChangeTabs());

        QCOMPARE(tabFiles(*window),
                 (QStringList{QStringLiteral("arrived.pdf"), QStringLiteral("first.pdf")}));
        MainWindow *moved = nullptr;
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *candidate = qobject_cast<MainWindow *>(w); candidate && candidate != window)
                moved = candidate;
        QVERIFY(moved);
        QCOMPARE(tabFiles(*moved), QStringList{QStringLiteral("dragged.pdf")});
    }

    // Checks that canceled Quit resumes recovery edits across windows and preserves chosen saves.
    void canceledQuitPreservesRecoveredEditsAcrossWindows()
    {
        QTemporaryDir files;
        const QString firstPath = files.filePath(QStringLiteral("first.pdf"));
        const QString secondPath = files.filePath(QStringLiteral("second.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), firstPath));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), secondPath));
        WindowManager manager;
        MainWindow *first = manager.createWindow();
        MainWindow *second = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*first, firstPath));
        QVERIFY(mervin::testing::openAndWait(*second, secondPath));
        auto *firstTab = first->findChild<TabPage *>();
        auto *secondTab = second->findChild<TabPage *>();
        QVERIFY(firstTab);
        QVERIFY(secondTab);
        QVERIFY(mervin::testing::retryMutation([&] { return (firstTab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("First pending edit")) >= 0); }));
        QVERIFY(mervin::testing::retryMutation([&] { return (secondTab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("Second pending edit")) >= 0); }));
        first->hide();
        second->hide();
        QVERIFY(mervin::testing::suspendAndWait(*firstTab));
        QVERIFY(mervin::testing::suspendAndWait(*secondTab));

        answers_ << QMessageBox::Discard << QMessageBox::Cancel;
        manager.closeAllForQuit();
        QTRY_VERIFY(answers_.isEmpty());
        QTRY_VERIFY(!firstTab->isClosing() && !secondTab->isClosing());
        QCOMPARE(manager.openTabPaths().size(), 2);
        QTRY_VERIFY(firstTab->isUsable() && secondTab->isUsable());
        QVERIFY(firstTab->hasUnsavedEdits());
        QVERIFY(secondTab->hasUnsavedEdits());
        QVERIFY(mervin::testing::waitForPage(firstTab->viewer()->annotModel(), 0));
        QVERIFY(mervin::testing::waitForPage(secondTab->viewer()->annotModel(), 0));
        const auto firstNotes = firstTab->viewer()->annotModel()->pageAnnots(0);
        const auto secondNotes = secondTab->viewer()->annotModel()->pageAnnots(0);
        QCOMPARE(firstNotes.size(), 1u);
        QCOMPARE(secondNotes.size(), 1u);
        QCOMPARE(firstNotes.front().contents, QStringLiteral("First pending edit"));
        QCOMPARE(secondNotes.front().contents, QStringLiteral("Second pending edit"));

        answers_ << QMessageBox::Save << QMessageBox::Cancel;
        manager.closeAllForQuit();
        QTRY_VERIFY(answers_.isEmpty());
        QTRY_VERIFY(!firstTab->isClosing() && !secondTab->isClosing());
        QCOMPARE(manager.openTabPaths().size(), 2);
        QTRY_VERIFY(firstTab->isUsable() && secondTab->isUsable());
        QVERIFY(!firstTab->hasUnsavedEdits());
        QVERIFY(secondTab->hasUnsavedEdits());
        auto saved = manager.engine()->openDocument(firstPath);
        QVERIFY(saved);
        const auto notes = AnnotModel(*saved).pageAnnots(0);
        QCOMPARE(notes.size(), 1u);
        QCOMPARE(notes.front().contents, QStringLiteral("First pending edit"));
    }

    // A tray restore brings back every hidden window, the one hidden last in front.
    // Creation order must not decide: a window opened later, and hidden first, would
    // otherwise come back over the window the user closed last.
    void trayRestoresTheWindowHiddenLastInFront()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("doc.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *documents = manager.createWindow();
        MainWindow *later = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*documents, path));
        QVERIFY(QTest::qWaitForWindowExposed(documents));
        QVERIFY(QTest::qWaitForWindowExposed(later));

        later->hideToTray();
        documents->hideToTray();
        QVERIFY(later->trayOrder() < documents->trayOrder());
        manager.restoreFromTray();
        QVERIFY(documents->isVisible() && !documents->isInTray());
        QVERIFY(later->isVisible() && !later->isInTray());
        QTRY_COMPARE(QApplication::activeWindow(), documents);

        // Hidden the other way round, the other window comes back in front.
        documents->hideToTray();
        later->hideToTray();
        manager.restoreFromTray();
        QTRY_COMPARE(QApplication::activeWindow(), later);
    }

    // Closing one window persists the surviving tabs before any later user action.
    void windowCloseSavesTheRemainingSession_data()
    {
        QTest::addColumn<bool>("quitAll");
        QTest::newRow("close-one-window") << false;
        QTest::newRow("quit-all-keeps-every-window") << true;
    }

    void windowCloseSavesTheRemainingSession()
    {
        QFETCH(bool, quitAll);
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString firstPath = root.filePath(QStringLiteral("first.pdf"));
        const QString secondPath = root.filePath(QStringLiteral("second.pdf"));
        for (const QString &path : {firstPath, secondPath})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        manager.applyMemorySettings(0, false);
        QPointer<MainWindow> first = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*first, firstPath));
        QPointer<MainWindow> second = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*second, secondPath));
        // Mount replies can save the session. Finish them before closing so they
        // cannot accidentally hide a missing save in the window-close path.
        for (const QString &path : {firstPath, secondPath})
            QTRY_VERIFY(!manager.fileProbe()->isChecking({path, {}}));
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), (QStringList{firstPath, secondPath}));

        if (quitAll)
            manager.closeAllForQuit();
        else
            second->close();
        QTRY_VERIFY(!second);
        QVERIFY(loadSaved(onDisk));
        if (quitAll) {
            QTRY_VERIFY(!first);
            QCOMPARE(onDisk.paths(), (QStringList{firstPath, secondPath}));
        } else {
            QVERIFY(first);
            QCOMPARE(onDisk.paths(), QStringList{firstPath});
            QCOMPARE(onDisk.activePath(), firstPath);
            first->close();
            QTRY_VERIFY(!first);
            QVERIFY(loadSaved(onDisk));
            QCOMPARE(onDisk.paths(), QStringList{firstPath});
        }
    }

    // Startup and late restore preserve Recent order and timestamps, including
    // documents the user removed from history, while retaining saved view state.
    void sessionRestorePreservesRecentHistory_data()
    {
        QTest::addColumn<bool>("late");
        QTest::newRow("startup-batch") << false;
        QTest::newRow("late-file-check") << true;
    }

    void sessionRestorePreservesRecentHistory()
    {
        QFETCH(bool, late);
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString first = root.filePath(QStringLiteral("first.pdf"));
        const QString second = root.filePath(QStringLiteral("second.pdf"));
        const QString removed = root.filePath(QStringLiteral("removed-from-recent.pdf"));
        const QString newest = root.filePath(QStringLiteral("newest.pdf"));
        for (const QString &path : {first, second, removed, newest})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RecentStore recent;
        QVERIFY(recent.add(first, 10, 1, RecentStore::mountOf(first)));
        QVERIFY(recent.add(second, 20, 1, RecentStore::mountOf(second)));
        QVERIFY(recent.add(newest, 30, 1, RecentStore::mountOf(newest)));
        QVERIFY(recent.save(RecentStore::defaultFile()));
        SessionStore saved;
        saved.setPaths({first, second, removed});
        saved.setActivePath(first);
        for (const QString &path : saved.paths())
            saved.setMount(path, RecentStore::mountOf(path));
        QVERIFY(saved.save());
        ViewState state;
        state.rotation = 90;
        ViewStateStore views;
        views.put(first, state, 10);
        QVERIFY(views.save(ViewStateStore::defaultFile()));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        manager.holdSession(true);
        FileProbe *probe = manager.fileProbe();
        QSignalBlocker blocked(probe);
        if (!late)
            blocked.unblock();
        const QStringList restore = restoredSession(manager);
        QCOMPARE(restore, late ? QStringList{} : saved.paths());
        bool staged = false;
        manager.openStaged(planStartupOpens({}, restore, manager.sessionActivePath()), restore,
                            [&] { staged = true; }, window);
        manager.holdSession(false);
        QTRY_VERIFY(staged);
        if (late) {
            blocked.unblock();
            for (const QString &path : saved.paths())
                probe->check({{path, saved.mount(path)}}, 60000);
        }
        QTRY_COMPARE(window->tabPaths(), saved.paths());
        auto *tabs = window->findChild<QTabWidget *>();
        auto *active = qobject_cast<TabPage *>(tabs->currentWidget());
        QVERIFY(active);
        QTRY_VERIFY(active->isLoaded());
        QCOMPARE(active->canonicalPath(), first);
        QCOMPARE(active->viewer()->rotation(), state.rotation);

        RecentStore onDisk;
        QVERIFY(loadSaved(onDisk, RecentStore::defaultFile()));
        QCOMPARE(manager.recentEntries().size(), recent.entries().size());
        QCOMPARE(onDisk.entries().size(), recent.entries().size());
        for (qsizetype i = 0; i < recent.entries().size(); ++i) {
            QCOMPARE(manager.recentEntries().at(i).path, recent.entries().at(i).path);
            QCOMPARE(manager.recentEntries().at(i).lastOpened, recent.entries().at(i).lastOpened);
            QCOMPARE(onDisk.entries().at(i).path, recent.entries().at(i).path);
            QCOMPARE(onDisk.entries().at(i).lastOpened, recent.entries().at(i).lastOpened);
        }

        // A user-requested lazy open, as for a command-line recovery document,
        // still records a new open. Lazy loading alone does not mean restore.
        QVERIFY(window->openFile(newest, false, -1, true, {}, /*lazy=*/true));
        QCOMPARE(manager.recentEntries().first().path, newest);
        QVERIFY(manager.recentEntries().first().lastOpened > 30);
        manager.openPaths({second}, QStringLiteral("new-tab"));
        QCOMPARE(manager.recentEntries().first().path, second);
        QVERIFY(manager.recentEntries().first().lastOpened > 20);
    }

    // A session document on an unavailable drive stays in the saved session through
    // later saves until the user opens it again. Then it is an ordinary tab.
    void sessionKeepsDocumentsOnUnavailableDrives()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString open = root.filePath(QStringLiteral("open.pdf"));
        const QString other = root.filePath(QStringLiteral("other.pdf"));
#ifdef Q_OS_WIN
        const QString away = QStringLiteral("//mervin-test-no-such-server/share/plan.pdf");
#else
        const QString away = QStringLiteral("/mnt/mervin-test-absent/plan.pdf");
#endif
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), open));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), other));
        SessionStore saved;
        saved.setPaths({away, open});
        QVERIFY(saved.save());

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QCOMPARE(restoredSession(manager), QStringList{open});
        QVERIFY(mervin::testing::openAndWait(*window, open));
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), QStringList{open});
        QCOMPARE(onDisk.activePath(), open);
        QCOMPARE(onDisk.unavailable().size(), 1);
        QCOMPARE(onDisk.unavailable().first().path, away);
        QCOMPARE(onDisk.unavailable().first().since, QDate::currentDate());

        // Every later save keeps it: opening and closing other documents.
        QVERIFY(mervin::testing::openAndWait(*window, other));
        QVERIFY(QMetaObject::invokeMethod(window, "closeTab", Q_ARG(int, 1)));
        QTRY_COMPARE(window->tabCount(), 1);
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), QStringList{open});
        QCOMPARE(onDisk.unavailable().size(), 1);
        QCOMPARE(onDisk.unavailable().first().path, away);
    }

    // A share mounted by hand on a folder, outside fstab, leaves the folder empty
    // once it is unmounted. The share's mount was recorded when the document was
    // opened, so the session keeps the document instead of dropping it as deleted.
    void sessionKeepsDocumentsWhoseRecordedMountIsGone()
    {
#ifndef Q_OS_WIN
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        QVERIFY(root.mkpath(QStringLiteral("share")));
        const QString share = root.filePath(QStringLiteral("share"));
        const QString open = root.filePath(QStringLiteral("open.pdf"));
        // One mount is in the session only, as after Recent trimmed the document.
        // The other is in Recent only, as a session saved by an older version has it.
        const QString inSession = root.filePath(QStringLiteral("share/plan.pdf"));
        const QString inRecent = root.filePath(QStringLiteral("share/older.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), open));
        const QString recentFile = RecentStore::defaultFile();
        RecentStore recent;
        recent.load(recentFile);
        const RecentStore before = recent;
        const auto restoreRecent = qScopeGuard([&] {
            mervin::appfiles::flush(10000); // the test's own writes first
            before.save(recentFile);
        });
        recent.add(inRecent, QDateTime::currentMSecsSinceEpoch(), 0, share);
        QVERIFY(recent.save(recentFile));
        SessionStore saved;
        saved.setMount(inSession, share);
        saved.setPaths({inSession, inRecent, open});
        QVERIFY(saved.save());

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QCOMPARE(restoredSession(manager), QStringList{open});
        QVERIFY(mervin::testing::openAndWait(*window, open));
        // The file system the document is on is recorded once its check answers.
        const auto recentMount = [&manager](const QString &file) {
            for (const RecentEntry &e : manager.recentEntries())
                if (e.path == file)
                    return e.mount;
            return QStringLiteral("no entry");
        };
        QTRY_COMPARE(recentMount(open), RecentStore::mountOf(open));
        // ...and saved in the session by then, without another save.
        SessionStore onDisk;
        QTRY_VERIFY(loadSaved(onDisk) && onDisk.mount(open) == RecentStore::mountOf(open));
        QCOMPARE(onDisk.paths(), QStringList{open});
        QCOMPARE(onDisk.unavailable().size(), 2);
        QCOMPARE(onDisk.mount(inSession), share);
        QCOMPARE(onDisk.mount(inRecent), share);
        // Opening a document records the file system it is on, in Recent and in
        // the session.
        QVERIFY(!RecentStore::mountOf(open).isEmpty());
        QCOMPARE(onDisk.mount(open), RecentStore::mountOf(open));
        RecentStore reloaded;
        QVERIFY(loadSaved(reloaded, recentFile));
        QCOMPARE(reloaded.recordedMount(open), RecentStore::mountOf(open));
#endif
    }

    // Recording a document that is not there, as a crash recovery tab opened lazily
    // or a tab focused again after its share went away does, keeps the mount it
    // was opened from. Once the file is back, its mount is recorded afresh.
    void recordingAMissingFileKeepsItsMount()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString path = root.filePath(QStringLiteral("plan.pdf"));
        const QString share = root.filePath(QStringLiteral("share"));
        const QString recentFile = RecentStore::defaultFile();
        RecentStore recent;
        recent.load(recentFile);
        const RecentStore before = recent;
        const auto restoreRecent = qScopeGuard([&] {
            mervin::appfiles::flush(10000); // the test's own writes first
            before.save(recentFile);
        });
        recent.add(path, QDateTime::currentMSecsSinceEpoch(), 0, share);
        QVERIFY(recent.save(recentFile));
        const auto mountOf = [](const WindowManager &manager, const QString &file) {
            for (const RecentEntry &e : manager.recentEntries())
                if (e.path == file)
                    return e.mount;
            return QStringLiteral("no entry");
        };

        WindowManager manager;
        manager.recordOpen(path, false);
        // The check finds no file and leaves the mount alone.
        QTRY_VERIFY(manager.fileProbe()->facts({path, share}).has_value());
        QCOMPARE(mountOf(manager, path), share);
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        manager.recordOpen(path, false);
        QTRY_COMPARE(mountOf(manager, path), RecentStore::mountOf(path));
    }

    // An unloaded tab whose file was deleted, such as a mail attachment's temporary
    // copy, closes without a question and without entering the reopen history.
    // A deleted parent folder counts when the captured source identifies its
    // volume. Unloaded tabs without a captured source and unavailable drives
    // remain. The window keeps showing Recent while tabs go.
    void unloadedTabsOfRemovedFilesClose()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        const QString kept = root.filePath(QStringLiteral("kept.pdf"));
        const QString shown = root.filePath(QStringLiteral("shown.pdf"));
        const QString inFolder = root.filePath(QStringLiteral("folder/inside.pdf"));
        const QString unverified = root.filePath(QStringLiteral("unverified/never-loaded.pdf"));
        QVERIFY(root.mkpath(QStringLiteral("folder")));
        QVERIFY(root.mkpath(QStringLiteral("unverified")));
#ifdef Q_OS_WIN
        const QString away = QStringLiteral("//mervin-test-no-such-server/share/plan.pdf");
#else
        const QString away = QStringLiteral("/mnt/mervin-test-absent/plan.pdf");
#endif
        for (const QString &path : {gone, kept, shown, inFolder, unverified})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, gone));
        QVERIFY(mervin::testing::openAndWait(*window, gone, /*allowDuplicate=*/true)); // a second view
        QVERIFY(mervin::testing::openAndWait(*window, kept));
        QVERIFY(mervin::testing::openAndWait(*window, inFolder));
        QVERIFY(window->openFile(unverified, false, -1, /*makeCurrent=*/false, {}, /*lazy=*/true));
        QVERIFY(window->openFile(away, false, -1, /*makeCurrent=*/false, {}, /*lazy=*/true));
        QVERIFY(mervin::testing::openAndWait(*window, shown));
        unloadBackgroundTabs(*window);
        const QStringList before{QStringLiteral("attachment.pdf"), QStringLiteral("attachment.pdf"),
                                 QStringLiteral("kept.pdf"), QStringLiteral("inside.pdf"),
                                 QStringLiteral("never-loaded.pdf"),
                                 QStringLiteral("plan.pdf"), QStringLiteral("shown.pdf")};
        QCOMPARE(tabFiles(*window), before);
        QCOMPARE(window->unloadedTabs().size(), 6);
        auto *recent = window->findChild<QToolButton *>(QStringLiteral("recentButton"));
        QVERIFY(recent);
        QTest::mouseClick(recent, Qt::LeftButton);
        QVERIFY(recent->isChecked());

        QVERIFY(QFile::remove(gone));
        QVERIFY(QDir(root.filePath(QStringLiteral("folder"))).removeRecursively());
        QVERIFY(QDir(root.filePath(QStringLiteral("unverified"))).removeRecursively());
        manager.closeRemovedTabs();
        const QStringList after{QStringLiteral("kept.pdf"), QStringLiteral("never-loaded.pdf"),
                                QStringLiteral("plan.pdf"), QStringLiteral("shown.pdf")};
        // Checking the share that is away can take a while on Windows.
        QTRY_COMPARE_WITH_TIMEOUT(tabFiles(*window), after, 30000);
        QVERIFY(recent->isChecked());
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QVERIFY(!onDisk.paths().contains(gone));
        QVERIFY(!onDisk.paths().contains(inFolder));
        QCOMPARE(onDisk.paths().size(), 4);

        // The file coming back does not make Ctrl+Shift+T offer the tab.
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), gone));
        QCOMPARE(reopened(manager, window), WindowManager::Reopen::NothingToReopen);
        QCOMPARE(tabFiles(*window), after);
    }

    // Clean loaded tabs also close, including the current tab and a document
    // whose temporary parent folder was removed from the same local volume.
    void loadedTabsOfRemovedFilesClose()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        const QString inFolder = root.filePath(QStringLiteral("folder/inside.pdf"));
        QVERIFY(root.mkpath(QStringLiteral("folder")));
        for (const QString &path : {gone, inFolder})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        QVERIFY(mervin::testing::openAndWait(*window, gone));
        QVERIFY(mervin::testing::openAndWait(*window, inFolder));
        for (const TabPage *tab : window->findChildren<TabPage *>())
            QVERIFY(tab->isLoaded());
        QCOMPARE(window->currentTabPath(), inFolder);

        QVERIFY(QFile::remove(gone));
        QVERIFY(QDir(root.filePath(QStringLiteral("folder"))).removeRecursively());
        manager.closeRemovedTabs();
        QTRY_COMPARE(tabFiles(*window), QStringList{QStringLiteral("properties.pdf")});
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), window->tabPaths());
        QCOMPARE(reopened(manager, window), WindowManager::Reopen::NothingToReopen);
    }

    // A tab of a file on a share mounted by hand keeps Retry while the share is
    // unmounted: its folder is still there, but not the mount it was opened from.
    // A deleted file closing in the same check shows that the check ran.
    void tabOnAnUnmountedShareStays()
    {
#ifndef Q_OS_WIN
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        QVERIFY(root.mkpath(QStringLiteral("share")));
        const QString share = root.filePath(QStringLiteral("share"));
        const QString away = root.filePath(QStringLiteral("share/plan.pdf"));
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), gone));
        const QString recentFile = RecentStore::defaultFile();
        RecentStore recent;
        recent.load(recentFile);
        const RecentStore before = recent;
        const auto restoreRecent = qScopeGuard([&] {
            mervin::appfiles::flush(10000); // the test's own writes first
            before.save(recentFile);
        });
        recent.add(away, QDateTime::currentMSecsSinceEpoch(), 0, share);
        QVERIFY(recent.save(recentFile));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(window->openFile(away, false, -1, true, {}, /*lazy=*/true));
        QVERIFY(mervin::testing::openAndWait(*window, gone));
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        unloadBackgroundTabs(*window);
        QVERIFY(QFile::remove(gone));
        manager.closeRemovedTabs();
        QTRY_COMPARE(tabFiles(*window),
                     (QStringList{QStringLiteral("plan.pdf"), QStringLiteral("properties.pdf")}));
#endif
    }

    // A file opened while startup holds the session, as a command-line file is, is
    // saved once the hold ends, even when there is no session to restore.
    void releasingTheHoldSavesTheSession()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString path = root.filePath(QStringLiteral("plan.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        SessionStore empty;
        QVERIFY(empty.save());
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        manager.holdSession(true);
        QVERIFY(mervin::testing::openAndWait(*window, path));
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QVERIFY(onDisk.paths().isEmpty());
        manager.holdSession(false);
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), QStringList{path});
    }

#ifndef Q_OS_WIN // Windows records no mounts, so the answer saves nothing there
    // A check answers after the last window has closed, as one on a slow share can.
    // The session the window left behind stays: there is nothing left to record.
    void lateAnswerKeepsTheSessionOfTheLastWindow()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString path = root.filePath(QStringLiteral("plan.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        QPointer<MainWindow> window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, path));
        // The file's mount is recorded once its check answers, which saves the session.
        QVERIFY(manager.fileProbe()->isChecking({path, {}}));
        delete window.data();
        QTRY_VERIFY(!manager.fileProbe()->isChecking({path, {}}));
        SessionStore onDisk;
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.paths(), QStringList{path});
    }
#endif

    // Moving a tab to another window keeps the mount the session recorded for its
    // file, which tells a share that is away from a deleted file.
    void movingATabKeepsItsRecordedMount()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString moved = root.filePath(QStringLiteral("moved.pdf"));
        const QString other = root.filePath(QStringLiteral("other.pdf"));
        for (const QString &path : {moved, other})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, moved));
        QVERIFY(mervin::testing::openAndWait(*window, other));
        SessionStore onDisk;
#ifndef Q_OS_WIN
        // Windows records no mounts. Elsewhere the session saves the mount once the
        // file's check has found it.
        QTRY_VERIFY(loadSaved(onDisk) && !onDisk.mount(moved).isEmpty());
#endif
        QVERIFY(loadSaved(onDisk));
        const QString mount = onDisk.mount(moved);

        manager.detachTab(window, 0, {});
        QCOMPARE(window->tabPaths(), QStringList{other});
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.mount(moved), mount);
        MainWindow *detached = nullptr;
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *candidate = qobject_cast<MainWindow *>(w); candidate && candidate != window)
                detached = candidate;
        QVERIFY(detached);

        manager.mergeTab(detached, 0, window, 0);
        QCOMPARE(window->tabPaths(), (QStringList{moved, other}));
        QVERIFY(loadSaved(onDisk));
        QCOMPARE(onDisk.mount(moved), mount);
        QCOMPARE(onDisk.paths().size(), 2);
    }

    // Coming back to Mervin is when it notices a deleted file. The tab goes without
    // being selected.
    void activatingAWindowClosesRemovedTabs()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), gone));

        WindowManager manager;
        MainWindow *documents = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*documents, gone));
        QVERIFY(mervin::testing::openAndWait(*documents, QStringLiteral(MERVIN_FIXTURE_PDF)));
        unloadBackgroundTabs(*documents);
        MainWindow *other = manager.createWindow();
        other->activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(other));
        QTest::qWait(200); // let the activation's own check finish
        QVERIFY(QFile::remove(gone));
        QCOMPARE(documents->tabCount(), 2);

        documents->activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(documents));
        QTRY_COMPARE(tabFiles(*documents), QStringList{QStringLiteral("properties.pdf")});
    }

    // Selecting an unloaded tab whose file was deleted closes it, instead of
    // leaving the load error with Retry on screen.
    void failedReloadOfARemovedFileClosesTheTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), gone));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, gone));
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        unloadBackgroundTabs(*window);
        auto *tabs = window->findChild<QTabWidget *>();
        QVERIFY(tabs);
        QPointer<TabPage> tab = qobject_cast<TabPage *>(tabs->widget(0));
        QVERIFY(tab);
        QVERIFY(tab->isSuspended());
        QVERIFY(QFile::remove(gone));

        QSignalSpy resumed(tab.data(), &TabPage::resumeFinished);
        tabs->setCurrentIndex(0);
        QTRY_COMPARE_WITH_TIMEOUT(resumed.size(), 1, 10000);
        QVERIFY(!resumed.first().at(0).toBool());
        QTRY_VERIFY(tab.isNull());
        QCOMPARE(tabFiles(*window), QStringList{QStringLiteral("properties.pdf")});
        QVERIFY(window->findChild<TabPage *>()->isLoaded());
    }

    // Loaded edits and suspended recovery copies survive original-file deletion.
    // A clean tab closing in the same check establishes that the scan ran.
    void editedTabOfARemovedFileStays_data()
    {
        QTest::addColumn<bool>("unload");
        QTest::newRow("loaded-edits") << false;
        QTest::newRow("suspended-recovery") << true;
    }

    void editedTabOfARemovedFileStays()
    {
        QFETCH(bool, unload);
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString edited = root.filePath(QStringLiteral("edited.pdf"));
        const QString clean = root.filePath(QStringLiteral("clean.pdf"));
        for (const QString &path : {edited, clean})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, edited));
        auto *editedTab = window->findChild<TabPage *>();
        QVERIFY(editedTab);
        QVERIFY(mervin::testing::retryMutation([&] { return (editedTab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("Kept edit")) >= 0); }));
        QVERIFY(mervin::testing::openAndWait(*window, clean));
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        if (unload)
            unloadBackgroundTabs(*window);
        QCOMPARE(editedTab->isSuspended(), unload);
        QCOMPARE(editedTab->isLoaded(), !unload);
        QVERIFY(editedTab->hasUnsavedEdits());
        QVERIFY(QFile::remove(edited));
        QVERIFY(QFile::remove(clean));

        manager.closeRemovedTabs();
        QTRY_COMPARE(tabFiles(*window),
                     (QStringList{QStringLiteral("edited.pdf"), QStringLiteral("properties.pdf")}));
        auto *tabs = window->findChild<QTabWidget *>();
        QVERIFY(tabs);
        tabs->setCurrentIndex(0);
        QTRY_VERIFY_WITH_TIMEOUT(editedTab->isLoaded(), 10000);
        QVERIFY(mervin::testing::waitForPage(editedTab->viewer()->annotModel(), 0));
        QCOMPARE(editedTab->viewer()->annotModel()->pageAnnots(0).front().contents,
                 QStringLiteral("Kept edit"));
        // Closing it still asks about the edits.
        answers_.append(QMessageBox::Discard);
        QVERIFY(QMetaObject::invokeMethod(window, "closeTab", Q_ARG(int, 0)));
        QTRY_COMPARE(window->tabCount(), 1);
    }

    // Pending inline text has not made the document dirty yet. Automatic cleanup
    // must commit that text and retain the edited tab instead of discarding it.
    void pendingEditorsSurviveSourceDeletion_data()
    {
        QTest::addColumn<bool>("annotation");
        QTest::newRow("form-field") << false;
        QTest::newRow("annotation-note") << true;
    }

    void pendingEditorsSurviveSourceDeletion()
    {
        QFETCH(bool, annotation);
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("edited.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FORM_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, path));
        const QPointer<TabPage> tab = window->findChild<TabPage *>();
        QVERIFY(tab);
        auto *viewer = tab->viewer();
        const QString text = QStringLiteral("Pending text survives deletion");
        int note = -1;
        if (annotation) {
            QVERIFY(mervin::testing::waitForPage(viewer->annotModel(), 0));
            const auto notes = viewer->annotModel()->pageAnnots(0);
            const auto found = std::find_if(notes.begin(), notes.end(), [](const auto &entry) {
                return entry.type == AnnotType::Text;
            });
            QVERIFY(found != notes.end());
            note = found->id;
            viewer->setCommentToolEnabled(true);
            viewer->setAnnotSubMode(AnnotSubMode::Note);
            viewer->revealAnnotation(0, note);
            QTRY_VERIFY(viewer->viewport()->findChild<QPlainTextEdit *>());
            auto *editor = viewer->viewport()->findChild<QPlainTextEdit *>();
            QVERIFY(editor && editor->isVisible() && !editor->isReadOnly());
            editor->setPlainText(text);
        } else {
            viewer->setFormMode(true);
            viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
            QTRY_VERIFY(viewer->viewport()->findChild<QLineEdit *>(Qt::FindDirectChildrenOnly));
            auto *editor = viewer->viewport()->findChild<QLineEdit *>(Qt::FindDirectChildrenOnly);
            QVERIFY(editor->isVisible() && !editor->isReadOnly());
            editor->setText(text);
        }
        QVERIFY(!tab->hasUnsavedEdits());
        QVERIFY(QFile::remove(path));
        manager.closeRemovedTabs();
        QTRY_VERIFY(!WindowManager::testing::removedTabScanRunning(manager));
        QVERIFY(tab);
        QVERIFY(tab->hasUnsavedEdits());
        QCOMPARE(window->tabCount(), 1);
        if (annotation) {
            QTRY_VERIFY(viewer->annotModel()->annot(0, note)
                && viewer->annotModel()->annot(0, note)->contents == text);
        } else {
            QVERIFY(mervin::testing::waitForPage(viewer->formModel(), 0));
            const auto fields = viewer->formModel()->pageFields(0);
            QVERIFY(std::any_of(fields.begin(), fields.end(), [&text](const auto &field) {
                return field.value == text;
            }));
        }
    }

    // An unfinished measurement has no committed mark or dirty flag yet, but its
    // points must survive cleanup until the user finishes or cancels the drawing.
    void unfinishedMeasurementSurvivesSourceDeletion()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("drawing.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, path));
        const QPointer<TabPage> tab = window->findChild<TabPage *>();
        QVERIFY(tab);
        auto state = tab->viewer()->captureResumeState();
        state.tool = ViewerWidget::ToolMode::Measure;
        state.measureEnabled = true;
        state.measureKind = MeasureKind::Polyline;
        state.inProgressPage = 0;
        state.inProgress = {{20, 20}, {40, 40}};
        tab->viewer()->restoreResumeState(state);
        QVERIFY(!tab->hasUnsavedEdits());
        QVERIFY(QFile::remove(path));
        manager.closeRemovedTabs();
        QTRY_VERIFY(!WindowManager::testing::removedTabScanRunning(manager));
        QVERIFY(tab);
        QCOMPARE(tab->viewer()->captureResumeState().inProgress, state.inProgress);

        state.inProgress.clear();
        state.inProgressPage = -1;
        tab->viewer()->restoreResumeState(state);
        manager.closeRemovedTabs();
        QTRY_VERIFY(!tab);
        QCOMPARE(window->tabCount(), 0);
    }

    // A queued scan result belongs to the tab it examined, not another tab that
    // reused its path before the GUI thread received the result.
    void staleRemovedFileScanKeepsAReplacementTab()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString path = root.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, path));
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        unloadBackgroundTabs(*window);
        QTRY_VERIFY(!WindowManager::testing::removedTabScanRunning(manager));
        const auto queued = std::make_shared<QSemaphore>();
        WindowManager::testing::observeRemovedTabScan(manager, [queued] { queued->release(); });
        QVERIFY(QFile::remove(path));
        manager.closeRemovedTabs();
        // Wait only for this scan, without dispatching its queued GUI removal.
        QVERIFY(queued->tryAcquire(1, 10000));
        QVERIFY(WindowManager::testing::removedTabScanRunning(manager));
        delete window->releaseTab(0);
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        QVERIFY(window->openFile(path, false, -1, /*makeCurrent=*/false, {}, /*lazy=*/true));
        QTRY_VERIFY(!WindowManager::testing::removedTabScanRunning(manager));
        QCOMPARE(tabFiles(*window),
                 (QStringList{QStringLiteral("properties.pdf"), QStringLiteral("attachment.pdf")}));
    }

    // While a dialog is open the window keeps the tab, since the dialog may depend
    // on the tab bar. The tab closes once the dialog is gone, after a fresh check
    // that spares a file which came back meanwhile.
    void busyWindowClosesARemovedTabLater()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        const QString back = root.filePath(QStringLiteral("restored.pdf"));
        for (const QString &path : {gone, back})
            QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));

        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, gone));
        QVERIFY(mervin::testing::openAndWait(*window, back));
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        unloadBackgroundTabs(*window);
        QVERIFY(QFile::remove(gone));
        QVERIFY(QFile::remove(back));

        QDialog dialog(window);
        dialog.setModal(true);
        dialog.show();
        QTRY_COMPARE(QApplication::activeModalWidget(), &dialog);
        manager.closeRemovedTabs();
        QTRY_VERIFY(!WindowManager::testing::removedTabScanRunning(manager));
        QCoreApplication::processEvents();
        manager.checkDocumentActivity();
        QCoreApplication::processEvents();
        QCOMPARE(window->tabCount(), 3);
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), back));
        dialog.close();
        QTRY_COMPARE_WITH_TIMEOUT(tabFiles(*window),
                                  (QStringList{QStringLiteral("restored.pdf"), QStringLiteral("properties.pdf")}),
                                  5000);
    }

    // A tab change waits while a menu, a modal dialog or a held mouse button may
    // hold a tab position, then runs, in the order asked. It never runs inside
    // the call that asks for it, so a tab's own button can ask to close the tab.
    // It runs on the next turn of the event loop once the dialog has closed or the
    // button is up, without waiting for the activity tick.
    void tabChangesWaitWhileTabPositionsMayBeHeld()
    {
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QStringList ran;
        const auto ask = [&](const QString &name) {
            window->whenTabsCanChange([&ran, name] { ran << name; });
        };
        // Asks while something holds positions, then runs the queue as the posted
        // run and the activity tick would meanwhile.
        const auto stillWaits = [&](const QString &name) {
            ask(name);
            QCoreApplication::processEvents();
            window->runTabChanges();
            return !window->canChangeTabs() && ran.isEmpty();
        };

        QVERIFY(window->canChangeTabs());
        ask(QStringLiteral("first"));
        ask(QStringLiteral("second"));
        QVERIFY(ran.isEmpty());
        QCoreApplication::processEvents();
        QCOMPARE(ran, (QStringList{QStringLiteral("first"), QStringLiteral("second")}));

        ran.clear();
        bool waited = false;
        QMenu menu(window);
        menu.addAction(QStringLiteral("Item"));
        QTimer::singleShot(0, &menu, [&] {
            waited = stillWaits(QStringLiteral("menu"));
            menu.close();
        });
        menu.exec(window->mapToGlobal(QPoint(20, 20)));
        QVERIFY(waited);
        // Nothing but the activity tick follows a menu closed without a click.
        QTRY_COMPARE(ran, QStringList{QStringLiteral("menu")});

        ran.clear();
        waited = false;
        QDialog dialog(window);
        QTimer::singleShot(0, &dialog, [&] {
            waited = stillWaits(QStringLiteral("dialog"));
            dialog.reject();
        });
        dialog.exec();
        QVERIFY(waited);
        QCoreApplication::processEvents();
        QCOMPARE(ran, QStringList{QStringLiteral("dialog")});

        // A press on a tab, as when the user starts to move it.
        ran.clear();
        auto *bar = window->findChild<QTabBar *>(QStringLiteral("docTabBar"));
        QVERIFY(bar);
        const QPoint at = bar->mapTo(window, bar->tabRect(0).center());
        QTest::mousePress(window->windowHandle(), Qt::LeftButton, {}, at);
        QVERIFY(stillWaits(QStringLiteral("mouse")));
        QTest::mouseRelease(window->windowHandle(), Qt::LeftButton, {}, at);
        QCoreApplication::processEvents();
        QCOMPARE(ran, QStringList{QStringLiteral("mouse")});
    }

    // A tab change asked for during a document operation runs once the operation
    // ends. A window without a manager has no release, closed modal window or
    // activity tick to run its queue, so only the end of the operation runs it.
    void tabChangesRunWhenADocumentOperationEnds()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(0, {50, 50}, Qt::yellow, {}, "pending") >= 0); }));

        // Ask during the unsaved-changes question, which runs inside the close's
        // document operation, then keep the tab.
        dialogs_.stop();
        QStringList ran;
        bool asked = false;
        bool waited = false;
        QTimer answer;
        connect(&answer, &QTimer::timeout, this, [&] {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box || asked)
                return;
            asked = true;
            window.whenTabsCanChange([&ran] { ran << QStringLiteral("operation"); });
            QCoreApplication::processEvents();
            window.runTabChanges();
            waited = ran.isEmpty();
            box->button(QMessageBox::Cancel)->click();
        });
        answer.start(5);
        QVERIFY(QMetaObject::invokeMethod(&window, "closeTab", Q_ARG(int, 0)));
        QTRY_VERIFY(asked);
        answer.stop();
        QVERIFY(asked);
        QVERIFY(waited);
        QCOMPARE(window.tabCount(), 1);
        QCoreApplication::processEvents();
        QCOMPARE(ran, QStringList{QStringLiteral("operation")});
    }

    // A removed file's tab closes only after the tab changes asked for before it,
    // as a window changes its tabs in the order asked.
    void removedFileTabClosesAfterEarlierTabChanges()
    {
        QTemporaryDir files;
        const QDir root(QFileInfo(files.path()).canonicalFilePath());
        const QString gone = root.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), gone));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        QVERIFY(window.openFile(gone, false, -1, /*makeCurrent=*/false, {}, /*lazy=*/true));
        QVERIFY(QFile::remove(gone));

        QStringList seen;
        window.whenTabsCanChange([&] { seen = tabFiles(window); });
        QVERIFY(window.canChangeTabs());
        QVERIFY(!window.closeRemovedTabs(gone));
        QCoreApplication::processEvents();
        QCOMPARE(seen, (QStringList{QStringLiteral("properties.pdf"), QStringLiteral("attachment.pdf")}));
        QVERIFY(window.closeRemovedTabs(gone));
        QCOMPARE(tabFiles(window), QStringList{QStringLiteral("properties.pdf")});
    }

    // A failed Duplicate closes its empty window without a modal warning.
    void failedDuplicateLeavesNoEmptyWindow()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("attachment.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        const auto windows = [] {
            int count = 0;
            for (QWidget *w : QApplication::topLevelWidgets())
                count += qobject_cast<MainWindow *>(w) != nullptr;
            return count;
        };
        WindowManager manager;
        MainWindow *window = manager.createWindow();
        QVERIFY(mervin::testing::openAndWait(*window, path));
        manager.duplicateToNewWindow(path, {}, {}, {});
        QTRY_COMPARE(windows(), 2);
        QPointer<TabPage> duplicate;
        for (QWidget *widget : QApplication::topLevelWidgets())
            if (auto *other = qobject_cast<MainWindow *>(widget); other && other != window)
                duplicate = other->findChild<TabPage *>();
        QVERIFY(duplicate);
        QTRY_VERIFY_WITH_TIMEOUT(duplicate && duplicate->isLoaded(), 10000);

        // A path with no file, as for an unloaded tab whose file was deleted. The
        // open tabs keep their file open, so Windows would not let the test delete it.
        manager.duplicateToNewWindow(files.filePath(QStringLiteral("gone.pdf")), {}, {}, {});
        QTRY_COMPARE(windows(), 2);
        QVERIFY(duplicate && duplicate->isLoaded());
        QVERIFY(clicked_.isEmpty());
        QVERIFY(unexpectedDialogs_.isEmpty());
    }

    // Checks unloaded Save preserves recovery until an external replacement is approved.
    void savingSuspendedEditsRequiresConfirmingExternalChanges()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("changed.pdf"));
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(
                    0, {40, 40}, Qt::yellow, {}, QStringLiteral("Preserved edit")) >= 0); }));
        QVERIFY(mervin::testing::suspendAndWait(*tab));
        QFile changed(path);
        QVERIFY(changed.open(QIODevice::Append));
        QVERIFY(changed.write("\n% External change\n") > 0);
        changed.close();
        QVERIFY(changed.open(QIODevice::ReadOnly));
        const QByteArray externalVersion = changed.readAll();
        changed.close();

        answers_.append(QMessageBox::Cancel);
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QTRY_VERIFY(!tab->isBusy());
        QVERIFY(tab->hasUnsavedEdits());
        QVERIFY(changed.open(QIODevice::ReadOnly));
        QCOMPARE(changed.readAll(), externalVersion);
        changed.close();

        answers_.append(QMessageBox::Yes);
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QTRY_VERIFY(!tab->hasUnsavedEdits());
        auto saved = engine.openDocument(path);
        QVERIFY(saved);
        const auto notes = AnnotModel(*saved).pageAnnots(0);
        QCOMPARE(notes.size(), 1u);
        QCOMPARE(notes.front().contents, QStringLiteral("Preserved edit"));
    }

    // Checks Save persists an empty measurement set after removing the last mark.
    void saveDeletionOfLastMeasurement()
    {
        QTemporaryDir files;
        const QString path = files.filePath("measured.pdf");
        MeasureDoc data;
        data.measurements.push_back({0, MeasureKind::Distance, {{10, 10}, {80, 10}}});
        QCOMPARE(MeasureExport::embedMervin(QStringLiteral(MERVIN_FIXTURE_PDF), path, data, {}),
                 MeasureExport::Status::Ok);
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        auto *viewer = tab->viewer();
        QVERIFY(!viewer->hasMeasurementEdits());
        viewer->clearMeasurements();
        QVERIFY(viewer->hasMeasurementEdits());
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QTRY_VERIFY(!tab->isBusy() && !viewer->hasUnsavedEdits());
        auto blob = MeasureExport::readMervinBlob(path);
        QVERIFY(blob);
        MeasureDoc saved;
        QVERIFY(parseMeasurements(*blob, &saved));
        QVERIFY(saved.measurements.empty());
        QVERIFY(saved.pageScales.empty());
        QVERIFY(QMetaObject::invokeMethod(&window, "closeTab", Q_ARG(int, 0)));
    }

    // Checks failed original replacement leaves editable snapshot content available.
    void failedSaveRetainsEditableSnapshot()
    {
        QTemporaryDir files;
        const QString path = files.filePath("read-only.pdf");
        QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), path));
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(mervin::testing::openAndWait(window, path));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QVERIFY(mervin::testing::retryMutation([&] { return (tab->viewer()->annotModel()->addTextNote(0, {40, 40}, Qt::yellow, {}, "retained") >= 0); }));
        const auto permissions = QFile::permissions(path);
        QVERIFY(QFile::setPermissions(path, QFileDevice::ReadOwner | QFileDevice::ReadUser
                                            | QFileDevice::ReadGroup | QFileDevice::ReadOther));
        // Permission changes also update the source change time on some platforms.
        if (tab->sourceChangedOnDisk())
            answers_.append(QMessageBox::Yes);
        answers_.append(QMessageBox::Ok);
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QTRY_VERIFY(tab->hasRecoverySnapshot() && tab->isUsable());
        QTRY_VERIFY(answers_.isEmpty());
        QCOMPARE(tab->path(), path);
        QVERIFY(tab->viewer()->document());
        QTRY_COMPARE(tab->viewer()->annotModel()->pageAnnots(0).size(), 1u);
        QVERIFY(QFile::setPermissions(path, permissions));
        if (tab->sourceChangedOnDisk())
            answers_.append(QMessageBox::Yes);
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
        QTRY_VERIFY(!tab->hasRecoverySnapshot());
        auto saved = engine.openDocument(path);
        QVERIFY(saved);
        QCOMPARE(AnnotModel(*saved).pageAnnots(0)[0].contents, QStringLiteral("retained"));
    }

    // The completed worker has posted its result before the query is superseded.
    void documentSearchDiscardsQueuedCompletion_data()
    {
        QTest::addColumn<QString>("action");
        for (const char *action : {"replace", "cancel", "clear", "destroy"})
            QTest::newRow(action) << QString::fromLatin1(action);
    }

    void documentSearchDiscardsQueuedCompletion()
    {
        QFETCH(QString, action);
        SearchDeliveries deliveries;
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(doc);
        auto search = std::make_unique<DocumentSearch>(&engine);
        int oldDeliveries = 0;
        search->start(doc.get(), "STANDARD", false, false,
                      [&](const auto &) { ++oldDeliveries; });
        QVERIFY(deliveries.wait());
        QCOMPARE(oldDeliveries, 0);
        int newDeliveries = 0;
        size_t newMatches = 0;
        if (action == QLatin1String("destroy"))
            search.reset();
        else if (action == QLatin1String("cancel")) {
            search->cancel();
            search->cancel();
        } else if (action == QLatin1String("clear"))
            search->clear();
        else
            search->start(doc.get(), "STANDARD", false, false, [&](const auto &matches) {
                ++newDeliveries;
                newMatches = matches.size();
            });
        if (action == QLatin1String("replace"))
            QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(oldDeliveries, 0);
        QCOMPARE(newDeliveries, action == QLatin1String("replace") ? 1 : 0);
        if (!search)
            search = std::make_unique<DocumentSearch>(&engine);
        if (action != QLatin1String("replace")) {
            search->start(doc.get(), "STANDARD", false, false, [&](const auto &matches) {
                ++newDeliveries;
                newMatches = matches.size();
            });
            QTRY_COMPARE(newDeliveries, 1);
        }
        QCOMPARE(newMatches, size_t(doc->pageCount()));
    }

    // A search of text read before answers as the first search did, and never within start().
    void documentSearchRepeatsReadText()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(doc);
        const size_t pages = size_t(doc->pageCount());
        DocumentSearch search(&engine);
        std::optional<std::vector<TextMatch>> first;
        search.start(doc.get(), "standard", false, false, [&](auto matches) { first = std::move(matches); });
        QTRY_VERIFY(first);
        QCOMPARE(first->size(), pages);

        struct Case
        {
            QString query;
            bool matchCase;
            bool wholeWord;
            size_t matches;
        };
        for (const Case &c : {Case{"standard", false, false, pages}, Case{"standard", true, false, 0},
                              Case{"STAND", true, true, 0}, Case{"STANDARD", true, true, pages}}) {
            std::optional<std::vector<TextMatch>> repeated;
            search.start(doc.get(), c.query, c.matchCase, c.wholeWord,
                         [&](auto matches) { repeated = std::move(matches); });
            QVERIFY(!repeated);
            QTRY_VERIFY(repeated);
            QCOMPARE(repeated->size(), c.matches);
            for (size_t i = 0; i < repeated->size(); ++i) {
                QCOMPARE((*repeated)[i].page, (*first)[i].page);
                QCOMPARE((*repeated)[i].start, (*first)[i].start);
                QCOMPARE((*repeated)[i].length, 8);
            }
        }
    }

    // Replacement removes intermediate jobs before the serial search worker starts them.
    void documentSearchKeepsOnlyLatestPendingQuery()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(doc);
        auto entered = std::make_shared<QSemaphore>();
        auto release = std::make_shared<QSemaphore>();
        auto queued = std::make_shared<QSemaphore>();
        auto started = std::make_shared<QStringList>();
        DocumentSearch::testing::observe([entered, release, started, queued](auto phase, const QString &query) {
            if (phase == DocumentSearch::testing::Phase::CompletionQueued) {
                queued->release();
                return;
            }
            if (phase != DocumentSearch::testing::Phase::Started)
                return;
            started->append(query);
            if (query == QLatin1String("held")) {
                entered->release();
                release->tryAcquire(1, 10000);
            }
        });
        const auto reset = qScopeGuard([release] {
            release->release();
            DocumentSearch::testing::observe({});
        });
        DocumentSearch search(&engine);
        int completions = 0;
        size_t count = 0;
        const auto completed = [&](const auto &matches) { ++completions; count = matches.size(); };
        search.start(doc.get(), "held", false, false, completed);
        QVERIFY(entered->tryAcquire(1, 5000));
        search.start(doc.get(), "intermediate", false, false, completed);
        search.start(doc.get(), "STANDARD", false, false, completed);
        release->release();
        QVERIFY(queued->tryAcquire(2, 10000));
        QCoreApplication::processEvents();
        QCOMPARE(*started, QStringList({"held", "STANDARD"}));
        QCOMPARE(completions, 1);
        QCOMPARE(count, size_t(doc->pageCount()));
    }

    void documentSearchReplacedAndClosed()
    {
        SearchDeliveries deliveries;
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.setDocument(doc.get());
        viewer.startFind("STANDARD", false, false);
        QVERIFY(deliveries.wait());
        QSignalSpy changed(&viewer, &ViewerWidget::findStatusChanged);
        viewer.startFind("absent", false, false);
        QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(viewer.matchCount(), 0);
        for (const auto &status : changed)
            QCOMPARE(status[1].toInt(), 0);
        viewer.startFind("STANDARD", false, false);
        QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(viewer.matchCount(), doc->pageCount());
        viewer.startFind("The", false, false);
        QVERIFY(deliveries.wait());
        viewer.setDocument(nullptr);
        doc.reset();
        QCoreApplication::processEvents();
        QCOMPARE(viewer.matchCount(), 0);
        auto replacement = engine.openDocument(QStringLiteral(MERVIN_FIXTURE_PDF));
        QVERIFY(replacement);
        viewer.setDocument(replacement.get());
        viewer.startFind("STANDARD", false, false);
        QTRY_COMPARE(viewer.matchCount(), replacement->pageCount());
        viewer.setDocument(nullptr);
    }

    // Find sees a form field's new value once the edit is in the document, both in the
    // search left open and in a new one.
    void findSeesEditedFormValue()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 700);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomMode(ViewerWidget::ZoomMode::FitPage);
        viewer.setFormMode(true);
        viewer.startFind(QStringLiteral("value-0"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_VERIFY(viewer.viewport()->findChild<QLineEdit *>(Qt::FindDirectChildrenOnly));
        auto *editor = viewer.viewport()->findChild<QLineEdit *>(Qt::FindDirectChildrenOnly);
        QCOMPARE(editor->text(), QStringLiteral("value-0"));
        editor->setText(QStringLiteral("Cedar"));
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(viewer.matchCount(), 0);
        viewer.startFind(QStringLiteral("Cedar"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        viewer.setDocument(nullptr);
    }

    void findKeepsItsPlaceAfterAnEdit_data()
    {
        QTest::addColumn<bool>("forward");
        QTest::newRow("next") << true;
        QTest::newRow("previous") << false;
    }

    // Each page of the form has one field, "value-0" to "value-3". Editing the current
    // match away leaves none current, and Next or Previous goes on from its place.
    // Editing another match keeps the current one.
    void findKeepsItsPlaceAfterAnEdit()
    {
        QFETCH(bool, forward);
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        const auto edit = [&viewer](const QString &value) {
            QLineEdit *field = fieldEditor(viewer, value);
            if (field) {
                field->setText(QStringLiteral("Done"));
                viewer.commitActiveFormEditor();
            }
            return field != nullptr;
        };
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2));

        QVERIFY(edit(QStringLiteral("value-1")));
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), 0);
        if (forward)
            viewer.findNext();
        else
            viewer.findPrev();
        QCOMPARE(viewer.currentMatchNumber(), forward ? 2 : 1); // value-2 or value-0

        QVERIFY(edit(QStringLiteral("value-0")));
        QTRY_COMPARE(viewer.matchCount(), 2);
        QCOMPARE(viewer.currentMatchNumber(), forward ? 1 : 0); // value-2 kept, or none
        viewer.findNext();
        QCOMPARE(viewer.currentMatchNumber(), forward ? 2 : 1); // value-3, or value-2
        viewer.setDocument(nullptr);
    }

    // Editing the current match away and then typing it back without a step in between
    // makes the match at that place current again.
    void findMakesAMatchBackAtItsPlaceCurrent()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2));
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-1"));
        QVERIFY(field);
        field->setText(QStringLiteral("Done"));
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), 0);
        field->setText(QStringLiteral("value-1"));
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(viewer.matchCount(), 4);
        QCOMPARE(viewer.currentMatchNumber(), 2);
        viewer.setDocument(nullptr);
    }

    // An edit that ends while a new search still waits for its matches does not take
    // that search's place: it still goes to the first match from the current page on.
    void findStillGoesToTheNearestMatchAfterAnEditDuringIt()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 700);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomMode(ViewerWidget::ZoomMode::FitPage);
        viewer.setFormMode(true);
        viewer.goToPage(1);
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-1"));
        QVERIFY(field);
        QCOMPARE(viewer.currentPage(), 1);
        field->setText(QStringLiteral("Done"));

        auto entered = std::make_shared<QSemaphore>();
        auto release = std::make_shared<QSemaphore>();
        auto held = std::make_shared<std::atomic<bool>>(false);
        DocumentSearch::testing::observe([entered, release, held](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::Started && !held->exchange(true)) {
                entered->release();
                release->tryAcquire(1, 10000);
            }
        });
        const auto reset = qScopeGuard([release] {
            release->release();
            DocumentSearch::testing::observe({});
        });
        viewer.startFind(QStringLiteral("value"), false, false);
        QVERIFY(entered->tryAcquire(1, 5000));
        QSignalSpy edits(&viewer, &ViewerWidget::formEditsChanged);
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(edits.size(), 2); // accepted, then in the document
        release->release();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), 2); // value-2 on page 2
        QTRY_COMPARE(viewer.currentPage(), 2);
        viewer.setDocument(nullptr);
    }

    // An edit that ends while the tab runs an operation starts no search, since the
    // paused viewer must not read the document. The search runs once the operation
    // ends, keeping its place.
    void findWaitsForTheOperationAfterAnEdit()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        QWidget card(viewer.viewport());
        viewer.setFindCard(&card);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2));
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-1"));
        QVERIFY(field);
        field->setText(QStringLiteral("Done"));

        auto started = std::make_shared<std::atomic<int>>(0);
        DocumentSearch::testing::observe([started](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::Started)
                ++*started;
        });
        const auto reset = qScopeGuard([] { DocumentSearch::testing::observe({}); });
        QSignalSpy edits(&viewer, &ViewerWidget::formEditsChanged);
        viewer.commitActiveFormEditor(); // as TabPage::startOperation does
        viewer.pauseForOperation();
        QTRY_COMPARE(edits.size(), 2); // accepted, then in the document
        // A search started by the edit would report within this time.
        QVERIFY(!QTest::qWaitFor([&] { return started->load() > 0; }, 500));
        QCOMPARE(viewer.matchCount(), 4);

        viewer.resumeAfterOperation();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), 0);
        QCOMPARE(started->load(), 1);
        viewer.findNext();
        QCOMPARE(viewer.currentMatchNumber(), 2); // value-2
        viewer.setDocument(nullptr);
    }

    // An operation that stops the search an edit started has it run again afterwards,
    // although the matches from before the edit are still there.
    void findRunsAgainWhenAnOperationStopsItsRerun()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        QWidget card(viewer.viewport());
        viewer.setFindCard(&card);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2));
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-1"));
        QVERIFY(field);
        field->setText(QStringLiteral("Done"));

        auto entered = std::make_shared<QSemaphore>();
        auto release = std::make_shared<QSemaphore>();
        auto held = std::make_shared<std::atomic<bool>>(false);
        DocumentSearch::testing::observe([entered, release, held](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::Started && !held->exchange(true)) {
                entered->release();
                release->tryAcquire(1, 10000);
            }
        });
        const auto reset = qScopeGuard([release] {
            release->release();
            DocumentSearch::testing::observe({});
        });
        viewer.commitActiveFormEditor();
        QTRY_VERIFY(entered->available() > 0); // the edit ended and its search started
        viewer.pauseForOperation();
        release->release();
        viewer.resumeAfterOperation();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), 0);
        viewer.findPrev();
        QCOMPARE(viewer.currentMatchNumber(), 1); // value-0
        viewer.setDocument(nullptr);
    }

    void findKeepsAStepMadeWhileAnEditIsSearched_data()
    {
        QTest::addColumn<QString>("edited");
        QTest::addColumn<int>("number");
        QTest::addColumn<int>("next");
        QTest::newRow("step to a match the edit keeps") << QStringLiteral("value-0") << 2 << 3;
        QTest::newRow("step to a match the edit removed") << QStringLiteral("value-2") << 0 << 3;
    }

    // Next while an edit's search runs is not undone when the results arrive: the match
    // stepped to stays current, or, when the edit removed it, Next goes on from there.
    void findKeepsAStepMadeWhileAnEditIsSearched()
    {
        QFETCH(QString, edited);
        QFETCH(int, number);
        QFETCH(int, next);
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2)); // value-1
        QLineEdit *field = fieldEditor(viewer, edited);
        QVERIFY(field);
        field->setText(QStringLiteral("Done"));

        auto entered = std::make_shared<QSemaphore>();
        auto release = std::make_shared<QSemaphore>();
        auto held = std::make_shared<std::atomic<bool>>(false);
        DocumentSearch::testing::observe([entered, release, held](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::Started && !held->exchange(true)) {
                entered->release();
                release->tryAcquire(1, 10000);
            }
        });
        const auto reset = qScopeGuard([release] {
            release->release();
            DocumentSearch::testing::observe({});
        });
        viewer.commitActiveFormEditor();
        QTRY_VERIFY(entered->available() > 0); // the edit ended and its search started
        viewer.findNext();
        QCOMPARE(viewer.currentMatchNumber(), 3); // value-2, among the matches from before the edit
        release->release();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QCOMPARE(viewer.currentMatchNumber(), number);
        viewer.findNext();
        QCOMPARE(viewer.currentMatchNumber(), next); // value-3
        viewer.setDocument(nullptr);
    }

    // While the tab runs an operation, a new query or a restore only records what to
    // search. The viewer searches once afterwards, for the newest query.
    void findRequestsWaitForTheOperation()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);

        auto started = std::make_shared<std::atomic<int>>(0);
        DocumentSearch::testing::observe([started](auto phase, const QString &) {
            if (phase == DocumentSearch::testing::Phase::Started)
                ++*started;
        });
        const auto reset = qScopeGuard([] { DocumentSearch::testing::observe({}); });
        viewer.pauseForOperation();
        viewer.startFind(QStringLiteral("value-1"), false, false);
        viewer.restoreFind({QStringLiteral("value-2"), false, false, 0, std::nullopt});
        // A search started by either would report within this time.
        QVERIFY(!QTest::qWaitFor([&] { return started->load() > 0; }, 500));

        viewer.resumeAfterOperation();
        QTRY_COMPARE(viewer.matchCount(), 1);
        QCOMPARE(viewer.findQuery(), QStringLiteral("value-2"));
        QCOMPARE(viewer.currentMatchNumber(), 1);
        QCOMPARE(started->load(), 1);
        viewer.setDocument(nullptr);
    }

    // In Fill Forms mode the opaque editors cover the page's highlights, so the editor of
    // a field holding a match is tinted, the current match's in its own colour. The tint
    // follows Next, keeps the focused editor's typing, cursor and selection, goes with an
    // edit that removes the match and with clearing, and reaches editors made later.
    void formEditorsShowFindMatches()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.activateWindow();
        QVERIFY(QTest::qWaitForWindowActive(&viewer));
        viewer.setScale(0.25);
        viewer.setFormMode(true);
        const auto tint = [](QWidget *editor) { return editor->property("mervinFindMatch").toByteArray(); };
        const auto editors = [&viewer] {
            QList<QLineEdit *> found;
            for (int field = 0; field < 4; ++field)
                found << fieldEditor(viewer, QStringLiteral("value-%1").arg(field));
            return found;
        };
        // The editor's own surface, away from its text.
        const auto surface = [](QWidget *editor) {
            const QImage image = editor->grab().toImage();
            return image.pixelColor(image.width() - 4, image.height() / 2);
        };
        const auto near = [](const QColor &a, const QColor &b) {
            return std::abs(a.red() - b.red()) <= 3 && std::abs(a.green() - b.green()) <= 3
                && std::abs(a.blue() - b.blue()) <= 3;
        };
        viewer.startFind(QStringLiteral("value"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 4);
        QVERIFY(goToMatch(viewer, 2)); // value-1
        QList<QLineEdit *> fields = editors();
        QVERIFY(!fields.contains(nullptr));
        QTRY_COMPARE(tint(fields[1]), QByteArray("current"));
        QCOMPARE(tint(fields[0]), QByteArray("match"));
        QCOMPARE(tint(fields[3]), QByteArray("match"));
        QVERIFY(near(surface(fields[1]), QColor(0xf0, 0xb3, 0x69)));
        QVERIFY(near(surface(fields[0]), QColor(0xe9, 0xe8, 0x9e)));

        viewer.findNext(); // value-2
        QCOMPARE(tint(fields[2]), QByteArray("current"));
        QCOMPARE(tint(fields[1]), QByteArray("match"));

        QLineEdit *typing = fields[3];
        typing->setFocus();
        QTRY_VERIFY(typing->hasFocus());
        typing->setText(QStringLiteral("value-3 and more"));
        typing->setSelection(0, 5);
        viewer.findNext(); // value-3, whose committed text still matches
        QCOMPARE(tint(typing), QByteArray("current"));
        QVERIFY(typing->hasFocus());
        QCOMPARE(typing->text(), QStringLiteral("value-3 and more"));
        QCOMPARE(typing->selectedText(), QStringLiteral("value"));
        typing->setText(QStringLiteral("value-3"));

        fields[0]->setText(QStringLiteral("Done"));
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(viewer.matchCount(), 3);
        QTRY_COMPARE(tint(fields[0]), QByteArray());
        QCOMPARE(tint(fields[3]), QByteArray("current"));

        viewer.setFormMode(false);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        viewer.setFormMode(true);
        QLineEdit *later = fieldEditor(viewer, QStringLiteral("value-3"));
        QVERIFY(later);
        QTRY_COMPARE(tint(later), QByteArray("current"));
        QLineEdit *other = fieldEditor(viewer, QStringLiteral("value-1"));
        QVERIFY(other);
        QCOMPARE(tint(other), QByteArray("match"));

        viewer.clearFind();
        QCOMPARE(tint(later), QByteArray());
        QCOMPARE(tint(other), QByteArray());
        viewer.setDocument(nullptr);
    }

    // Text longer than its field keeps its unclipped place in the page text, so a match
    // near its end lies outside the field. It still tints that field's editor and no other,
    // and the page paints no highlight for it outside the field.
    void formEditorTintFollowsTheFieldNotTheTextsExtent()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(1.0);
        viewer.setFormMode(true);
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-0"));
        QVERIFY(field);
        QSignalSpy edits(&viewer, &ViewerWidget::formEditsChanged);
        field->setText(QString(30, QLatin1Char('W')) + QStringLiteral(" Cedar"));
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(edits.size(), 2); // accepted, then in the document
        viewer.startFind(QStringLiteral("Cedar"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_COMPARE(field->property("mervinFindMatch").toByteArray(), QByteArray("current"));
        const auto editors = viewer.viewport()->findChildren<QWidget *>(Qt::FindDirectChildrenOnly);
        for (QWidget *editor : editors) {
            if (editor != field && editor->property("mervinFindMatch").isValid())
                QCOMPARE(editor->property("mervinFindMatch").toByteArray(), QByteArray());
        }
        // The current-match highlight over white paper, (255, 187, 105), nowhere on the page.
        const QImage image = viewer.viewport()->grab().toImage();
        const qreal ratio = image.devicePixelRatio();
        int highlighted = 0;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                const QColor c = image.pixelColor(x, y);
                if (std::abs(c.red() - 255) <= 4 && std::abs(c.green() - 187) <= 6
                    && std::abs(c.blue() - 105) <= 6)
                    ++highlighted;
            }
        }
        QVERIFY2(highlighted == 0, qPrintable(QStringLiteral("%1 highlight pixels at ratio %2")
                                                  .arg(highlighted).arg(ratio)));
        viewer.setDocument(nullptr);
    }

    // A field whose widget is written into the page's annotation list has no object number
    // of its own; a match in its text still tints its editor.
    void formEditorTintFindsAWidgetWrittenInThePage()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("inline.pdf"));
        QVERIFY(writeFormPdf(path, "BT /F1 12 Tf 20 260 Td (Printed) Tj ET",
                             "<< /Type /Annot /Subtype /Widget /FT /Tx /T (inline) /V (Juniper) /F 4 "
                             "/Rect [20 200 220 220] /AP << /N 6 0 R >> >> 7 0 R",
                             "7 0 R",
                             {fieldAppearance("Juniper", 200),
                              "<< /Type /Annot /Subtype /Widget /FT /Tx /T (listed) /V (Other) /F 4 "
                              "/Rect [20 150 220 170] /AP << /N 8 0 R >> >>",
                              fieldAppearance("Other", 200)}));
        RenderEngine engine;
        auto doc = engine.openDocument(path);
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(1.0);
        viewer.setFormMode(true);
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("Juniper"));
        QVERIFY(field);
        viewer.startFind(QStringLiteral("Juniper"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_COMPARE(field->property("mervinFindMatch").toByteArray(), QByteArray("current"));
        viewer.setDocument(nullptr);
    }

    // At 300% a field shows the start of a long value, and the match lies past the field's
    // end in the unclipped text. Find and Next bring the field's editor, which shows the
    // match by its tint, into view instead of where the clipped text would be.
    void findBringsTheEditorOfAFieldMatchIntoView()
    {
        RenderEngine engine;
        auto doc = engine.openDocument(QStringLiteral(MERVIN_FORM_PDF));
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomEaseMs(0);
        viewer.setScale(1.0);
        viewer.setFormMode(true);
        QLineEdit *field = fieldEditor(viewer, QStringLiteral("value-0"));
        QVERIFY(field);
        QSignalSpy edits(&viewer, &ViewerWidget::formEditsChanged);
        const QString value = QString(42, QLatin1Char('W')) + QStringLiteral(" Cedar");
        field->setText(value);
        viewer.commitActiveFormEditor();
        QTRY_COMPARE(edits.size(), 2); // accepted, then in the document
        viewer.setScale(3.0);
        const auto inView = [&] {
            QLineEdit *editor = fieldEditor(viewer, value);
            return editor && editor->isVisible() && viewer.viewport()->rect().intersects(editor->geometry())
                   && editor->property("mervinFindMatch").toByteArray() == QByteArray("current");
        };
        viewer.startFind(QStringLiteral("Cedar"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_VERIFY(inView());
        viewer.verticalScrollBar()->setValue(viewer.verticalScrollBar()->maximum());
        viewer.horizontalScrollBar()->setValue(viewer.horizontalScrollBar()->maximum());
        QTRY_VERIFY(!inView());
        viewer.findNext();
        QTRY_VERIFY(inView());
        viewer.setDocument(nullptr);
    }

    // A field wider than the view holds a match at its start and one at its end. Find leaves
    // the first, which is in view, where it is; Next and Previous move the view between them.
    void findMovesBetweenMatchesInAFieldWiderThanTheView()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("wide.pdf"));
        const QByteArray value = "Juniper" + QByteArray(130, '.') + "Juniper";
        QVERIFY(writeFormPdf(path, "", "6 0 R", "6 0 R",
                             {"<< /Type /Annot /Subtype /Widget /FT /Tx /T (wide) /V (" + value + ") /F 4 "
                              "/Rect [20 200 560 220] /AP << /N 7 0 R >> >>",
                              fieldAppearance(value, 540)},
                             "[0 0 612 300]"));
        RenderEngine engine;
        auto doc = engine.openDocument(path);
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 700);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomEaseMs(0);
        viewer.setScale(2.0);
        viewer.setFormMode(true);
        QLineEdit *field = fieldEditor(viewer, QString::fromLatin1(value));
        QVERIFY(field);
        QVERIFY(field->width() > viewer.viewport()->width());
        QScrollBar *bar = viewer.horizontalScrollBar();
        bar->setValue(0);
        viewer.startFind(QStringLiteral("Juniper"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 2);
        QTRY_COMPARE(viewer.currentMatchNumber(), 1);
        QCOMPARE(bar->value(), 0);
        viewer.findNext();
        QCOMPARE(viewer.currentMatchNumber(), 2);
        QVERIFY2(bar->value() > 0, qPrintable(QString::number(bar->value())));
        viewer.findPrev();
        QCOMPARE(viewer.currentMatchNumber(), 1);
        QCOMPARE(bar->value(), 0);
        viewer.setDocument(nullptr);
    }

    // A long value runs past its field, which lies far from the page's top-left corner, and
    // its match lies past the field's end. Find brings the field's editor into view.
    void findBringsAFieldFarFromThePageCornerIntoView()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("far.pdf"));
        const QByteArray value = QByteArray(42, 'W') + " Cedar";
        QVERIFY(writeFormPdf(path, "", "6 0 R", "6 0 R",
                             {"<< /Type /Annot /Subtype /Widget /FT /Tx /T (far) /V (" + value + ") /F 4 "
                              "/Rect [300 100 500 120] /AP << /N 7 0 R >> >>",
                              fieldAppearance(value, 200)},
                             "[0 0 612 792]"));
        RenderEngine engine;
        auto doc = engine.openDocument(path);
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 700);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomEaseMs(0);
        viewer.setScale(3.0);
        viewer.setFormMode(true);
        viewer.horizontalScrollBar()->setValue(0);
        viewer.verticalScrollBar()->setValue(0);
        viewer.startFind(QStringLiteral("Cedar"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_VERIFY([&] {
            QLineEdit *editor = fieldEditor(viewer, QString::fromLatin1(value));
            return editor && viewer.viewport()->rect().intersects(editor->geometry())
                   && editor->property("mervinFindMatch").toByteArray() == QByteArray("current");
        }());
        viewer.setDocument(nullptr);
    }

    void findMovesTheCardOffAMatchThatScrollingCannotUncover_data()
    {
        QTest::addColumn<bool>("fillForms");
        QTest::newRow("page highlight") << false;
        QTest::newRow("tinted field") << true;
    }

    // At Fit Page nothing scrolls, so a match under the find card stays hidden unless the
    // card moves: it goes to the bottom right, keeps the typing and the focus, and the page
    // stays where it is. Closing Find puts it back.
    void findMovesTheCardOffAMatchThatScrollingCannotUncover()
    {
        QFETCH(bool, fillForms);
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.resize(900, 700);
        tab.show();
        QVERIFY(QTest::qWaitForWindowActive(&tab));
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
        viewer->setFormMode(fillForms); // a document with fields opens in Fill Forms mode
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        QCOMPARE(viewer->matchCount(), 2);
        card->next(); // as Enter does
        QCOMPARE(viewer->currentMatchNumber(), 2);

        QTRY_VERIFY(cardInTheCorner(card, usual));
        QCOMPARE(viewer->verticalScrollBar()->maximum(), 0);
        QCOMPARE(viewer->horizontalScrollBar()->maximum(), 0);
        const QRect moved = card->geometry();
        auto *field = card->findChild<QLineEdit *>(QStringLiteral("findField"));
        QVERIFY(field->hasFocus());
        QCOMPARE(field->text(), QStringLiteral("Cedar"));
        QRect match;
        if (fillForms) {
            QLineEdit *editor = fieldEditor(*viewer, QStringLiteral("Cedar"));
            QVERIFY(editor);
            QCOMPARE(editor->property("mervinFindMatch").toByteArray(), QByteArray("current"));
            match = editor->geometry();
        } else {
            // The upper half holds only the field's match, which Next stops showing as current.
            const QRect upper(0, 0, viewer->viewport()->width(), viewer->viewport()->height() / 2);
            match = paintChange(*viewer, upper, [card] { card->next(); });
            card->prev();
            QCOMPARE(viewer->currentMatchNumber(), 2);
            QTRY_VERIFY(cardInTheCorner(card, usual));
        }
        const QString where = QStringLiteral("match %1,%2 %3x%4, card %5,%6 %7x%8 before, %9,%10 after")
                                  .arg(match.x()).arg(match.y()).arg(match.width()).arg(match.height())
                                  .arg(usual.x()).arg(usual.y()).arg(usual.width()).arg(usual.height())
                                  .arg(moved.x()).arg(moved.y());
        QVERIFY2(usual.intersects(match), qPrintable(where));
        QVERIFY2(!moved.intersects(match), qPrintable(where));
        if (fillForms) {
            QWidget *top = viewer->viewport()->childAt(moved.center());
            QVERIFY(top == card || card->isAncestorOf(top));
        }
        card->dismiss();
        QTRY_COMPARE(card->geometry(), usual);
        viewer->setDocument(nullptr);
    }

    // The card moved aside returns once the current match is clear of its usual place: when
    // Next goes to a match elsewhere, when the query is deleted and when a new query finds
    // nothing.
    void theCardReturnsOnceTheMatchIsClearOfItsPlace()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 700);
        tab.show();
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        QCOMPARE(viewer->currentMatchNumber(), 1);
        QCOMPARE(card->geometry(), usual);
        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QTRY_VERIFY(cardInTheCorner(card, usual));

        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 1);
        QTRY_COMPARE(card->geometry(), usual);
        card->prev();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QTRY_VERIFY(cardInTheCorner(card, usual));

        card->findChild<QLineEdit *>(QStringLiteral("findField"))->clear();
        QTRY_COMPARE(card->geometry(), usual);
        QCOMPARE(viewer->matchCount(), 0);

        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QTRY_VERIFY(cardInTheCorner(card, usual));

        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        QCOMPARE(viewer->matchCount(), 0);
        QTRY_COMPARE(card->geometry(), usual);
        viewer->setDocument(nullptr);
    }

    // A zoom that brings the current match under the card moves the card aside without
    // scrolling, as Find does. A scroll that brings it there leaves the card in place, so the
    // card does not hop while the user scrolls.
    void aZoomMovesTheCardOffTheCurrentMatchAndAScrollDoesNot()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 700);
        tab.show();
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitWidth);
        viewer->setFormMode(true);
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        const int fitWidthView = viewer->viewport()->width();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QLineEdit *editor = fieldEditor(*viewer, QStringLiteral("Cedar"));
        QVERIFY(editor);
        QTRY_VERIFY(editor->property("mervinFindMatch").toByteArray() == QByteArray("current")
                    && viewer->viewport()->rect().contains(editor->geometry())
                    && !usual.intersects(editor->geometry()));
        QCoreApplication::sendPostedEvents();
        QCOMPARE(card->geometry(), usual);

        QScrollBar *bar = viewer->verticalScrollBar();
        bar->setValue(bar->value() + editor->geometry().center().y() - usual.center().y());
        QVERIFY(usual.intersects(editor->geometry()));
        QCoreApplication::sendPostedEvents();
        QCOMPARE(card->geometry(), usual);

        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
        // Fit Page has no vertical scroll bar, so the viewport and the card's usual place
        // reach further right.
        const auto home = [&] {
            return usual.translated(viewer->viewport()->width() - fitWidthView, 0);
        };
        QTRY_VERIFY(cardInTheCorner(card, home()));
        QCOMPARE(bar->maximum(), 0);
        QVERIFY(home().intersects(editor->geometry()));
        QVERIFY(!card->geometry().intersects(editor->geometry()));
        viewer->setDocument(nullptr);
    }

    // Dragging the Measure panel drags the card's usual place with it. Once that place is
    // clear of the match, the card leaves the corner and takes it.
    void draggingAnotherPanelBringsTheCardBack()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 700);
        tab.show();
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setZoomMode(ViewerWidget::ZoomMode::FitPage);
        viewer->setMeasureMode(true);
        QWidget *panel = tab.measurePanel();
        QTRY_VERIFY(panel->isVisible());
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QTRY_VERIFY(cardInTheCorner(card, usual));
        QCoreApplication::sendPostedEvents();
        QVERIFY(cardInTheCorner(card, usual));
        const QRect corner = card->geometry();

        const QPoint body(2, 2);
        QVERIFY(!panel->childAt(body));
        const QPoint global(400, 300);
        const QPoint delta(0, 300);
        QMouseEvent press(QEvent::MouseButtonPress, body, global, Qt::LeftButton, Qt::LeftButton, {});
        QCoreApplication::sendEvent(panel, &press);
        QMouseEvent move(QEvent::MouseMove, body + delta, global + delta, Qt::NoButton, Qt::LeftButton, {});
        QCoreApplication::sendEvent(panel, &move);
        QMouseEvent release(QEvent::MouseButtonRelease, body + delta, global + delta, Qt::LeftButton,
                            Qt::NoButton, {});
        QCoreApplication::sendEvent(panel, &release);

        QVERIFY(panel->geometry().top() > usual.bottom() + 200);
        QVERIFY(!panel->geometry().intersects(corner));
        // No wait: a later view update would also bring the card back.
        QCoreApplication::sendPostedEvents();
        QVERIFY(!cardInTheCorner(card, usual));
        QCOMPARE(card->geometry().right(), panel->geometry().right());
        QVERIFY(card->geometry().bottom() < panel->geometry().top());
        QVERIFY(card->geometry().top() > usual.bottom());
        viewer->setDocument(nullptr);
    }

    // A page that can scroll, but not far enough to uncover the match under the card, goes
    // back to where it was, and the card moves aside instead. The field touches the page's top
    // edge, so the page cannot scroll it below the card, and the page is a little wider than
    // the view, so a scroll to the right moves it a little but cannot clear the wide card.
    void aScrollThatCannotUncoverTheMatchIsUndone()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path, 790));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(650, 700);
        tab.show();
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setScale(1.0);
        viewer->setFormMode(true);
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        QCOMPARE(viewer->currentMatchNumber(), 1);
        QScrollBar *across = viewer->horizontalScrollBar();
        QScrollBar *down = viewer->verticalScrollBar();
        across->setValue(0);
        down->setValue(0);
        QLineEdit *editor = fieldEditor(*viewer, QStringLiteral("Cedar"));
        QVERIFY(editor);
        QVERIFY(across->maximum() > 0);
        QVERIFY(viewer->viewport()->rect().contains(editor->geometry()));
        QVERIFY(usual.intersects(editor->geometry()));

        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);
        QTRY_VERIFY(cardInTheCorner(card, usual));
        QCOMPARE(across->value(), 0);
        QCOMPARE(down->value(), 0);
        QVERIFY(!card->geometry().intersects(editor->geometry()));
        viewer->setDocument(nullptr);
    }

    // Where scrolling can uncover a match under the card, Find scrolls and the card stays.
    void findScrollsAMatchClearOfTheCardWhereItCan()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("corners.pdf"));
        QVERIFY(writeCornersPdf(path));
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 700);
        tab.show();
        QVERIFY(tab.open(path));
        ViewerWidget *viewer = tab.viewer();
        viewer->setZoomEaseMs(0);
        viewer->setScale(2.0);
        viewer->setFormMode(true);
        FindCard *card = tab.findCard();
        card->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        const QRect usual = card->geometry();
        card->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents();
        QCOMPARE(viewer->currentMatchNumber(), 1);
        viewer->horizontalScrollBar()->setValue(viewer->horizontalScrollBar()->maximum());
        viewer->verticalScrollBar()->setValue(0);
        QLineEdit *editor = fieldEditor(*viewer, QStringLiteral("Cedar"));
        QVERIFY(editor);
        viewer->verticalScrollBar()->setValue(editor->geometry().center().y() - usual.center().y());
        QVERIFY(usual.intersects(editor->geometry()));
        const int scrolled = viewer->verticalScrollBar()->value();
        card->next();
        QCOMPARE(viewer->currentMatchNumber(), 2);

        QTRY_VERIFY(viewer->verticalScrollBar()->value() != scrolled);
        QCOMPARE(card->geometry(), usual);
        QCOMPARE(editor->property("mervinFindMatch").toByteArray(), QByteArray("current"));
        QVERIFY(viewer->viewport()->rect().contains(editor->geometry()));
        QVERIFY(!usual.intersects(editor->geometry()));
        viewer->setDocument(nullptr);
    }

    // A read-only field has no editor, so the page highlight shows its match, also where the
    // text runs past the field: Find scrolls to the text, and the highlight is in view.
    void findScrollsToTheTextOfAReadOnlyField()
    {
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("readonly.pdf"));
        const QByteArray value = QByteArray(42, 'W') + " Cedar";
        QVERIFY(writeFormPdf(path, "", "6 0 R", "6 0 R",
                             {"<< /Type /Annot /Subtype /Widget /FT /Tx /Ff 1 /T (fixed) /V (" + value + ") /F 4 "
                              "/Rect [20 200 220 220] /AP << /N 7 0 R >> >>",
                              fieldAppearance(value, 200)},
                             "[0 0 612 300]"));
        RenderEngine engine;
        auto doc = engine.openDocument(path);
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 700);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setZoomEaseMs(0);
        viewer.setScale(3.0);
        viewer.setFormMode(true);
        viewer.horizontalScrollBar()->setValue(0);
        viewer.startFind(QStringLiteral("Cedar"), false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        QTRY_COMPARE(viewer.currentMatchNumber(), 1);
        QVERIFY(viewer.viewport()->findChildren<QLineEdit *>(Qt::FindDirectChildrenOnly).isEmpty());
        // The highlight is what the viewer's own paint loses when the search ends.
        const QImage found = ownPaint(viewer);
        viewer.clearFind();
        const QImage cleared = ownPaint(viewer);
        int highlight = 0;
        for (int y = 0; y < found.height(); ++y) {
            for (int x = 0; x < found.width(); ++x)
                highlight += found.pixel(x, y) != cleared.pixel(x, y);
        }
        QVERIFY2(highlight > 0, "the match's highlight is out of view");
        viewer.setDocument(nullptr);
    }

    // With the find card closed after a search that found nothing, the query is typed into a
    // field and the card opened again (F3) while the field still has focus. The reopened search
    // runs before the focus loss commits the value; the match the edit adds becomes current.
    void reopenedSearchMakesTheMatchOfAnUncommittedValueCurrent()
    {
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 900);
        tab.show();
        QVERIFY(tab.open(QStringLiteral(MERVIN_FORM_PDF)));
        ViewerWidget *viewer = tab.viewer();
        viewer->setFormMode(true);
        QLineEdit *field = fieldEditor(*viewer, QStringLiteral("value-0"));
        QVERIFY(field);
        tab.findCard()->open(QStringLiteral("Cedar"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents(); // the result, which also keeps the small document's text
        QCOMPARE(viewer->matchCount(), 0);
        tab.findCard()->dismiss();
        field->setText(QStringLiteral("Cedar"));
        tab.findCard()->open(); // what F3 does with the card closed
        QFocusEvent focusOut(QEvent::FocusOut); // the card took the focus: the value is committed
        QCoreApplication::sendEvent(field, &focusOut);
        QTRY_COMPARE(viewer->matchCount(), 1);
        QTRY_COMPARE(viewer->currentMatchNumber(), 1);
        viewer->setDocument(nullptr);
    }

    // In single-page mode a search finds `value-2` on page 3. With the card closed and page 1
    // shown, page 1's field gets `value-2` too, and the card opens again (F3) while the field
    // still has focus. The reopened search's matches describe the document before the edit; the
    // view stays on page 1, and the match in the edited field becomes current.
    void reopenedSearchStaysOnTheEditedFieldsPage()
    {
        SearchDeliveries deliveries;
        RenderEngine engine;
        TabPage tab(&engine);
        tab.setAttribute(Qt::WA_DontShowOnScreen);
        tab.resize(900, 900);
        tab.show();
        QVERIFY(tab.open(QStringLiteral(MERVIN_FORM_PDF)));
        ViewerWidget *viewer = tab.viewer();
        viewer->setLayoutMode({ViewLayout::Scroll::Single, false});
        viewer->setFormMode(true);
        tab.findCard()->open(QStringLiteral("value-2"));
        QVERIFY(deliveries.wait());
        QCoreApplication::sendPostedEvents(); // the result, which also keeps the small document's text
        QCOMPARE(viewer->matchCount(), 1);
        QCOMPARE(viewer->currentPage(), 2);
        tab.findCard()->dismiss();
        viewer->goToPage(0);
        QLineEdit *field = fieldEditor(*viewer, QStringLiteral("value-0"));
        QVERIFY(field);
        QSignalSpy pages(viewer, &ViewerWidget::pageChanged);
        field->setText(QStringLiteral("value-2"));
        tab.findCard()->open(); // what F3 does with the card closed
        QFocusEvent focusOut(QEvent::FocusOut); // the card took the focus: the value is committed
        QCoreApplication::sendEvent(field, &focusOut);
        QTRY_COMPARE(viewer->matchCount(), 2);
        QTRY_COMPARE(viewer->currentMatchNumber(), 1);
        QCOMPARE(viewer->currentPage(), 0);
        for (const QList<QVariant> &change : pages)
            QCOMPARE(change.at(0).toInt(), 1); // never another page
        viewer->setDocument(nullptr);
    }

    // A match whose text two fields drew, as MuPDF joins adjacent fields on one line, tints
    // both editors and paints no page highlight. A match that also takes in printed text
    // tints the field's editor and keeps the page highlight. Printed text under a field, such
    // as a date pattern, tints that field's editor and keeps its page highlight.
    void formEditorTintFollowsEachPartOfAMatch_data()
    {
        QTest::addColumn<QString>("query");
        QTest::addColumn<QStringList>("tinted"); // the editors' values
        QTest::addColumn<bool>("highlighted");
        QTest::newRow("two fields") << QStringLiteral("555 1234")
                                    << QStringList{QStringLiteral("555"), QStringLiteral(" 1234")} << false;
        QTest::newRow("printed text and a field") << QStringLiteral("Tel 555")
                                                  << QStringList{QStringLiteral("555")} << true;
        QTest::newRow("printed text under a field") << QStringLiteral("YYYY")
                                                    << QStringList{QStringLiteral("date")} << true;
    }

    void formEditorTintFollowsEachPartOfAMatch()
    {
        QFETCH(QString, query);
        QFETCH(QStringList, tinted);
        QFETCH(bool, highlighted);
        QTemporaryDir files;
        const QString path = files.filePath(QStringLiteral("parts.pdf"));
        // "Tel ", printed last, ends where the first field's text starts, which ends where the
        // second field's starts. The date pattern lies inside the third field.
        QVERIFY(writeFormPdf(path,
                             "BT /F1 12 Tf 30 105 Td (DD.MM.YYYY) Tj ET BT /F1 12 Tf 1.996 205 Td (Tel ) Tj ET",
                             "6 0 R 8 0 R 10 0 R", "6 0 R 8 0 R 10 0 R",
                             {"<< /Type /Annot /Subtype /Widget /FT /Tx /T (area) /V (555) /F 4 "
                              "/Rect [20 200 42.016 220] /AP << /N 7 0 R >> >>",
                              fieldAppearance("555", 22),
                              "<< /Type /Annot /Subtype /Widget /FT /Tx /T (number) /V ( 1234) /F 4 "
                              "/Rect [40.016 200 140 220] /AP << /N 9 0 R >> >>",
                              fieldAppearance(" 1234", 100),
                              "<< /Type /Annot /Subtype /Widget /FT /Tx /T (when) /V (date) /F 4 "
                              "/Rect [20 100 220 120] /AP << /N 11 0 R >> >>",
                              fieldAppearance("", 200)}));
        RenderEngine engine;
        auto doc = engine.openDocument(path);
        QVERIFY(doc);
        ViewerWidget viewer(&engine);
        viewer.resize(900, 1000);
        viewer.setDocument(doc.get());
        viewer.show();
        viewer.setScale(1.0);
        viewer.setFormMode(true);
        QVERIFY(fieldEditor(viewer, QStringLiteral("date")));
        viewer.startFind(query, false, false);
        QTRY_COMPARE(viewer.matchCount(), 1);
        const auto states = [&] {
            QStringList current;
            for (auto *line : viewer.viewport()->findChildren<QLineEdit *>(Qt::FindDirectChildrenOnly)) {
                if (line->property("mervinFindMatch").toByteArray() == QByteArray("current"))
                    current << line->text();
            }
            current.sort();
            return current;
        };
        std::sort(tinted.begin(), tinted.end());
        QTRY_COMPARE(states(), tinted);
        // The page highlight is what the viewer's own paint loses when the search ends.
        const QImage found = ownPaint(viewer);
        viewer.clearFind();
        const QImage cleared = ownPaint(viewer);
        QCOMPARE(found.size(), cleared.size());
        int highlight = 0;
        for (int y = 0; y < found.height(); ++y) {
            for (int x = 0; x < found.width(); ++x)
                highlight += found.pixel(x, y) != cleared.pixel(x, y);
        }
        QVERIFY2((highlight > 0) == highlighted, qPrintable(QStringLiteral("%1 highlight pixels").arg(highlight)));
        viewer.setDocument(nullptr);
    }

    // Each tab keeps its own field, result count and navigation; dismiss clears only its viewer.
    void tabFindStateAndClearAreIndependent()
    {
        SearchDeliveries deliveries;
        RenderEngine engine;
        QTabWidget tabs;
        auto *first = new TabPage(&engine);
        auto *second = new TabPage(&engine);
        tabs.addTab(first, "first");
        tabs.addTab(second, "second");
        tabs.resize(900, 700);
        tabs.show();
        QVERIFY(first->open(QStringLiteral(MERVIN_FIXTURE_PDF)));
        QVERIFY(second->open(QStringLiteral(MERVIN_FIXTURE_PDF)));
        const auto options = first->findCard()->findChildren<QCheckBox *>();
        QCOMPARE(options.size(), 2);
        for (auto *option : options)
            option->setChecked(true);
        first->findCard()->open(QStringLiteral("STANDARD"));
        QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(first->viewer()->matchCount(), 4);
        QCOMPARE(first->viewer()->currentMatchNumber(), 1);
        QVERIFY(first->viewer()->findCaseSensitive());
        QVERIFY(first->viewer()->findWholeWord());
        first->findCard()->next();
        QCOMPARE(first->viewer()->currentMatchNumber(), 2);
        QCOMPARE(first->findCard()->findChild<QLabel *>("findCount")->text(), QStringLiteral("2 of 4"));
        tabs.setCurrentWidget(second);
        second->findCard()->open(QStringLiteral("absent"));
        QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(second->viewer()->matchCount(), 0);
        QVERIFY(!second->viewer()->findCaseSensitive());
        QVERIFY(!second->viewer()->findWholeWord());
        QCOMPARE(second->findCard()->findChild<QLabel *>("findCount")->text(), QStringLiteral("No results"));
        QCOMPARE(first->findCard()->query(), QStringLiteral("STANDARD"));
        QVERIFY(first->findCard()->isOpen());
        QVERIFY(first->findCard()->caseSensitive());
        QVERIFY(first->findCard()->wholeWord());
        QCOMPARE(first->viewer()->currentMatchNumber(), 2);
        second->findCard()->dismiss();
        QVERIFY(second->viewer()->findQuery().isEmpty());
        QCOMPARE(second->viewer()->matchCount(), 0);
        QCOMPARE(first->viewer()->matchCount(), 4);
        tabs.setCurrentWidget(first);
        first->findCard()->prev();
        QCOMPARE(first->viewer()->currentMatchNumber(), 1);
        first->findCard()->dismiss();
        QVERIFY(first->viewer()->findQuery().isEmpty());
        QCOMPARE(first->viewer()->matchCount(), 0);
        QCOMPARE(first->findCard()->query(), QStringLiteral("STANDARD"));
        first->findCard()->open();
        QVERIFY(deliveries.wait());
        QCoreApplication::processEvents();
        QCOMPARE(first->viewer()->matchCount(), 4);
        QCOMPARE(second->findCard()->query(), QStringLiteral("absent"));
        QVERIFY(!second->findCard()->isOpen());
    }

    /// Moving the last tab destroys its old window while selection extraction survives.
    void pendingFindSurvivesSourceWindowDestruction()
    {
        WindowManager manager;
        QPointer<MainWindow> source = manager.createWindow();
        MainWindow *target = manager.createWindow();
        QVERIFY(testing::openAndWait(*source, QStringLiteral(MERVIN_FIXTURE_PDF)));
        auto *tab = source->findChild<TabPage *>();
        QVERIFY(tab);
        QAction *find = nullptr;
        for (auto *action : source->findChildren<QAction *>())
            if (action->shortcut() == QKeySequence(QKeySequence::Find)) find = action;
        QVERIFY(find);
        tab->viewer()->selectAll();
        QSemaphore entered, release;
        std::atomic<bool> once{true};
        ViewerQueries::testing::observe([&](bool edit, int key) {
            if (!edit && key == -5 && once.exchange(false)) { entered.release(); release.acquire(); }
        });
        const auto unblock = qScopeGuard([&] { release.release(100); ViewerQueries::testing::observe({}); });
        find->trigger();
        QTRY_VERIFY(entered.available() == 1);
        manager.mergeTab(source, 0, target, 0);
        QTRY_VERIFY(source.isNull());
        QCOMPARE(target->findChild<TabPage *>(), tab);
        QVERIFY(tab->findCard()->query().isEmpty());
        bool finished = false;
        tab->viewer()->requestFindPreset([&](QString preset) {
            finished = preset.contains(QStringLiteral("STANDARD TEST"));
        });
        release.release();
        QTRY_VERIFY(finished);
        QVERIFY(tab->findCard()->query().isEmpty());
    }

    void findSelectionArrivesWithoutReplacingNewTyping()
    {
        RenderEngine engine;
        MainWindow window(&engine, nullptr);
        QVERIFY(testing::openAndWait(window, QStringLiteral(MERVIN_FIXTURE_PDF)));
        auto *tab = window.findChild<TabPage *>();
        QVERIFY(tab);
        QAction *find = nullptr;
        for (auto *action : window.findChildren<QAction *>())
            if (action->shortcut() == QKeySequence(QKeySequence::Find)) find = action;
        QVERIFY(find);
        tab->viewer()->selectAll();
        QSemaphore entered, release;
        ViewerQueries::testing::observe([&](bool edit, int key) {
            if (!edit && key == -5) { entered.release(); release.acquire(); }
        });
        const auto unblock = qScopeGuard([&] { release.release(100); ViewerQueries::testing::observe({}); });
        find->trigger();
        QVERIFY(tab->findCard()->isOpen());
        QTRY_VERIFY(entered.available() == 1);
        entered.acquire();
        release.release();
        QTRY_VERIFY(tab->findCard()->query().contains(QStringLiteral("STANDARD TEST")));

        find->trigger();
        QTRY_VERIFY(entered.available() == 1);
        auto *field = tab->findCard()->findChild<QLineEdit *>(QStringLiteral("findField"));
        QVERIFY(field);
        QTest::keyClicks(field, QStringLiteral("typed while loading"));
        ViewerQueries::testing::observe({});
        release.release();
        bool finished = false;
        tab->viewer()->requestFindPreset([&](QString) { finished = true; });
        QTRY_VERIFY(finished);
        QCOMPARE(field->text(), QStringLiteral("typed while loading"));
    }

private:
    std::unique_ptr<QTemporaryDir> profile_;
    QTimer dialogs_;
    QList<QMessageBox::StandardButton> answers_;
    QStringList clicked_; // the text of each button the dialog handler clicked
    QStringList unexpectedDialogs_;
};

QTEST_MAIN(TstDocumentWorkflow)
#include "tst_document_workflow.moc"
