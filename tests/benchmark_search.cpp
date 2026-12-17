#include "benchmark_search.h"

#include "render/ContentSearch.h"
#include "ui/FindCard.h"
#include "ui/MainWindow.h"
#include "ui/RecentFilesPanel.h"

#include <QElapsedTimer>
#include <QEventLoop>
#include <QFileInfo>
#include <QListWidget>
#include <QTimer>
#include <stdexcept>
#include <utility>

using namespace mervin;

QJsonObject benchmarkFind(TabPage &tab, const QString &query)
{
    if (!tab.isVisible() || !tab.isUsable() || query.isEmpty())
        throw std::runtime_error("Find needs a visible, loaded document and a query");

    const auto find = [&] {
        QEventLoop loop;
        QTimer::singleShot(60000, &loop, &QEventLoop::quit);
        QElapsedTimer timer;
        double ms = 0;
        int matches = -1;
        timer.start();
        tab.findCard()->open(query);
        // Opening resets the count synchronously. Only the queued result can mean zero matches.
        QObject::connect(tab.viewer(), &ViewerWidget::findStatusChanged, &loop,
                         [&](int, int total) {
            ms = timer.nsecsElapsed() / 1e6;
            matches = total;
            loop.quit();
        });
        loop.exec();
        if (matches < 0)
            throw std::runtime_error("Find timed out");
        if (tab.findCard()->query() != query)
            throw std::runtime_error("Find changed the search query");
        return std::pair{ms, matches};
    };

    const auto [first, matches] = find();
    tab.findCard()->dismiss();
    const auto [repeat, repeatedMatches] = find();
    tab.findCard()->dismiss();
    if (repeatedMatches != matches)
        throw std::runtime_error("Repeated Find returned a different match count");
    return {{"find_ms", first}, {"find_repeat_ms", repeat}, {"matches", matches}};
}

QJsonObject benchmarkRecent(MainWindow &window, const QStringList &paths, const QString &query)
{
    using Scope = RecentSearchField::Scope;
    auto *panel = window.findChild<RecentFilesPanel *>();
    auto *search = window.findChild<ContentSearch *>();
    const QString needle = query.trimmed();
    if (!panel || !panel->isVisible() || !search || needle.isEmpty())
        throw std::runtime_error("Recent search needs a visible Recent page and a query");
    auto *field = panel->findChild<RecentSearchField *>();
    auto *list = panel->findChild<QListWidget *>();
    if (!field || !list)
        throw std::runtime_error("Could not find the Recent search field or results list");

    QList<RecentEntry> entries;
    QStringList names, remaining;
    for (const QString &path : paths) {
        RecentEntry entry;
        entry.path = path;
        entries.append(entry);
        if (QFileInfo(path).fileName().contains(needle, Qt::CaseInsensitive))
            names.append(path);
        else
            remaining.append(path);
    }
    panel->setEntries(entries);
    const auto listed = [&] {
        QStringList results;
        for (int i = 0; i < list->count(); ++i) {
            const QString path = list->item(i)->data(Qt::UserRole).toString();
            if (!path.isEmpty())
                results.append(path);
        }
        return results;
    };

    field->setScope(Scope::Names);
    QElapsedTimer timer;
    timer.start();
    field->setText(query);
    const double namesMs = timer.nsecsElapsed() / 1e6;
    if (field->text() != query || listed() != names)
        throw std::runtime_error("Recent file name results do not match the input files");

    struct Scan {
        double totalMs;
        double scanMs;
        QStringList results;
    };
    const auto scan = [&](Scope scope, const QStringList &expectedPaths, QStringList results) {
        field->clear();
        field->setScope(scope);
        QEventLoop loop;
        QTimer::singleShot(60000, &loop, &QEventLoop::quit);
        qint64 requestedNs = -1, finishedNs = -1;
        QStringList requested;
        int scanned = 0, matched = -1;
        const auto initialCount = results.size();
        QObject::connect(panel, &RecentFilesPanel::contentSearchRequested, &loop,
                         [&](const QString &, const QStringList &files) {
            requestedNs = timer.nsecsElapsed();
            requested = files;
        });
        QObject::connect(search, &ContentSearch::hit, &loop,
                         [&](const QString &path) { results.append(path); });
        QObject::connect(search, &ContentSearch::progress, &loop,
                         [&](int count) { scanned = count; });
        QObject::connect(search, &ContentSearch::finished, &loop, [&](bool canceled, int count) {
            finishedNs = timer.nsecsElapsed();
            if (!canceled)
                matched = count;
            loop.quit();
        });
        timer.start();
        field->setText(query);
        loop.exec();
        if (finishedNs < 0)
            throw std::runtime_error("Recent content search timed out");
        if (requestedNs < 0 || requested != expectedPaths || scanned != expectedPaths.size()
            || matched != results.size() - initialCount || listed() != results)
            throw std::runtime_error("Recent content search returned incomplete or unexpected results");
        const double scanMs = requested.isEmpty() ? 0 : (finishedNs - requestedNs) / 1e6;
        return Scan{finishedNs / 1e6, scanMs, results};
    };
    const auto contents = scan(Scope::Contents, paths, {});
    const auto all = scan(Scope::All, remaining, names);
    QStringList combined = names + contents.results;
    combined.removeDuplicates();
    if (all.results != combined)
        throw std::runtime_error("Recent All results disagree with Names and Contents");

    return {{"recent_names_ms", namesMs},
            {"recent_contents_ms", contents.totalMs}, {"recent_contents_scan_ms", contents.scanMs},
            {"recent_all_ms", all.totalMs}, {"recent_all_scan_ms", all.scanMs},
            {"name_matches", int(names.size())}, {"content_matches", int(contents.results.size())},
            {"all_matches", int(all.results.size())}};
}
