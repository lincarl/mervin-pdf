#include "recent/PathKey.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDeadlineTimer>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QProcess>
#include <QSet>
#include <QSysInfo>
#include <QTemporaryDir>
#include <algorithm>
#include <cstdio>
#include <iterator>
#include <numeric>
#include <stdexcept>

struct Example {
    const char *name;
    int matches;
};

static constexpr auto defaultQuery = "an";
static constexpr Example examples[] = {
    {"long.pdf", 10000}, {"images.pdf", 12}, {"scan.pdf", 0},
    {"schematic.pdf", 20}, {"drawing.pdf", 0}, {"form_comment.pdf", 4}
};

static QStringList inputFiles(QStringList arguments)
{
    if (arguments.isEmpty()) {
        const QDir fixtures(MERVIN_FIXTURES_DIR);
        for (const auto &example : examples)
            arguments.append(fixtures.filePath(example.name));
    }

    QSet<QString> seen;
    QStringList paths;
    for (const auto &argument : arguments) {
        const QFileInfo input(argument);
        const QFileInfoList files = input.isDir()
            ? QDir(argument).entryInfoList({"*.pdf"}, QDir::Files, QDir::Name)
            : QFileInfoList{input};
        if (files.isEmpty())
            throw std::runtime_error(("No PDFs in " + argument).toStdString());
        for (const auto &file : files) {
            const auto path = file.canonicalFilePath();
            if (path.isEmpty() || !file.isFile() || !file.isReadable())
                throw std::runtime_error(("Cannot read " + file.filePath()).toStdString());
            const auto key = mervin::normalizePathKey(path);
            if (!seen.contains(key)) {
                paths.append(path);
                seen.insert(key);
            }
        }
    }
    return paths;
}

static QString fileHash(const QString &path)
{
    QFile file(path);
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!file.open(QIODevice::ReadOnly) || !hash.addData(&file))
        throw std::runtime_error(("Cannot hash " + path).toStdString());
    return QString::fromLatin1(hash.result().toHex());
}

static QJsonObject runWorker(const QString &scenario, const QStringList &paths, const QString &query)
{
    QTemporaryDir profile;
    if (!profile.isValid())
        throw std::runtime_error(profile.errorString().toStdString());
    const auto write = [&](const QString &name, const QByteArray &data) {
        QFile file(profile.filePath(name));
        if (!file.open(QIODevice::WriteOnly) || file.write(data) != data.size() || !file.flush())
            throw std::runtime_error(("Cannot write " + name + ": " + file.errorString()).toStdString());
    };
    write("config.toml", "auto_update = false\nclose_to_tray = true\nui_language = \"en\"\n");
    const QJsonObject request{{"scenario", scenario}, {"paths", QJsonArray::fromStringList(paths)},
                              {"query", query}};
    write("request.json", QJsonDocument(request).toJson());

    QStringList args{"--profile", profile.path(), "--language", "en"};
    if (scenario == "open" || scenario == "viewer" || scenario == "print" || scenario == "switch")
        args += paths;
    else if (scenario == "tray")
        args += paths.first();

    QProcess worker;
    worker.setProgram(MERVIN_BENCHMARK_DESKTOP);
    worker.setArguments(args);
    worker.setProcessChannelMode(QProcess::MergedChannels);
    auto env = QProcessEnvironment::systemEnvironment();
    env.insert("MERVIN_BENCHMARK_START_NS",
               QString::number(QDeadlineTimer::current(Qt::PreciseTimer).deadlineNSecs()));
    worker.setProcessEnvironment(env);
    worker.start();
    const auto failure = [&](const QString &reason) {
        return std::runtime_error(QString("%1 (%2): %3\n%4")
            .arg(scenario, QFileInfo(paths.first()).fileName(), reason,
                 QString::fromLocal8Bit(worker.readAll())).toStdString());
    };
    if (!worker.waitForFinished(300000)) {
        const QString error = worker.errorString();
        worker.kill();
        worker.waitForFinished();
        throw failure(error);
    }
    if (worker.exitStatus() != QProcess::NormalExit || worker.exitCode() != 0)
        throw failure(QString("Worker exited with code %1").arg(worker.exitCode()));
    QFile file(profile.filePath("result.json"));
    if (!file.open(QIODevice::ReadOnly))
        throw failure("Worker produced no result");
    const auto result = QJsonDocument::fromJson(file.readAll()).object();
    if (result.isEmpty())
        throw failure("Invalid worker result");
    return result;
}

struct Measurements {
    QJsonObject fixed;
    QMap<QString, QList<double>> samples;

    void sample(const QString &key, const QJsonValue &value)
    {
        const double number = value.toDouble(-1);
        if (number < 0)
            throw std::runtime_error(("Invalid sample for " + key).toStdString());
        samples[key].append(number);
    }

    void count(const QString &key, const QJsonValue &value, int minimum = 0)
    {
        if (value.toInt(-1) < minimum || (fixed.contains(key) && fixed.value(key) != value))
            throw std::runtime_error(("Invalid or inconsistent " + key).toStdString());
        fixed.insert(key, value);
    }

    QJsonObject report() const
    {
        auto result = fixed;
        for (const auto &[key, times] : samples.asKeyValueRange()) {
            QJsonArray ordered;
            for (double ms : times)
                ordered.append(ms);
            auto sorted = times;
            std::sort(sorted.begin(), sorted.end());
            const auto n = sorted.size();
            const double median = std::midpoint(sorted[(n - 1) / 2], sorted[n / 2]);
            result[key] = QJsonObject{{"samples", ordered}, {"median", median}};
        }
        return result;
    }
};

struct DocumentMeasurements {
    Measurements document, scroll;

    void addPrint(const QJsonObject &result)
    {
        for (const char *key : {"print_dialog_ms", "print_preview_ms", "print_total_ms", "print_redraw_ms"})
            document.sample(key, result.value(key));
        const double total = result.value("print_dialog_ms").toDouble()
                           + result.value("print_preview_ms").toDouble();
        if (!qFuzzyCompare(total, result.value("print_total_ms").toDouble()))
            throw std::runtime_error("Print dialog and preview times disagree with their total");
    }

    void addViewer(const QJsonObject &result, int run)
    {
        document.count("pages", result.value("pages"), 1);
        const auto available = [&](const QString &key) {
            const auto object = result.value(key).toObject();
            if (object.contains("unsupported")) {
                if (object.size() != 1 || object.value("unsupported").toString().trimmed().isEmpty()
                    || (run > 0 && document.fixed.value(key) != object))
                    throw std::runtime_error(("Invalid or inconsistent reason for " + key).toStdString());
                document.fixed.insert(key, object);
                return false;
            }
            if (document.fixed.contains(key))
                throw std::runtime_error(("Inconsistent availability of " + key).toStdString());
            return true;
        };
        for (const char *key : {"zoom_ms", "jump_ms"})
            if (available(key))
                document.sample(key, result.value(key));
        if (!available("scroll"))
            return;

        const auto data = result.value("scroll").toObject();
        const int frames = data.value("frames").toInt(-1);
        const int blank = data.value("blank_frames").toInt(-1);
        if (frames < 1 || blank < 0 || blank > frames || data.value("distance_px").toInt(-1) < 1
            || data.value("p95_frame_ms").toDouble() > data.value("max_frame_ms").toDouble())
            throw std::runtime_error("Invalid scrolling measurements");
        for (const char *key : {"p95_frame_ms", "max_frame_ms", "settle_ms", "frames",
                                "blank_frames", "distance_px"})
            scroll.sample(key, data.value(key));
    }

    QJsonObject report() const
    {
        auto file = document.report();
        if (!scroll.samples.isEmpty())
            file["scroll"] = scroll.report();
        return file;
    }
};

static QJsonObject benchmark(const QStringList &arguments, const QString &query, int runs)
{
    const auto paths = inputFiles(arguments);
    const bool checkExamples = arguments.isEmpty() && query == defaultQuery;
    if (checkExamples && paths.size() != std::ssize(examples))
        throw std::runtime_error("Expected one PDF per generated example");
    QList<DocumentMeasurements> documents(paths.size());
    Measurements recent, tray;
    const QJsonObject needTwo{{"unsupported", "Requires two PDFs"}};
    const QJsonObject noTray{{"unsupported", "No system tray"}};
    bool trayAvailable = false;
    for (int run = 0; run < runs; ++run) {
        for (qsizetype i = 0; i < paths.size(); ++i) {
            const auto result = runWorker("open", {paths[i]}, query);
            for (const char *key : {"cold_open_ms", "find_ms", "find_repeat_ms"})
                documents[i].document.sample(key, result.value(key));
            documents[i].document.count("matches", result.value("matches"));
            if (checkExamples && result.value("matches").toInt() != examples[i].matches)
                throw std::runtime_error(QString("Expected %1 Find matches in %2, got %3")
                    .arg(examples[i].matches).arg(examples[i].name).arg(result.value("matches").toInt())
                    .toStdString());
            documents[i].addViewer(runWorker("viewer", {paths[i]}, query), run);
            documents[i].addPrint(runWorker("print", {paths[i]}, query));
        }
        if (paths.size() >= 2) {
            const auto switches = runWorker("switch", paths, query);
            for (const char *key : {"switch_ms", "resume_ms"}) {
                const auto times = switches.value(key).toArray();
                if (times.size() != paths.size())
                    throw std::runtime_error("Expected one tab timing per document");
                for (qsizetype i = 0; i < paths.size(); ++i)
                    documents[i].document.sample(key, times.at(i));
            }

            const auto result = runWorker("tray", paths.first(2), query);
            if (run > 0 && trayAvailable != (result != noTray))
                throw std::runtime_error("System tray availability changed between runs");
            trayAvailable = result != noTray;
            if (trayAvailable)
                tray.sample("tray_open_ms", result.value("tray_open_ms"));
        }
        const auto result = runWorker("recent", paths, query);
        for (const char *key : {"recent_names_ms", "recent_contents_ms", "recent_all_ms",
                                "recent_contents_scan_ms", "recent_all_scan_ms"})
            recent.sample(key, result.value(key));
        for (const char *key : {"name_matches", "content_matches", "all_matches"})
            recent.count(key, result.value(key));
        if (checkExamples && (result.value("name_matches") != 1 || result.value("content_matches") != 4
                              || result.value("all_matches") != 5))
            throw std::runtime_error("Expected 1 name, 4 content and 5 combined matches in Recent");
    }

    QJsonArray files;
    for (qsizetype i = 0; i < paths.size(); ++i) {
        auto file = documents[i].report();
        file["file"] = QFileInfo(paths[i]).fileName();
        file["sha256"] = fileHash(paths[i]);
        if (paths.size() < 2) {
            file["switch_ms"] = needTwo;
            file["resume_ms"] = needTwo;
        }
        files.append(file);
    }
    auto report = tray.report();
    if (!trayAvailable)
        report["tray_open_ms"] = paths.size() < 2 ? needTwo : noTray;
    report["platform"] = QSysInfo::prettyProductName();
    report["architecture"] = QSysInfo::currentCpuArchitecture();
    report["qt"] = qVersion();
    report["build_type"] = MERVIN_BUILD_TYPE;
    report["runs"] = runs;
    report["query"] = query;
    report["documents"] = files;
    report["recent"] = recent.report();
    return report;
}

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addOption({"runs", "Repeat each scenario (default 3).", "count", "3"});
    parser.addOption({"query", "Search text for Find and Recent (default an).", "text", defaultQuery});
    parser.addPositionalArgument("path", "PDF files or directories. Defaults to generated PDFs.",
                                 "[path ...]");
    parser.process(app);
    try {
        const int runs = parser.value("runs").toInt();
        const auto query = parser.value("query").trimmed();
        if (runs < 1 || query.isEmpty())
            throw std::runtime_error("Use a positive integer for --runs and nonempty text for --query");
        const auto report = benchmark(parser.positionalArguments(), query, runs);
        const auto json = QJsonDocument(report).toJson();
        if (std::fwrite(json.constData(), 1, json.size(), stdout) != size_t(json.size())
            || std::fflush(stdout) != 0)
            throw std::runtime_error("Cannot write benchmark results");
        return 0;
    } catch (const std::exception &error) {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}
