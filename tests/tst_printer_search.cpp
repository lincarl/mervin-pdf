#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "io/AppFiles.h"
#include "io/Background.h"
#include "print/PrinterSearch.h"
#include "ui/MainWindow.h"

#include <QElapsedTimer>
#include <QPrinter>
#include <QPrinterInfo>
#include <QScopeGuard>
#include <QTemporaryDir>
#include <QThread>
#include <QtTest>

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>

using namespace mervin;
using printing::PrinterList;
using printing::PrinterSearch;

namespace {

PrinterList printerList(const QStringList &names, const QString &defaultName)
{
    PrinterList list;
    for (const QString &name : names)
        list.printers.append({name, QString(), QPrinterInfo()});
    list.defaultName = defaultName;
    return list;
}

QStringList names(const PrinterList &list)
{
    QStringList result;
    for (const auto &printer : list.printers)
        result.append(printer.name);
    return result;
}

// Stands in for CUPS and the clock. Searches can be held until released, and every
// QPrinter it builds names the thread and the printer it was built for.
struct FakeSystem
{
    std::mutex mutex;
    std::condition_variable changed;
    PrinterList found;       // what the next search finds
    bool hold = false;       // searches wait for release()
    int searches = 0;        // searches started
    int finished = 0;        // searches that returned their list
    std::atomic<int> workerPrinters{0}; // QPrinters built on a search's thread
    QString guiDefault;      // the default printer Ctrl+P sees
    qint64 now = 0;
    std::function<void()> onGuiPrinter; // runs when the GUI thread builds a QPrinter

    void release()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex);
            hold = false;
        }
        changed.notify_all();
    }

    static PrinterSearch::Backend backend(const std::shared_ptr<FakeSystem> &fake)
    {
        PrinterSearch::Backend backend;
        backend.defaultName = [fake] { return fake->guiDefault; };
        backend.search = [fake] {
            std::unique_lock<std::mutex> lock(fake->mutex);
            ++fake->searches;
            fake->changed.notify_all();
            fake->changed.wait(lock, [&fake] { return !fake->hold; });
            ++fake->finished;
            return fake->found;
        };
        const QThread *gui = QThread::currentThread();
        backend.printer = [fake, gui](const printing::Printer *use) {
            const bool onGui = QThread::currentThread() == gui;
            auto printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            printer->setDocName((onGui ? QStringLiteral("gui:") : QStringLiteral("worker:"))
                                + (use ? use->name : QString()));
            if (onGui && fake->onGuiPrinter)
                fake->onGuiPrinter();
            if (!onGui)
                ++fake->workerPrinters;
            return printer;
        };
        backend.now = [fake] { return fake->now; };
        return backend;
    }

    int started()
    {
        const std::lock_guard<std::mutex> lock(mutex);
        return searches;
    }

    bool waitForSearches(int count)
    {
        std::unique_lock<std::mutex> lock(mutex);
        return changed.wait_for(lock, std::chrono::seconds(10), [&] { return searches >= count; });
    }
};

// Lets a test finish a search it holds and wait for the search to settle.
bool finishSearch(FakeSystem &fake, PrinterSearch &search)
{
    fake.release();
    return QTest::qWaitFor([&search] { return !search.searching(); }, 10000);
}

} // namespace

class TstPrinterSearch : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanup();
    void firstShowSearchesThenEveryInterval();
    void hiddenWindowsPauseSearches();
    void onlyOneSearchRunsAtATime();
    void printWithAListDoesNotWait();
    void printWithoutAListWaitsForTheRunningSearch();
    void printWithoutAListOrSearchSearchesAtOnce();
    void preparedPrinterFollowsTheCurrentDefault();
    void exitLeavesARunningSearchBehind();
    void windowStatesPauseAndResumeSearches();
};

void TstPrinterSearch::initTestCase()
{
    // Qt loads its print plugin without a lock. Load it here, as the app does.
    QPrinterInfo::defaultPrinterName();
}

void TstPrinterSearch::cleanup()
{
    QTRY_COMPARE_WITH_TIMEOUT(background::running(), 0, 10000);
}

void TstPrinterSearch::firstShowSearchesThenEveryInterval()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    QCOMPARE(fake->started(), 0);
    QVERIFY(!search.dueAt());

    search.setShown(true);
    QVERIFY(fake->waitForSearches(1));
    QTRY_COMPARE(found.size(), 1);
    QCOMPARE(names(found.first().first().value<PrinterList>()), QStringList{"Office"});
    QTRY_VERIFY(!search.searching());
    QCOMPARE(search.dueAt(), PrinterSearch::kIntervalMs);

    fake->now = PrinterSearch::kIntervalMs - 1;
    search.checkDue();
    QVERIFY(!search.searching());
    QCOMPARE(fake->started(), 1);

    fake->found = printerList({"Office", "Home"}, "Office");
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForSearches(2));
    QTRY_COMPARE(found.size(), 2);
    QCOMPARE(names(*search.list()), (QStringList{"Office", "Home"}));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(search.dueAt(), 2 * PrinterSearch::kIntervalMs);
}

void TstPrinterSearch::hiddenWindowsPauseSearches()
{
    auto fake = std::make_shared<FakeSystem>();
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 1);

    search.setShown(false);
    QVERIFY(!search.dueAt());
    fake->now = 3 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(!search.searching());

    // Shown again after more than an interval: search at once.
    search.setShown(true);
    QVERIFY(fake->waitForSearches(2));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(search.dueAt(), 4 * PrinterSearch::kIntervalMs);

    // Shown again within the interval: wait for the rest of it.
    fake->now += 1000;
    search.setShown(false);
    fake->now += 1000;
    search.setShown(true);
    QCOMPARE(fake->started(), 2);
    QVERIFY(!search.searching());
    QCOMPARE(search.dueAt(), 4 * PrinterSearch::kIntervalMs);
}

void TstPrinterSearch::onlyOneSearchRunsAtATime()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(search.searching());
    QCOMPARE(background::running(), 1);

    // Neither Print, the interval nor showing again starts another one meanwhile.
    fake->now = PrinterSearch::kIntervalMs + 5000;
    const auto ready = search.forDialog();
    QCOMPARE(names(ready.list), QStringList{"Office"});
    fake->now = 3 * PrinterSearch::kIntervalMs;
    search.checkDue();
    search.setShown(false);
    search.setShown(true);
    QVERIFY(!search.dueAt());
    QCOMPARE(background::running(), 1);

    // The running search counts as the one Print started, so the interval starts
    // from Print.
    fake->now = PrinterSearch::kIntervalMs + 6000;
    QVERIFY(finishSearch(*fake, search));
    QCOMPARE(fake->started(), 2);
    QCOMPARE(search.dueAt(), 2 * PrinterSearch::kIntervalMs + 5000);
}

void TstPrinterSearch::printWithAListDoesNotWait()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office");
    fake->guiDefault = "Office";
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());

    // The search Print starts finds a new printer, but only once released.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
        fake->found = printerList({"Office", "Home", "Lab"}, "Office");
    }
    fake->now = 1000;
    QSignalSpy found(&search, &PrinterSearch::found);
    auto ready = search.forDialog();
    QCOMPARE(names(ready.list), (QStringList{"Office", "Home"}));
    QVERIFY(ready.printer);
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QVERIFY(fake->waitForSearches(2));
    QVERIFY(search.searching());
    QCOMPARE(found.size(), 0);

    QVERIFY(finishSearch(*fake, search));
    QCOMPARE(found.size(), 1);
    QCOMPARE(names(*search.list()), (QStringList{"Office", "Home", "Lab"}));
    // Print started the interval again.
    QCOMPARE(search.dueAt(), 1000 + PrinterSearch::kIntervalMs);
}

void TstPrinterSearch::printWithoutAListWaitsForTheRunningSearch()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    fake->hold = true;
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QVERIFY(fake->waitForSearches(1));

    // The QPrinter is built here while the search still runs. Only then does it end.
    fake->onGuiPrinter = [&fake] { fake->release(); };
    auto ready = search.forDialog();
    QCOMPARE(names(ready.list), QStringList{"Office"});
    QCOMPARE(ready.list.defaultName, QStringLiteral("Office"));
    QVERIFY(ready.printer);
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QCOMPARE(fake->started(), 1);
    QTRY_VERIFY(!search.searching());
}

void TstPrinterSearch::printWithoutAListOrSearchSearchesAtOnce()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({}, QString());
    PrinterSearch search(FakeSystem::backend(fake));
    QVERIFY(!search.list());

    auto ready = search.forDialog();
    QCOMPARE(fake->started(), 1);
    QVERIFY(search.list());
    QVERIFY(ready.list.printers.isEmpty());
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QTRY_VERIFY(!search.searching());

    // The search also prepared the next dialog's Print to file printer.
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:"));
    QTRY_VERIFY(!search.searching());
}

void TstPrinterSearch::preparedPrinterFollowsTheCurrentDefault()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office");
    fake->guiDefault = "Office";
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());

    // The default changed after the search: build for the new one, from the list.
    fake->guiDefault = "Home";
    auto ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Home"));
    QTRY_VERIFY(!search.searching());

    // A default missing from the list is left to QPrinter, which finds it itself.
    fake->guiDefault = "Lab";
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QTRY_VERIFY(!search.searching());

    // Without a default, QPrinter takes the first printer, as the search prepared it.
    fake->guiDefault.clear();
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));

    // A prepared printer serves one dialog only.
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Office"));
    QVERIFY(finishSearch(*fake, search));
}

void TstPrinterSearch::exitLeavesARunningSearchBehind()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->hold = true;
    {
        PrinterSearch search(FakeSystem::backend(fake));
        search.setShown(true);
        QVERIFY(fake->waitForSearches(1));
    }
    // The end of the process gives other work 5 s, but does not wait for this.
    QElapsedTimer settling;
    settling.start();
    QVERIFY(!background::settle(5000));
    QVERIFY(settling.elapsed() < 4000);
    // The very end of the process waits for it only briefly.
    QVERIFY(!background::settleUnawaited(50));
    fake->release();
    QVERIFY(background::settleUnawaited(10000));
    QTRY_COMPARE_WITH_TIMEOUT(background::running(), 0, 10000);
    QVERIFY(background::settle(0));
    QCOMPARE(fake->finished, 1);
    // Nothing is prepared for a dialog that can no longer open.
    QCOMPARE(fake->workerPrinters.load(), 0);
}

void TstPrinterSearch::windowStatesPauseAndResumeSearches()
{
    QTemporaryDir profile;
    QVERIFY(profile.isValid());
    ConfigPaths::setOverrideDir(profile.path());
    const auto restoreProfile = qScopeGuard([] {
        appfiles::flush(10000);
        ConfigPaths::setOverrideDir({});
    });
    Settings settings;
    settings.autoUpdate = false;
    settings.closeToTray = false;
    QVERIFY(settings.save());

    auto fake = std::make_shared<FakeSystem>();
    {
        WindowManager manager;
        manager.searchPrinters(std::make_unique<PrinterSearch>(FakeSystem::backend(fake)));
        PrinterSearch *search = manager.printerSearch();
        QVERIFY(search);
        MainWindow *window = manager.createWindow();
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QTRY_COMPARE(fake->started(), 1);
        QTRY_VERIFY(search->dueAt());

        window->showMinimized();
        QTRY_VERIFY(!search->dueAt());
        window->showNormal();
        QTRY_VERIFY(search->dueAt());
        // Hidden, as in the tray.
        window->hide();
        QTRY_VERIFY(!search->dueAt());
        fake->now = PrinterSearch::kIntervalMs;
        window->show();
        QTRY_COMPARE(fake->started(), 2);
        QTRY_VERIFY(search->dueAt());
    }
}

QTEST_MAIN(TstPrinterSearch)
#include "tst_printer_search.moc"
