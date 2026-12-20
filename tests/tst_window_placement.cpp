#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "ui/MainWindow.h"
#include "ui/TabPage.h"
#include "ui/WindowPlacement.h"
#include "dialogs/LayoutMinimum.h"
#include "dialogs/PrintDialog.h"
#include "dialogs/SettingsDialog.h"
#include "ui/LanguageCombo.h"
#include "ui/Theme.h"
#include "render/RenderEngine.h"

#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFontDatabase>
#include <QLabel>
#include <QMenu>
#include <QPointer>
#include <QPrinter>
#include <QPushButton>
#include <QScreen>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QTemporaryDir>
#include <QVBoxLayout>
#include <QtTest>

class TstWindowPlacement : public QObject
{
    Q_OBJECT

private slots:
    // Offscreen Windows needs an explicit font, just like the Print layout suite.
    void initTestCase()
    {
        const QString fontPath = qEnvironmentVariable("MERVIN_TEST_FONT");
        if (!fontPath.isEmpty()) {
            const QString latinPath = QFileInfo(fontPath).absoluteDir().filePath(
                QStringLiteral("NotoSans-Regular.ttf"));
            QVERIFY2(QFontDatabase::addApplicationFont(latinPath) >= 0,
                     qPrintable(QStringLiteral("Could not load %1. Run scripts/fetch-test-font.py.")
                                    .arg(latinPath)));
        }
        QVERIFY2(QFontDatabase::families().contains(QStringLiteral("Noto Sans")),
                 "Noto Sans is required. Set MERVIN_TEST_FONT after running scripts/fetch-test-font.py.");
        QApplication::setFont(QFont(QStringLiteral("Noto Sans"), 10));
    }

    // An oversized client and its native frame must both fit, even when the
    // dialog was explicitly positioned beyond the bottom-right screen edge.
    void oversizedDialogFits()
    {
        QDialog dialog;
        auto *layout = new QVBoxLayout(&dialog);
        layout->addWidget(new QLabel(QStringLiteral("Window content")));
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        layout->addWidget(buttons);
        const QRect available = dialog.screen()->availableGeometry();
        dialog.resize(available.size() + QSize(200, 200));
        dialog.move(available.bottomRight() - QPoint(100, 100));
        dialog.show();
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
        for (QAbstractButton *button : buttons->buttons())
            QVERIFY(available.contains(QRect(button->mapToGlobal(QPoint()), button->size())));
        dialog.resize(dialog.width(), available.height() + 100);
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
    }

    // Child dialogs stay on the parent's monitor, including negative coordinates.
    void dialogUsesParentsScreen()
    {
        const auto screens = QGuiApplication::screens();
        QCOMPARE(screens.size(), 3);
        const QRect available = screens.at(1)->availableGeometry();
        QWidget parent;
        parent.resize(400, 300);
        parent.move(available.bottomRight() - QPoint(450, 350));
        parent.show();
        QTRY_COMPARE(parent.screen(), screens.at(1));
        QDialog dialog(&parent);
        dialog.resize(800, 700);
        dialog.show();
        QTRY_COMPARE(dialog.screen(), screens.at(1));
        QTest::qWait(50);
        qInfo() << "Parent monitor" << available << "dialog frame" << dialog.frameGeometry()
                << "minimum" << dialog.minimumSize() << "client" << dialog.geometry();
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
    }

    // A document's toolbar text can change without growing the window. Preserve
    // a user's deliberate placement across adjacent monitors in that case.
    void layoutChangesPreservePlacementAcrossScreens()
    {
        QWidget window;
        auto *layout = new QVBoxLayout(&window);
        auto *label = new QLabel(QStringLiteral("Page 1 of 2"));
        layout->addWidget(label);
        window.resize(400, 300);
        window.show();
        QVERIFY(QTest::qWaitForWindowExposed(&window));
        QTest::qWait(50);
        window.move(-200, 100);
        QTest::qWait(50);
        const QRect placed = window.frameGeometry();
        const QSize size = window.size();
        const auto screens = QGuiApplication::screens();
        QVERIFY(!screens.at(0)->availableGeometry().contains(placed));
        QVERIFY(!screens.at(1)->availableGeometry().contains(placed));
        QVERIFY((QRegion(screens.at(0)->availableGeometry())
                 | QRegion(screens.at(1)->availableGeometry())).contains(placed));

        label->setText(QStringLiteral("Page 10000 of 10000"));
        QCoreApplication::sendPostedEvents(nullptr, QEvent::LayoutRequest);
        QTest::qWait(50);
        QCOMPARE(window.size(), size);
        QCOMPARE(window.frameGeometry(), placed);

        window.resize(size - QSize(20, 20));
        QTest::qWait(50);
        // The offscreen platform can shift frame margins during resize. The
        // application must still leave this smaller window spanning both screens.
        QVERIFY(window.frameGeometry().left() < screens.at(0)->availableGeometry().left());
        QVERIFY(window.frameGeometry().right() >= screens.at(0)->availableGeometry().left());
    }

    void openingPdfRestoresPlacementAcrossScreens()
    {
        const QString path = QFileInfo(QStringLiteral(MERVIN_FIXTURE_PDF)).canonicalFilePath();
        QVERIFY(!path.isEmpty());
        mervin::WindowManager manager;
        MainWindow *window = manager.createWindow();
        window->resize(1000, 560);
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QCoreApplication::processEvents();
        window->move(1300, 50);
        QCoreApplication::processEvents();
        const QRect placed = window->frameGeometry();
        const auto screens = QGuiApplication::screens();
        QVERIFY(screens.at(0)->availableGeometry().contains(placed.topLeft()));
        QVERIFY(screens.at(2)->availableGeometry().contains(placed.bottomRight()));

        window->showMinimized();
        QCoreApplication::processEvents();
        QVERIFY(window->isMinimized());
        manager.openPaths({path}, QStringLiteral("new-tab"));
        const QPointer<mervin::TabPage> tab = window->findChild<mervin::TabPage *>();
        QTRY_VERIFY(tab && tab->isLoaded());
        QCoreApplication::processEvents();
        QVERIFY(window->isVisible() && !window->isMinimized());
        QCOMPARE(window->currentTabPath(), path);
        QCOMPARE(window->frameGeometry(), placed);
    }

    void settingsLanguageFitsAfterMovingToSmallerScreen()
    {
        SettingsDialog dialog(mervin::Settings{});
        auto *picker = dialog.findChild<mervin::LanguageCombo *>();
        QVERIFY(picker);
        picker->setFont(QFont(QStringLiteral("Noto Sans"), 28));
        dialog.show();
        QVERIFY(QTest::qWaitForWindowExposed(&dialog));
        dialog.resize(dialog.minimumSize());
        QCoreApplication::processEvents();
        QScreen *screen = QGuiApplication::screens().at(1);
        const QRect area = screen->availableGeometry();
        dialog.move(area.right() - dialog.width() - 10, area.bottom() - dialog.height() - 10);
        QTRY_COMPARE(dialog.screen(), screen);
        QVERIFY(area.contains(dialog.frameGeometry()));
        const int before = dialog.width();
        picker->setLanguage(QStringLiteral("pt_PT"));
        QTRY_VERIFY(dialog.width() > before);
        QTRY_VERIFY(area.contains(dialog.frameGeometry()));
    }

    // The real print settings can scroll while every footer action stays visible.
    void printFitsWithReachableSettings_data()
    {
        QTest::addColumn<int>("screenIndex");
        QTest::addColumn<int>("fontSize");
        QTest::newRow("baseline") << 0 << 10;
        QTest::newRow("baseline-large-font") << 0 << 15;
        QTest::newRow("compact") << 1 << 10;
        QTest::newRow("compact-large-font") << 1 << 15;
    }

    void printFitsWithReachableSettings()
    {
        QFETCH(int, screenIndex);
        QFETCH(int, fontSize);
        QApplication::setFont(QFont(QStringLiteral("Noto Sans"), fontSize));
        mervin::Theme::applyApp();
        QWidget parent;
        parent.resize(500, 300);
        const QRect available = QGuiApplication::screens().at(screenIndex)->availableGeometry();
        parent.move(available.right() - 520, available.bottom() - 320);
        parent.show();
        QTRY_COMPARE(parent.screen(), QGuiApplication::screens().at(screenIndex));
        QPrinter printer;
        printer.setOutputFormat(QPrinter::PdfFormat);
        mervin::RenderEngine engine;
        PrintDialog dialog(&printer, &engine, nullptr, 0, QPageLayout::Portrait, 1,
                           QStringLiteral("example"), &parent);
        dialog.resize(1000, available.height() + 200);
        dialog.show();
        QTest::qWait(50);
        qInfo() << "Print work area" << available << "frame" << dialog.frameGeometry()
                << "minimum" << dialog.minimumSize() << "client" << dialog.geometry()
                << "hint" << dialog.minimumSizeHint()
                << "height for minimum width" << dialog.layout()->totalHeightForWidth(dialog.minimumWidth());
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
        for (const char *name : {"printSystemDialog", "printCancel", "printConfirm"}) {
            auto *button = dialog.findChild<QPushButton *>(QLatin1String(name));
            QVERIFY(button);
            QVERIFY(available.contains(QRect(button->mapToGlobal(QPoint()), button->size())));
        }
        auto *scroll = dialog.findChild<QScrollArea *>(QStringLiteral("printSettingsScroll"));
        auto *last = dialog.findChild<QWidget *>(QStringLiteral("printTwoSided"));
        QVERIFY(scroll && last);
        scroll->ensureWidgetVisible(last);
        QTRY_VERIFY(scroll->viewport()->rect().contains(
            QRect(last->mapTo(scroll->viewport(), QPoint()), last->size())));
    }

    // Print uses spare desktop height before scrolling, both on opening and when
    // repeat controls appear. A short screen still bounds the complete frame.
    void printGrowsBeforeScrolling_data()
    {
        QTest::addColumn<int>("screenIndex");
        QTest::addColumn<int>("fontSize");
        QTest::addColumn<bool>("restoreRepeat");
        for (int screenIndex : {0, 1, 2}) {
            for (int fontSize : {10, 15}) {
                for (bool restoreRepeat : {false, true}) {
                    const QByteArray name = QByteArray::number(screenIndex) + '-'
                        + QByteArray::number(fontSize) + (restoreRepeat ? "-saved" : "-live");
                    QTest::newRow(name.constData()) << screenIndex << fontSize << restoreRepeat;
                }
            }
        }
    }

    void printGrowsBeforeScrolling()
    {
        QFETCH(int, screenIndex);
        QFETCH(int, fontSize);
        QFETCH(bool, restoreRepeat);
        QApplication::setFont(QFont(QStringLiteral("Noto Sans"), fontSize));
        mervin::Theme::applyApp();
        QWidget parent;
        parent.resize(500, 300);
        QScreen *screen = QGuiApplication::screens().at(screenIndex);
        const QRect available = screen->availableGeometry();
        parent.move(available.right() - 520, available.bottom() - 320);
        parent.show();
        QTRY_COMPARE(parent.screen(), screen);
        QPrinter printer;
        printer.setOutputFormat(QPrinter::PdfFormat);
        mervin::RenderEngine engine;
        PrintDialog dialog(&printer, &engine, nullptr, 0, QPageLayout::Portrait, 1,
                           QStringLiteral("example"), &parent);
        if (restoreRepeat) {
            auto saved = dialog.preferences();
            saved.settings.layoutMode = mervin::printing::PageLayoutMode::Repeat;
            dialog.restorePreferences(saved);
        }
        auto *scroll = dialog.findChild<QScrollArea *>(QStringLiteral("printSettingsScroll"));
        auto *mode = dialog.findChild<QComboBox *>(QStringLiteral("printPageLayout"));
        QVERIFY(scroll && mode);
        dialog.show();
        QTRY_COMPARE(dialog.screen(), screen);
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
        QTRY_VERIFY(scroll->verticalScrollBar()->maximum() == 0
                    || dialog.frameGeometry().height() >= available.height() - 2);
        if (!restoreRepeat) {
            const int initialHeight = dialog.height();
            mode->setCurrentIndex(mode->findData(int(mervin::printing::PageLayoutMode::Repeat)));
            QTRY_VERIFY(scroll->verticalScrollBar()->maximum() == 0
                        || dialog.frameGeometry().height() >= available.height() - 2);
            QVERIFY(dialog.height() >= initialHeight);
        }
        QTest::qWait(50);
        QVERIFY(available.contains(dialog.frameGeometry()));
        QVERIFY(scroll->verticalScrollBar()->maximum() == 0
                || dialog.frameGeometry().height() >= available.height() - 2);
        // The tall screen has enough room for the default-font repeat controls.
        if (screenIndex == 2 && fontSize == 10)
            QCOMPARE(scroll->verticalScrollBar()->maximum(), 0);
        for (const char *name : {"printSystemDialog", "printCancel", "printConfirm"}) {
            auto *button = dialog.findChild<QPushButton *>(QLatin1String(name));
            QVERIFY(button);
            QVERIFY(available.contains(QRect(button->mapToGlobal(QPoint()), button->size())));
        }
        const QSize expanded = dialog.size();
        mode->setCurrentIndex(mode->findData(int(mervin::printing::PageLayoutMode::Single)));
        QTest::qWait(50);
        QCOMPARE(dialog.size(), expanded);
        mode->setCurrentIndex(mode->findData(int(mervin::printing::PageLayoutMode::Repeat)));
        QTest::qWait(50);
        // Automatic fitting must not impose a new minimum or undo manual resizing.
        dialog.resize(dialog.width(), dialog.minimumHeight());
        auto *rows = dialog.findChild<QSpinBox *>(QStringLiteral("printRows"));
        QVERIFY(rows);
        rows->setValue(6);
        QTest::qWait(50);
        QCOMPARE(dialog.height(), dialog.minimumHeight());
        QVERIFY(scroll->verticalScrollBar()->maximum() > 0);
        const QSize chosenSize = dialog.size();
        dialog.showMinimized();
        QTRY_VERIFY(dialog.isMinimized());
        dialog.showNormal();
        QTest::qWait(50);
        QCOMPARE(dialog.size(), chosenSize);
        auto *last = dialog.findChild<QWidget *>(QStringLiteral("printTwoSided"));
        QVERIFY(last);
        scroll->ensureWidgetVisible(last);
        QTRY_VERIFY(scroll->viewport()->rect().contains(
            QRect(last->mapTo(scroll->viewport(), QPoint()), last->size())));
    }

    // A dialog's comfortable minimum gives way on a work area smaller than it, as at
    // 1280 x 720 with 150 percent scaling, so the whole window and its buttons fit.
    void minimumFloorFitsSmallWorkArea()
    {
        QScreen *screen = QGuiApplication::screens().at(1);
        const QRect available = screen->availableGeometry();
        QWidget parent;
        parent.resize(300, 200);
        parent.move(available.topLeft() + QPoint(20, 20));
        parent.show();
        QTRY_COMPARE(parent.screen(), screen);
        QDialog dialog(&parent);
        auto *layout = new QVBoxLayout(&dialog);
        layout->addWidget(new QLabel(QStringLiteral("Window content")));
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        layout->addWidget(buttons);
        mervin::followLayoutMinimum(dialog, available.size() + QSize(-100, 200));
        dialog.show();
        QTRY_COMPARE(dialog.screen(), screen);
        QTRY_VERIFY(available.contains(dialog.frameGeometry()));
        QVERIFY(dialog.minimumHeight() < available.height());
        // The floor still applies where the work area has room for it.
        QCOMPARE(dialog.minimumWidth(), available.width() - 100);
        for (QAbstractButton *button : buttons->buttons())
            QVERIFY(available.contains(QRect(button->mapToGlobal(QPoint()), button->size())));
    }

    // Showing an ordinary window again must preserve a deliberate maximized state.
    void maximizedWindowKeepsItsState()
    {
        QWidget window;
        window.showMaximized();
        QTest::qWait(10);
        QVERIFY(window.isMaximized());
    }
};

// Work areas with different sizes catch primary-screen assumptions. The
// desktop suite separately verifies real frames, taskbars and OS scaling.
int main(int argc, char **argv)
{
    const QString workingDirectory = QDir::currentPath();
    QTemporaryDir configuration;
    if (!configuration.isValid() || !QDir::setCurrent(configuration.path()))
        return 1;
    QFile file(QStringLiteral("screens.json"));
    if (!file.open(QIODevice::WriteOnly)
        || file.write(R"({"screens": [
            {"name": "baseline", "x": 0, "y": 0, "width": 1536, "height": 826},
            {"name": "compact", "x": -1024, "y": 0, "width": 1024, "height": 670},
            {"name": "tall", "x": 1536, "y": -730, "width": 1536, "height": 1400}]})") < 0)
        return 1;
    file.close();
    qputenv("QT_QPA_PLATFORM", "offscreen:configfile=screens.json");
    // Theme loading creates the settings directory even when no settings exist.
    // Keep it inside the temporary directory for the whole application lifetime.
    mervin::ConfigPaths::setOverrideDir(configuration.filePath(QStringLiteral("profile")));
    QApplication app(argc, argv);
    mervin::keepWindowsOnScreen(app);
    if (!QDir::setCurrent(workingDirectory))
        return 1;
    TstWindowPlacement test;
    return QTest::qExec(&test, argc, argv);
}

#include "tst_window_placement.moc"
