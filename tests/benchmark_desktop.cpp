#include "benchmark_print.h"
#include "benchmark_scroll.h"
#include "benchmark_search.h"
#include "config/ConfigPaths.h"
#include "recent/PathKey.h"
#include "ui/MainWindow.h"
#include "ui/TabPage.h"
#include "ui/ViewerWidget.h"

#include <QApplication>
#include <QDeadlineTimer>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPointer>
#include <QProcess>
#include <QScopeGuard>
#include <QScrollBar>
#include <QSystemTrayIcon>
#include <QTabBar>
#include <QTabWidget>
#include <QTimer>

#include <cstdio>
#include <cstdlib>
#include <stdexcept>

namespace {

qint64 nowNs()
{
    return QDeadlineTimer::current(Qt::PreciseTimer).deadlineNSecs();
}

class FirstFrame : public QEventLoop
{
public:
    FirstFrame(MainWindow &window, const QString &path)
        : tabs_(window.findChild<QTabWidget *>()), key_(mervin::normalizePathKey(path))
    {
        if (!tabs_)
            throw std::runtime_error("Missing document tabs");
        qApp->installEventFilter(this);
    }

    double wait(qint64 startNs)
    {
        QTimer timeout;
        connect(&timeout, &QTimer::timeout, this, [] { QCoreApplication::exit(1); });
        timeout.start(60000);
        const int status = exec();
        qApp->removeEventFilter(this);
        if (status != 0 || !page_ || paintedNs_ <= startNs)
            throw std::runtime_error("Document did not load and paint in the expected tab");
        return (paintedNs_ - startNs) / 1e6;
    }

    mervin::TabPage &page() const { return *page_; }

private:
    bool eventFilter(QObject *object, QEvent *event) override
    {
        if (event->type() == QEvent::Show) {
            const auto name = object->objectName();
            if (name == "retryDocumentLoad" || name == "documentPassword" || name == "renderFailureNotice")
                QTimer::singleShot(0, this, [] { QCoreApplication::exit(1); });
        }
        if (event->type() != QEvent::Paint || !tabs_)
            return false;
        auto *tab = qobject_cast<mervin::TabPage *>(tabs_->currentWidget());
        if (!tab || object != tab->viewer()->viewport() || !tab->isUsable()
            || mervin::normalizePathKey(tab->canonicalPath()) != key_)
            return false;

        tab->viewer()->resetPaintStats();
        QTimer::singleShot(0, this, [this, tab = QPointer<mervin::TabPage>(tab)] {
            const qint64 endNs = nowNs();
            if (!tab || !tabs_ || tabs_->currentWidget() != tab || !tab->isUsable()
                || !tab->viewer()->isVisible() || tab->window()->isMinimized())
                return;
            const auto stats = tab->viewer()->paintStats();
            if (stats.fresh > 0 && !stats.blank && !stats.preview && !stats.eased
                && !tab->viewer()->zoomEaseActive()) {
                paintedNs_ = endNs;
                page_ = tab;
                quit();
            }
        });
        return false;
    }

    QPointer<QTabWidget> tabs_;
    QString key_;
    QPointer<mervin::TabPage> page_;
    qint64 paintedNs_ = 0;
};

QJsonValue jumpAcrossDocument(MainWindow &window, const QString &path, mervin::ViewerWidget &viewer)
{
    const int last = viewer.pageCount() - 1;
    if (last == 0)
        return QJsonObject{{"unsupported", "Requires two pages"}};
    auto *scroll = viewer.verticalScrollBar();
    if (scroll->maximum() == 0)
        return QJsonObject{{"unsupported", "All pages fit in the viewport"}};

    const auto goTo = [&](int page) {
        const qint64 startNs = nowNs();
        viewer.goToPage(page);
        const double ms = FirstFrame(window, path).wait(startNs);
        if (viewer.currentPage() != page)
            throw std::runtime_error("Page jump did not reach the requested page");
        return ms;
    };
    const int target = viewer.currentPage() <= last / 2 ? last : 0;
    goTo(last - target);
    const int before = scroll->value();
    const double ms = goTo(target);
    const int after = scroll->value();
    if (before == after && after == scroll->maximum()) {
        const auto anchor = viewer.scrollAnchor();
        if (anchor.page == 0 && anchor.fracY <= 0)
            return QJsonObject{{"unsupported", "Page endpoints share a scroll position"}};
    }
    if (target == last ? after <= before : after >= before)
        throw std::runtime_error("Page jump did not move the viewport to the opposite end");
    return ms;
}

QJsonObject benchmarkViewer(MainWindow &window, const QString &path, qint64 startNs)
{
    FirstFrame opened(window, path);
    opened.wait(startNs);
    auto &viewer = *opened.page().viewer();
    QJsonObject result{{"pages", viewer.pageCount()}};
    const double scale = viewer.scale();
    if (qFuzzyCompare(scale, viewer.maximumScale())) {
        result["zoom_ms"] = QJsonObject{{"unsupported", "Already at maximum zoom"}};
    } else {
        const qint64 zoomStartNs = nowNs();
        viewer.zoomIn();
        if (viewer.scale() <= scale)
            throw std::runtime_error("Zoom In did not increase the scale");
        result["zoom_ms"] = FirstFrame(window, path).wait(zoomStartNs);
    }
    result["scroll"] = benchmarkScroll(viewer);
    result["jump_ms"] = jumpAcrossDocument(window, path, viewer);
    return result;
}

QJsonObject switchTabs(MainWindow &window, const QStringList &paths)
{
    auto *bar = window.findChild<QTabBar *>(QStringLiteral("docTabBar"));
    auto *tabs = window.findChild<QTabWidget *>();
    if (!tabs || !bar || !bar->isVisible() || bar->count() != paths.size())
        throw std::runtime_error("Expected one visible tab per PDF");
    const auto select = [&](int index) {
        if (bar->currentIndex() == index)
            throw std::runtime_error("Expected a different tab before switching");
        FirstFrame frame(window, paths.at(index));
        const qint64 startNs = nowNs();
        bar->setCurrentIndex(index);
        return frame.wait(startNs);
    };
    for (int i = 0; i < paths.size(); ++i)
        select(i);
    QJsonArray times;
    for (int i = 0; i < paths.size(); ++i)
        times.append(select(i));
    QJsonArray resumes;
    for (int i = 0; i < paths.size(); ++i) {
        const QPointer<mervin::TabPage> tab = qobject_cast<mervin::TabPage *>(tabs->widget(i));
        if (!tab || tabs->currentIndex() == i || !tab->isUsable() || tab->hasUnsavedEdits())
            throw std::runtime_error("Expected a clean, inactive document before unloading");
        if (!tab->suspend() || !tab || !tab->isSuspended())
            throw std::runtime_error("Could not unload the inactive document");
        resumes.append(select(i));
    }
    return {{"switch_ms", times}, {"resume_ms", resumes}};
}

QJsonObject openFromTray(MainWindow &window, const QString &path)
{
    if (!QSystemTrayIcon::isSystemTrayAvailable())
        return {{"unsupported", "No system tray"}};
    QPointer<MainWindow> primary(&window);
    window.close();
    QCoreApplication::processEvents();
    if (!primary || !primary->isInTray() || primary->isVisible())
        throw std::runtime_error("Closing the window did not send it to the tray");

    QProcess launch;
    const auto stop = qScopeGuard([&] {
        if (launch.state() != QProcess::NotRunning) {
            launch.kill();
            launch.waitForFinished(5000);
        }
    });
    const QStringList args{"--profile", mervin::ConfigPaths::overrideDir(), path};
    FirstFrame frame(window, path);
    const qint64 startNs = nowNs();
    launch.start(QStringLiteral(MERVIN_APP_EXE), args);
    if (!launch.waitForStarted(10000))
        throw std::runtime_error("Could not launch MervinPDF for the tray handoff");
    const double ms = frame.wait(startNs);
    if (!primary || primary->isInTray() || primary->tabCount() != 2
        || (launch.state() != QProcess::NotRunning && !launch.waitForFinished(10000))
        || launch.exitStatus() != QProcess::NormalExit || launch.exitCode() != 0)
        throw std::runtime_error("MervinPDF did not complete the tray handoff");
    return {{"tray_open_ms", ms}};
}

QJsonObject run(MainWindow &window, const QJsonObject &request, qint64 startNs)
{
    const QString scenario = request["scenario"].toString();
    const QString query = request["query"].toString();
    QStringList paths;
    for (const auto path : request["paths"].toArray())
        paths.append(path.toString());
    if (scenario == "recent" && window.tabCount() == 0)
        return benchmarkRecent(window, paths, query);
    if (scenario == "viewer" && paths.size() == 1)
        return benchmarkViewer(window, paths.first(), startNs);
    if (scenario == "print" && paths.size() == 1) {
        FirstFrame(window, paths.first()).wait(startNs);
        return benchmarkPrint(window);
    }
    if (scenario == "open" && paths.size() == 1) {
        FirstFrame frame(window, paths.first());
        const double ms = frame.wait(startNs);
        auto result = benchmarkFind(frame.page(), query);
        result["cold_open_ms"] = ms;
        return result;
    }
    if (scenario == "switch" && paths.size() >= 2) {
        FirstFrame(window, paths.last()).wait(startNs);
        return switchTabs(window, paths);
    }
    if (scenario == "tray" && paths.size() == 2) {
        FirstFrame(window, paths.first()).wait(startNs);
        return openFromTray(window, paths.last());
    }
    throw std::runtime_error("Invalid desktop benchmark request");
}

void startBenchmark()
{
    const qint64 startNs = qgetenv("MERVIN_BENCHMARK_START_NS").toLongLong();
    const auto args = QCoreApplication::arguments();
    if (startNs <= 0 || args.value(1) != "--profile" || !QDir::isAbsolutePath(args.value(2))) {
        std::fputs("Run the desktop worker through the benchmark driver.\n", stderr);
        std::_Exit(2);
    }
    QTimer::singleShot(0, QCoreApplication::instance(), [startNs] {
        try {
            const QDir profile(mervin::ConfigPaths::overrideDir());
            QFile input(profile.filePath("request.json"));
            if (mervin::ConfigPaths::overrideDir().isEmpty() || !input.open(QIODevice::ReadOnly))
                throw std::runtime_error("Missing isolated desktop benchmark request");
            MainWindow *window = nullptr;
            for (auto *widget : QApplication::topLevelWidgets())
                if (auto *main = qobject_cast<MainWindow *>(widget); main && main->isVisible())
                    window = main;
            if (!window)
                throw std::runtime_error("No visible application window");
            const auto result = run(*window, QJsonDocument::fromJson(input.readAll()).object(), startNs);
            const auto json = QJsonDocument(result).toJson(QJsonDocument::Compact);
            QFile output(profile.filePath("result.json"));
            if (!output.open(QIODevice::WriteOnly) || output.write(json) != json.size() || !output.flush())
                throw std::runtime_error("Could not save desktop benchmark result");
            QCoreApplication::exit(0);
        } catch (const std::exception &error) {
            std::fprintf(stderr, "%s\n", error.what());
            QCoreApplication::exit(1);
        }
    });
}

Q_COREAPP_STARTUP_FUNCTION(startBenchmark)

}
