#include "app/WindowManager.h"
#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "io/AppFiles.h"
#include "io/Background.h"
#include "print/PrintServer.h"
#include "print/PrinterSearch.h"
#include "ui/MainWindow.h"

#include <QElapsedTimer>
#include <QPrinter>
#include <QPrinterInfo>
#include <QScopeGuard>
#include <QGuiApplication>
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

PrinterList printerList(const QStringList &names, const QString &defaultName,
                        bool discovered = false)
{
    PrinterList list;
    for (const QString &name : names)
        list.printers.append({name, QString(), QPrinterInfo(), discovered});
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

// Whether the work refusingPasswords() runs on this thread was asked for a password.
thread_local bool passwordAsked = false;

// Stands in for CUPS and the clock. Searches can be held until released, and every
// QPrinter it builds names the thread and the printer it was built for.
struct FakeSystem
{
    std::mutex mutex;
    std::condition_variable changed;
    PrinterList found;       // what the next search finds
    QList<PrinterList> next; // what the next searches find in turn, before found
    bool unreachable = false; // searches cannot ask the print server and find no list
    bool hold = false;       // searches on a search's thread wait for release()
    bool holdPrinters = false; // QPrinters built on a search's thread wait for releasePrinters()
    bool holdDetails = false; // details read on a search's thread wait for releaseDetails()
    bool printersUsable = true; // the QPrinters it builds print on their printer
    QStringList unreadable; // printers whose details cannot be read
    // The print server asks for a password when a search lists printers, or when it
    // builds a QPrinter, on the search's own thread.
    bool askPasswordForList = false;
    bool askPasswordForPrinter = false;
    int searches = 0;        // searches started
    int finished = 0;        // searches that returned their list
    std::atomic<int> workerPrinters{0}; // QPrinters built on a search's thread
    int guiSearches = 0;     // searches that ran on the GUI thread
    std::atomic<int> detailReads{0}; // printers whose details were read
    bool supportLoaded = false; // loadSupport() ran on the GUI thread
    bool searchedFirst = false; // a search ran before loadSupport()
    qint64 now = 0;
    // Starts work as the system does, or keeps it from ever starting when null.
    std::function<void(std::function<void()>)> run = background::startUnawaited;
    std::function<void()> parked; // work that run did not start
    std::function<void()> onGuiPrinter; // runs when the GUI thread builds a QPrinter

    void release()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex);
            hold = false;
        }
        changed.notify_all();
    }

    void releasePrinters()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex);
            holdPrinters = false;
        }
        changed.notify_all();
    }

    void releaseDetails()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex);
            holdDetails = false;
        }
        changed.notify_all();
    }

    static PrinterSearch::Backend backend(const std::shared_ptr<FakeSystem> &fake)
    {
        PrinterSearch::Backend backend;
        const QThread *gui = QThread::currentThread();
        backend.loadSupport = [fake, gui] {
            const std::lock_guard<std::mutex> lock(fake->mutex);
            fake->supportLoaded = QThread::currentThread() == gui;
        };
        backend.search = [fake, gui]() -> std::optional<PrinterList> {
            std::unique_lock<std::mutex> lock(fake->mutex);
            if (!fake->supportLoaded)
                fake->searchedFirst = true;
            if (QThread::currentThread() == gui)
                ++fake->guiSearches;
            else if (fake->askPasswordForList)
                passwordAsked = true;
            ++fake->searches;
            fake->changed.notify_all();
            if (QThread::currentThread() != gui)
                fake->changed.wait(lock, [&fake] { return !fake->hold; });
            ++fake->finished;
            if (fake->unreachable)
                return std::nullopt;
            if (!fake->next.isEmpty())
                return fake->next.takeFirst();
            return fake->found;
        };
        backend.details = [fake, gui](const QString &name) -> std::optional<QPrinterInfo> {
            ++fake->detailReads;
            std::unique_lock<std::mutex> lock(fake->mutex);
            if (QThread::currentThread() != gui) {
                fake->changed.notify_all();
                fake->changed.wait(lock, [&fake] { return !fake->holdDetails; });
            }
            if (fake->unreadable.contains(name))
                return std::nullopt;
            return QPrinterInfo();
        };
        backend.printer = [fake, gui](const printing::Printer *use) {
            const bool onGui = QThread::currentThread() == gui;
            if (!onGui) {
                std::unique_lock<std::mutex> lock(fake->mutex);
                fake->changed.wait(lock, [&fake] { return !fake->holdPrinters; });
                if (fake->askPasswordForPrinter)
                    passwordAsked = true;
            }
            auto printer = std::make_unique<QPrinter>(QPrinter::HighResolution);
            printer->setDocName((onGui ? QStringLiteral("gui:") : QStringLiteral("worker:"))
                                + (use ? use->name : QString()));
            if (onGui && fake->onGuiPrinter)
                fake->onGuiPrinter();
            if (!onGui)
                ++fake->workerPrinters;
            return printer;
        };
        backend.usable = [fake](const QPrinter &, const QString &, const QPrinterInfo &) {
            return fake->printersUsable;
        };
        backend.now = [fake] { return fake->now; };
        backend.run = [fake](std::function<void()> work) {
            if (fake->run)
                fake->run(std::move(work));
            else
                fake->parked = std::move(work);
        };
        backend.refusingPasswords = [](const std::function<void()> &work) {
            passwordAsked = false;
            work();
            return std::exchange(passwordAsked, false);
        };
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

    bool waitForDetailReads(int count)
    {
        std::unique_lock<std::mutex> lock(mutex);
        return changed.wait_for(lock, std::chrono::seconds(10),
                                [&] { return detailReads >= count; });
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
    void unreachableServerLeavesTheLastList();
    void printWithoutAListOpensWhileTheServerIsUnreachable();
    void preparedPrinterFollowsTheListDefault();
    void listsBringTheDetailsOfQueuesOnly();
    void intervalSearchesKeepTheQPrinterForADiscoveredPrinter();
    void intervalSearchesRebuildTheQPrinterForAQueue();
    void intervalSearchesRebuildAQPrinterNotOnItsPrinter();
    void unreadDetailsPrepareNoQPrinter();
    void printBuildsAQPrinterForThePrinterWhenThePreparedOneIsNotOnIt();
    void takingAKeptQPrinterDuringASearchPreparesTheNext();
    void printDuringAListingIsFollowedByOneSearch();
    void firstSearchWaitsForItsDelay();
    void printSearchesHereWhenTheSearchNeverBegins();
    void unnamedPrintersAreLeftOut();
    void queueAnswersTellGoneFromNoAnswer();
    void resultsArrivingWhileAPrinterIsBuilt();
    void becomingActiveSearchesWhenOverdue();
    void passwordRequestDropsOnlyThatList();
    void olderSearchLeavesTheListPrintMadeItself();
    void passwordRequestForAPrinterDropsOnlyThePrinter();
    void printWithoutAListSearchesHereAfterAPasswordRequest();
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
    QVERIFY(fake->waitForSearches(2));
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

    // The search Print came during had begun its listing, so one more follows it.
    QVERIFY(finishSearch(*fake, search));
    QCOMPARE(fake->started(), 3);
}

void TstPrinterSearch::printWithAListDoesNotWait()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office");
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
    // The search Print came during is followed by one more.
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 2);
}

void TstPrinterSearch::printWithoutAListOrSearchSearchesAtOnce()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({}, QString());
    PrinterSearch search(FakeSystem::backend(fake));
    QVERIFY(!search.list());
    // Its thread begins while the QPrinter is built here.
    fake->onGuiPrinter = [&fake] { fake->waitForSearches(1); };

    auto ready = search.forDialog();
    fake->onGuiPrinter = nullptr;
    QCOMPARE(fake->started(), 1);
    QCOMPARE(fake->guiSearches, 0);
    QVERIFY(search.list());
    QVERIFY(ready.list.printers.isEmpty());
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QTRY_VERIFY(!search.searching());

    // The search also prepared the next dialog's Print to file printer.
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:"));
    QTRY_VERIFY(!search.searching());
}

// A search that cannot ask the print server, as when the print service is stopped or
// restarting, finds no list. The last list and the QPrinter prepared for it stay, and the
// next search tries again.
void TstPrinterSearch::unreachableServerLeavesTheLastList()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    QSignalSpy ended(&search, &PrinterSearch::endedWithoutList);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);
    QCOMPARE(ended.size(), 0);

    fake->unreachable = true;
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForSearches(2));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);
    QCOMPARE(ended.size(), 1);
    QCOMPARE(names(*search.list()), QStringList{"Office"});
    QCOMPARE(search.dueAt(), 2 * PrinterSearch::kIntervalMs);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    auto ready = search.forDialog();
    QCOMPARE(names(ready.list), QStringList{"Office"});
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QCOMPARE(fake->workerPrinters.load(), 1);

    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->unreachable = false;
        fake->found = printerList({"Office", "Home"}, "Office");
    }
    QVERIFY(finishSearch(*fake, search));
    QCOMPARE(found.size(), 2);
    QCOMPARE(ended.size(), 1);
    QCOMPARE(names(*search.list()), (QStringList{"Office", "Home"}));
}

// Print opens without printers, as when the server has none, and does not ask the
// server again on the GUI thread, where an unreachable server would hold it.
void TstPrinterSearch::printWithoutAListOpensWhileTheServerIsUnreachable()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->unreachable = true;
    fake->hold = true;
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QVERIFY(fake->waitForSearches(1));
    fake->onGuiPrinter = [&fake] { fake->release(); };

    auto ready = search.forDialog();
    fake->onGuiPrinter = nullptr;
    QVERIFY(ready.list.printers.isEmpty());
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QCOMPARE(fake->guiSearches, 0);
    QVERIFY(!search.list());
    // The search Print came during is followed by one more, on the search's thread.
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 2);
    QCOMPARE(fake->guiSearches, 0);
}

void TstPrinterSearch::preparedPrinterFollowsTheListDefault()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Home");
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    auto ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Home"));
    // A prepared printer serves one dialog only. The next is built here, from the list.
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Home"));

    // Without a default, QPrinter takes the first printer.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, QString());
    }
    QVERIFY(finishSearch(*fake, search));
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));

    // A default printer the list lacks is left to QPrinter, which finds it itself.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office"}, QStringLiteral("Lab"));
    }
    QVERIFY(finishSearch(*fake, search));
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    search.forDialog();
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QVERIFY(finishSearch(*fake, search));

    // A printer prepared for an older list is left once a newer list names another default.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, "Home");
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, "Office");
        fake->holdPrinters = true;
    }
    const auto releasePrinters = qScopeGuard([&fake] { fake->releasePrinters(); });
    QSignalSpy found(&search, &PrinterSearch::found);
    fake->now = 2 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_COMPARE(found.size(), 1);
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Office"));
    fake->releasePrinters();
    QTRY_VERIFY(!search.searching());
}

// Each print device built can make the print server ask a printer it discovered on the
// network, so a search builds the QPrinter for the next dialog, and reads its printer's
// details, only when none is kept for the printer its list wants.
// Reading a discovered printer's details makes the print server ask that printer, so a
// search reads those only of the printer it prepares a QPrinter for. Printers with a
// permanent queue have theirs read by every search, before it delivers its list.
void TstPrinterSearch::listsBringTheDetailsOfQueuesOnly()
{
    auto fake = std::make_shared<FakeSystem>();
    for (const QString &name : {QStringLiteral("Office"), QStringLiteral("Home"),
                                QStringLiteral("Lab")}) {
        fake->found.printers.append({name, QString(), std::nullopt,
                                     name != QStringLiteral("Office")});
    }
    fake->found.defaultName = QStringLiteral("Home");
    fake->holdDetails = true;
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    const auto read = [](const PrinterList &list) {
        QStringList names;
        for (const auto &printer : list.printers) {
            if (printer.info)
                names.append(printer.name);
        }
        return names;
    };
    search.setShown(true);
    QVERIFY(fake->waitForDetailReads(1));
    QCoreApplication::processEvents();
    QCOMPARE(found.size(), 0);
    fake->releaseDetails();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);
    QCOMPARE(read(found.last().first().value<PrinterList>()), (QStringList{"Office", "Home"}));
    QCOMPARE(fake->detailReads.load(), 2);

    // A search that keeps Home's QPrinter does not read Home's details again.
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 2);
    QCOMPARE(read(found.last().first().value<PrinterList>()), QStringList{"Office"});
    QCOMPARE(fake->detailReads.load(), 3);
    QCOMPARE(fake->workerPrinters.load(), 1);
}

void TstPrinterSearch::intervalSearchesKeepTheQPrinterForADiscoveredPrinter()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office", true);
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 1);
    QCOMPARE(fake->detailReads.load(), 1);

    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 2);
    QCOMPARE(fake->workerPrinters.load(), 1);
    QCOMPARE(fake->detailReads.load(), 1);

    // A dialog takes it, and the search Print starts prepares the next one.
    auto ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 3);
    QCOMPARE(fake->workerPrinters.load(), 2);

    // A changed default printer gets its own.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, "Home", true);
    }
    fake->now = 2 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 3);
    QCOMPARE(fake->detailReads.load(), 3);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Home"));
    QVERIFY(finishSearch(*fake, search));
}

void TstPrinterSearch::intervalSearchesRebuildTheQPrinterForAQueue()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 1);
    QCOMPARE(fake->detailReads.load(), 2);

    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 2);
    QCOMPARE(fake->workerPrinters.load(), 2);
    QCOMPARE(fake->detailReads.load(), 4);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    QCOMPARE(search.forDialog().printer->docName(), QStringLiteral("worker:Office"));
    QVERIFY(finishSearch(*fake, search));
}

// A QPrinter whose printer's details could not be read is on another printer or on PDF
// output, so it is not kept for a discovered printer.
void TstPrinterSearch::intervalSearchesRebuildAQPrinterNotOnItsPrinter()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office", true);
    fake->printersUsable = false;
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 1);

    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 2);
    QCOMPARE(fake->detailReads.load(), 2);
}

// Details the print server did not give, as while it restarts, are not taken as read, so
// no QPrinter is prepared from them, which would be on another printer or on PDF output.
void TstPrinterSearch::unreadDetailsPrepareNoQPrinter()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office", "Home"}, "Office");
    fake->unreadable = {QStringLiteral("Office")};
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    const auto list = found.last().first().value<PrinterList>();
    QVERIFY(!list.printers.at(0).info);
    QVERIFY(list.printers.at(1).info);
    QCOMPARE(fake->workerPrinters.load(), 0);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    QCOMPARE(search.forDialog().printer->docName(), QStringLiteral("gui:Office"));
    QVERIFY(finishSearch(*fake, search));
}

// A prepared QPrinter that does not print on its printer is not handed to a dialog. One
// prepared for Print to file, as without printers, is.
void TstPrinterSearch::printBuildsAQPrinterForThePrinterWhenThePreparedOneIsNotOnIt()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->workerPrinters.load(), 1);
    fake->printersUsable = false;
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    QCOMPARE(search.forDialog().printer->docName(), QStringLiteral("gui:Office"));
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({}, QString());
    }
    QVERIFY(finishSearch(*fake, search));
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    QCOMPARE(search.forDialog().printer->docName(), QStringLiteral("worker:"));
    QVERIFY(finishSearch(*fake, search));
}

void TstPrinterSearch::takingAKeptQPrinterDuringASearchPreparesTheNext()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office", true);
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForSearches(2));

    auto ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QCOMPARE(fake->started(), 2);
    fake->release();
    QTRY_COMPARE(fake->workerPrinters.load(), 2);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 3);

    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QVERIFY(finishSearch(*fake, search));

    // A search whose thread had not begun when Print took the kept QPrinter prepares a
    // new one itself, and no other search follows it.
    fake->run = nullptr;
    fake->now = 3 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(search.searching());
    const int started = fake->started();
    const int built = fake->workerPrinters.load();
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    fake->run = background::startUnawaited;
    fake->run(std::exchange(fake->parked, nullptr));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), started + 1);
    QCOMPARE(fake->workerPrinters.load(), built + 1);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Office"));
    QVERIFY(finishSearch(*fake, search));
}

// A search that had begun its listing when Print came may miss a printer added just
// before, so exactly one more search follows it, however often Print came, and the
// interval counts from that one. A search that had not begun lists afterwards anyway.
void TstPrinterSearch::printDuringAListingIsFollowedByOneSearch()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
        fake->next = {printerList({"Office"}, "Office"),
                      printerList({"Office", "Home"}, "Office")};
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForSearches(2));
    search.forDialog();
    search.forDialog();
    QCOMPARE(fake->started(), 2);

    fake->now = PrinterSearch::kIntervalMs + 10;
    QVERIFY(finishSearch(*fake, search));
    QTRY_COMPARE(found.size(), 3);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 3);
    QCOMPARE(names(found.last().first().value<PrinterList>()), (QStringList{"Office", "Home"}));
    QCOMPARE(search.dueAt(), 2 * PrinterSearch::kIntervalMs + 10);

    // Print before a search's thread began. That search counts as the one Print
    // started, so the interval starts from Print.
    fake->run = nullptr;
    fake->now = 2 * PrinterSearch::kIntervalMs + 10;
    search.checkDue();
    QVERIFY(search.searching());
    fake->now = 2 * PrinterSearch::kIntervalMs + 20;
    search.forDialog();
    fake->run = background::startUnawaited;
    fake->run(std::exchange(fake->parked, nullptr));
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 4);
    QCOMPARE(search.dueAt(), 3 * PrinterSearch::kIntervalMs + 20);
}

void TstPrinterSearch::firstSearchWaitsForItsDelay()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    search.delayFirstSearch(2500);
    search.setShown(true);
    QVERIFY(!search.searching());
    QCOMPARE(search.dueAt(), 2500);
    fake->now = 2499;
    search.checkDue();
    QVERIFY(!search.searching());
    fake->now = 2500;
    search.checkDue();
    QVERIFY(search.searching());
    QTRY_VERIFY(!search.searching());
    QVERIFY(fake->supportLoaded);
    QVERIFY(!fake->searchedFirst);

    // Print before the delay searches at once.
    PrinterSearch early(FakeSystem::backend(fake));
    early.delayFirstSearch(2500);
    early.setShown(true);
    QVERIFY(!early.searching());
    const auto ready = early.forDialog();
    QCOMPARE(names(ready.list), QStringList{"Office"});
    QTRY_VERIFY(!early.searching());
}

void TstPrinterSearch::printSearchesHereWhenTheSearchNeverBegins()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    fake->run = nullptr;
    PrinterSearch search(FakeSystem::backend(fake));
    const auto ready = search.forDialog();
    QCOMPARE(names(ready.list), QStringList{"Office"});
    QCOMPARE(fake->guiSearches, 1);
    QVERIFY(!search.searching());

    // The search that never began does nothing if it ever does.
    QVERIFY(fake->parked);
    fake->parked();
    QCOMPARE(fake->started(), 1);
}

// Building a QPrinter can show Qt's password dialog, whose event loop delivers results.
void TstPrinterSearch::resultsArrivingWhileAPrinterIsBuilt()
{
    {
        // Before any list: the search's list and end arrive during the build.
        auto fake = std::make_shared<FakeSystem>();
        fake->found = printerList({"Office"}, "Office");
        PrinterSearch search(FakeSystem::backend(fake));
        fake->onGuiPrinter = [&search] {
            QVERIFY(QTest::qWaitFor([&search] { return !search.searching(); }, 10000));
        };
        const auto ready = search.forDialog();
        QCOMPARE(names(ready.list), QStringList{"Office"});
        QVERIFY(!search.searching());
        // The list arrived, so the GUI thread did not search as well.
        QCOMPARE(fake->guiSearches, 0);
    }
    {
        // With a list: a newer one arrives while the next QPrinter is built.
        auto fake = std::make_shared<FakeSystem>();
        fake->found = printerList({"Office"}, "Office");
        PrinterSearch search(FakeSystem::backend(fake));
        search.setShown(true);
        QTRY_VERIFY(!search.searching());
        {
            const std::lock_guard<std::mutex> lock(fake->mutex);
            fake->hold = true;
            fake->found = printerList({"Office", "Home"}, "Office");
        }
        search.forDialog(); // takes the prepared QPrinter and starts a search
        fake->onGuiPrinter = [&fake, &search] {
            fake->release();
            QVERIFY(QTest::qWaitFor([&search] { return !search.searching(); }, 10000));
        };
        const auto ready = search.forDialog();
        QCOMPARE(names(ready.list), (QStringList{"Office", "Home"}));
    }
    for (const bool prepared : {true, false}) {
        // A newer list names another default printer while the QPrinter is built. The
        // QPrinter is for that one, prepared by the search when it is ready.
        auto fake = std::make_shared<FakeSystem>();
        fake->found = printerList({"Office", "Home"}, "Office");
        PrinterSearch search(FakeSystem::backend(fake));
        search.setShown(true);
        QTRY_VERIFY(!search.searching());
        {
            const std::lock_guard<std::mutex> lock(fake->mutex);
            fake->hold = true;
            fake->holdPrinters = !prepared;
            fake->found = printerList({"Office", "Home"}, "Home");
        }
        const auto releasePrinters = qScopeGuard([&fake] { fake->releasePrinters(); });
        search.forDialog(); // takes the prepared QPrinter and starts a search
        fake->onGuiPrinter = [&fake, &search, prepared] {
            fake->release();
            QVERIFY(QTest::qWaitFor([&search, prepared] {
                return prepared ? !search.searching()
                                : search.list()->defaultName == QStringLiteral("Home");
            }, 10000));
        };
        const auto ready = search.forDialog();
        fake->onGuiPrinter = nullptr;
        QCOMPARE(ready.list.defaultName, QStringLiteral("Home"));
        QCOMPARE(ready.printer->docName(),
                 prepared ? QStringLiteral("worker:Home") : QStringLiteral("gui:Home"));
    }
}

// The interval timer stops during suspend. An overdue search starts when the
// application becomes active again.
void TstPrinterSearch::becomingActiveSearchesWhenOverdue()
{
    auto fake = std::make_shared<FakeSystem>();
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    // The offscreen platform has no application states of its own, so send them.
    emit qGuiApp->applicationStateChanged(Qt::ApplicationActive);
    QCOMPARE(fake->started(), 1);

    fake->now = PrinterSearch::kIntervalMs;
    emit qGuiApp->applicationStateChanged(Qt::ApplicationInactive);
    QVERIFY(!search.searching());
    emit qGuiApp->applicationStateChanged(Qt::ApplicationActive);
    QVERIFY(search.searching());
    QTRY_COMPARE(fake->started(), 2);
}

// A print server that asks for a password can only be answered by Qt's dialog on the
// GUI thread. A search on its own thread refuses, and its list, which may lack every
// printer, is dropped. Until a search makes its list without a request, Print searches
// on the GUI thread. Searches go on running on their own meanwhile.
void TstPrinterSearch::passwordRequestDropsOnlyThatList()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    QSignalSpy ended(&search, &PrinterSearch::endedWithoutList);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->askPasswordForList = true;
        fake->found = printerList({}, QString());
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 2);
    QCOMPARE(found.size(), 1);
    QCOMPARE(ended.size(), 1);
    QCOMPARE(names(*search.list()), QStringList{"Office"});
    QCOMPARE(search.dueAt(), 2 * PrinterSearch::kIntervalMs);

    // Print searches here, and starts no search on another thread, also when one
    // runs on its own meanwhile.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, "Home");
        fake->hold = true;
    }
    fake->now = 2 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForSearches(3));
    fake->now = 2 * PrinterSearch::kIntervalMs + 1000;
    auto ready = search.forDialog();
    QCOMPARE(fake->guiSearches, 1);
    QCOMPARE(fake->started(), 4);
    QCOMPARE(names(ready.list), (QStringList{"Office", "Home"}));
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Home"));
    QCOMPARE(found.size(), 2);
    fake->release();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 4);
    QCOMPARE(found.size(), 2);
    QCOMPARE(search.dueAt(), 3 * PrinterSearch::kIntervalMs + 1000);

    // The next search makes its list without a request, which ends this.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->askPasswordForList = false;
    }
    fake->now = 3 * PrinterSearch::kIntervalMs + 1000;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 3);
    ready = search.forDialog();
    QCOMPARE(fake->guiSearches, 1);
    QCOMPARE(ready.printer->docName(), QStringLiteral("worker:Home"));
    QVERIFY(finishSearch(*fake, search));
}

// After a password request, Print lists the printers itself while a search that began
// earlier still runs. That search's older list must not replace Print's, which would
// hide a printer added in between until the next search.
void TstPrinterSearch::olderSearchLeavesTheListPrintMadeItself()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->askPasswordForList = true;
    }
    fake->now = PrinterSearch::kIntervalMs;
    search.checkDue();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);

    // The server stops asking. The next search lists Office only and is held while it
    // reads Office's details.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->askPasswordForList = false;
        fake->holdDetails = true;
    }
    const int reads = fake->detailReads.load();
    fake->now = 2 * PrinterSearch::kIntervalMs;
    search.checkDue();
    QVERIFY(fake->waitForDetailReads(reads + 1));

    // Home is added, and Print lists both.
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->found = printerList({"Office", "Home"}, "Office");
    }
    fake->now = 2 * PrinterSearch::kIntervalMs + 1000;
    const auto ready = search.forDialog();
    QCOMPARE(fake->guiSearches, 1);
    QCOMPARE(names(ready.list), (QStringList{"Office", "Home"}));
    QCOMPARE(found.size(), 2);

    fake->releaseDetails();
    QTRY_VERIFY(!search.searching());
    QCOMPARE(fake->started(), 4);
    QCOMPARE(found.size(), 2);
    QCOMPARE(names(*search.list()), (QStringList{"Office", "Home"}));
}

// A request while only the QPrinter is built leaves the list, made without one. The
// QPrinter is built on the GUI thread instead.
void TstPrinterSearch::passwordRequestForAPrinterDropsOnlyThePrinter()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    fake->askPasswordForPrinter = true;
    PrinterSearch search(FakeSystem::backend(fake));
    QSignalSpy found(&search, &PrinterSearch::found);
    search.setShown(true);
    QTRY_VERIFY(!search.searching());
    QCOMPARE(found.size(), 1);
    {
        const std::lock_guard<std::mutex> lock(fake->mutex);
        fake->hold = true;
    }
    const auto ready = search.forDialog();
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:Office"));
    QCOMPARE(fake->guiSearches, 0);
    QVERIFY(search.searching());
    QVERIFY(finishSearch(*fake, search));
}

void TstPrinterSearch::printWithoutAListSearchesHereAfterAPasswordRequest()
{
    auto fake = std::make_shared<FakeSystem>();
    fake->found = printerList({"Office"}, "Office");
    fake->askPasswordForList = true;
    fake->hold = true;
    PrinterSearch search(FakeSystem::backend(fake));
    search.setShown(true);
    QVERIFY(fake->waitForSearches(1));

    // The search ends asking for a password while the QPrinter is built here.
    fake->onGuiPrinter = [&fake] { fake->release(); };
    const auto ready = search.forDialog();
    fake->onGuiPrinter = nullptr;
    QCOMPARE(fake->guiSearches, 1);
    QCOMPARE(names(ready.list), QStringList{"Office"});
    QCOMPARE(ready.printer->docName(), QStringLiteral("gui:"));
    QVERIFY(!search.searching());
    QVERIFY(search.dueAt());
}

void TstPrinterSearch::unnamedPrintersAreLeftOut()
{
    QVERIFY(printing::printersFrom({QPrinterInfo()}).isEmpty());
}

// A print job's printer is gone only when the print server answers that it has no such
// queue and CUPS cannot find the printer either, as it finds a printer it discovered on
// the network without a queue. A password request tells nothing, and no answer is a
// failure to start.
void TstPrinterSearch::queueAnswersTellGoneFromNoAnswer()
{
    using printing::QueueState;
    QCOMPARE(printing::queueStateFrom(0x0000, false, false), QueueState::Exists);
    QCOMPARE(printing::queueStateFrom(0x0001, false, false), QueueState::Exists);
    QCOMPARE(printing::queueStateFrom(0x0406, false, true), QueueState::Exists);
    QCOMPARE(printing::queueStateFrom(0x0406, false, false), QueueState::Gone);
    QCOMPARE(printing::queueStateFrom(0x0406, true, false), QueueState::Unknown);
    QCOMPARE(printing::queueStateFrom(std::nullopt, true, false), QueueState::Unknown);
    QCOMPARE(printing::queueStateFrom(std::nullopt, false, false), QueueState::Unavailable);
    QCOMPARE(printing::queueStateFrom(0x0503, false, false), QueueState::Unavailable);
    QCOMPARE(printing::queueStateFrom(0x0401, false, false), QueueState::Unavailable);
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

    // Nor when the search was reading a printer's details, and it reads no others.
    fake->found = printerList({"Office", "Home"}, "Office");
    fake->holdDetails = true;
    {
        PrinterSearch search(FakeSystem::backend(fake));
        search.setShown(true);
        QVERIFY(fake->waitForDetailReads(1));
    }
    fake->releaseDetails();
    QVERIFY(background::settleUnawaited(10000));
    QCOMPARE(fake->workerPrinters.load(), 0);
    QCOMPARE(fake->detailReads.load(), 1);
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
