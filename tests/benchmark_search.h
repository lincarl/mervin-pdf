#pragma once

#include <QJsonObject>
#include <QStringList>

class MainWindow;
namespace mervin {
class TabPage;
}

QJsonObject benchmarkFind(mervin::TabPage &tab, const QString &query);
QJsonObject benchmarkRecent(MainWindow &window, const QStringList &paths, const QString &query);
