#include "render/ContentSearch.h"
#include "io/JobContext.h"
#include "io/Background.h"
#include "recent/PathKey.h"

#include <QElapsedTimer>

#include <QByteArray>
#include <QFile>
#include <QFileInfo>
#include <QList>
#include <QSignalSpy>
#include <QScopeGuard>
#include <QSemaphore>
#include <QString>
#include <QStringList>
#include <QTest>
#include <QTemporaryDir>
#include <QThread>

#include <memory>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>

using mervin::ContentSearch;

// Exercises worker-thread searches using real PDFs with deterministic page text.
class TstContentSearch : public QObject
{
    Q_OBJECT

private slots:
    void blankQueryFinishesImmediately();
    void emptyPathListFinishes();
    void findsTermInRealPdf();
    void reportsFilesInPathOrder();
    void missesAbsentTerm();
    void findsTheFirstPageDespiteAWrongPageCount();
    void replacedQueryRejectsQueuedResults();
    void destroyedSearchDropsQueuedResults();
    void activeSearchStops_data();
    void activeSearchStops();
    void keepsOnlyLatestPendingQuery();
    void skipsTakenDestinations_data();
    void skipsTakenDestinations();
    void rereadsAFileRewrittenWhileRead();
    void finishesAFileThatKeepsChanging();
    void keepsTheLastHitOfAFileLeftBroken();
    void waitsForASlowRewrite();
    void rereadsAFileWhoseFirstOpenFailsWhileWritten();
    void failedPageCountIsAFailedOpen();
    void removedFileIsAMiss_data();
    void removedFileIsAMiss();
    void waitEndsWithTheSearch_data();
    void waitEndsWithTheSearch();
    void brokenFileIsAMissAtOnce();
    void helperLeavesAFileReadAgainWhileItOpens();
};

namespace {

// Assembles numbered PDF objects and their cross-reference table.
QByteArray assemblePdf(const QList<QByteArray> &bodies)
{
    QByteArray pdf = "%PDF-1.7\n";
    QList<int> offsets;
    for (int i = 0; i < bodies.size(); ++i) {
        offsets << pdf.size();
        pdf += QByteArray::number(i + 1) + " 0 obj\n" + bodies[i] + "\nendobj\n";
    }
    const int xrefOff = pdf.size();
    const int n = bodies.size() + 1;
    pdf += "xref\n0 " + QByteArray::number(n) + "\n";
    pdf += "0000000000 65535 f \n";
    for (int off : offsets) {
        QByteArray rec = QByteArray::number(off);
        while (rec.size() < 10)
            rec.prepend('0');
        pdf += rec + " 00000 n \n";
    }
    pdf += "trailer\n<< /Size " + QByteArray::number(n)
           + " /Root 1 0 R >>\nstartxref\n" + QByteArray::number(xrefOff) + "\n%%EOF\n";
    return pdf;
}

// Writes three pages with distinct matches on pages 2 and 3, or returns empty on failure.
QString writeSearchPdf(const QTemporaryDir &dir)
{
    const QList<QByteArray> contents = {
        "BT /F1 10 Tf 50 740 Td (Opening page without the requested text.) Tj ET",
        "BT /F1 10 Tf 14 TL 50 740 Td "
        "(STARTMARK This introduction belongs outside the short preview.) Tj T* "
        "(More introductory text keeps the match away from the page start.) Tj T* "
        "(Amber context) Tj T* "
        "(pineNeedlework follows the wrapped line with cedar context.) Tj T* "
        "(Additional trailing text keeps the preview shorter than this page.) Tj T* "
        "(Further trailing words belong outside the preview for this result.) Tj T* "
        "(ENDMARK) Tj ET",
        "BT /F1 10 Tf 50 740 Td (Later context has another pineNeedlework match.) Tj ET",
    };

    QList<QByteArray> objs;
    objs << "<< /Type /Catalog /Pages 2 0 R >>";
    objs << "<< /Type /Pages /Kids [3 0 R 5 0 R 7 0 R] /Count 3 >>";
    for (int page = 0; page < contents.size(); ++page) {
        const QByteArray &content = contents[page];
        objs << "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] "
                "/Resources << /Font << /F1 9 0 R >> >> /Contents "
                + QByteArray::number(4 + 2 * page) + " 0 R >>";
        objs << "<< /Length " + QByteArray::number(content.size()) + " >>\nstream\n"
                + content + "\nendstream";
    }
    objs << "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>";

    const QString path = dir.filePath(QStringLiteral("search.pdf"));
    const QByteArray pdf = assemblePdf(objs);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(pdf) != pdf.size())
        return {};
    file.close();
    return path;
}

// Writes one page per entry of `texts` to `name`, or returns empty on failure.
QString writePagesPdf(const QTemporaryDir &dir, const QString &name, const QList<QByteArray> &texts)
{
    const int font = 3 + 2 * int(texts.size());
    QByteArray kids;
    QList<QByteArray> objs;
    objs << "<< /Type /Catalog /Pages 2 0 R >>";
    objs << QByteArray();
    for (int page = 0; page < texts.size(); ++page) {
        const QByteArray content = "BT /F1 10 Tf 50 740 Td (" + texts[page] + ") Tj ET";
        kids += QByteArray::number(3 + 2 * page) + " 0 R ";
        objs << "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 "
                + QByteArray::number(font) + " 0 R >> >> /Contents "
                + QByteArray::number(4 + 2 * page) + " 0 R >>";
        objs << "<< /Length " + QByteArray::number(content.size()) + " >>\nstream\n"
                + content + "\nendstream";
    }
    objs[1] = "<< /Type /Pages /Kids [" + kids + "] /Count " + QByteArray::number(texts.size()) + " >>";
    objs << "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>";

    const QString path = dir.filePath(name);
    const QByteArray pdf = assemblePdf(objs);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(pdf) != pdf.size())
        return {};
    return path;
}

} // namespace

void TstContentSearch::blankQueryFinishesImmediately()
{
    ContentSearch cs;
    QSignalSpy done(&cs, &ContentSearch::finished);
    cs.start({QStringLiteral("C:/whatever.pdf")}, QStringLiteral("   "));
    QCOMPARE(done.count(), 1);          // blank query -> immediate finish
    QVERIFY(!done.at(0).at(0).toBool()); // not canceled
    QCOMPARE(done.at(0).at(1).toInt(), 0);
}

void TstContentSearch::emptyPathListFinishes()
{
    ContentSearch cs;
    QSignalSpy done(&cs, &ContentSearch::finished);
    cs.start({}, QStringLiteral("anything"));
    QCOMPARE(done.count(), 1);
    QCOMPARE(done.at(0).at(1).toInt(), 0);
}

// Checks the first matching page, snippet context and continuation after an unreadable input.
void TstContentSearch::findsTermInRealPdf()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString pdf = writeSearchPdf(files);
    QVERIFY(!pdf.isEmpty());
    const QString missing = files.filePath(QStringLiteral("missing.pdf"));

    ContentSearch cs;
    QSignalSpy hits(&cs, &ContentSearch::hit);
    QSignalSpy progress(&cs, &ContentSearch::progress);
    QSignalSpy done(&cs, &ContentSearch::finished);

    // Match a differently cased substring within pineNeedlework on pages 2 and 3.
    cs.start({missing, pdf}, QStringLiteral("nEeDlE"));
    QTRY_COMPARE_WITH_TIMEOUT(done.count(), 1, 10000);
    QCOMPARE(hits.count(), 1);
    QCOMPARE(hits.at(0).at(0).toString(), pdf);
    QCOMPARE(hits.at(0).at(1).toInt(), 2);
    const QString snippet = hits.at(0).at(2).toString();
    QVERIFY2(snippet.contains(QStringLiteral("Amber context pineNeedlework")), qPrintable(snippet));
    QVERIFY2(snippet.contains(QStringLiteral("cedar context")), qPrintable(snippet));
    QVERIFY(!snippet.contains(QLatin1Char('\n')));
    QVERIFY(!snippet.contains(QLatin1Char('\r')));
    QVERIFY(!snippet.contains(QStringLiteral("STARTMARK")));
    QVERIFY(!snippet.contains(QStringLiteral("ENDMARK")));
    QVERIFY(!progress.isEmpty());
    QCOMPARE(progress.last().at(0).toInt(), 2);
    QCOMPARE(progress.last().at(1).toInt(), 2);
    QVERIFY(!done.at(0).at(0).toBool());
    QCOMPARE(done.at(0).at(1).toInt(), 1);
    QVERIFY(!cs.isRunning());
}

// A long file ahead of quick ones still comes first, with its first matching page.
void TstContentSearch::reportsFilesInPathOrder()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QList<QByteArray> longPages;
    for (int page = 1; page <= 40; ++page)
        longPages << "Filler page " + QByteArray::number(page);
    longPages[29] = "First walnut on page thirty";
    longPages[35] = "Second walnut on page thirty-six";
    const QString late = writePagesPdf(files, QStringLiteral("late.pdf"), longPages);
    const QString none = writePagesPdf(files, QStringLiteral("none.pdf"), {"Nothing here", "Nor here"});
    const QString missing = files.filePath(QStringLiteral("missing.pdf"));
    const QString early = writePagesPdf(files, QStringLiteral("early.pdf"), {"A walnut at once"});
    QVERIFY(!late.isEmpty() && !none.isEmpty() && !early.isEmpty());

    ContentSearch cs;
    QSignalSpy hits(&cs, &ContentSearch::hit);
    QSignalSpy progress(&cs, &ContentSearch::progress);
    QSignalSpy done(&cs, &ContentSearch::finished);
    cs.start({late, none, missing, early}, QStringLiteral("WALNUT"));
    QTRY_COMPARE_WITH_TIMEOUT(done.count(), 1, 10000);

    QCOMPARE(hits.count(), 2);
    QCOMPARE(hits.at(0).at(0).toString(), late);
    QCOMPARE(hits.at(0).at(1).toInt(), 30);
    QCOMPARE(hits.at(0).at(2).toString(), QStringLiteral("First walnut on page thirty"));
    QCOMPARE(hits.at(1).at(0).toString(), early);
    QCOMPARE(hits.at(1).at(1).toInt(), 1);
    QCOMPARE(progress.count(), 4);
    for (int i = 0; i < 4; ++i) {
        QCOMPARE(progress.at(i).at(0).toInt(), i + 1);
        QCOMPARE(progress.at(i).at(1).toInt(), 4);
    }
    QVERIFY(!done.at(0).at(0).toBool());
    QCOMPARE(done.at(0).at(1).toInt(), 2);
}

// Checks that a known absent query finishes with no hits.
void TstContentSearch::missesAbsentTerm()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString pdf = writeSearchPdf(files);
    QVERIFY(!pdf.isEmpty());

    ContentSearch cs;
    QSignalSpy hits(&cs, &ContentSearch::hit);
    QSignalSpy progress(&cs, &ContentSearch::progress);
    QSignalSpy done(&cs, &ContentSearch::finished);

    cs.start({pdf}, QStringLiteral("zqxjk_no_such_term_42"));
    QTRY_COMPARE_WITH_TIMEOUT(done.count(), 1, 10000);
    QCOMPARE(hits.count(), 0);
    QVERIFY(!progress.isEmpty());
    QCOMPARE(progress.last().at(0).toInt(), 1);
    QCOMPARE(progress.last().at(1).toInt(), 1);
    QVERIFY(!done.at(0).at(0).toBool());
    QCOMPARE(done.at(0).at(1).toInt(), 0);
    QVERIFY(!cs.isRunning());
}


// A readable file whose nested /Pages node claims no pages while it holds the first
// page. Its first page is the one inside that node, as when the file is shown.
void TstContentSearch::findsTheFirstPageDespiteAWrongPageCount()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const auto page = [](int parent, int contents) {
        return "<< /Type /Page /Parent " + QByteArray::number(parent)
               + " 0 R /MediaBox [0 0 612 792] /Resources << /Font << /F1 8 0 R >> >> /Contents "
               + QByteArray::number(contents) + " 0 R >>";
    };
    const auto stream = [](const QByteArray &text) {
        const QByteArray content = "BT /F1 10 Tf 50 740 Td (" + text + ") Tj ET";
        return "<< /Length " + QByteArray::number(content.size()) + " >>\nstream\n" + content
               + "\nendstream";
    };
    const QByteArray pdf = assemblePdf({
        "<< /Type /Catalog /Pages 2 0 R >>",
        "<< /Type /Pages /Kids [3 0 R 5 0 R] /Count 2 >>",
        "<< /Type /Pages /Parent 2 0 R /Kids [4 0 R] /Count 0 >>",
        page(3, 6),
        page(2, 7),
        stream("First page with a lantern"),
        stream("Second page"),
        "<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>",
    });
    const QString path = files.filePath(QStringLiteral("miscounted.pdf"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QCOMPARE(file.write(pdf), pdf.size());
    file.close();

    ContentSearch cs;
    QSignalSpy hits(&cs, &ContentSearch::hit);
    QSignalSpy done(&cs, &ContentSearch::finished);
    cs.start({path}, QStringLiteral("lantern"));
    QTRY_COMPARE_WITH_TIMEOUT(done.count(), 1, 10000);
    QCOMPARE(hits.count(), 1);
    QCOMPARE(hits.at(0).at(1).toInt(), 1);
    QCOMPARE(hits.at(0).at(2).toString(), QStringLiteral("First page with a lantern"));
}

// Settle workers without GUI dispatch, so old hits, progress and completion are queued.
void TstContentSearch::replacedQueryRejectsQueuedResults()
{
    QTemporaryDir files;
    const QString pdf = writeSearchPdf(files);
    QVERIFY(!pdf.isEmpty());
    ContentSearch search;
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy progress(&search, &ContentSearch::progress);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({pdf, pdf}, "needle");
    QVERIFY(mervin::background::settle(10000));
    QVERIFY(hits.isEmpty() && progress.isEmpty() && done.isEmpty());
    search.start({pdf}, "Opening");
    QVERIFY(mervin::background::settle(10000));
    QCoreApplication::processEvents();
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][1].toInt(), 1);
    QVERIFY(hits[0][2].toString().contains(QStringLiteral("Opening")));
    QCOMPARE(progress.size(), 1);
    QCOMPARE(progress[0][0].toInt(), 1);
    QCOMPARE(progress[0][1].toInt(), 1);
    QCOMPARE(done.size(), 1);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 1);
    QVERIFY(!search.isRunning());
}

// Destruction invalidates deliveries already posted by a completed worker.
void TstContentSearch::destroyedSearchDropsQueuedResults()
{
    QTemporaryDir files;
    const QString pdf = writeSearchPdf(files);
    QVERIFY(!pdf.isEmpty());
    int deliveries = 0;
    {
        ContentSearch search;
        connect(&search, &ContentSearch::hit, this, [&] { ++deliveries; });
        connect(&search, &ContentSearch::progress, this, [&] { ++deliveries; });
        connect(&search, &ContentSearch::finished, this, [&] { ++deliveries; });
        search.start({pdf}, "needle");
        QVERIFY(mervin::background::settle(10000));
        QCOMPARE(deliveries, 0);
    }
    QCoreApplication::processEvents();
    QCOMPARE(deliveries, 0);
    ContentSearch survivor;
    QSignalSpy hits(&survivor, &ContentSearch::hit);
    QSignalSpy done(&survivor, &ContentSearch::finished);
    survivor.start({pdf}, "needle");
    QTRY_COMPARE(done.size(), 1);
    QCOMPARE(hits.size(), 1);
}

void TstContentSearch::activeSearchStops_data()
{
    QTest::addColumn<bool>("blank");
    QTest::newRow("blank supersedes active query") << true;
    QTest::newRow("cancel is idempotent") << false;
}

// Acknowledge an active open before cancellation, then drain it and recover.
void TstContentSearch::activeSearchStops()
{
    QFETCH(bool, blank);
    ContentSearch search;
    auto entered = std::make_shared<QSemaphore>();
    auto release = std::make_shared<QSemaphore>();
    ContentSearch::testing::observe(search, [entered, release](auto phase, const QString &) {
        if (phase == ContentSearch::testing::Phase::Opening) {
            entered->release();
            release->tryAcquire(1, 10000);
        }
    });
    const auto unblock = qScopeGuard([release] { release->release(); });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy progress(&search, &ContentSearch::progress);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({QStringLiteral(MERVIN_FIXTURE_PDF)}, "STANDARD");
    QVERIFY(entered->tryAcquire(1, 5000));
    QVERIFY(search.isRunning());
    if (blank)
        search.start({QStringLiteral(MERVIN_FIXTURE_PDF)}, "  ");
    else {
        search.cancel();
        search.cancel();
    }
    QCOMPARE(done.size(), 1);
    QCOMPARE(done[0][0].toBool(), !blank);
    QCOMPARE(done[0][1].toInt(), 0);
    QVERIFY(!search.isRunning());
    release->release();
    QVERIFY(mervin::background::settle(10000));
    QCoreApplication::processEvents();
    QCOMPARE(done.size(), 1);
    QVERIFY(hits.isEmpty() && progress.isEmpty());
    ContentSearch::testing::observe(search, {});
    search.start({QStringLiteral(MERVIN_FIXTURE_PDF)}, "STANDARD");
    QTRY_COMPARE(done.size(), 2);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(progress.size(), 1);
}

// While one worker is held, intermediate queries never begin extraction.
void TstContentSearch::keepsOnlyLatestPendingQuery()
{
    ContentSearch search;
    auto entered = std::make_shared<QSemaphore>();
    auto release = std::make_shared<QSemaphore>();
    auto started = std::make_shared<QStringList>();
    ContentSearch::testing::observe(search, [entered, release, started](auto phase, const QString &query) {
        if (phase != ContentSearch::testing::Phase::Started)
            return;
        started->append(query); // a single serial worker; read only after settle
        if (query == QLatin1String("held")) {
            entered->release();
            release->tryAcquire(1, 10000);
        }
    });
    const auto unblock = qScopeGuard([release] { release->release(); });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    const QStringList paths{QStringLiteral(MERVIN_FIXTURE_PDF)};
    search.start(paths, "held");
    QVERIFY(entered->tryAcquire(1, 5000));
    search.start(paths, "intermediate");
    search.start(paths, "STANDARD");
    release->release();
    QVERIFY(mervin::background::settle(10000));
    QCoreApplication::processEvents();
    QCOMPARE(*started, QStringList({"held", "STANDARD"}));
    QCOMPARE(done.size(), 1);
    QCOMPARE(hits.size(), 1);
}

// Selects locked or reserved output keys and aliases that must not be searched.
void TstContentSearch::skipsTakenDestinations_data()
{
    QTest::addColumn<bool>("reserved");
    QTest::addColumn<bool>("alias");
    QTest::newRow("destination lock") << false << false;
    QTest::newRow("output reservation") << true << false;
#ifdef Q_OS_UNIX
    QTest::newRow("aliased destination lock") << false << true;
    QTest::newRow("aliased output reservation") << true << true;
#endif
}

// Checks search skips protected inputs without opening their document bytes.
void TstContentSearch::skipsTakenDestinations()
{
    QFETCH(bool, reserved);
    QFETCH(bool, alias);
    QTemporaryDir files;
    const QString source = files.filePath(QStringLiteral("matching.pdf"));
    const QString alternate = files.filePath(QStringLiteral("alias.pdf"));
    QVERIFY(QFile::copy(QStringLiteral(MERVIN_FIXTURE_PDF), source));
    if (alias)
        QVERIFY(QFile::link(source, alternate));
    const QString path = alias ? alternate : source;
    mervin::job::State writer;
    const mervin::job::Scope scope(writer);
    std::unique_ptr<mervin::job::DestinationLock> lock;
    if (reserved) {
        QVERIFY(mervin::job::reserveDestinations({mervin::fileKey(QFileInfo(source))}));
    } else {
        lock = std::make_unique<mervin::job::DestinationLock>(source);
        QVERIFY(lock->owns());
    }
    ContentSearch search;
    auto opens = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [opens](auto phase, const QString &) {
        if (phase == ContentSearch::testing::Phase::Opening)
            ++*opens;
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy progress(&search, &ContentSearch::progress);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("STANDARD"));
    QTRY_COMPARE(done.size(), 1);
    QCOMPARE(hits.size(), 0);
    QCOMPARE(progress.size(), 1);
    QCOMPARE(progress[0][0].toInt(), 1);
    QCOMPARE(progress[0][1].toInt(), 1);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 0);
    QVERIFY(!search.isRunning());

    QCOMPARE(opens->load(), 0);
    lock.reset();
    writer.stop();
    done.clear();
    progress.clear();
    search.start({path}, QStringLiteral("STANDARD"));
    QTRY_COMPARE(done.size(), 1);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(opens->load(), 1);
    QCOMPARE(hits[0][0].toString(), path);
    QVERIFY(hits[0][1].toInt() >= 1);
    QVERIFY(hits[0][2].toString().contains(QStringLiteral("STANDARD"), Qt::CaseInsensitive));
    QCOMPARE(progress.size(), 1);
    QCOMPARE(progress[0][0].toInt(), 1);
    QCOMPARE(progress[0][1].toInt(), 1);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 1);
}

namespace {

// Six pages of filler, with `term` on the first or the last page.
QList<QByteArray> termPages(bool first)
{
    QList<QByteArray> pages;
    for (int page = 1; page <= 6; ++page)
        pages << (first ? "Short filler " : "A longer filler line ") + QByteArray::number(page);
    pages[first ? 0 : 5] += " with juniper";
    return pages;
}

// Replaces the contents of `path` with `bytes`, as a program rewriting it in place does.
bool rewrite(const QString &path, const QByteArray &bytes)
{
    QFile out(path);
    return out.open(QIODevice::WriteOnly) && out.write(bytes) == bytes.size();
}

// The bytes of a PDF with `pages`, or empty on failure.
QByteArray pagesPdfBytes(const QTemporaryDir &dir, const QString &name, const QList<QByteArray> &pages)
{
    QFile file(writePagesPdf(dir, name, pages));
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

// Short waits for a file to settle, so tests that change files finish quickly.
void settleQuickly(ContentSearch &search)
{
    ContentSearch::testing::settleTiming(search, std::chrono::milliseconds(10),
                                         std::chrono::milliseconds(1000));
}

} // namespace

// Another program rewrites the file in place after its first page is read, moving the
// term to that page. The search reads the new version again and finds the term.
void TstContentSearch::rereadsAFileRewrittenWhileRead()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("rewritten.pdf"), termPages(false));
    const QByteArray rewritten = pagesPdfBytes(files, QStringLiteral("next.pdf"), termPages(true));
    QVERIFY(!path.isEmpty() && !rewritten.isEmpty());
    // A different size changes the stamp even where the clock does not advance.
    QVERIFY(QFileInfo(path).size() != rewritten.size());
    ContentSearch search;
    settleQuickly(search);
    auto rewrites = std::make_shared<std::atomic<int>>(0);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [path, rewritten, rewrites, failedWrites](auto phase, const QString &file) {
        if (phase != ContentSearch::testing::Phase::PageRead || file != path || rewrites->fetch_add(1))
            return;
        if (!rewrite(path, rewritten))
            ++*failedWrites;
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][0].toString(), path);
    QCOMPARE(hits[0][1].toInt(), 1);
    QCOMPARE(hits[0][2].toString(), QStringLiteral("Short filler 1 with juniper"));
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 1);
}

// A file rewritten after every page it gives is read again only a few times, and the
// search still finishes.
void TstContentSearch::finishesAFileThatKeepsChanging()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("changing.pdf"), termPages(false));
    QVERIFY(!path.isEmpty());
    // Each write has a size of its own, so it changes the stamp even where the clock
    // does not advance between writes. The term moves between the first and last page.
    QList<QByteArray> versions;
    for (int write = 0; write < 32; ++write) {
        QList<QByteArray> pages = termPages(write % 2 == 0);
        pages[2] += QByteArray(write + 1, '.');
        versions << pagesPdfBytes(files, QStringLiteral("version.pdf"), pages);
        QVERIFY(!versions.last().isEmpty());
    }
    ContentSearch search;
    settleQuickly(search);
    auto rewrites = std::make_shared<std::atomic<int>>(0);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    auto opens = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &file) {
        if (phase == ContentSearch::testing::Phase::Opening)
            ++*opens;
        if (phase != ContentSearch::testing::Phase::PageRead || file != path)
            return;
        const int write = rewrites->fetch_add(1);
        if (write >= versions.size() || !rewrite(path, versions[write]))
            ++*failedWrites;
    });
    QSignalSpy progress(&search, &ContentSearch::progress);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(opens->load(), 3);
    QCOMPARE(progress.size(), 1);
    QCOMPARE(progress[0][0].toInt(), 1);
    QCOMPARE(progress[0][1].toInt(), 1);
}

// Another program starts rewriting the file in place after its first page is read and
// leaves it broken. The reread, once the file has settled, cannot open it, so the hit the
// first read found counts.
void TstContentSearch::keepsTheLastHitOfAFileLeftBroken()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("rewritten.pdf"), termPages(true));
    QVERIFY(!path.isEmpty());
    ContentSearch search;
    settleQuickly(search);
    auto opens = std::make_shared<std::atomic<int>>(0);
    auto broken = std::make_shared<std::atomic<bool>>(false);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &file) {
        if (phase == ContentSearch::testing::Phase::Opening)
            ++*opens;
        else if (phase == ContentSearch::testing::Phase::PageRead && file == path
                 && !broken->exchange(true) && !rewrite(path, "%PDF-1.7\n"))
            ++*failedWrites;
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QCOMPARE(opens->load(), 2);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][1].toInt(), 1);
    QCOMPARE(hits[0][2].toString(), QStringLiteral("Short filler 1 with juniper"));
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 1);
}

// Another program rewrites the file in place, slowly: it still writes when the first wait
// for the file to settle gives up, and during the read after it. The search waits again
// and reads the finished version.
void TstContentSearch::waitsForASlowRewrite()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("slow.pdf"), termPages(false));
    QVERIFY(!path.isEmpty());
    // Versions without the term, each of its own size, as the writer goes on.
    QList<QByteArray> partial;
    for (int write = 0; write < 64; ++write) {
        QList<QByteArray> pages;
        for (int page = 1; page <= 6; ++page)
            pages << "Partial filler " + QByteArray::number(page);
        pages[2] += QByteArray(write + 1, '.');
        partial << pagesPdfBytes(files, QStringLiteral("partial.pdf"), pages);
        QVERIFY(!partial.last().isEmpty());
    }
    const QByteArray finished = pagesPdfBytes(files, QStringLiteral("finished.pdf"), termPages(true));
    QVERIFY(!finished.isEmpty());

    struct Writer
    {
        std::mutex mutex;
        int opens = 0;
        int waits = 0;
        int pollsInFirstWait = 0;
        int written = 0;
        bool changedFirstRead = false;
        bool changedSecondRead = false;
        bool finished = false;
        int failedWrites = 0;
    };
    auto writer = std::make_shared<Writer>();
    ContentSearch search;
    ContentSearch::testing::settleTiming(search, std::chrono::milliseconds(20),
                                         std::chrono::milliseconds(100));
    ContentSearch::testing::observe(search, [=](auto phase, const QString &file) {
        using Phase = ContentSearch::testing::Phase;
        if (file != path)
            return;
        std::lock_guard lock(writer->mutex);
        const auto write = [&](const QByteArray &bytes) {
            if (!rewrite(path, bytes))
                ++writer->failedWrites;
        };
        switch (phase) {
        case Phase::Opening:
            ++writer->opens;
            break;
        case Phase::Settling:
            ++writer->waits;
            break;
        case Phase::PageRead:
            if (writer->opens == 1 && !std::exchange(writer->changedFirstRead, true))
                write(partial[writer->written++ % partial.size()]);
            else if (writer->opens == 2 && !std::exchange(writer->changedSecondRead, true))
                write(partial[writer->written++ % partial.size()]);
            break;
        case Phase::Polling:
            if (writer->waits == 1) {
                ++writer->pollsInFirstWait;
                write(partial[writer->written++ % partial.size()]);
            } else if (writer->waits == 2 && !std::exchange(writer->finished, true)) {
                write(finished);
            }
            break;
        default:
            break;
        }
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    {
        std::lock_guard lock(writer->mutex);
        QCOMPARE(writer->failedWrites, 0);
        QCOMPARE(writer->waits, 2);
        QVERIFY(writer->pollsInFirstWait >= 2); // the file still changed when the wait ended
        QCOMPARE(writer->opens, 3);
    }
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][1].toInt(), 1);
    QCOMPARE(hits[0][2].toString(), QStringLiteral("Short filler 1 with juniper"));
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 1);
}

// The file is still being written when the search first opens it, and the writer finishes
// during that failed open. The search waits for the file to settle and reads it.
void TstContentSearch::rereadsAFileWhoseFirstOpenFailsWhileWritten()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = files.filePath(QStringLiteral("written.pdf"));
    QVERIFY(rewrite(path, "%PDF-1.7\n"));
    const QByteArray finished = pagesPdfBytes(files, QStringLiteral("finished.pdf"), termPages(true));
    QVERIFY(!finished.isEmpty());
    ContentSearch search;
    settleQuickly(search);
    auto opens = std::make_shared<std::atomic<int>>(0);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &) {
        if (phase == ContentSearch::testing::Phase::Opening)
            ++*opens;
        else if (phase == ContentSearch::testing::Phase::OpenFailed && opens->load() == 1
                 && !rewrite(path, finished))
            ++*failedWrites;
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QCOMPARE(opens->load(), 2);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][1].toInt(), 1);
    QCOMPARE(hits[0][2].toString(), QStringLiteral("Short filler 1 with juniper"));
}

// After the first read, the file is rewritten to a version whose pages MuPDF cannot
// count, and the writer finishes while the reread fails on it. That failure counts as a
// failed open, not as a file without pages, so the finished version is read.
void TstContentSearch::failedPageCountIsAFailedOpen()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("rewritten.pdf"), termPages(false));
    QByteArray uncountable = pagesPdfBytes(files, QStringLiteral("uncountable.pdf"), termPages(false));
    QVERIFY(!path.isEmpty() && uncountable.contains("/Count 6"));
    uncountable.replace("/Count 6", "/Count -1");
    const QByteArray finished = pagesPdfBytes(files, QStringLiteral("finished.pdf"), termPages(true));
    QVERIFY(!finished.isEmpty());
    ContentSearch search;
    settleQuickly(search);
    auto opens = std::make_shared<std::atomic<int>>(0);
    auto changed = std::make_shared<std::atomic<bool>>(false);
    auto failedOpens = std::make_shared<std::atomic<int>>(0);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &file) {
        using Phase = ContentSearch::testing::Phase;
        if (phase == Phase::Opening) {
            ++*opens;
        } else if (phase == Phase::PageRead && file == path && !changed->exchange(true)) {
            if (!rewrite(path, uncountable))
                ++*failedWrites;
        } else if (phase == Phase::OpenFailed && failedOpens->fetch_add(1) == 0) {
            if (!rewrite(path, finished))
                ++*failedWrites;
        }
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QCOMPARE(failedOpens->load(), 1);
    QCOMPARE(opens->load(), 3);
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits[0][1].toInt(), 1);
    QCOMPARE(hits[0][2].toString(), QStringLiteral("Short filler 1 with juniper"));
}

void TstContentSearch::removedFileIsAMiss_data()
{
    QTest::addColumn<int>("removedInRead");
    QTest::newRow("removed during its read") << 1;
    QTest::newRow("removed during the last reread") << 3;
}

// A file removed while it is read is a miss, although the reads before found the term:
// during its first read, or after it changed during two reads, during the last reread.
void TstContentSearch::removedFileIsAMiss()
{
    QFETCH(int, removedInRead);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("removed.pdf"), termPages(true));
    QVERIFY(!path.isEmpty());
    // Versions with the term, each of its own size, for the reads before the removal.
    QList<QByteArray> versions;
    for (int write = 0; write < 2; ++write) {
        QList<QByteArray> pages = termPages(true);
        pages[2] += QByteArray(write + 1, '.');
        versions << pagesPdfBytes(files, QStringLiteral("version.pdf"), pages);
        QVERIFY(!versions.last().isEmpty());
    }
    ContentSearch search;
    settleQuickly(search);
    auto opens = std::make_shared<std::atomic<int>>(0);
    auto changedRead = std::make_shared<std::atomic<int>>(0); // the last read that changed the file
    auto removed = std::make_shared<std::atomic<bool>>(false);
    auto failures = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &file) {
        if (phase == ContentSearch::testing::Phase::Opening) {
            ++*opens;
            return;
        }
        if (phase != ContentSearch::testing::Phase::PageRead || file != path)
            return;
        const int read = opens->load();
        if (changedRead->exchange(read) == read)
            return; // the first page of each read changes the file
        if (read < removedInRead) {
            if (!rewrite(path, versions[read - 1]))
                ++*failures;
        } else if (!removed->exchange(true) && !QFile::remove(path)) {
            ++*failures;
        }
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QVERIFY(removed->load());
    QCOMPARE(failures->load(), 0);
    QCOMPARE(opens->load(), removedInRead == 1 ? 2 : 3); // the reread after a removal finds no file
    QCOMPARE(hits.size(), 0);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 0);
}

void TstContentSearch::waitEndsWithTheSearch_data()
{
    QTest::addColumn<QString>("end");
    QTest::newRow("newer search") << QStringLiteral("newer search");
    QTest::newRow("cancel") << QStringLiteral("cancel");
    QTest::newRow("destroyed") << QStringLiteral("destroyed");
}

// A newer search, a cancel or destroying the service ends a wait for a file to settle at
// once, although each poll of that wait would take seconds.
void TstContentSearch::waitEndsWithTheSearch()
{
    QFETCH(QString, end);
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = writePagesPdf(files, QStringLiteral("rewritten.pdf"), termPages(false));
    const QByteArray rewritten = pagesPdfBytes(files, QStringLiteral("next.pdf"), termPages(true));
    const QString other = writePagesPdf(files, QStringLiteral("other.pdf"), termPages(true));
    QVERIFY(!path.isEmpty() && !rewritten.isEmpty() && !other.isEmpty());
    auto search = std::make_unique<ContentSearch>();
    ContentSearch::testing::settleTiming(*search, std::chrono::seconds(5), std::chrono::seconds(20));
    auto changed = std::make_shared<std::atomic<bool>>(false);
    auto settling = std::make_shared<std::atomic<int>>(0);
    auto failedWrites = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(*search, [=](auto phase, const QString &file) {
        if (phase == ContentSearch::testing::Phase::Settling)
            ++*settling;
        else if (phase == ContentSearch::testing::Phase::PageRead && file == path
                 && !changed->exchange(true) && !rewrite(path, rewritten))
            ++*failedWrites;
    });
    QSignalSpy hits(search.get(), &ContentSearch::hit);
    search->start({path}, QStringLiteral("juniper"));
    QTRY_VERIFY_WITH_TIMEOUT(settling->load() > 0, 10000);
    QCOMPARE(failedWrites->load(), 0);
    QElapsedTimer elapsed;
    elapsed.start();
    if (end == QLatin1String("newer search")) {
        search->start({other}, QStringLiteral("juniper"));
        QTRY_VERIFY_WITH_TIMEOUT(!hits.isEmpty(), 10000);
        QCOMPARE(hits.size(), 1);
        QCOMPARE(hits[0][0].toString(), other);
    } else if (end == QLatin1String("cancel")) {
        search->cancel();
        QVERIFY(mervin::background::settle(10000));
    } else {
        search.reset();
        QVERIFY(mervin::background::settle(10000));
    }
    QVERIFY2(elapsed.elapsed() < 2000, qPrintable(QStringLiteral("took %1 ms").arg(elapsed.elapsed())));
    QCOMPARE(settling->load(), 1);
}

// A file MuPDF cannot open, and that nothing writes, is a miss without a wait.
void TstContentSearch::brokenFileIsAMissAtOnce()
{
    QTemporaryDir files;
    QVERIFY(files.isValid());
    const QString path = files.filePath(QStringLiteral("broken.pdf"));
    QVERIFY(rewrite(path, "%PDF-1.7\nnot a document\n"));
    ContentSearch search;
    ContentSearch::testing::settleTiming(search, std::chrono::seconds(5), std::chrono::seconds(20));
    auto opens = std::make_shared<std::atomic<int>>(0);
    auto settling = std::make_shared<std::atomic<int>>(0);
    ContentSearch::testing::observe(search, [=](auto phase, const QString &) {
        if (phase == ContentSearch::testing::Phase::Opening)
            ++*opens;
        else if (phase == ContentSearch::testing::Phase::Settling)
            ++*settling;
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    QElapsedTimer elapsed;
    elapsed.start();
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 10000);
    QVERIFY2(elapsed.elapsed() < 2000, qPrintable(QStringLiteral("took %1 ms").arg(elapsed.elapsed())));
    QCOMPARE(opens->load(), 1);
    QCOMPARE(settling->load(), 0);
    QCOMPARE(hits.size(), 0);
    QCOMPARE(done[0][1].toInt(), 0);
}

// A helper opens its own copy of the file. Before it takes pages, another program
// rewrites the file and the opening thread starts reading it again. The helper must not
// read pages of the new read with its copy, which it opened on the old version.
void TstContentSearch::helperLeavesAFileReadAgainWhileItOpens()
{
    if (QThread::idealThreadCount() < 2)
        QSKIP("With one thread, the scan has no helpers.");
    QTemporaryDir files;
    QVERIFY(files.isValid());
    QList<QByteArray> before;
    QList<QByteArray> after;
    for (int page = 1; page <= 6; ++page) {
        before << "A longer filler line " + QByteArray::number(page);
        after << "Short filler " + QByteArray::number(page);
    }
    before[1] += " with juniper";
    const QString path = writePagesPdf(files, QStringLiteral("rewritten.pdf"), before);
    const QByteArray rewritten = pagesPdfBytes(files, QStringLiteral("next.pdf"), after);
    QVERIFY(!path.isEmpty() && !rewritten.isEmpty());

    struct Steps
    {
        std::mutex mutex;
        std::condition_variable changed;
        std::thread::id opener;
        int openerPages = 0;
        int joined = 0;
        int left = 0;
        bool released = false;
        bool rereadWaits = false; // the reread waits at its first page for the helpers
        int helperPagesInReread = 0; // pages helpers read meanwhile
        bool failed = false; // a wait ran out or the rewrite failed
        bool wait(std::unique_lock<std::mutex> &lock, const std::function<bool()> &done)
        {
            if (!changed.wait_for(lock, std::chrono::seconds(10), done))
                failed = true;
            return !failed;
        }
    };
    auto steps = std::make_shared<Steps>();
    ContentSearch search;
    settleQuickly(search);
    ContentSearch::testing::observe(search, [steps, path, rewritten](auto phase, const QString &file) {
        using Phase = ContentSearch::testing::Phase;
        if (file != path)
            return;
        std::unique_lock lock(steps->mutex);
        switch (phase) {
        case Phase::Opening:
            if (steps->opener == std::thread::id())
                steps->opener = std::this_thread::get_id();
            break;
        case Phase::HelperOpened:
            ++steps->joined;
            steps->changed.notify_all();
            steps->wait(lock, [&] { return steps->released; });
            break;
        case Phase::HelperDone:
            ++steps->left;
            steps->changed.notify_all();
            break;
        case Phase::PageRead:
            if (std::this_thread::get_id() != steps->opener) {
                if (steps->rereadWaits)
                    ++steps->helperPagesInReread;
                break;
            }
            // The second page of the first read: a helper has opened the file meanwhile.
            if (++steps->openerPages == 2 && steps->wait(lock, [&] { return steps->joined > 0; })
                && !rewrite(path, rewritten)) {
                steps->failed = true;
            }
            // The first page of the reread: the helpers go on and leave the file.
            if (steps->openerPages == 3) {
                steps->released = true;
                steps->rereadWaits = true;
                steps->changed.notify_all();
                steps->wait(lock, [&] { return steps->left == steps->joined; });
                steps->rereadWaits = false;
            }
            break;
        default:
            break;
        }
    });
    QSignalSpy hits(&search, &ContentSearch::hit);
    QSignalSpy done(&search, &ContentSearch::finished);
    search.start({path}, QStringLiteral("juniper"));
    QTRY_COMPARE_WITH_TIMEOUT(done.size(), 1, 30000);
    {
        std::lock_guard lock(steps->mutex);
        QVERIFY(!steps->failed);
        QVERIFY(steps->openerPages >= 3); // the reread started
        QVERIFY(steps->joined > 0);
        QCOMPARE(steps->helperPagesInReread, 0);
    }
    QCOMPARE(hits.size(), 0);
    QVERIFY(!done[0][0].toBool());
    QCOMPARE(done[0][1].toInt(), 0);
}

QTEST_GUILESS_MAIN(TstContentSearch)
#include "tst_content_search.moc"
