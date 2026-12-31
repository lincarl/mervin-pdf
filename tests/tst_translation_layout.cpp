#include "TestWaits.h"
#include "TextFit.h"

#include "config/ConfigPaths.h"
#include "config/Settings.h"
#include "io/AppFiles.h"
#include "dialogs/CalibrationDialog.h"
#include "dialogs/ContentScroll.h"
#include "dialogs/ExportMeasureDialog.h"
#include "dialogs/ExtractDialog.h"
#include "dialogs/FirstRunDialog.h"
#include "dialogs/ManageLanguagesDialog.h"
#include "dialogs/MergeDialog.h"
#include "dialogs/OcrPopup.h"
#include "dialogs/PrintDialog.h"
#include "dialogs/PrintPasswordDialog.h"
#include "dialogs/RowList.h"
#include "ui/WindowPlacement.h"
#include "dialogs/SecurityDialog.h"
#include "dialogs/SettingsDialog.h"
#include "i18n/UiLanguage.h"
#include "io/JobContext.h"
#include "io/SaveCheck.h"
#include "ocr/TessdataManager.h"
#include "print/PrintPreviewWidget.h"
#include "print/PrinterPreparation.h"
#include "render/AnnotModel.h"
#include "render/Document.h"
#include "render/RenderEngine.h"
#include "recent/PathKey.h"
#include "security/QpdfService.h"
#include "security/QpdfWorker.h"
#include "ui/AnnotPanel.h"
#include "ui/AnnotPopup.h"
#include "ui/LanguageCombo.h"
#include "ui/MainWindow.h"
#include "ui/MeasurePanel.h"
#include "ui/TabPage.h"
#include "ui/TextLayout.h"
#include "ui/Theme.h"
#include "ui/ThemeCard.h"
#include "ui/ThemeTokens.h"
#include "ui/ViewerWidget.h"
#include "ui/WaitBar.h"
#include "update/Updater.h"

#include <QAbstractSpinBox>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QContextMenuEvent>
#include <QDateTime>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileDialog>
#include <QFontDatabase>
#include <QFontMetrics>
#include <QGroupBox>
#include <QHelpEvent>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QScopeGuard>
#include <QLayout>
#include <QLineEdit>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QMenu>
#include <QMetaEnum>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPrinter>
#include <QPointer>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScreen>
#include <QSizeGrip>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStatusBar>
#include <QStyleHints>
#include <QTabWidget>
#include <QPainter>
#include <QPdfWriter>
#include <QTemporaryDir>
#include <QTest>
#include <QTextDocument>
#include <QTimeZone>
#include <QTimer>
#include <QStyleOptionToolButton>
#include <QToolBar>
#include <QToolButton>
#include <QToolTip>
#include <QWheelEvent>
#include <QXmlStreamReader>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <functional>
#include <optional>
#include <utility>

namespace {

namespace i18n = mervin::i18n;

// CTest runs one process per language to keep each check within its timeout.
// Running the executable directly still exercises every shipped language.
QStringList layoutLanguages()
{
    const QString requested = qEnvironmentVariable("MERVIN_TEST_LANGUAGE");
    return requested.isEmpty() ? i18n::availableLanguages() : QStringList{requested};
}

// Runs the event loop until it is idle, so queued layout work has reached every
// widget. A single pass can stop halfway, as when a list gains its scroll bar and
// widens its header before the dialog's minimum follows.
void settle()
{
    QCoreApplication::processEvents(QEventLoop::AllEvents, 1000);
}

// Whether all of `child` shows in `window`: isVisible() is also true for a widget
// that a scroll area holds outside its viewport.
bool inView(const QWidget &window, const QWidget &child)
{
    if (!child.isVisibleTo(&window))
        return false;
    QRect rect = child.geometry();
    for (const QWidget *parent = child.parentWidget(); parent; parent = parent->parentWidget()) {
        const auto *scroll = qobject_cast<const QAbstractScrollArea *>(parent->parentWidget());
        if (((scroll && scroll->viewport() == parent) || parent == &window)
            && !parent->rect().contains(rect))
            return false;
        if (parent == &window)
            return true;
        rect.translate(parent->pos());
    }
    return false;
}

// Every new compiled catalog automatically enters the same layout matrix.
void addLanguageMatrix()
{
    QTest::addColumn<QString>("language");
    QTest::addColumn<double>("fontScale");
    QTest::addColumn<bool>("minimumSize");
    for (const QString &language : layoutLanguages()) {
        for (const double scale : {1.0, 1.5}) {
            for (const bool minimum : {false, true}) {
                const QByteArray name = QStringLiteral("%1-%2pt-%3")
                                            .arg(language).arg(10 * scale)
                                            .arg(minimum ? "minimum" : "default").toUtf8();
                QTest::newRow(name.constData()) << language << scale << minimum;
            }
        }
    }
}

// A real asynchronous QNetworkReply without sockets or credentials. The dialog
// still parses and displays its normal catalog and error responses.
class CatalogReply final : public QNetworkReply
{
public:
    CatalogReply(const QNetworkRequest &request, QByteArray payload, NetworkError error,
                 QObject *parent)
        : QNetworkReply(parent), payload_(std::move(payload))
    {
        setRequest(request);
        setUrl(request.url());
        setOperation(QNetworkAccessManager::GetOperation);
        open(QIODevice::ReadOnly | QIODevice::Unbuffered);
        if (error != NoError)
            setError(error, QStringLiteral("The language server could not be reached. Try again later."));
        QTimer::singleShot(0, this, [this] {
            setFinished(true);
            emit readyRead();
            emit finished();
        });
    }

    void abort() override {}
    qint64 bytesAvailable() const override
    {
        return payload_.size() - offset_ + QNetworkReply::bytesAvailable();
    }

protected:
    qint64 readData(char *data, qint64 maximum) override
    {
        const qint64 count = qMin(maximum, payload_.size() - offset_);
        if (!count)
            return -1;
        std::memcpy(data, payload_.constData() + offset_, size_t(count));
        offset_ += count;
        return count;
    }

private:
    QByteArray payload_;
    qint64 offset_ = 0;
};

class CatalogNetwork final : public QNetworkAccessManager
{
public:
    explicit CatalogNetwork(QByteArray payload,
                            QNetworkReply::NetworkError error = QNetworkReply::NoError)
        : payload_(std::move(payload)), error_(error)
    {}

    int requests = 0;
    int completed = 0;

protected:
    QNetworkReply *createRequest(Operation operation, const QNetworkRequest &request,
                                 QIODevice *outgoing) override
    {
        Q_UNUSED(operation);
        Q_UNUSED(outgoing);
        ++requests;
        auto *reply = new CatalogReply(request, payload_, error_, this);
        connect(reply, &QNetworkReply::finished, this, [this] { ++completed; });
        return reply;
    }

private:
    QByteArray payload_;
    QNetworkReply::NetworkError error_;
};

QByteArray catalogPayload()
{
    QJsonArray models;
    for (const char *code : {"eng", "swe", "chi_tra", "aze", "osd", "srp"}) {
        const QString file = QLatin1String(code) + QStringLiteral(".traineddata");
        models.append(QJsonObject{
            {QStringLiteral("name"), file},
            {QStringLiteral("size"), 48765432},
            {QStringLiteral("download_url"),
             QStringLiteral("https://raw.githubusercontent.com/tesseract-ocr/tessdata_best/main/")
                 + file}});
    }
    return QJsonDocument(models).toJson(QJsonDocument::Compact);
}

} // namespace

// Opens each application-owned dialog using the shipped theme and real widgets.
// OS-owned file/print/colour pickers are outside this portable Qt geometry test.
// Add a slot and its addLanguageMatrix() data function for each new dialog.
class TstTranslationLayout : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void init();
    void cleanup();
    void cleanupTestCase();

    void catalogGlyphs_data();
    void catalogGlyphs();

    void calibration_data() { addLanguageMatrix(); }
    void calibration();
    void exportMeasurements_data() { addLanguageMatrix(); }
    void exportMeasurements();
    void extract_data() { addLanguageMatrix(); }
    void extract();
    void deletePages_data() { addLanguageMatrix(); }
    void deletePages();
    void firstRun_data() { addLanguageMatrix(); }
    void firstRun();
    void languagePicker_data() { addLanguageMatrix(); }
    void languagePicker();
    void loadPlaceholder_data() { addLanguageMatrix(); }
    void loadPlaceholder();
    void removedFileNotice_data() { addLanguageMatrix(); }
    void removedFileNotice();
    void recentTabRow_data() { addLanguageMatrix(); }
    void recentTabRow();
    void manageLanguages_data() { addLanguageMatrix(); }
    void manageLanguages();
    void merge_data() { addLanguageMatrix(); }
    void merge();
    void ocr_data() { addLanguageMatrix(); }
    void ocr();
    void renderFailure_data() { addLanguageMatrix(); }
    void renderFailure();
    void print_data() { addLanguageMatrix(); }
    void print();
    void printPaperChoice_data() { addLanguageMatrix(); }
    void printPaperChoice();
    void printPassword_data() { addLanguageMatrix(); }
    void printPassword();
    void security_data() { addLanguageMatrix(); }
    void security();
    // Selects language, font and minimum-width rows for saved-file recovery warnings.
    void saveRecoveryWarning_data() { addLanguageMatrix(); }
    void saveRecoveryWarning();
    void settings_data() { addLanguageMatrix(); }
    void settings();
    void storeUpdates_data() { addLanguageMatrix(); }
    void storeUpdates();
    void splitMessages_data() { addLanguageMatrix(); }
    void splitMessages();
    void toolPanels_data() { addLanguageMatrix(); }
    void toolPanels();
    void measurePopups_data() { addLanguageMatrix(); }
    void measurePopups();
    void updateCheckWarning_data() { addLanguageMatrix(); }
    void updateCheckWarning();
    void updateCloseWarning_data() { addLanguageMatrix(); }
    void updateCloseWarning();
    void updateRestartPrompt_data() { addLanguageMatrix(); }
    void updateRestartPrompt();
    void waitBar_data() { addLanguageMatrix(); }
    void waitBar();

private:
    // Shows `widget`, at its minimum size in the minimum-size rows, and checks the text
    // in `part` of it, or in all of it.
    void inspect(QWidget &widget, const QString &state, QWidget *part = nullptr);
    void inspectPopup(QWidget &widget, const QString &state);
    void inspectMessage(QWidget &parent, const QString &state, const std::function<void()> &action);
    QString modelPath(const char *code) const;
    QTemporaryDir profile_;
    QString originalProfile_;
    QFont originalFont_;
    QString originalStyleSheet_;
    QPalette originalPalette_;
    Qt::ColorScheme originalScheme_ = Qt::ColorScheme::Unknown;
    QLocale originalLocale_;
    QString originalLanguage_;
    QString fontFamily_;
    QString plain_;
    QString long_; // 10,000 pages
    QString encrypted_;
    bool minimumSize_ = false;
};

void TstTranslationLayout::initTestCase()
{
    QVERIFY(profile_.isValid());
    // Explicit desktop acceptance runs need a window manager and a visible taskbar.
    // Ordinary offscreen catalog checks cannot establish this environment.
    const QString desktop = qEnvironmentVariable("MERVIN_LAYOUT_DESKTOP");
    if (!desktop.isEmpty()) {
        QVERIFY(desktop == QStringLiteral("baseline") || desktop == QStringLiteral("compact"));
        QVERIFY(QGuiApplication::platformName() != QStringLiteral("offscreen"));
        QScreen *screen = QGuiApplication::primaryScreen();
        QVERIFY(screen);
        const QRect available = screen->availableGeometry();
        QVERIFY(screen->geometry().contains(available));
        QVERIFY2(available.height() < screen->geometry().height(), "A visible taskbar must reserve work area");
        if (desktop == QStringLiteral("baseline")) {
            QCOMPARE(screen->devicePixelRatio(), 1.25);
            QCOMPARE(screen->size(), QSize(1536, 864));
        } else {
            QVERIFY(available.width() < 1536 || available.height() < 800);
        }
        qInfo() << "Desktop geometry" << screen->geometry() << "work area" << available
                << "scale" << screen->devicePixelRatio();
    }
    originalProfile_ = mervin::ConfigPaths::overrideDir();
    originalFont_ = QApplication::font();
    originalStyleSheet_ = qApp->styleSheet();
    originalPalette_ = qApp->palette();
    originalScheme_ = QGuiApplication::styleHints()->colorScheme();
    originalLanguage_ = i18n::current();
    mervin::ConfigPaths::setOverrideDir(profile_.path());

    for (const QString &language : layoutLanguages())
        QVERIFY2(i18n::availableLanguages().contains(language), qPrintable(language));

    // Load the same pinned fonts on Linux and Windows. Checking only Latin
    // and Chinese allowed missing glyphs in the other languages to go unseen.
    const QString fontPath = qEnvironmentVariable("MERVIN_TEST_FONT");
    const QStringList filenames{
        QStringLiteral("NotoSans-Regular.ttf"),
        QStringLiteral("NotoSansArabic-Regular.ttf"),
        QStringLiteral("NotoSansArmenian-Regular.ttf"),
        QStringLiteral("NotoSansGeorgian-Regular.ttf"),
        QStringLiteral("NotoSansDevanagari-Regular.ttf"),
        QStringLiteral("NotoSansThai-Regular.ttf"),
        QStringLiteral("NotoSansCJKsc-Regular.otf"),
        QStringLiteral("NotoSansCJKtc-Regular.otf"),
        QStringLiteral("NotoSansCJKjp-Regular.otf"),
        QStringLiteral("NotoSansCJKkr-Regular.otf")};
    if (!fontPath.isEmpty()) {
        const QDir directory = QFileInfo(fontPath).absoluteDir();
        for (const QString &name : filenames) {
            const QString path = directory.filePath(name);
            QVERIFY2(QFontDatabase::addApplicationFont(path) >= 0,
                     qPrintable(QStringLiteral("Could not load %1. Run scripts/fetch-test-font.py.")
                                    .arg(path)));
        }
    }
    const QStringList families{
        QStringLiteral("Noto Sans"), QStringLiteral("Noto Sans Arabic"),
        QStringLiteral("Noto Sans Armenian"), QStringLiteral("Noto Sans Georgian"),
        QStringLiteral("Noto Sans Devanagari"), QStringLiteral("Noto Sans Thai"),
        QStringLiteral("Noto Sans CJK SC"), QStringLiteral("Noto Sans CJK TC"),
        QStringLiteral("Noto Sans CJK JP"), QStringLiteral("Noto Sans CJK KR")};
    for (const QString &family : families)
        QVERIFY2(QFontDatabase::families().contains(family), qPrintable(family));
    fontFamily_ = QStringLiteral("Noto Sans");
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Arabic,
                                                    QStringLiteral("Noto Sans Arabic"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Armenian,
                                                    QStringLiteral("Noto Sans Armenian"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Georgian,
                                                    QStringLiteral("Noto Sans Georgian"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Devanagari,
                                                    QStringLiteral("Noto Sans Devanagari"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Thai,
                                                    QStringLiteral("Noto Sans Thai"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Han,
                                                    QStringLiteral("Noto Sans CJK SC"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Hangul,
                                                    QStringLiteral("Noto Sans CJK KR"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Hiragana,
                                                    QStringLiteral("Noto Sans CJK JP"));
    QFontDatabase::addApplicationFallbackFontFamily(QChar::Script_Katakana,
                                                    QStringLiteral("Noto Sans CJK JP"));

    const QString fixtures = QStringLiteral(MERVIN_FIXTURES_DIR);
    plain_ = profile_.filePath(QStringLiteral("structural-engineering-report-revised-for-construction.pdf"));
    QVERIFY(QFile::copy(QDir(fixtures).filePath(QStringLiteral("images.pdf")), plain_));
    long_ = QDir(fixtures).filePath(QStringLiteral("long.pdf"));
    encrypted_ = profile_.filePath(QStringLiteral("protected-engineering-report.pdf"));
    mervin::QpdfService::Permissions permissions;
    permissions.canPrint = permissions.canCopy = permissions.canModify = permissions.canAnnotate = false;
    mervin::QpdfService service;
    QString error;
    const auto result = service.encrypt(plain_, encrypted_, {}, QStringLiteral("secret"),
                                        QStringLiteral("owner-secret"),
                                        mervin::QpdfService::Algorithm::AES256, permissions, &error);
    QVERIFY2(result == mervin::QpdfService::Status::Ok, qPrintable(error));
    QVERIFY(QDir().mkpath(profile_.filePath(QStringLiteral("tessdata"))));
}

QString TstTranslationLayout::modelPath(const char *code) const
{
    return profile_.filePath(QStringLiteral("tessdata/%1.traineddata").arg(QLatin1String(code)));
}

void TstTranslationLayout::init()
{
    QFETCH(QString, language);
    QFETCH(double, fontScale);
    QFETCH(bool, minimumSize);
    minimumSize_ = minimumSize;
    // The UI language does not change regional formats in Mervin.
    QLocale::setDefault(QLocale::c());
    QFont font(fontFamily_);
    font.setPointSizeF(10 * fontScale);
    QApplication::setFont(font);
    i18n::apply(language);
    QGuiApplication::styleHints()->setColorScheme(Qt::ColorScheme::Dark);
    qApp->setPalette(mervin::theme::darkPalette(QColor()));
    mervin::Theme::applyApp();
    // Only presence and size are read. These are never sent to the OCR engine.
    for (const char *code : {"eng", "swe", "chi_tra"}) {
        QFile file(modelPath(code));
        QVERIFY(file.open(QIODevice::WriteOnly));
        QCOMPARE(file.write(QByteArray(1024, 'x')), qint64(1024));
    }
}

void TstTranslationLayout::cleanup()
{
    // Finish deferred widget/reply deletion before switching language and font.
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
}

void TstTranslationLayout::cleanupTestCase()
{
    QVERIFY(mervin::appfiles::flush(10000));
    i18n::apply(originalLanguage_);
    QLocale::setDefault(originalLocale_);
    QApplication::setFont(originalFont_);
    QGuiApplication::styleHints()->setColorScheme(originalScheme_);
    qApp->setPalette(originalPalette_);
    qApp->setStyleSheet(originalStyleSheet_);
    mervin::ConfigPaths::setOverrideDir(originalProfile_);
}

void TstTranslationLayout::catalogGlyphs_data()
{
    QTest::addColumn<QString>("language");
    QTest::addColumn<double>("fontScale");
    QTest::addColumn<bool>("minimumSize");
    for (const QString &language : layoutLanguages())
        QTest::newRow(qPrintable(language)) << language << 1.0 << false;
}

// Missing glyphs can occupy less space than the intended characters and make a
// fitting test pass with unreadable boxes. Check every catalog, including all
// plural forms and the English source, against the font and its Qt fallbacks.
void TstTranslationLayout::catalogGlyphs()
{
    QFETCH(QString, language);
    const QDir directory(QStringLiteral(MERVIN_TRANSLATIONS_DIR));
    QStringList paths{directory.filePath(QStringLiteral("mervin_%1.ts").arg(language))};
    const QString supplement = directory.filePath(QStringLiteral("qt/qtbase_%1.ts").arg(language));
    if (QFileInfo::exists(supplement))
        paths.append(supplement);
    for (const QString &path : paths) {
        QFile file(path);
        QVERIFY2(file.open(QIODevice::ReadOnly), qPrintable(path));
        QXmlStreamReader xml(&file);
        const QFontMetrics metrics(QApplication::font());
        QString context;
        QString source;
        QStringList missing;
        int messages = 0;
        while (!xml.atEnd()) {
            xml.readNext();
            if (!xml.isStartElement())
                continue;
            if (xml.name() == QLatin1String("name")) {
                context = xml.readElementText();
            } else if (xml.name() == QLatin1String("source")
                       || xml.name() == QLatin1String("translation")) {
                const bool isSource = xml.name() == QLatin1String("source");
                // IncludeChildElements includes every <numerusform>, so each
                // plural form contributes its code points to this check.
                QString text = xml.readElementText(QXmlStreamReader::IncludeChildElements);
                if (isSource) {
                    source = text;
                    ++messages;
                }
                if (Qt::mightBeRichText(text)) {
                    QTextDocument document;
                    document.setHtml(text);
                    text = document.toPlainText();
                }
                for (const char32_t codePoint : text.toUcs4()) {
                    const auto category = QChar::category(codePoint);
                    if (QChar::isSpace(codePoint) || category == QChar::Other_Control
                        || category == QChar::Other_Format || metrics.inFontUcs4(codePoint))
                        continue;
                    missing.append(QStringLiteral("%1, source '%2', %3 has no glyph for U+%4")
                                       .arg(context, source,
                                            isSource ? QStringLiteral("English") : language,
                                            QString::number(codePoint, 16).toUpper().rightJustified(4, '0')));
                }
            }
        }
        QVERIFY2(!xml.hasError(), qPrintable(xml.errorString()));
        QVERIFY(messages > 0);
        missing.removeDuplicates();
        QVERIFY2(missing.isEmpty(), qPrintable(path + QLatin1Char('\n') + missing.join(QLatin1Char('\n'))));
    }
}

void TstTranslationLayout::languagePicker()
{
    mervin::LanguageCombo combo;
    combo.setLanguage(i18n::current());
    inspect(combo, QStringLiteral("Closed language picker"));
    combo.showPopup();
    QTest::qWait(1);
    QListView *list = combo.listView();
    for (int row = 0; row < list->model()->rowCount(); ++row) {
        const QModelIndex index = list->model()->index(row, 0);
        list->scrollTo(index);
        QCoreApplication::processEvents();
        const QString text = index.data().toString();
        const QSize needed = QFontMetrics(list->font()).size(Qt::TextSingleLine, text);
        const QRect available = list->visualRect(index);
        QVERIFY2(available.height() >= needed.height(), qPrintable(text));
        QVERIFY2(available.width() >= needed.width(), qPrintable(text));
    }
    combo.hidePopup();
}

// The document tabs and Recent toolbar button must fit in both Recent states. The
// main menu button ends the toolbar, also once a 10,000-page count has widened it.
void TstTranslationLayout::recentTabRow()
{
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    auto *row = window.findChild<QWidget *>(QStringLiteral("tabRowWidget"));
    auto *toolbar = window.findChild<QToolBar *>(QStringLiteral("mainToolBar"));
    QVERIFY(row);
    QVERIFY(toolbar);
    auto *recent = toolbar->findChild<QToolButton *>(QStringLiteral("recentButton"));
    auto *open = toolbar->findChild<QToolButton *>(QStringLiteral("openButton"));
    QVERIFY(recent);
    QVERIFY(open);
    QVERIFY(!row->findChild<QToolButton *>(QStringLiteral("recentButton")));
    QVERIFY(recent->isChecked());
    auto *menu = toolbar->findChild<QToolButton *>(QStringLiteral("menuButton"));
    QVERIFY(menu);
    QCOMPARE(toolbar->widgetForAction(toolbar->actions().constLast()), menu);
    auto *scroll = toolbar->findChild<QScrollArea *>(QStringLiteral("commandScroll"));
    QVERIFY(scroll);
    // Every command can scroll into view. The main menu remains pinned.
    const auto checkToolbar = [&](const QString &state) {
        for (QAbstractButton *button : toolbar->findChildren<QAbstractButton *>()) {
            if (!button->isVisibleTo(&window))
                continue;
            if (scroll->widget()->isAncestorOf(button)) {
                scroll->ensureWidgetVisible(button);
                settle();
                QVERIFY2(scroll->viewport()->rect().contains(
                    QRect(button->mapTo(scroll->viewport(), QPoint()), button->size())),
                    qPrintable(state));
            } else {
                QVERIFY2(toolbar->rect().contains(
                    QRect(button->mapTo(toolbar, QPoint()), button->size())), qPrintable(state));
            }
        }
        QVERIFY2(menu->isVisibleTo(&window), qPrintable(state));
        const QRect bounds(menu->mapTo(toolbar, QPoint()), menu->size());
        const int gap = toolbar->isRightToLeft() ? bounds.left() : toolbar->width() - 1 - bounds.right();
        QVERIFY2(gap >= 0 && gap < menu->width(), qPrintable(state));
    };
    inspect(window, QStringLiteral("Recent tab row"), row);
    QCOMPARE(recent->iconSize(), open->iconSize());
    QCOMPARE(recent->toolButtonStyle(), open->toolButtonStyle());
    QCOMPARE(recent->height(), open->height());
    const int recentIndex = scroll->widget()->layout()->indexOf(recent);
    QVERIFY(recentIndex >= 0);
    QCOMPARE(scroll->widget()->layout()->indexOf(open), recentIndex + 1);
    QVERIFY(!recent->icon().isNull());
    QVERIFY(!recent->toolTip().isEmpty());
    if (recent->toolButtonStyle() == Qt::ToolButtonIconOnly) {
        for (const auto *name : {"openButton", "saveButton", "documentButton"}) {
            auto *split = toolbar->findChild<QToolButton *>(QLatin1String(name));
            QVERIFY(split);
            QStyleOptionToolButton option;
            option.initFrom(split);
            option.features = QStyleOptionToolButton::MenuButtonPopup | QStyleOptionToolButton::HasMenu;
            const QRect menu = split->style()->subControlRect(
                QStyle::CC_ToolButton, &option, QStyle::SC_ToolButtonMenu, split);
            // The icon keeps its ordinary button space, separate from the menu hit area.
            QVERIFY2(split->width() >= recent->width() + menu.width(), name);
        }
    }
    inspect(window, QStringLiteral("Recent toolbar"), toolbar);
    checkToolbar(QStringLiteral("Recent toolbar"));
    QVERIFY(mervin::testing::openAndWait(window, plain_));
    inspect(window, QStringLiteral("Document tab row"), row);
    inspect(window, QStringLiteral("Document toolbar"), toolbar);
    QVERIFY(!recent->isChecked());
    checkToolbar(QStringLiteral("Document toolbar"));
    // A longer page count must remain reachable without growing the window.
    QVERIFY(mervin::testing::openAndWait(window, long_));
    settle();
    checkToolbar(QStringLiteral("Long document toolbar"));

    // Reopening after the theme changes also exercises the menu's size refresh.
    for (const bool dark : {true, false}) {
        QGuiApplication::styleHints()->setColorScheme(dark ? Qt::ColorScheme::Dark
                                                         : Qt::ColorScheme::Light);
        qApp->setPalette(dark ? mervin::theme::darkPalette(QColor())
                             : mervin::theme::lightPalette(QColor()));
        mervin::Theme::applyApp();
        settle();
        // The menu follows the button's far edge and stays within the available
        // desktop. Keep the window in its ordinary position for the desktop capture.
        const QRect screen = menu->screen()->availableGeometry();
        bool inspected = false;
        QTimer inspectMenu;
        inspectMenu.setSingleShot(true);
        connect(&inspectMenu, &QTimer::timeout, this, [&] {
            QPointer<QMenu> popup = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            const auto close = qScopeGuard([popup] { if (popup) popup->close(); });
            QVERIFY(popup && popup == menu->menu());
            settle();
            // A tall menu can wrap into columns. Every column must keep its labels
            // visible and its actions reachable on the baseline desktop.
            inspectPopup(*popup, dark ? QStringLiteral("Main menu dark")
                                      : QStringLiteral("Main menu light"));
            // Check the painted state mark, not only the action's bounding box.
            // It must appear opposite the icon, including in right-to-left menus.
            QCOMPARE(popup->isRightToLeft(), qApp->isRightToLeft());
            const QImage pixels = popup->grab().toImage();
            const QColor accent = mervin::Theme::accentColor(
                mervin::Settings::load().accentColor, QApplication::palette());
            const auto accentPixels = [&](const QRect &area) {
                const qreal ratio = pixels.devicePixelRatio();
                const QRect sample = QRectF(area.x() * ratio, area.y() * ratio,
                                             area.width() * ratio, area.height() * ratio)
                                         .toAlignedRect().intersected(pixels.rect());
                int count = 0;
                for (int y = sample.top(); y <= sample.bottom(); ++y) {
                    for (int x = sample.left(); x <= sample.right(); ++x) {
                        const QColor color = pixels.pixelColor(x, y);
                        if (std::abs(color.red() - accent.red()) <= 20
                            && std::abs(color.green() - accent.green()) <= 20
                            && std::abs(color.blue() - accent.blue()) <= 20)
                            ++count;
                    }
                }
                return count;
            };
            int checked = 0;
            for (QAction *action : popup->actions()) {
                if (!action->isChecked() || !action->property("rightCheck").toBool())
                    continue;
                const QRect row = popup->actionGeometry(action);
                const QRect left(row.left(), row.top(), 40, row.height());
                const QRect right(row.right() - 39, row.top(), 40, row.height());
                QVERIFY2(accentPixels(popup->isRightToLeft() ? left : right) > 3,
                         qPrintable(action->text()));
                ++checked;
            }
            QVERIFY(checked > 0);
            const QRect button(menu->mapToGlobal(QPoint()), menu->size());
            const QRect shown = popup->geometry();
            const int lined = window.isRightToLeft() ? button.left() : button.right() + 1 - shown.width();
            // A menu too wide for the room beside the button stays on the screen instead.
            if (lined >= screen.left() && lined + shown.width() <= screen.right() + 1)
                QCOMPARE(shown.left(), lined);
            else
                QVERIFY(shown.left() >= screen.left() && shown.right() <= screen.right());
            inspected = true;
        });
        inspectMenu.start(0);
        menu->showMenu();
        QVERIFY(inspected);
    }
}

// The notice a tab shows in place of its pages when the drive stops answering while
// the document loads, with a long file name in a long folder. The main window sets the
// tab's size, down to the narrowest the window gets. Its own minimum height leaves
// almost no room for pages, so it keeps the height it opens with. Only the tab is
// checked, as the rest of the window is not part of this scenario.
void TstTranslationLayout::loadPlaceholder()
{
    const QString folder = profile_.filePath(QStringLiteral(
        "structural-engineering-department/project-archive-2026/revised-drawings-for-construction"));
    const QString path = QDir(folder).filePath(QFileInfo(plain_).fileName());
    // A name with nowhere to wrap, which the notice shortens in the middle.
    const QString unbroken = QDir(folder).filePath(QStringLiteral("Revision").repeated(30)
                                                   + QStringLiteral(".pdf"));
    // The loads wait at their first step, as on a drive that stopped answering.
    mervin::job::testing::holdWhen([folder](mervin::job::Step step, const QString &file) {
        return step == mervin::job::Step::Reading && QFileInfo(file).path() == folder;
    });
    mervin::TabPage::setSlowDelayForTesting(0);
    const auto restore = qScopeGuard([] {
        mervin::job::testing::release();
        mervin::TabPage::setSlowDelayForTesting(mervin::TabPage::kSlowMs);
    });
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
    settle();
    window.setMinimumHeight(window.height());
    QVERIFY(window.openFile(path, false, -1, true, {}, true));
    auto *tab = window.findChild<mervin::TabPage *>();
    QVERIFY(tab);
    auto *stop = tab->findChild<QPushButton *>(QStringLiteral("stopDocumentLoad"));
    QVERIFY(stop);
    QTRY_VERIFY(stop->isVisible());
    auto *close = tab->findChild<QPushButton *>(QStringLiteral("closeDocumentTab"));
    QVERIFY(close && close->isHidden());
    inspect(window, QStringLiteral("Slow document load"), tab);

    QVERIFY(window.openFile(unbroken, false, -1, true, {}, true));
    auto *first = tab;
    tab = qobject_cast<mervin::TabPage *>(window.findChild<QTabWidget *>()->currentWidget());
    QVERIFY(tab);
    // The new tab, so the first tab's button cannot pass the checks below.
    QVERIFY(tab != first);
    QCOMPARE(tab->tabTitle(), QFileInfo(unbroken).fileName());
    stop = tab->findChild<QPushButton *>(QStringLiteral("stopDocumentLoad"));
    QVERIFY(stop);
    QTRY_VERIFY(stop->isVisible());
    inspect(window, QStringLiteral("Slow document load with an unbroken file name"), tab);

    // Keep the real failed-load label and Retry/Close layout while checking reader reasons.
    tab->stopWaiting();
    close = tab->findChild<QPushButton *>(QStringLiteral("closeDocumentTab"));
    QVERIFY(close && close->isVisible());
    QVERIFY(tab->findChild<QPushButton *>(QStringLiteral("retryDocumentLoad"))->isVisible());
    auto *status = tab->findChild<QLabel *>(QStringLiteral("documentLoadStatus"));
    QVERIFY(status && status->isVisible());
    const struct {
        const char *state;
        QString text;
    } failures[] = {
        {"Missing document", mervin::RenderEngine::tr("The file was not found.")},
        {"Damaged document", mervin::RenderEngine::tr("The file is damaged.")},
        {"Rejected password", mervin::RenderEngine::tr("The password was not accepted.")},
        {"Password required", mervin::RenderEngine::tr("This document is password-protected.")},
    };
    for (const auto &failure : failures) {
        status->setText(failure.text);
        inspect(window, QString::fromLatin1(failure.state), tab);
    }
    const QString output = profile_.filePath(
        QStringLiteral("structural-plan-reserved-for-an-active-page-tool.pdf"));
    mervin::job::State writing;
    const mervin::job::Scope scope(writing);
    QVERIFY(mervin::job::reserveDestinations({mervin::normalizePathKey(output)}));
    QVERIFY(window.openFile(output));
    auto *reserved = qobject_cast<mervin::TabPage *>(window.findChild<QTabWidget *>()->currentWidget());
    QVERIFY(reserved);
    QTRY_VERIFY(!reserved->isLoading());
    QCOMPARE(reserved->findChild<QLabel *>(QStringLiteral("documentLoadStatus"))->text(),
             mervin::TabPage::pathBeingWrittenError());
    inspect(window, QStringLiteral("Opening an output that is being written"), reserved);
}

// Checks the automatic-close status notice, including wrapping at compact widths.
void TstTranslationLayout::removedFileNotice()
{
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
    settle();
    const QString missing = profile_.filePath(QStringLiteral("deleted-attachment.pdf"));
    QVERIFY(window.openFile(missing, false, -1, false, {}, /*lazy=*/true));
    // Remove the lazy shell before its queued foreground resume starts.
    QVERIFY(window.closeRemovedTabs(missing));
    QCOMPARE(window.tabCount(), 0);
    auto *bar = window.statusBar();
    auto *notice = bar->findChild<QLabel *>(QStringLiteral("statusNotice"));
    QVERIFY(notice);
    QCOMPARE(notice->text(), MainWindow::tr("Tab closed. The file was deleted."));
    inspect(window, QStringLiteral("Automatic close of a deleted file"), bar);
    QVERIFY(bar->isVisibleTo(&window));
    QVERIFY(notice->isVisibleTo(bar));
    QVERIFY(bar->rect().contains(QRect(notice->mapTo(bar, QPoint()), notice->size())));

}

/// Checks the warning a manual update check shows when the server's answer is not a release.
void TstTranslationLayout::updateCheckWarning()
{
    QMessageBox warning(QMessageBox::Warning, mervin::Updater::tr("Update"),
        mervin::Updater::tr("Couldn't check for updates right now.\n\n%1")
            .arg(mervin::Updater::tr("The update server's answer couldn't be read.")),
        QMessageBox::Ok);
    inspect(warning, QStringLiteral("Update check answer not readable"));
}

/// Checks the warning a manual update shows when Mervin is too busy to close for it.
void TstTranslationLayout::updateCloseWarning()
{
    QMessageBox warning(QMessageBox::Warning, mervin::Updater::tr("Update"),
                        mervin::Updater::closeRefusedText(), QMessageBox::Ok);
    inspect(warning, QStringLiteral("Mervin too busy to close for an update"));
}

// Covers the real update prompt, including long version numbers and both actions.
void TstTranslationLayout::updateRestartPrompt()
{
    QMessageBox box;
    auto *now = mervin::Updater::configureRestartPrompt(box, QStringLiteral("123.456.789"));
    QVERIFY(now);
    inspect(box, QStringLiteral("Downloaded update restart choice"));
    QVERIFY(box.defaultButton());
    QCOMPARE(box.defaultButton()->text(), mervin::Updater::tr("Later"));
    QCOMPARE(box.escapeButton(), box.defaultButton());
    QCOMPARE(now->text(), mervin::Updater::tr("Now"));
}

// The bar over a tab whose operation waits for a drive that stopped answering, saving
// to a long folder and reading a file name that cannot wrap from it. The main window
// sets the tab's size, down to the narrowest the window gets, as for the slow load.
void TstTranslationLayout::waitBar()
{
    const QString folder = profile_.filePath(QStringLiteral(
        "structural-engineering-department/project-archive-2026/revised-drawings-for-construction"));
    const QString unbroken = QDir(folder).filePath(QStringLiteral("Revision").repeated(30)
                                                   + QStringLiteral(".pdf"));
    // The operations wait at their only step, as on a drive that stopped answering.
    mervin::job::testing::holdWhen([folder](mervin::job::Step step, const QString &path) {
        return (step == mervin::job::Step::Writing && path == folder)
            || (step == mervin::job::Step::Reading && QFileInfo(path).path() == folder);
    });
    mervin::TabPage::setSlowDelayForTesting(0);
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    // Release a held document before window/engine teardown, including a failed check.
    const auto restore = qScopeGuard([] {
        mervin::job::testing::release();
        mervin::TabPage::setSlowDelayForTesting(mervin::TabPage::kSlowMs);
    });
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
    settle();
    window.setMinimumHeight(window.height());
    QVERIFY(mervin::testing::openAndWait(window, plain_));
    auto *tab = window.findChild<mervin::TabPage *>();
    QVERIFY(tab);
    auto *stop = tab->findChild<QPushButton *>(QStringLiteral("waitBarStop"));
    QVERIFY(stop);

    mervin::TabPage::Operation saving;
    saving.destination = folder;
    saving.work = [folder] { mervin::job::writing(folder); };
    tab->startOperation(saving);
    QTRY_VERIFY(stop->isVisible());
    inspect(window, QStringLiteral("Wait bar saving to a long folder"), tab);
    // The scroll bar's column stays free, on the left from right to left.
    const QRect bar = QStyle::visualRect(tab->layoutDirection(), tab->rect(),
                                         stop->parentWidget()->geometry());
    QCOMPARE(bar.left(), 0);
    QCOMPARE(bar.right(), tab->width() - tab->viewer()->verticalScrollBar()->width() - 1);

    tab->stopWaiting();
    mervin::TabPage::Operation reading;
    reading.destination = profile_.path();
    reading.work = [unbroken] { mervin::job::reading(unbroken); };
    tab->startOperation(reading);
    QTRY_VERIFY(stop->isVisible());
    QTRY_VERIFY(stop->parentWidget()->findChild<QLabel *>()->text().contains(QStringLiteral("Revision")));
    inspect(window, QStringLiteral("Wait bar reading an unbroken file name"), tab);
    tab->stopWaiting();
    mervin::job::testing::release();
    QTRY_COMPARE(mervin::job::testing::held(), 0);

    const QString printer = QStringLiteral("OfficeLaserArchitecturalDrawingsDepartmentPrinter")
                                .repeated(8);
    mervin::job::testing::holdWhen([printer](mervin::job::Step step, const QString &path) {
        return step == mervin::job::Step::Printing && path == printer;
    });
    mervin::TabPage::Operation printing;
    printing.work = [printer] { mervin::job::printing(printer); };
    tab->startOperation(std::move(printing));
    QTRY_VERIFY(stop->isVisible());
    QTRY_VERIFY(stop->parentWidget()->findChild<QLabel *>()->text().contains(QStringLiteral("Office")));
    inspect(window, QStringLiteral("Wait bar for a long printer name"), tab);
    tab->stopWaiting();
    mervin::job::testing::release();
    QTRY_COMPARE(mervin::job::testing::held(), 0);

    // Stop hides its button while an actual document Hold waits for the drive.
    // The longer notice gets the full bar width at every language/font/window size.
    mervin::job::testing::holdWhen([folder](mervin::job::Step step, const QString &path) {
        return step == mervin::job::Step::Writing && path == folder;
    });
    const auto lifetime = tab->viewer()->document()->lifetime();
    mervin::TabPage::Operation trapped;
    trapped.destination = folder;
    trapped.work = [lifetime, folder] {
        if (!mervin::job::beginHolding())
            return;
        const auto release = qScopeGuard([] { mervin::job::endHolding(); });
        const mervin::Document::Hold hold(lifetime, mervin::job::stopped);
        if (hold.document())
            mervin::job::writing(folder);
    };
    tab->startOperation(std::move(trapped));
    QTRY_VERIFY(stop->isVisible());
    QTRY_COMPARE(mervin::job::testing::held(), 1);
    tab->stopWaiting();
    QVERIFY(tab->isBusy());
    QVERIFY(tab->isOperationStopped());
    QVERIFY(stop->isHidden());
    QVERIFY(stop->parentWidget()->isVisible());
    auto *notice = stop->parentWidget()->findChild<QLabel *>(QStringLiteral("waitBarText"));
    QVERIFY(notice);
    QCOMPARE(notice->text(), mervin::TabPage::tr(
        "Stopped waiting. The document stays locked until the drive answers."));
    inspect(window, QStringLiteral("Stopped wait bar while the document remains locked"), tab);
    mervin::job::testing::release();
    QTRY_VERIFY(tab->isUsable());
    QVERIFY(stop->parentWidget()->isHidden());

    // A subsequent ordinary operation must restore the Stop button and normal text.
    mervin::job::testing::holdWhen([folder](mervin::job::Step step, const QString &path) {
        return step == mervin::job::Step::Writing && path == folder;
    });
    tab->startOperation(saving);
    QTRY_VERIFY(stop->isVisible());
    QVERIFY(notice->text() != mervin::TabPage::tr(
        "Stopped waiting. The document stays locked until the drive answers."));
    tab->stopWaiting();
}

void TstTranslationLayout::inspect(QWidget &widget, const QString &state, QWidget *part)
{
    const bool desktop = !qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP");
    // A window shown while WA_DontShowOnScreen was set has no mapped native
    // window on X11. Clear it while hidden so desktop checks see the dialog.
    if (desktop && widget.isVisible() && widget.testAttribute(Qt::WA_DontShowOnScreen))
        widget.hide();
    widget.setAttribute(Qt::WA_DontShowOnScreen, !desktop);
    widget.ensurePolished();
    widget.show();
    if (desktop && widget.isWindow())
        QVERIFY(QTest::qWaitForWindowExposed(&widget));
    settle();
    if (minimumSize_) {
        // The smallest size the user can reach. A window can be dragged down to
        // its minimum size, even below what its layout needs, so a dialog's
        // minimum has to follow its layout. A layout gives an embedded panel at
        // least its minimum size hint. A fixed-size dialog has the same dimensions
        // in both matrix entries. The smaller size can raise the minimum again,
        // as when a list gains its scroll bar, so resize until the size holds.
        const bool window = qobject_cast<QDialog *>(&widget);
        const auto minimum = [&widget, window] {
            return window ? widget.minimumSize()
                          : widget.minimumSize().expandedTo(widget.minimumSizeHint());
        };
        for (int turn = 0; turn < 10 && widget.size() != minimum(); ++turn) {
            widget.resize(minimum());
            settle();
        }
        // Otherwise the check below would pass at a larger size.
        QVERIFY2(widget.size() == minimum(),
                 qPrintable(state + QStringLiteral(" did not settle at its minimum size")));
    }
    if (qobject_cast<SettingsDialog *>(&widget)) {
        auto *footer = widget.findChild<QWidget *>(QStringLiteral("settingsFooter"));
        auto *nav = widget.findChild<QListWidget *>(QStringLiteral("settingsNav"));
        auto *stack = widget.findChild<QStackedWidget *>();
        QVERIFY(footer);
        QVERIFY(nav);
        QVERIFY(stack);
        QVERIFY(stack->currentWidget());
        const auto bounds = [&widget](QWidget *child) {
            return QRect(child->mapTo(&widget, QPoint()), child->size());
        };
        for (QWidget *region : {footer, static_cast<QWidget *>(nav),
                                stack->currentWidget()}) {
            QVERIFY2(region->isVisibleTo(&widget), qPrintable(state));
            QVERIFY2(!bounds(region).isEmpty(), qPrintable(state));
            QVERIFY2(widget.rect().contains(bounds(region)), qPrintable(state));
        }
        QVERIFY(!bounds(nav).intersects(bounds(stack->currentWidget())));
        QVERIFY(!bounds(nav).intersects(bounds(footer)));
        QVERIFY(!bounds(stack->currentWidget()).intersects(bounds(footer)));
        auto *buttons = footer->findChild<QDialogButtonBox *>();
        QVERIFY(buttons);
        for (const auto which : {QDialogButtonBox::Ok, QDialogButtonBox::Cancel,
                                 QDialogButtonBox::Apply}) {
            auto *button = buttons->button(which);
            QVERIFY(button);
            QVERIFY2(button->isVisibleTo(&widget), qPrintable(state));
            QVERIFY2(bounds(footer).contains(bounds(button)), qPrintable(state));
            if (desktop) {
                QVERIFY2(widget.screen()->availableGeometry().contains(
                             QRect(button->mapToGlobal(QPoint()), button->size())),
                         qPrintable(state));
            }
        }
    }
    if (desktop && widget.isWindow()) {
        QTRY_VERIFY(widget.windowHandle());
        QTRY_VERIFY2(widget.screen()->availableGeometry().contains(widget.frameGeometry()),
                     qPrintable(state + QStringLiteral(" window extends beyond the work area (%1,%2 %3x%4)")
                         .arg(widget.frameGeometry().x()).arg(widget.frameGeometry().y())
                         .arg(widget.frameGeometry().width()).arg(widget.frameGeometry().height())));
        for (QDialogButtonBox *box : widget.findChildren<QDialogButtonBox *>()) {
            if (!box->isVisibleTo(&widget))
                continue;
            for (QAbstractButton *button : box->buttons()) {
                if (!button->isVisibleTo(&widget))
                    continue;
                const QRect buttonRect(button->mapToGlobal(QPoint()), button->size());
                QVERIFY2(widget.screen()->availableGeometry().contains(buttonRect), qPrintable(state));
                QVERIFY2(widget.rect().contains(QRect(button->mapTo(&widget, QPoint()), button->size())),
                         qPrintable(state + QStringLiteral(" footer action is clipped")));
            }
        }
    } else if (widget.isWindow()) {
        // Without a desktop there is no frame to check, but the window itself must fit.
        const QSize area = widget.screen()->availableGeometry().size();
        QTRY_VERIFY2(area.expandedTo(widget.size()) == area,
                     qPrintable(state + QStringLiteral(" window is larger than the work area (%1x%2)")
                         .arg(widget.width()).arg(widget.height())));
    }
    // Scrolling must reach every control and text in a dialog's scrolling content,
    // also at its smallest size. Rows of a list or strip scroll with that instead.
    for (QScrollArea *scroll : widget.findChildren<QScrollArea *>()) {
        if (!dynamic_cast<mervin::ContentScroll *>(scroll) || !scroll->isVisibleTo(&widget))
            continue;
        QWidget *content = scroll->widget();
        for (QWidget *control : content->findChildren<QWidget *>()) {
            if (!control->isVisibleTo(&widget)
                || !(qobject_cast<QAbstractButton *>(control) || qobject_cast<QComboBox *>(control)
                     || qobject_cast<QAbstractSpinBox *>(control) || qobject_cast<QLineEdit *>(control)
                     || qobject_cast<QLabel *>(control)))
                continue;
            bool inList = false;
            for (QWidget *parent = control->parentWidget(); parent != content;
                 parent = parent->parentWidget())
                inList = inList || qobject_cast<QAbstractScrollArea *>(parent);
            if (inList || qobject_cast<QAbstractSpinBox *>(control->parentWidget()))
                continue;
            // Text taller than the view is read in parts; a control must fit whole.
            const QString name = state + QStringLiteral(" cannot scroll to ")
                + QLatin1String(control->metaObject()->className()) + QLatin1Char(' ')
                + control->objectName();
            const int top = control->mapTo(content, QPoint()).y();
            if (qobject_cast<QLabel *>(control) && control->height() > scroll->viewport()->height()) {
                const int x = control->mapTo(scroll->viewport(), QPoint()).x();
                QVERIFY2(x >= 0 && x + control->width() <= scroll->viewport()->width()
                             && scroll->verticalScrollBar()->maximum()
                                    >= top + control->height() - scroll->viewport()->height(),
                         qPrintable(name));
                continue;
            }
            scroll->verticalScrollBar()->setValue(top);
            QVERIFY2(scroll->viewport()->rect().contains(
                         QRect(control->mapTo(scroll->viewport(), QPoint()), control->size())),
                     qPrintable(name));
        }
        scroll->verticalScrollBar()->setValue(0);
    }
    // These lists only scroll vertically. Text fitting inside a row is not enough
    // if stale item-widget geometry puts whole columns outside the viewport.
    for (QListWidget *list : widget.findChildren<QListWidget *>()) {
        if (!dynamic_cast<mervin::RowList *>(list) || !list->isVisibleTo(&widget))
            continue;
        for (int index = 0; index < list->count(); ++index) {
            const QWidget *row = list->itemWidget(list->item(index));
            QVERIFY(row);
            QVERIFY2(row->width() >= row->minimumSizeHint().width(), qPrintable(state));
            QVERIFY2(row->x() >= 0 && row->geometry().right() < list->viewport()->width(),
                     qPrintable(state + QStringLiteral(" row %1 extends beyond the list viewport")
                         .arg(index + 1)));
        }
    }
    const QStringList problems = textfit::check(part ? *part : widget);
    for (QRadioButton *radio : widget.findChildren<QRadioButton *>()) {
        const auto *card = dynamic_cast<const mervin::ThemeCard *>(radio);
        if (!card || !card->isVisibleTo(&widget))
            continue;
        const QRectF caption = card->captionRect();
        const QRectF indicator = card->indicatorRect();
        QVERIFY2(card->fontMetrics().horizontalAdvance(card->text()) <= caption.width(),
                 qPrintable(state + QStringLiteral(" theme caption is too wide: ") + card->text()));
        QVERIFY2(card->fontMetrics().height() <= caption.height(),
                 qPrintable(state + QStringLiteral(" theme caption is too tall: ") + card->text()));
        QVERIFY(QRectF(card->rect()).contains(caption));
        QVERIFY(QRectF(card->rect()).contains(indicator));
        QVERIFY(!caption.intersects(indicator));
    }
    const QString details = state + QLatin1Char('\n') + problems.join(QLatin1Char('\n'));
    const QPixmap capture = widget.grab();
    QVERIFY2(!capture.isNull(), qPrintable(state));
    const QString screenshotDirectory = qEnvironmentVariable("MERVIN_LAYOUT_SCREENSHOTS");
    if (!screenshotDirectory.isEmpty()) {
        QVERIFY(QDir().mkpath(screenshotDirectory));
        QString name = QStringLiteral("%1-%2-%3.png")
                           .arg(QLatin1String(QTest::currentTestFunction()),
                                QLatin1String(QTest::currentDataTag()), state);
        name.replace(QRegularExpression(QStringLiteral("[^A-Za-z0-9._-]+")), QStringLiteral("-"));
        QVERIFY(capture.save(QDir(screenshotDirectory).filePath(name)));
        if (desktop) {
            const QPixmap screen = widget.screen()->grabWindow(0);
            QVERIFY(!screen.isNull());
            QVERIFY(screen.save(QDir(screenshotDirectory).filePath(QStringLiteral("desktop-") + name)));
        }
    }
    QVERIFY2(problems.isEmpty(), qPrintable(details));
}

// Reads an already settled popup without changing its visibility or running another event loop.
void TstTranslationLayout::inspectPopup(QWidget &widget, const QString &state)
{
    QVERIFY(widget.isVisible());
    const QString directory = qEnvironmentVariable("MERVIN_LAYOUT_SCREENSHOTS");
    if (!directory.isEmpty()) {
        QVERIFY(QDir().mkpath(directory));
        QString name = QStringLiteral("%1-%2-%3.png")
            .arg(QLatin1String(QTest::currentTestFunction()), QLatin1String(QTest::currentDataTag()), state);
        name.replace(QRegularExpression(QStringLiteral("[^A-Za-z0-9._-]+")), QStringLiteral("-"));
        QVERIFY(widget.grab().save(QDir(directory).filePath(name)));
        if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
            QVERIFY(widget.screen()->grabWindow(0).save(
                QDir(directory).filePath(QStringLiteral("desktop-") + name)));
    }
    if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
        QVERIFY2(widget.screen()->availableGeometry().contains(widget.frameGeometry()),
                 qPrintable(state));
    const QStringList problems = textfit::check(widget);
    QVERIFY2(problems.isEmpty(), qPrintable(state + QLatin1Char('\n') + problems.join(u'\n')));
    if (auto *menu = qobject_cast<QMenu *>(&widget)) {
        QList<int> columns;
        for (QAction *action : menu->actions()) {
            if (!action->isVisible() || action->isSeparator())
                continue;
            const QRect rect = menu->actionGeometry(action);
            QVERIFY2(rect.isValid() && menu->rect().contains(rect), qPrintable(action->text()));
            QVERIFY(menu->fontMetrics().horizontalAdvance(action->text()) <= rect.width());
            QVERIFY(menu->fontMetrics().height() <= rect.height());
            QCOMPARE(menu->actionAt(rect.center()), action);
            if (!columns.contains(rect.left()))
                columns.append(rect.left());
        }
        if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
            qInfo() << state << "geometry" << menu->geometry() << "columns" << columns.size();
    }
}

// Inspect the real message shown by an action, then dismiss it. The watchdog
// also closes an unexpected modal dialog so CI reports a failure instead of
// waiting indefinitely for a person to click a button. Some messages come at the
// end of a background job, such as a save that reopens the file three times, so
// the wait allows for a slow runner. It ends as soon as the message shows.
void TstTranslationLayout::inspectMessage(QWidget &parent, const QString &state,
                                         const std::function<void()> &action)
{
    constexpr qint64 kMessageWaitMs = 10000;
    bool sawMessage = false;
    bool timedOut = false;
    QElapsedTimer elapsed;
    elapsed.start();
    QTimer poll;
    connect(&poll, &QTimer::timeout, &parent, [&] {
        auto *modal = qobject_cast<QDialog *>(QApplication::activeModalWidget());
        if (auto *box = qobject_cast<QMessageBox *>(modal)) {
            sawMessage = true;
            poll.stop();
            inspect(*box, state);
            box->accept();
        } else if (elapsed.elapsed() > kMessageWaitMs) {
            timedOut = true;
            if (modal)
                modal->reject();
        }
    });
    poll.start(10);
    action();
    while (!sawMessage && !timedOut)
        QTest::qWait(10);
    poll.stop();
    QVERIFY2(!timedOut && sawMessage, qPrintable(state + QStringLiteral(" did not show the expected message")));
}

// Checks the actual Save recovery warning across committed replacement failure states.
void TstTranslationLayout::saveRecoveryWarning()
{
    QTemporaryDir files(profile_.filePath(QStringLiteral("save-warning-XXXXXX")));
    QVERIFY(files.isValid());
    const QString path = files.filePath(QFileInfo(plain_).fileName());
    QVERIFY(QFile::copy(plain_, path));
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.setAttribute(Qt::WA_DontShowOnScreen);
    window.show();
    QVERIFY(mervin::testing::openAndWait(window, path));
    auto *tab = window.findChild<mervin::TabPage *>();
    QVERIFY(tab);
    QVERIFY(mervin::testing::retryMutation([&] {
        return tab->viewer()->annotModel()->addTextNote(
            0, {40, 40}, Qt::yellow, {}, QStringLiteral("Retained edit")) >= 0;
    }));
    std::atomic<bool> reopenFailed{false};
    const auto restore = qScopeGuard([] {
        mervin::job::testing::release();
        mervin::job::testing::failWhen({});
    });
    mervin::job::testing::failWhen([path, &reopenFailed, opensAtCommit = -1]
                                (mervin::job::Step step, const QString &file) mutable {
        if (step == mervin::job::Step::Commit && file == path)
            opensAtCommit = mervin::RenderEngine::testing::opens();
        if (opensAtCommit >= 0 && mervin::RenderEngine::testing::opens() > opensAtCommit
            && step == mervin::job::Step::Reading && file == path) {
            reopenFailed = true;
            return true;
        }
        return false;
    });
    // Keep recovery loading while the actual Save warning gives its retained path.
    mervin::job::testing::holdWhen([&reopenFailed]
                                (mervin::job::Step step, const QString &file) {
        return reopenFailed && step == mervin::job::Step::Reading
            && file.contains(QStringLiteral("/recovery/"));
    });
    inspectMessage(window, QStringLiteral("Saved file awaiting recovery after reopen failure"), [&] {
        QVERIFY(QMetaObject::invokeMethod(&window, "saveMeasurements"));
    });
    QVERIFY(tab->isLoading());
    QVERIFY(tab->hasRecoverySnapshot());
    mervin::job::testing::release();
    QTRY_VERIFY(tab->isUsable());
    QVERIFY(tab->hasUnsavedEdits());
}

void TstTranslationLayout::calibration()
{
    for (auto mode : {mervin::CalibrationDialog::Mode::Calibrate,
                      mervin::CalibrationDialog::Mode::SetScale}) {
        mervin::CalibrationDialog dialog(mode, 125.0, mervin::MeasureUnit::Millimeter);
        inspect(dialog, mode == mervin::CalibrationDialog::Mode::Calibrate
                            ? QStringLiteral("Calibrate") : QStringLiteral("Set scale"));
    }
    // Choosing Measure on a file whose saved measurements Mervin cannot read.
    QMessageBox unreadable(QMessageBox::Information, MainWindow::tr("Measure"),
        MainWindow::tr("Mervin cannot read this file's measurements. Measuring is off so that "
                       "they stay unchanged."),
        QMessageBox::Ok);
    inspect(unreadable, QStringLiteral("Measure with unreadable measurements"));
}

void TstTranslationLayout::exportMeasurements()
{
    mervin::ExportMeasureDialog dialog;
    inspect(dialog, QStringLiteral("Export with measurements"));
}

/// Checks Extract controls with retained password, count-change and read failures.
void TstTranslationLayout::extract()
{
    mervin::ExtractDialog::Source source;
    source.path = plain_;
    source.viewerPageCount = 12;
    source.seedPage = 6;
    source.hasUnsavedEdits = true;
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog dialog(source);
    inspect(dialog, QStringLiteral("Extract with unsaved changes"));
    for (auto mode : {mervin::ExtractPlan::Mode::Extract, mervin::ExtractPlan::Mode::Delete}) {
        auto xfaSource = source;
        xfaSource.mode = mode;
        for (auto failure : {mervin::ExtractDialog::Choices::Failure::Read,
                             mervin::ExtractDialog::Choices::Failure::Write}) {
            auto choices = dialog.choices();
            choices.failure = failure;
            choices.error = mervin::PageOps::xfaTransformationError();
            mervin::ExtractDialog unsupported(xfaSource, nullptr, choices);
            auto *reason = unsupported.findChild<QLabel *>(QStringLiteral("extractError"));
            QVERIFY(reason);
            QTRY_COMPARE(reason->text(), choices.error);
            inspect(unsupported, QStringLiteral("Page operation with XFA form %1 %2")
                .arg(int(mode)).arg(int(failure)));
            choices.error = mervin::qpdfWorker::failureText();
            mervin::ExtractDialog bounded(xfaSource, nullptr, choices);
            auto *limitReason = bounded.findChild<QLabel *>(QStringLiteral("extractError"));
            QVERIFY(limitReason);
            QTRY_COMPARE(limitReason->text(), choices.error);
            inspect(bounded, QStringLiteral("Page operation resource limit %1 %2")
                .arg(int(mode)).arg(int(failure)));
        }
    }
    auto *range = dialog.findChild<QLineEdit *>(QStringLiteral("extractRowSpec"));
    auto *error = dialog.findChild<QLabel *>(QStringLiteral("extractError"));
    auto *output = dialog.findChild<QLineEdit *>(QStringLiteral("extractOutput"));
    QVERIFY(range && error && output);
    {
        // A Save as check that takes long, as on a share that stopped answering.
        auto release = qScopeGuard([] { mervin::SaveCheck::holdForTesting(false); });
        mervin::SaveCheck::holdForTesting(true);
        output->setText(profile_.filePath(QStringLiteral("held.pdf")));
        QTest::keyClick(output, Qt::Key_End); // an edit, which checks the new text
        QTest::keyClicks(output, QStringLiteral("x"));
        QTRY_COMPARE(error->text(), mervin::SaveCheck::checkingText());
        inspect(dialog, QStringLiteral("Extract checking the folder"));
        QVERIFY(inView(dialog, *error));
    }
    QTRY_VERIFY(!dialog.findChild<mervin::SaveCheck *>()->pending());
    range->selectAll();
    QTest::keyClicks(range, QStringLiteral("999999"));
    QVERIFY(!error->text().isEmpty());
    inspect(dialog, QStringLiteral("Extract invalid range"));
    QVERIFY(inView(dialog, *error));
    QVERIFY(inView(dialog, *dialog.findChild<QPushButton *>(QStringLiteral("extractAccept"))));
    range->selectAll();
    QTest::keyClick(range, Qt::Key_Delete);
    QVERIFY(range->text().isEmpty());
    QVERIFY(!error->text().isEmpty());
    inspect(dialog, QStringLiteral("Extract empty range"));
    const auto *rows = dialog.findChild<QListWidget *>(QStringLiteral("extractList"));
    QVERIFY(rows && rows->count() > 0);
    const QWidget *row = rows->itemWidget(rows->item(0));
    QVERIFY(row);
    QVERIFY2(row->width() >= row->minimumSizeHint().width(),
             "Extract row allocation must include all column controls");

    source.path = encrypted_;
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog locked(source);
    auto *password = locked.findChild<QLineEdit *>(QStringLiteral("extractPassword"));
    auto *accept = locked.findChild<QPushButton *>(QStringLiteral("extractAccept"));
    QVERIFY(password && accept);
    inspect(locked, QStringLiteral("Extract encrypted document"));
    auto choices = locked.choices();
    choices.password = QStringLiteral("incorrect-password");
    choices.failure = mervin::ExtractDialog::Choices::Failure::Password;
    mervin::ExtractDialog rejected(source, nullptr, choices);
    inspect(rejected, QStringLiteral("Extract rejected password"));
    choices.failure = mervin::ExtractDialog::Choices::Failure::ChangedCount;
    source.probe = {mervin::PageOps::Status::Ok, 12, {}, {}};
    mervin::ExtractDialog changed(source, nullptr, choices);
    inspect(changed, QStringLiteral("Extract changed page count"));

    source.path = profile_.filePath(QStringLiteral("missing-source.pdf"));
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog missing(source);
    inspect(missing, QStringLiteral("Extract unreadable document"));
}

// Document > Delete Pages: the Extract window in its Delete mode, with its own
// title, button, result line and errors.
/// Checks Delete controls with retained password, count-change and read failures.
void TstTranslationLayout::deletePages()
{
    mervin::ExtractDialog::Source source;
    source.mode = mervin::ExtractPlan::Mode::Delete;
    source.path = plain_;
    source.viewerPageCount = 12;
    source.seedPage = 6;
    source.hasUnsavedEdits = true;
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog dialog(source);
    inspect(dialog, QStringLiteral("Delete pages with unsaved changes"));
    auto *rows = dialog.findChild<QListWidget *>(QStringLiteral("extractList"));
    auto *error = dialog.findChild<QLabel *>(QStringLiteral("extractError"));
    auto *summary = dialog.findChild<QLabel *>(QStringLiteral("extractSummary"));
    QVERIFY(rows && error && summary);
    // The rows are rebuilt after a split, so each step looks the field up again.
    const auto field = [rows](int row) {
        QWidget *w = rows->itemWidget(rows->item(row));
        return w ? w->findChild<QLineEdit *>(QStringLiteral("extractRowSpec")) : nullptr;
    };
    QVERIFY(field(0));

    // Every other page: the longest result line, with the unsaved-changes note.
    field(0)->selectAll();
    field(0)->insert(QStringLiteral("2, 4, 6, 8, 10"));
    QTRY_COMPARE(rows->count(), 5);
    QVERIFY(!summary->text().isEmpty());
    inspect(dialog, QStringLiteral("Delete pages long result"));

    field(0)->selectAll();
    QTest::keyClicks(field(0), QStringLiteral("all"));
    QVERIFY(!error->text().isEmpty());
    QVERIFY(summary->text().isEmpty());
    inspect(dialog, QStringLiteral("Delete pages every page"));
    field(0)->selectAll();
    QTest::keyClicks(field(0), QStringLiteral("999999"));
    QVERIFY(!error->text().isEmpty());
    inspect(dialog, QStringLiteral("Delete pages invalid range"));
    QVERIFY(inView(dialog, *error));
    // Each row's ✕ removes it on the next event-loop turn, and the rows are rebuilt.
    for (int left = rows->count(); left > 0; --left) {
        auto *x = rows->itemWidget(rows->item(0))->findChild<QToolButton *>(
            QStringLiteral("rowListX"));
        QVERIFY(x);
        x->click();
        QTRY_COMPARE(rows->count(), left - 1);
    }
    QVERIFY(!error->text().isEmpty());
    inspect(dialog, QStringLiteral("Delete pages no rows"));

    source.path = encrypted_;
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog locked(source);
    auto *password = locked.findChild<QLineEdit *>(QStringLiteral("extractPassword"));
    auto *accept = locked.findChild<QPushButton *>(QStringLiteral("extractAccept"));
    QVERIFY(password && accept);
    inspect(locked, QStringLiteral("Delete pages encrypted document"));
    auto choices = locked.choices();
    choices.password = QStringLiteral("incorrect-password");
    choices.failure = mervin::ExtractDialog::Choices::Failure::Password;
    mervin::ExtractDialog rejected(source, nullptr, choices);
    inspect(rejected, QStringLiteral("Delete pages rejected password"));
    choices.failure = mervin::ExtractDialog::Choices::Failure::ChangedCount;
    source.probe = {mervin::PageOps::Status::Ok, 12, {}, {}};
    mervin::ExtractDialog changed(source, nullptr, choices);
    inspect(changed, QStringLiteral("Delete pages changed page count"));

    source.path = profile_.filePath(QStringLiteral("missing-source.pdf"));
    source.probe = mervin::ExtractDialog::probeSource(source.path, source.password);
    mervin::ExtractDialog missing(source);
    inspect(missing, QStringLiteral("Delete pages unreadable document"));
}

void TstTranslationLayout::firstRun()
{
    for (const bool offerDefaultApp : {false, true}) {
        mervin::FirstRunDialog dialog(offerDefaultApp);
        inspect(dialog, offerDefaultApp ? QStringLiteral("Welcome with default-app option")
                                       : QStringLiteral("Welcome"));
        auto *download = dialog.findChild<QCheckBox *>(QStringLiteral("downloadOcr"));
        QVERIFY(download);
        QVERIFY(download->isChecked());
        download->setChecked(false);
        inspect(dialog, QStringLiteral("Welcome without OCR download"));
    }
}

void TstTranslationLayout::manageLanguages()
{
    {
        CatalogNetwork network(catalogPayload());
        mervin::ManageLanguagesDialog dialog(QStringLiteral("chi_tra"), nullptr, &network);
        QTRY_COMPARE(network.completed, 1);
        QTRY_VERIFY(!mervin::TessdataManager::busy()); // the installed languages
        QCOMPARE(network.requests, 1);
        inspect(dialog, QStringLiteral("OCR languages installed and available"));
        for (const char *name : {"ocrInstalledLanguages", "ocrAvailableLanguages"}) {
            auto *list = dialog.findChild<QListWidget *>(QLatin1String(name));
            QVERIFY(list);
            for (int index = 0; index < list->count(); ++index) {
                QListWidgetItem *item = list->item(index);
                QWidget *row = list->itemWidget(item);
                QVERIFY(row);
                list->scrollToItem(item, QAbstractItemView::PositionAtCenter);
                list->horizontalScrollBar()->setValue(list->horizontalScrollBar()->maximum());
                QCoreApplication::processEvents();
                const QRect allocation = list->visualItemRect(item);
                QVERIFY2(allocation.width() >= row->minimumSizeHint().width(),
                         "A language row must reserve its full width in the scrollable list.");
                QVERIFY2(allocation.height() >= row->minimumSizeHint().height(),
                         "A language row must reserve its full height without overlapping the next row.");
                auto *action = row->findChild<QPushButton *>(QStringLiteral("ocrLanguageAction"));
                QVERIFY(action);
                const QRect actionRect(action->mapTo(list->viewport(), QPoint()), action->size());
                QVERIFY2(list->viewport()->rect().contains(actionRect),
                         "Scrolling to a language row must reveal its entire action button.");
            }
            inspect(dialog, QStringLiteral("OCR language actions %1").arg(QLatin1String(name)));
            list->horizontalScrollBar()->setValue(0);
            list->verticalScrollBar()->setValue(0);
        }
        auto *search = dialog.findChild<QLineEdit *>(QStringLiteral("ocrLanguageSearch"));
        QVERIFY(search);
        search->setText(QStringLiteral("no-such-language"));
        inspect(dialog, QStringLiteral("OCR languages no search matches"));
    }
    for (const auto error : {QNetworkReply::NoError, QNetworkReply::HostNotFoundError}) {
        CatalogNetwork network(QByteArrayLiteral("invalid-json"), error);
        mervin::ManageLanguagesDialog dialog(QStringLiteral("eng"), nullptr, &network);
        QTRY_COMPARE(network.completed, 1);
        QTRY_VERIFY(!mervin::TessdataManager::busy()); // the installed languages
        QCOMPARE(network.requests, 1);
        inspect(dialog, error == QNetworkReply::NoError ? QStringLiteral("OCR catalog invalid")
                                                       : QStringLiteral("OCR catalog unavailable"));
    }
    for (const char *code : {"eng", "swe", "chi_tra"})
        QVERIFY(QFile::remove(modelPath(code)));
    CatalogNetwork network(catalogPayload());
    mervin::ManageLanguagesDialog empty(QString(), nullptr, &network);
    QTRY_COMPARE(network.completed, 1);
    QTRY_VERIFY(!mervin::TessdataManager::busy()); // the installed languages
    inspect(empty, QStringLiteral("OCR languages none installed"));
}

/// Checks translated Merge layouts while rows read, output checks wait and validation fails.
void TstTranslationLayout::merge()
{
    QTemporaryDir inputs;
    QVERIFY(inputs.isValid());
    for (const QString &name : {
             QStringLiteral("Building coordination report with structural revisions and updated floor plans.pdf"),
             QStringLiteral("BuildingCoordinationReportWithStructuralRevisionsAndUpdatedFloorPlans"
                            "WithStructuralRevisionsAndUpdatedFloorPlans.pdf")}) {
        const QString pending = inputs.filePath(name);
        QVERIFY(QFile::copy(plain_, pending));
        mervin::job::testing::holdWhen([pending](mervin::job::Step step, const QString &path) {
            return step == mervin::job::Step::Reading && path == pending;
        });
        const auto release = qScopeGuard([] { mervin::job::testing::release(); });
        mervin::MergeDialog reading(pending, 12);
        QTRY_VERIFY(mervin::job::testing::held() > 0);
        QVERIFY(reading.reading());
        inspect(reading, QStringLiteral("Merge reading a long input file name"));
        const auto *reason = reading.findChild<QLabel *>(QStringLiteral("mergeError"));
        QVERIFY(reason);
        QVERIFY(inView(reading, *reason));
        // Elision may shorten the name, but its identity and direction stay visible.
        QVERIFY(reason->text().contains(QChar(0x2068)));
        QVERIFY(reason->text().contains(QChar(0x2069)));
        QVERIFY(reason->text().contains(QStringLiteral("Building")));
        QVERIFY(reason->text().contains(QStringLiteral(".pdf")));
        mervin::job::testing::release();
        QTRY_VERIFY(!reading.reading());
    }
    mervin::MergeDialog dialog(plain_, 12);
    dialog.addPaths({plain_});
    QTRY_VERIFY(!dialog.reading());
    inspect(dialog, QStringLiteral("Merge populated documents"));
    {
        // Adding rows to an open dialog can introduce a scrollbar after its minimum
        // was measured. Both the initial rows and the last row must remain usable.
        mervin::MergeDialog growing(dialog.plan(), profile_.filePath("row-layout.pdf"), {}, -1);
        inspect(growing, QStringLiteral("Merge rows before adding duplicates"));
        auto *rows = growing.findChild<QListWidget *>(QStringLiteral("mergeList"));
        QPushButton *duplicate = nullptr;
        for (QPushButton *button : growing.findChildren<QPushButton *>())
            if (button->text() == mervin::MergeDialog::tr("Duplicate"))
                duplicate = button;
        QVERIFY(rows && duplicate);
        QCOMPARE(rows->count(), 2);
        const int rowHeight = rows->visualItemRect(rows->item(0)).height();
        QVERIFY(rowHeight > 0);
        // Column growth can reduce surrounding text wrapping and enlarge the list.
        // Exceed the whole work area so that reflow cannot remove the scrollbar.
        const int availableHeight = qMax(rows->viewport()->height(),
                                        growing.screen()->availableGeometry().height());
        const int overflowingCount = availableHeight / rowHeight + 2;
        for (int count = 2; count < overflowingCount; ++count) {
            duplicate->click();
            QCOMPARE(rows->count(), count + 1);
        }
        inspect(growing, QStringLiteral("Merge rows after adding duplicates"));
        QVERIFY(rows->verticalScrollBar()->maximum() > 0);
        for (const bool last : {false, true}) {
            const int index = last ? rows->count() - 1 : 0;
            rows->scrollToItem(rows->item(index));
            settle();
            QWidget *row = rows->itemWidget(rows->item(index));
            QVERIFY(row);
            auto *output = row->findChild<QLabel *>(QStringLiteral("rowListOutput"));
            auto *remove = row->findChild<QToolButton *>(QStringLiteral("rowListX"));
            QVERIFY(output && remove);
            QCOMPARE(output->text(), growing.plan().outputText(index));
            for (QWidget *control : {static_cast<QWidget *>(output), static_cast<QWidget *>(remove)}) {
                // At the smallest size the rows also scroll with the dialog's content.
                growing.findChild<QScrollArea *>(QStringLiteral("mergeContent"))
                    ->ensureWidgetVisible(control, 0, 0);
                const QRect bounds(control->mapTo(rows->viewport(), QPoint()), control->size());
                QVERIFY(rows->viewport()->rect().contains(bounds));
                QVERIFY(control->visibleRegion().contains(control->rect()));
            }
            QCOMPARE(rows->viewport()->childAt(remove->mapTo(rows->viewport(), remove->rect().center())),
                     remove);
            const int before = rows->count();
            QTest::mouseClick(remove, Qt::LeftButton);
            QTRY_COMPARE(rows->count(), before - 1);
        }
    }
    {
        // Reopened plans already know their page counts. Exercise larger values
        // without creating a large PDF, then grow both columns through range edits.
        mervin::MergePlan largePlan;
        auto entry = dialog.plan().at(0);
        entry.pageCount = 12345;
        entry.spec = QStringLiteral("1");
        largePlan.append(entry);
        largePlan.append(entry);
        mervin::MergeDialog large(largePlan, profile_.filePath("large-row-layout.pdf"), {}, -1);
        inspect(large, QStringLiteral("Merge large page counts before range changes"));
        auto *rows = large.findChild<QListWidget *>(QStringLiteral("mergeList"));
        QVERIFY(rows);
        QCOMPARE(rows->count(), 2);
        for (int index = 0; index < rows->count(); ++index) {
            QWidget *row = rows->itemWidget(rows->item(index));
            QVERIFY(row);
            auto *spec = row->findChild<QLineEdit *>(QStringLiteral("mergeRowSpec"));
            QVERIFY(spec);
            spec->setText(QStringLiteral("1-12344"));
        }
        inspect(large, QStringLiteral("Merge large page counts after range changes"));
        const auto expected = large.plan().rowTexts();
        for (const QString &column : {QStringLiteral("Count"), QStringLiteral("Output")}) {
            const QString name = QStringLiteral("rowList") + column;
            auto *header = large.findChild<QLabel *>(name + QStringLiteral("Header"));
            QVERIFY(header);
            for (int index = 0; index < rows->count(); ++index) {
                QWidget *row = rows->itemWidget(rows->item(index));
                auto *label = row->findChild<QLabel *>(name);
                QVERIFY(label);
                QCOMPARE(label->text(), column == QStringLiteral("Count")
                                           ? expected.at(index).count : expected.at(index).output);
                QCOMPARE(label->width(), header->width());
                QCOMPARE(label->mapTo(&large, QPoint()).x(), header->mapTo(&large, QPoint()).x());
            }
        }
    }
    {
        // An encrypted document merged with another file shows the encryption note.
        mervin::MergeDialog mixed(encrypted_, 12, QStringLiteral("secret"));
        mixed.addPaths({plain_});
        QTRY_VERIFY(!mixed.reading());
        inspect(mixed, QStringLiteral("Merge encrypted and plain documents"));
        // The warning shows beside Merge at every size, since Merge writes without asking.
        const auto *note = mixed.findChild<QLabel *>(QStringLiteral("mergeEncryptionNote"));
        QVERIFY(note && inView(mixed, *note));
        QVERIFY(inView(mixed, *mixed.findChild<QPushButton *>(QStringLiteral("mergeAccept"))));
    }
    {
        // Combined measurements too large to save replace the write summary.
        const QString output = profile_.filePath(QStringLiteral("merge-measured-output.pdf"));
        const QString tooLarge = mervin::PageOps::measurementsTooLargeError();
        mervin::MergeDialog failed(dialog.plan(), output, tooLarge, -1);
        auto *reason = failed.findChild<QLabel *>(QStringLiteral("mergeError"));
        QVERIFY(reason);
        QTRY_COMPARE(reason->text(), tooLarge);
        inspect(failed, QStringLiteral("Merge measurements too large to save"));
    }
    {
        const QString output = profile_.filePath(QStringLiteral("merge-xfa-output.pdf"));
        const QString reason = mervin::PageOps::xfaTransformationError();
        mervin::MergeDialog failed(dialog.plan(), output, reason, 0);
        auto *label = failed.findChild<QLabel *>(QStringLiteral("mergeError"));
        QVERIFY(label);
        QTRY_VERIFY(label->text().contains(reason));
        inspect(failed, QStringLiteral("Merge unsupported XFA form"));
    }
    for (int failedIndex : {-1, 0}) {
        const QString output = profile_.filePath(QStringLiteral("merge-limit-output.pdf"));
        const QString reason = mervin::qpdfWorker::failureText();
        mervin::MergeDialog failed(dialog.plan(), output, reason, failedIndex);
        auto *label = failed.findChild<QLabel *>(QStringLiteral("mergeError"));
        QVERIFY(label);
        QTRY_VERIFY(label->text().contains(reason));
        inspect(failed, QStringLiteral("Merge resource limit %1").arg(failedIndex));
    }
    for (const auto conflict : {mervin::MergeDialog::Conflict::Changed,
                                mervin::MergeDialog::Conflict::CheckFailed}) {
        const QString output = profile_.filePath(QStringLiteral("merge-consent-output.pdf"));
        mervin::MergeDialog failed(dialog.plan(), output, QStringLiteral("Destination check failed"),
                                   -1, conflict);
        auto *reason = failed.findChild<QLabel *>(QStringLiteral("mergeError"));
        auto *retry = failed.findChild<QPushButton *>(QStringLiteral("mergeAccept"));
        QVERIFY(reason && retry);
        QTRY_COMPARE(reason->text(),
                     mervin::MergeDialog::failureSummary(dialog.plan(), output, -1, conflict));
        QTRY_VERIFY(retry->isEnabled());
        inspect(failed, conflict == mervin::MergeDialog::Conflict::Changed
                            ? QStringLiteral("Merge destination changed before publication")
                            : QStringLiteral("Merge destination could not be checked"));
    }
    {
        // A Save as check that takes long, as on a share that stopped answering.
        auto *output = dialog.findChild<QLineEdit *>(QStringLiteral("mergeOutput"));
        auto *error = dialog.findChild<QLabel *>(QStringLiteral("mergeError"));
        QVERIFY(output && error);
        auto release = qScopeGuard([] { mervin::SaveCheck::holdForTesting(false); });
        mervin::SaveCheck::holdForTesting(true);
        output->setText(profile_.filePath(QStringLiteral("held.pdf")));
        QTest::keyClick(output, Qt::Key_End); // an edit, which checks the new text
        QTest::keyClicks(output, QStringLiteral("x"));
        QTRY_COMPARE(error->text(), mervin::SaveCheck::checkingText());
        inspect(dialog, QStringLiteral("Merge checking the folder"));
        QVERIFY(inView(dialog, *error));
    }
    QTRY_VERIFY(!dialog.findChild<mervin::SaveCheck *>()->pending());
    auto *range = dialog.findChild<QLineEdit *>(QStringLiteral("mergeRowSpec"));
    QVERIFY(range);
    range->selectAll();
    QTest::keyClicks(range, QStringLiteral("999999"));
    inspect(dialog, QStringLiteral("Merge invalid range"));
    QVERIFY(inView(dialog, *dialog.findChild<QLabel *>(QStringLiteral("mergeError"))));
    inspectMessage(dialog, QStringLiteral("Merge unreadable-file warning"), [&] {
        dialog.addPaths({encrypted_, profile_.filePath(QStringLiteral("missing-source.pdf"))});
        QVERIFY(QTest::qWaitFor([&dialog] { return !dialog.reading(); }, 5000));
    });
    inspect(dialog, QStringLiteral("Merge encrypted and missing documents"));
    mervin::MergeDialog empty(QString(), 0);
    inspect(empty, QStringLiteral("Merge no documents"));
}

void TstTranslationLayout::ocr()
{
    mervin::OcrPopup populated({QStringLiteral("eng"), QStringLiteral("swe"),
                               QStringLiteral("chi_tra")}, QStringLiteral("chi_tra"));
    inspect(populated, QStringLiteral("OCR awaiting text"));
    populated.setRawText(QStringLiteral("The engineering report contains a long recognised sentence.\n"
                                       "施工图纸包含测量数据。\nMätningen följer ritningens skala."));
    inspect(populated, QStringLiteral("OCR recognised text"));
    mervin::OcrPopup empty({});
    inspect(empty, QStringLiteral("OCR no installed languages"));
}

/// Checks the actual failed-page notice and recovery control at compact widths.
void TstTranslationLayout::renderFailure()
{
    const QString path = profile_.filePath(QStringLiteral("oversized-page.pdf"));
    const QList<QByteArray> objects{
        "<< /Type /Catalog /Pages 2 0 R >>",
        "<< /Type /Pages /Count 1 /Kids [3 0 R] >>",
        "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 20000000 842] >>"};
    QByteArray pdf = "%PDF-1.7\n";
    QByteArray xref = "0000000000 65535 f \n";
    for (qsizetype i = 0; i < objects.size(); ++i) {
        xref += QByteArray::number(pdf.size()).rightJustified(10, '0') + " 00000 n \n";
        pdf += QByteArray::number(i + 1) + " 0 obj\n" + objects[i] + "\nendobj\n";
    }
    const auto start = QByteArray::number(pdf.size());
    pdf += "xref\n0 4\n" + xref + "trailer\n<< /Size 4 /Root 1 0 R >>\nstartxref\n"
        + start + "\n%%EOF\n";
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly));
    QCOMPARE(file.write(pdf), pdf.size());
    file.close();
    mervin::RenderEngine engine;
    MainWindow window(&engine, nullptr);
    window.show();
    window.resize(640, 700);
    QVERIFY(mervin::testing::openAndWait(window, path));
    auto *viewer = window.findChild<mervin::ViewerWidget *>();
    QVERIFY(viewer);
    auto *notice = viewer->findChild<QWidget *>(QStringLiteral("renderFailureNotice"));
    QVERIFY(notice);
    QTRY_VERIFY(notice->isVisible());
    inspect(window, QStringLiteral("Page render failure"), notice);
    QVERIFY(viewer->viewport()->rect().contains(notice->geometry()));
}

void TstTranslationLayout::printPaperChoice()
{
    mervin::RenderEngine engine;
    auto document = engine.openDocument(plain_);
    QVERIFY(document);
    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize(QPageSize::A4));
    const QString office = QStringLiteral("Office");
    const QString branch = QStringLiteral("US office");
    PrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        QStringLiteral("report"), nullptr,
        [branch](const QString &name) {
            if (name == branch)
                return PrintDialog::PaperCapabilities{
                    {QPageSize(QPageSize::Letter), QPageSize(QPageSize::Legal)}, false, {}, {}};
            return PrintDialog::PaperCapabilities{{QPageSize(QPageSize::A4)}, false, {}, {}};
        },
        mervin::printing::PrinterList{{{office, QString(), QPrinterInfo()},
                                       {branch, QString(), QPrinterInfo()}}, office},
        [](const QPrinter &, const QString &) { return true; });
    auto *toFile = dialog.findChild<QCheckBox *>(QStringLiteral("printToFile"));
    auto *printers = dialog.findChild<QComboBox *>(QStringLiteral("printPrinter"));
    auto *preview = dialog.findChild<mervin::PrintPreviewWidget *>();
    QVERIFY(toFile && printers && preview);
    dialog.setAttribute(Qt::WA_DontShowOnScreen);
    dialog.show();
    toFile->setChecked(false);
    printers->setCurrentIndex(printers->findData(branch));
    QTRY_COMPARE(preview->message(), PrintDialog::tr("Choose a paper size."));
    inspect(dialog, QStringLiteral("Print waiting for a paper size choice"));
    const QRect area = preview->rect().adjusted(20, 20, -20, -20);
    const QStringList notices{preview->message(),
                              PrintDialog::tr("Could not apply the printer settings.")};
    for (const QString &notice : notices) {
        QVERIFY2(area.contains(preview->fontMetrics().boundingRect(
                     area, Qt::AlignCenter | Qt::TextWordWrap, notice)),
                 qPrintable(QStringLiteral("Print preview clips ") + notice));
    }
}

// The print server asks for a user name and password as a print job is sent, again after
// refusing an answer, and the job then reports the refusal. A CUPS queue name has no
// spaces to wrap at.
void TstTranslationLayout::printPassword()
{
    const QString printer = QStringLiteral("HP_Color_LaserJet_Pro_MFP_M479fdw_Second_Floor");
    mervin::PrintPasswordDialog first(printer, {QStringLiteral("engineering-office"), false});
    inspect(first, QStringLiteral("Print server password"));
    mervin::PrintPasswordDialog again(printer, {QStringLiteral("engineering-office"), true});
    QVERIFY(again.findChild<QLabel *>(QStringLiteral("printPasswordRefused")));
    inspect(again, QStringLiteral("Print server password refused"));
    // Both notes at once, the password going unencrypted over the network.
    mervin::PrintPasswordDialog insecure(printer, {QStringLiteral("engineering-office"), true, true});
    QVERIFY(insecure.findChild<QLabel *>(QStringLiteral("printPasswordInsecure")));
    inspect(insecure, QStringLiteral("Print server password over an unencrypted connection"));
    QMessageBox refused(QMessageBox::Warning, MainWindow::tr("Print"),
                        MainWindow::tr("The print server did not accept the print job."),
                        QMessageBox::Ok);
    inspect(refused, QStringLiteral("Print job refused by the print server"));
}

void TstTranslationLayout::print()
{
    mervin::RenderEngine engine;
    auto document = engine.openDocument(QDir(QStringLiteral(MERVIN_FIXTURES_DIR))
                                           .filePath(QStringLiteral("long.pdf")));
    QVERIFY(document);
    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setPageSize(QPageSize(QPageSize::A4));
    PrintDialog dialog(&printer, &engine, document.get(), 0, QPageLayout::Portrait, 10000,
                       QStringLiteral("structural-engineering-report"));
    auto *preview = dialog.findChild<mervin::PrintPreviewWidget *>();
    auto *custom = dialog.findChild<QRadioButton *>(QStringLiteral("printCustomPages"));
    auto *pages = dialog.findChild<QLineEdit *>(QStringLiteral("printPages"));
    auto *confirm = dialog.findChild<QPushButton *>(QStringLiteral("printConfirm"));
    QVERIFY(preview && custom && pages && confirm);
    dialog.setAttribute(Qt::WA_DontShowOnScreen);
    dialog.show();
    QTRY_VERIFY(confirm->isEnabled());
    QTRY_VERIFY(preview->isReady());
    inspect(dialog, QStringLiteral("Print 10000-page document"));
    auto *pageLayout = dialog.findChild<QComboBox *>(QStringLiteral("printPageLayout"));
    auto *rows = dialog.findChild<QSpinBox *>(QStringLiteral("printRows"));
    auto *columns = dialog.findChild<QSpinBox *>(QStringLiteral("printColumns"));
    auto *orientation = dialog.findChild<QComboBox *>(QStringLiteral("printPageOrientation"));
    QVERIFY(pageLayout && rows && columns && orientation);
    pageLayout->setCurrentIndex(pageLayout->findData(int(mervin::printing::PageLayoutMode::Repeat)));
    rows->setValue(8);
    columns->setValue(8);
    orientation->setCurrentIndex(orientation->findData(int(mervin::printing::PageOrientation::Landscape)));
    QTRY_VERIFY(confirm->isEnabled());
    QTRY_VERIFY(preview->isReady());
    inspect(dialog, QStringLiteral("Print repeated pages and independent page orientation"));
    pageLayout->setCurrentIndex(pageLayout->findData(int(mervin::printing::PageLayoutMode::Single)));
    custom->setChecked(true);
    pages->setText(QStringLiteral("10000,1,10000"));
    QTRY_VERIFY(confirm->isEnabled());
    QTRY_VERIFY(preview->isReady());
    inspect(dialog, QStringLiteral("Print custom page order"));
    const auto *pageLabel = dialog.findChild<QLabel *>(QStringLiteral("printPageLabel"));
    QVERIFY(pageLabel);
    QVERIFY2(preview->geometry().bottom() < pageLabel->geometry().top(),
             "Print navigation overlaps the preview at the selected dialog size");
    pages->setText(QStringLiteral("10001"));
    QTRY_VERIFY(!confirm->isEnabled());
    QVERIFY(!preview->isReady());
    inspect(dialog, QStringLiteral("Print invalid page selection"));

    // Small source pages produce automatic percentages wider than the custom range.
    const QString tinyPath = profile_.filePath(QStringLiteral("tiny-print-page.pdf"));
    {
        QPdfWriter writer(tinyPath);
        writer.setResolution(72);
        writer.setPageSize(QPageSize(QSizeF(10, 16), QPageSize::Point));
        writer.setPageMargins(QMarginsF());
        QPainter painter(&writer);
        QVERIFY(painter.isActive());
        painter.fillRect(QRectF(0, 0, 10, 16), Qt::red);
        QVERIFY(painter.end());
    }
    auto tinyDocument = engine.openDocument(tinyPath);
    QVERIFY(tinyDocument);
    QPrinter tinyPrinter;
    tinyPrinter.setOutputFormat(QPrinter::PdfFormat);
    tinyPrinter.setPageSize(QPageSize(QPageSize::A4));
    PrintDialog tiny(&tinyPrinter, &engine, tinyDocument.get(), 0, QPageLayout::Portrait,
                     1, QStringLiteral("tiny-print-page"));
    auto *percent = tiny.findChild<QSpinBox *>(QStringLiteral("printScalePercent"));
    QVERIFY(percent);
    QVERIFY(percent->value() > 1000);
    inspect(tiny, QStringLiteral("Print large automatic percentage"));

    // Print found the selected printer gone, as when it left the network. A CUPS name
    // has no spaces to wrap at, so it can only be shortened.
    const QString gone = QStringLiteral("HP_Color_LaserJet_Pro_MFP_M479fdw_Second_Floor");
    QPrinter gonePrinter;
    gonePrinter.setOutputFormat(QPrinter::PdfFormat);
    gonePrinter.setPageSize(QPageSize(QPageSize::A4));
    PrintDialog goneDialog(&gonePrinter, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        QStringLiteral("structural-engineering-report"), nullptr, {},
        mervin::printing::PrinterList{{{gone, QString(), QPrinterInfo()},
                                       {QStringLiteral("Office test printer"), QString(),
                                        QPrinterInfo()}},
                                      gone},
        [](const QPrinter &, const QString &) { return false; });
    auto *goneToFile = goneDialog.findChild<QCheckBox *>(QStringLiteral("printToFile"));
    auto *goneConfirm = goneDialog.findChild<QPushButton *>(QStringLiteral("printConfirm"));
    auto *gonePreview = goneDialog.findChild<mervin::PrintPreviewWidget *>();
    QVERIFY(goneToFile && goneConfirm && gonePreview);
    goneDialog.setAttribute(Qt::WA_DontShowOnScreen);
    goneDialog.show();
    goneToFile->setChecked(false);
    QTRY_VERIFY(goneConfirm->isEnabled());
    goneConfirm->click();
    const QStringList noticeParts =
        PrintDialog::tr("The printer %1 is no longer available.").split(QStringLiteral("%1"));
    QCOMPARE(noticeParts.size(), 2);
    QVERIFY(gonePreview->message().startsWith(noticeParts.first() + QChar(0x2068)));
    QVERIFY(gonePreview->message().endsWith(QChar(0x2069) + noticeParts.last()));
    inspect(goneDialog, QStringLiteral("Print selected printer no longer available"));
    // The preview paints its message centred and wrapped inside a 20-pixel margin.
    const QRect messageArea = gonePreview->rect().adjusted(20, 20, -20, -20);
    const QRect messageNeeds = gonePreview->fontMetrics().boundingRect(
        messageArea, Qt::AlignCenter | Qt::TextWordWrap, gonePreview->message());
    QVERIFY2(messageArea.contains(messageNeeds),
             "The printer notice does not fit the print preview");

    // The chosen printer's settings have not arrived yet, and the preview says so. The
    // preparation never answers here.
    QPrinter waitingPrinter;
    waitingPrinter.setOutputFormat(QPrinter::PdfFormat);
    waitingPrinter.setPageSize(QPageSize(QPageSize::A4));
    PrintDialog::PrinterPreparer neverAnswers;
    neverAnswers.start = [](const QString &, std::optional<QPrinterInfo>, QPointer<QObject>,
                            mervin::printing::PasswordAnswer,
                            std::function<void(std::shared_ptr<PrintDialog::Preparation>)>) {};
    const QString office = QStringLiteral("Office test printer");
    PrintDialog waitingDialog(&waitingPrinter, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        QStringLiteral("structural-engineering-report"), nullptr, {},
        mervin::printing::PrinterList{{{office, QString(), QPrinterInfo()},
                                       {gone, QString(), QPrinterInfo()}},
                                      office},
        [office](const QPrinter &printer, const QString &name) {
            return printer.outputFormat() == QPrinter::PdfFormat && name == office;
        },
        {}, [](const QString &) { return QPrinterInfo(); }, neverAnswers);
    auto *waitingToFile = waitingDialog.findChild<QCheckBox *>(QStringLiteral("printToFile"));
    auto *waitingPrinters = waitingDialog.findChild<QComboBox *>(QStringLiteral("printPrinter"));
    auto *waitingPreview = waitingDialog.findChild<mervin::PrintPreviewWidget *>();
    QVERIFY(waitingToFile && waitingPrinters && waitingPreview);
    waitingDialog.setAttribute(Qt::WA_DontShowOnScreen);
    waitingDialog.show();
    waitingToFile->setChecked(false);
    waitingPrinters->setCurrentIndex(waitingPrinters->findData(gone));
    QTRY_VERIFY(waitingPreview->message().contains(gone.left(10)));
    inspect(waitingDialog, QStringLiteral("Print waiting for the printer's settings"));
    const QRect waitingArea = waitingPreview->rect().adjusted(20, 20, -20, -20);
    QVERIFY2(waitingArea.contains(waitingPreview->fontMetrics().boundingRect(
                 waitingArea, Qt::AlignCenter | Qt::TextWordWrap, waitingPreview->message())),
             "The waiting notice does not fit the print preview");

    QList<std::function<void()>> pending;
    mervin::printing::PrinterPreparation preparation({
        [] { return std::optional<mervin::printing::PrinterList>(); },
        {},
        [&pending](std::function<void()> work) { pending.append(std::move(work)); }
    });
    PrintDialog loading(nullptr, &engine, document.get(), 0, QPageLayout::Portrait, 1,
        QStringLiteral("structural-engineering-report"), nullptr, {},
        mervin::printing::PrinterList{{{office, {}, std::nullopt}}, office},
        {}, {}, {}, {}, &preparation);
    loading.setAttribute(Qt::WA_DontShowOnScreen);
    loading.show();
    auto *paper = loading.findChild<QComboBox *>(QStringLiteral("printPaperSize"));
    auto *checking = loading.findChild<mervin::PrintPreviewWidget *>();
    QVERIFY(paper && checking);
    QCOMPARE(paper->currentText(), PrintDialog::tr("Loading…"));
    inspect(loading, QStringLiteral("Print loading paper sizes"));
    QVERIFY(!pending.isEmpty());
    pending.takeFirst()();
    QTRY_COMPARE(checking->message(), PrintDialog::tr("Could not check the printer list."));
    inspect(loading, QStringLiteral("Print unable to check printer list"));
    const QRect checkArea = checking->rect().adjusted(20, 20, -20, -20);
    QVERIFY(checkArea.contains(checking->fontMetrics().boundingRect(
        checkArea, Qt::AlignCenter | Qt::TextWordWrap, checking->message())));

    // The print job found the queue gone. Its message box shows the name as this does.
    QMessageBox printerGone(QMessageBox::Warning, MainWindow::tr("Print"), QString(),
                            QMessageBox::Ok);
    mervin::setTextWithName(printerGone, PrintDialog::tr("The printer %1 is no longer available."),
                            gone);
    inspect(printerGone, QStringLiteral("Print job printer no longer available"));
    // A name wider than the screen is shortened, keeping both ends.
    QMessageBox printerGoneLong(QMessageBox::Warning, MainWindow::tr("Print"), QString(),
                                QMessageBox::Ok);
    mervin::setTextWithName(printerGoneLong,
                            PrintDialog::tr("The printer %1 is no longer available."),
                            gone.repeated(5));
    QVERIFY(printerGoneLong.text().contains(QStringLiteral("HP_Color")));
    QVERIFY(printerGoneLong.text().contains(QStringLiteral("Second_Floor")));
    inspect(printerGoneLong, QStringLiteral("Print job printer with a very long name"));

    QMessageBox warning(QMessageBox::Warning, MainWindow::tr("Print"),
        MainWindow::tr("Could not finish the print job.") + QStringLiteral("\n\n")
            + MainWindow::tr("Pages sent to the printer may already have printed."),
        QMessageBox::Ok);
    inspect(warning, QStringLiteral("Native print submission warning"));
}

/// Checks Security information, retained choices and destination-consent messages in every language.
void TstTranslationLayout::security()
{
    mervin::SecurityDialog clear(plain_, mervin::QpdfService::Info{});
    inspect(clear, QStringLiteral("Security unencrypted document"));
    mervin::QpdfService::Info info;
    QCOMPARE(mervin::QpdfService().readInfo(encrypted_, QStringLiteral("secret"), info),
             mervin::QpdfService::Status::Ok);
    mervin::SecurityDialog protectedDocument(encrypted_, info);
    inspect(protectedDocument, QStringLiteral("Security restricted encrypted document"));
    // The longest summary has both limited states beside two Not allowed.
    mervin::QpdfService::Info limited;
    limited.encrypted = true;
    limited.algorithm = QStringLiteral("RC4");
    limited.keyLengthBits = 128;
    limited.revision = 3;
    limited.permissions = {false, false, false, false};
    limited.lowResolutionPrintOnly = limited.pageAssemblyOnly = true;
    mervin::SecurityDialog limitedDocument(encrypted_, limited);
    const QString summary = limitedDocument.findChild<QGroupBox *>()->findChild<QLabel *>()->text();
    QVERIFY(summary.contains(mervin::SecurityDialog::tr("Low resolution only")));
    QVERIFY(summary.contains(mervin::SecurityDialog::tr("Page assembly only")));
    // A restriction below changes what an empty owner password becomes.
    limitedDocument.findChild<QCheckBox *>(QStringLiteral("securityAllowCopy"))->setChecked(false);
    QCOMPARE(limitedDocument.findChild<QLineEdit *>(QStringLiteral("securityOwnerPassword"))
                 ->placeholderText(),
             mervin::SecurityDialog::tr("defaults to a random password"));
    inspect(limitedDocument, QStringLiteral("Security low-resolution and assembly-only permissions"));

    // The inline refusal of an owner password that repeats the open password. It
    // appears in an open dialog, which must grow to fit it.
    mervin::SecurityDialog refusal(plain_, mervin::QpdfService::Info{});
    refusal.setAttribute(Qt::WA_DontShowOnScreen);
    refusal.show();
    settle();
    refusal.findChild<QLineEdit *>(QStringLiteral("securityUserPassword"))->setText(QStringLiteral("same"));
    refusal.findChild<QLineEdit *>(QStringLiteral("securityOwnerPassword"))->setText(QStringLiteral("same"));
    refusal.findChild<QCheckBox *>(QStringLiteral("securityAllowPrint"))->setChecked(false);
    // A Save As picker here would mean the refusal failed. Close it rather than wait.
    QTimer guard;
    connect(&guard, &QTimer::timeout, &refusal, [] {
        if (auto *picker = qobject_cast<QFileDialog *>(QApplication::activeModalWidget()))
            picker->reject();
    });
    guard.start(50);
    refusal.findChild<QPushButton *>(QStringLiteral("securityEncrypt"))->click();
    guard.stop();
    auto *refused = refusal.findChild<QLabel *>(QStringLiteral("securityError"));
    QVERIFY(refused && !refused->isHidden());
    QCOMPARE(refused->text(),
             mervin::SecurityDialog::tr("Use a different owner password to restrict permissions."));
    inspect(refusal, QStringLiteral("Security refused owner password"));

    // Different passwords that agree as far as the algorithm reads them are refused with a
    // reason that names its limit.
    const QString start32 = QStringLiteral("Northwind quarterly report 2026 ");
    const QString start127 = QString(63, QChar(0xFC)) + QLatin1Char('a');
    const struct
    {
        int algorithm; // index in the algorithm list
        QString start;
        QString reason;
    } sharedStarts[] = {
        {1, start32, mervin::SecurityDialog::tr("AES-128 and RC4-128 use only the first 32 characters "
                                                "of a password. Make the two passwords differ within them.")},
        {0, start127, mervin::SecurityDialog::tr("AES-256 uses only the first 127 bytes of a password. "
                                                 "Make the two passwords differ within them.")}};
    for (const auto &shared : sharedStarts) {
        mervin::SecurityDialog sharedStart(plain_, mervin::QpdfService::Info{});
        sharedStart.setAttribute(Qt::WA_DontShowOnScreen);
        sharedStart.show();
        settle();
        sharedStart.findChild<QLineEdit *>(QStringLiteral("securityUserPassword"))
            ->setText(shared.start + QStringLiteral("read"));
        sharedStart.findChild<QLineEdit *>(QStringLiteral("securityOwnerPassword"))
            ->setText(shared.start + QStringLiteral("admin"));
        sharedStart.findChild<QComboBox *>(QStringLiteral("securityAlgorithm"))
            ->setCurrentIndex(shared.algorithm);
        sharedStart.findChild<QCheckBox *>(QStringLiteral("securityAllowPrint"))->setChecked(false);
        guard.start(50);
        sharedStart.findChild<QPushButton *>(QStringLiteral("securityEncrypt"))->click();
        guard.stop();
        auto *startRefused = sharedStart.findChild<QLabel *>(QStringLiteral("securityError"));
        QVERIFY(startRefused && !startRefused->isHidden());
        QCOMPARE(startRefused->text(), shared.reason);
        inspect(sharedStart, QStringLiteral("Security refused owner password with the same first %1")
                                 .arg(shared.algorithm == 0 ? QStringLiteral("127 bytes")
                                                            : QStringLiteral("32 characters")));
    }

    {
        // A password AES-128 cannot store is refused on its own field, which comes
        // into view with the reason although the sections were scrolled to Encrypt
        // below them.
        mervin::SecurityDialog unencodable(plain_, mervin::QpdfService::Info{});
        inspect(unencodable, QStringLiteral("Security before an unencodable open password"));
        auto *sections = unencodable.findChild<QScrollArea *>(QStringLiteral("securitySections"));
        auto *open = unencodable.findChild<QLineEdit *>(QStringLiteral("securityUserPassword"));
        QVERIFY(sections && open);
        open->setText(QStringLiteral("\u6587\u4ef6"));
        unencodable.findChild<QComboBox *>(QStringLiteral("securityAlgorithm"))->setCurrentIndex(1);
        sections->verticalScrollBar()->setValue(sections->verticalScrollBar()->maximum());
        guard.start(50);
        unencodable.findChild<QPushButton *>(QStringLiteral("securityEncrypt"))->click();
        guard.stop();
        QCOMPARE(unencodable.focusWidget(), open);
        QTRY_VERIFY(inView(unencodable, *open));
        auto *reason = unencodable.findChild<QLabel *>(QStringLiteral("securityError"));
        QVERIFY(reason && inView(unencodable, *reason));
    }

    {
        // The wheel picks another algorithm while the sections fit, but not while they
        // scroll. Qt passes only real wheel events on to the scroll area.
        mervin::SecurityDialog wheel(plain_, mervin::QpdfService::Info{});
        inspect(wheel, QStringLiteral("Security wheel over the algorithm"));
        auto *sections = wheel.findChild<QScrollArea *>(QStringLiteral("securitySections"));
        auto *algorithm = wheel.findChild<QComboBox *>(QStringLiteral("securityAlgorithm"));
        QVERIFY(sections && algorithm);
        const bool scrolls = sections->verticalScrollBar()->maximum() > 0;
        sections->verticalScrollBar()->setValue(0);
        QWheelEvent turn(QPointF(algorithm->rect().center()),
                         QPointF(algorithm->mapToGlobal(algorithm->rect().center())), QPoint(),
                         QPoint(0, -120), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
        QApplication::sendEvent(algorithm, &turn);
        QCOMPARE(algorithm->currentIndex(), scrolls ? 0 : 1);
    }

    mervin::SecurityDialog::Request choices;
    choices.output = QStringLiteral("/srv/nas/docs/chosen-encrypted-copy.pdf");
    choices.userPassword = QStringLiteral("chosen open password");
    choices.ownerPassword = QStringLiteral("chosen owner password");
    choices.algorithm = mervin::QpdfService::Algorithm::AES128;
    choices.permissions = {false, false, false, false};
    mervin::SecurityDialog failedRead(encrypted_, {},
        mervin::SecurityDialog::tr("A password is required."), choices);
    inspect(failedRead, QStringLiteral("Security failed information and retained choices"));

    const QStringList failures{
        mervin::SecurityDialog::tr("The destination changed. Try again to review it."),
        mervin::SecurityDialog::tr("Could not check the destination. Try again or choose another name."),
        mervin::SecurityDialog::tr("The operation failed.\n\n%1")
            .arg(mervin::QpdfService::tr("A password contains characters that AES-128 and "
                                         "RC4-128 cannot use. Choose AES-256."))};
    for (int index = 0; index < failures.size(); ++index) {
        QMessageBox warning(QMessageBox::Warning,
            mervin::SecurityDialog::tr("Operation failed"), failures.at(index), QMessageBox::Ok);
        inspect(warning, QStringLiteral("Security destination failure %1").arg(index));
    }
    QMessageBox replacement(QMessageBox::Question,
        mervin::SecurityDialog::tr("Document Security"), {},
        QMessageBox::Yes | QMessageBox::No);
    replacement.setTextFormat(Qt::PlainText);
    replacement.setDefaultButton(QMessageBox::No);
    replacement.ensurePolished();
    const QString name = QChar(0x2068) + mervin::elidedLabelText(replacement.fontMetrics(),
        QStringLiteral("Revision").repeated(30) + QStringLiteral(".pdf"), Qt::ElideMiddle,
        qMax(1, replacement.screen()->availableGeometry().width() / 2)) + QChar(0x2069);
    replacement.setText(mervin::SecurityDialog::tr("\"%1\" already exists. Replace it?").arg(name));
    inspect(replacement, QStringLiteral("Security replacement with long filename"));
}

/// Checks Split's replacement question and kept-file warning with a long folder and name.
void TstTranslationLayout::splitMessages()
{
    QMessageBox xfa(QMessageBox::Warning, MainWindow::tr("Split Pages"),
                    mervin::PageOps::xfaTransformationError(), QMessageBox::Ok);
    xfa.setTextFormat(Qt::PlainText);
    inspect(xfa, QStringLiteral("Split unsupported XFA form"));
    QMessageBox resourceLimit(QMessageBox::Warning, MainWindow::tr("Split Pages"),
                             mervin::qpdfWorker::failureText(), QMessageBox::Ok);
    resourceLimit.setTextFormat(Qt::PlainText);
    inspect(resourceLimit, QStringLiteral("Split resource limit"));
    // MainWindow fits the folder and the name to half the screen like this.
    const QString folder = QStringLiteral("/srv/nas/projects/")
        + QStringLiteral("Construction").repeated(12) + QStringLiteral("/drawings/issued/split");
    QMessageBox replacement(QMessageBox::Question, MainWindow::tr("Split Pages"), {},
                            QMessageBox::Yes | QMessageBox::No);
    replacement.setTextFormat(Qt::PlainText);
    replacement.setDefaultButton(QMessageBox::No);
    replacement.ensurePolished();
    const int width = qMax(1, replacement.screen()->availableGeometry().width() / 2);
    replacement.setText(mervin::fitFileSentence([](const QString &, const QString &shown) {
        return MainWindow::tr("%n file(s) in %1 already exist. Replace them?", nullptr, 12)
            .arg(shown);
    }, {}, folder, replacement.fontMetrics(), width));
    inspect(replacement, QStringLiteral("Split replacement with long folder"));
    QMessageBox kept(QMessageBox::Warning, MainWindow::tr("Split Pages"), {}, QMessageBox::Ok);
    kept.setTextFormat(Qt::PlainText);
    kept.ensurePolished();
    kept.setText(mervin::fitFileSentence([](const QString &shown, const QString &) {
        return MainWindow::tr("\"%1\" changed after Split checked it, so Split stopped "
                              "without replacing it.").arg(shown);
    }, QStringLiteral("Revision").repeated(30) + QStringLiteral("-003.pdf"), {},
        kept.fontMetrics(), width));
    inspect(kept, QStringLiteral("Split kept a changed file with a long name"));
}

void TstTranslationLayout::settings()
{
    mervin::Settings values;
    values.uiLanguage = i18n::current();
    values.annotationAuthor = QStringLiteral("Construction drawing review and approval team");
    values.ocrDefaultLanguage = QStringLiteral("chi_tra");
    SettingsDialog::UpdateInfo updates;
    updates.checkAvailable = true;
    updates.canSelfUpdate = true;
    updates.lastCheck = QDateTime(QDate(2026, 9, 28), QTime(12, 30), QTimeZone::utc());
    SettingsDialog dialog(values, updates, SettingsDialog::Page::General);
    QTRY_VERIFY(!mervin::TessdataManager::busy()); // the installed OCR languages
    const auto pages = QMetaEnum::fromType<SettingsDialog::Page>();
    for (int i = 0; i < pages.keyCount(); ++i) {
        const auto page = static_cast<SettingsDialog::Page>(pages.value(i));
        dialog.showPage(page);
        QCOMPARE(dialog.currentPage(), page);
        inspect(dialog, QStringLiteral("Settings %1").arg(QLatin1String(pages.key(i))));
        for (auto *scroll : dialog.findChildren<QScrollArea *>()) {
            if (scroll->isVisibleTo(&dialog)) {
                const QString desktop = qEnvironmentVariable("MERVIN_LAYOUT_DESKTOP");
                if (page == SettingsDialog::Page::General && !desktop.isEmpty()) {
                    if (desktop == QStringLiteral("baseline") && !minimumSize_
                        && QApplication::font().pointSizeF() == 10) {
                        QCOMPARE(scroll->verticalScrollBar()->maximum(), 0);
                        for (QGroupBox *group : scroll->widget()->findChildren<QGroupBox *>()) {
                            QVERIFY(group->isVisibleTo(&dialog));
                            QVERIFY(scroll->viewport()->rect().contains(
                                QRect(group->mapTo(scroll->viewport(), QPoint()), group->size())));
                        }
                    }
                    // Every control must remain reachable when the page scrolls.
                    for (QWidget *control : scroll->widget()->findChildren<QWidget *>()) {
                        if (!control->isVisibleTo(&dialog)
                            || !(qobject_cast<QAbstractButton *>(control)
                                 || qobject_cast<QComboBox *>(control)
                                 || qobject_cast<QSpinBox *>(control)))
                            continue;
                        // Scroll to the complete control. ensureWidgetVisible can
                        // target only an editor's cursor rectangle, leaving its
                        // outer frame partly clipped even when it is reachable.
                        const QPoint contentPosition = control->mapTo(scroll->widget(), QPoint());
                        scroll->horizontalScrollBar()->setValue(contentPosition.x());
                        scroll->verticalScrollBar()->setValue(contentPosition.y());
                        settle();
                        if (!scroll->viewport()->rect().contains(
                                QRect(control->mapTo(scroll->viewport(), QPoint()), control->size())))
                            qInfo() << control->metaObject()->className() << control->objectName()
                                    << "control" << QRect(control->mapTo(scroll->viewport(), QPoint()), control->size())
                                    << "viewport" << scroll->viewport()->rect()
                                    << "scroll" << scroll->horizontalScrollBar()->value()
                                    << scroll->horizontalScrollBar()->maximum()
                                    << scroll->verticalScrollBar()->value()
                                    << scroll->verticalScrollBar()->maximum();
                        QVERIFY2(scroll->viewport()->rect().contains(
                                     QRect(control->mapTo(scroll->viewport(), QPoint()), control->size())),
                                 qPrintable(control->objectName()));
                    }
                }
                scroll->verticalScrollBar()->setValue(scroll->verticalScrollBar()->maximum());
                inspect(dialog, QStringLiteral("Settings %1 scrolled to bottom")
                                    .arg(QLatin1String(pages.key(i))));
                scroll->verticalScrollBar()->setValue(0);
            }
        }
        if (page == SettingsDialog::Page::General) {
            auto *picker = dialog.findChild<mervin::LanguageCombo *>();
            auto *stack = dialog.findChild<QStackedWidget *>();
            auto *scroll = stack ? qobject_cast<QScrollArea *>(stack->currentWidget()) : nullptr;
            QVERIFY(picker && scroll);
            for (const auto &code : {QStringLiteral("pt_PT"), QStringLiteral("ar")}) {
                picker->setLanguage(code);
                QCOMPARE(picker->language(), code);
                inspect(dialog, QStringLiteral("Settings selected language %1").arg(code));
                const int outsidePage = dialog.width() - scroll->viewport()->width();
                const int availableWidth = dialog.screen()->availableGeometry().width() - 40;
                if (scroll->widget()->minimumSizeHint().width() + outsidePage <= availableWidth) {
                    QCOMPARE(scroll->horizontalScrollBar()->maximum(), 0);
                } else {
                    // The picker itself can be wider than the viewport at large fonts.
                    const QRect field = picker->rect();
                    for (const QPoint corner : {field.topLeft(), field.bottomRight()}) {
                        const QPoint target = picker->mapTo(scroll->widget(), corner);
                        scroll->ensureVisible(target.x(), target.y());
                        settle();
                        const QPoint visible = picker->mapTo(scroll->viewport(), corner);
                        QVERIFY(scroll->viewport()->rect().contains(visible));
                    }
                }
            }
            picker->setLanguage(values.uiLanguage);
            auto *search = dialog.findChild<QComboBox *>(QStringLiteral("recentSearchScope"));
            QVERIFY(search);
            const int previous = search->currentIndex();
            const int all = search->findData(QStringLiteral("all"));
            QVERIFY(all >= 0);
            search->setCurrentIndex(all);
            inspect(dialog, QStringLiteral("Settings recent search names and contents"));
            search->setCurrentIndex(previous);
        }
    }
    auto portableUpdates = updates;
    portableUpdates.canSelfUpdate = false;
    SettingsDialog portable(values, portableUpdates, SettingsDialog::Page::Updates);
    QTRY_VERIFY(!mervin::TessdataManager::busy());
    inspect(portable, QStringLiteral("Settings updates without automatic installation"));
    auto detectingUpdates = updates;
    detectingUpdates.ready = false;
    SettingsDialog detecting(values, detectingUpdates, SettingsDialog::Page::Updates);
    QTRY_VERIFY(!mervin::TessdataManager::busy());
    inspect(detecting, QStringLiteral("Settings waiting for update provider"));
    detecting.setUpdateInfo(updates);
    inspect(detecting, QStringLiteral("Settings update provider arrived"));
    dialog.showPage(SettingsDialog::Page::General);
    auto *duration = dialog.findChild<QSpinBox *>(QStringLiteral("unloadInactiveMinutes"));
    auto *never = dialog.findChild<QCheckBox *>(QStringLiteral("neverUnloadDocuments"));
    QVERIFY(duration && never);
    never->setChecked(true);
    inspect(dialog, QStringLiteral("Settings never unload"));
    never->setChecked(false);
    duration->findChild<QLineEdit *>()->clear();
    auto *hint = dialog.findChild<QLabel *>(QStringLiteral("unloadHint"));
    QVERIFY(hint && !hint->text().isEmpty());
    inspect(dialog, QStringLiteral("Settings invalid unload interval"));
    never->setChecked(true);

    // Exercise the actual translated save-failure message without touching a
    // profile on disk or starting the application restart path.
    connect(&dialog, &SettingsDialog::applyRequested, &dialog, [&dialog] {
        dialog.reportSaveFailure(QStringLiteral("The configuration folder could not be written. "
                                               "Check the folder permissions and try again."));
    });
    auto *buttons = dialog.findChild<QDialogButtonBox *>();
    QVERIFY(buttons && buttons->button(QDialogButtonBox::Apply));
    QVERIFY(buttons->button(QDialogButtonBox::Apply)->isEnabled());
    inspectMessage(dialog, QStringLiteral("Settings save failure"), [&] {
        buttons->button(QDialogButtonBox::Apply)->click();
    });
}

// Checks the Store message and action independently of unrelated Settings pages.
void TstTranslationLayout::storeUpdates()
{
    mervin::Settings values;
    values.uiLanguage = i18n::current();
    SettingsDialog::UpdateInfo updates;
    updates.checkAvailable = true;
    updates.storeManaged = true;
    updates.lastCheck = QDateTime(QDate(2026, 10, 20), QTime(12, 0), QTimeZone::utc());
    SettingsDialog dialog(values, updates, SettingsDialog::Page::Updates);
    QTRY_VERIFY(!mervin::TessdataManager::busy());
    inspect(dialog, QStringLiteral("Settings updates managed by Microsoft Store"));
}

// Opens the tool's actual help and context-menu widgets through Qt input events.
void TstTranslationLayout::measurePopups()
{
    const auto hideTooltip = qScopeGuard([] { QToolTip::hideText(); });
    mervin::MeasurePanel panel;
    panel.setResetVisible(true);
    panel.setMeasurements({QStringLiteral("123456.789 m²")});
    inspect(panel, QStringLiteral("Measure popup host"));
    if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
        QVERIFY(QTest::qWaitForWindowActive(&panel));
    int seen = 0;
    for (QWidget *control : panel.findChildren<QWidget *>()) {
        if (!control->isVisible() || control->toolTip().isEmpty())
            continue;
        const QPoint pos = control->rect().center();
        QTest::mouseMove(control, pos);
        settle();
        QHelpEvent help(QEvent::ToolTip, pos, control->mapToGlobal(pos));
        QApplication::sendEvent(control, &help);
        if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
            QTest::qWait(80); // Let the X server map and paint before acquiring the transient label.
        else
            settle();
        QTRY_VERIFY(QToolTip::isVisible());
        QCOMPARE(QToolTip::text(), control->toolTip());
        QPointer<QLabel> tip;
        for (QWidget *widget : QApplication::topLevelWidgets()) {
            auto *label = qobject_cast<QLabel *>(widget);
            if (label && label->isVisible() && label->windowType() == Qt::ToolTip)
                tip = label;
        }
        QVERIFY(tip);
        QCOMPARE(tip->text(), control->toolTip());
        inspectPopup(*tip, QStringLiteral("Measure tooltip %1").arg(++seen));
    }
    QVERIFY(seen > 0);
    QToolTip::hideText();
    auto *list = panel.findChild<QListWidget *>(QStringLiteral("measureList"));
    QVERIFY(list && list->count() == 1);
    const auto inspectContext = [&](QWidget &receiver, const QPoint &pos, const char *context,
                                    const QString &state) {
        bool inspected = false;
        QTimer dismiss;
        QElapsedTimer waiting;
        waiting.start();
        connect(&dismiss, &QTimer::timeout, this, [&] {
            QPointer<QMenu> menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (!menu) {
                if (waiting.elapsed() >= 5000) {
                    dismiss.stop();
                    if (QWidget *popup = QApplication::activePopupWidget())
                        popup->close();
                    if (QWidget *modal = QApplication::activeModalWidget())
                        modal->close();
                }
                return;
            }
            dismiss.stop();
            const auto close = qScopeGuard([menu] { if (menu) menu->close(); });
            if (!qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"))
                QTest::qWait(80);
            else
                settle();
            QVERIFY(menu && menu->isVisible());
            QStringList actions;
            for (QAction *action : menu->actions())
                if (!action->isSeparator())
                    actions.append(action->text());
            QCOMPARE(actions, (QStringList{QCoreApplication::translate(context, "Copy value"),
                                          QCoreApplication::translate(context, "Delete measurement")}));
            inspectPopup(*menu, state);
            inspected = true;
        });
        dismiss.start(10);
        QContextMenuEvent event(QContextMenuEvent::Mouse, pos, receiver.mapToGlobal(pos));
        QApplication::sendEvent(&receiver, &event);
        QVERIFY(inspected);
    };
    inspectContext(*list->viewport(), list->visualItemRect(list->item(0)).center(),
                   "mervin::MeasurePanel", QStringLiteral("Measure list context menu"));
    panel.hide();

    // The on-page menu has a separate translation context and a real measurement hit test.
    mervin::RenderEngine engine;
    auto document = engine.openDocument(plain_);
    QVERIFY(document);
    mervin::ViewerWidget viewer(&engine);
    viewer.setAttribute(Qt::WA_DontShowOnScreen,
                        qEnvironmentVariableIsEmpty("MERVIN_LAYOUT_DESKTOP"));
    viewer.resize(900, 650);
    viewer.show();
    viewer.setDocument(document.get());
    viewer.setZoomEaseMs(0);
    viewer.setZoomMode(mervin::ViewerWidget::ZoomMode::FitPage);
    viewer.setPageScaleOverride(0, mervin::MeasureModel::fromRatio(100));
    viewer.setMeasureMode(true);
    viewer.setMeasureSnap(false);
    settle();
    const QPoint first = viewer.viewport()->rect().center() - QPoint(40, 0);
    const QPoint second = first + QPoint(80, 0);
    QCOMPARE(viewer.pageUnder(first), 0);
    QTest::mouseClick(viewer.viewport(), Qt::LeftButton, Qt::NoModifier, first);
    QTest::mouseClick(viewer.viewport(), Qt::LeftButton, Qt::NoModifier, second);
    QVERIFY(viewer.hasMeasurements());
    inspectContext(*viewer.viewport(), first, "mervin::ViewerWidget",
                   QStringLiteral("Measure page context menu"));
}

void TstTranslationLayout::toolPanels()
{
    mervin::MeasurePanel measure;
    measure.setScaleText(QStringLiteral("1 : 1000000"));
    measure.setReadout(QStringLiteral("123456.789 m²"));
    measure.setResetVisible(true);
    measure.setMeasurements({QStringLiteral("123456.789 m²"), QStringLiteral("98765.432 mm")});
    inspect(measure, QStringLiteral("Measurement tools with reset and results"));
    const auto labels = measure.findChildren<QLabel *>(QStringLiteral("measureRowText"));
    QCOMPARE(labels.size(), 2);
    for (QLabel *label : labels)
        QVERIFY(!label->text().isEmpty());
    // Child row allocation can settle after both the immediate and deferred panel
    // fits. A later usable width must recover text elided at zero width.
    QLabel *first = labels.front();
    const int originalWidth = first->width();
    first->setFixedWidth(0);
    QTRY_VERIFY(first->text().isEmpty());
    first->setFixedWidth(originalWidth);
    QTRY_VERIFY(!first->text().isEmpty());
    mervin::AnnotPanel annotations;
    inspect(annotations, QStringLiteral("Annotation tools"));
    // The comment card of a highlight without an author: the translated
    // "Annotation" and the date head it, above the empty comment and the colours.
    mervin::AnnotPopup card;
    mervin::Annotation highlight;
    highlight.type = mervin::AnnotType::Highlight;
    highlight.color = mervin::annot::palette().front();
    highlight.modifiedMs = QDateTime(QDate(2026, 10, 12), QTime(12, 0)).toMSecsSinceEpoch();
    card.showFor(highlight);
    inspect(card, QStringLiteral("Annotation card"));
}

// Match the baseline work area in headless catalog checks. Qt's default 800 by
// 800 screen is too narrow for the columns of the large-font Arabic main menu.
// Real desktop acceptance still uses its window manager's available geometry.
int main(int argc, char **argv)
{
    const QString workingDirectory = QDir::currentPath();
    QTemporaryDir configuration;
    if (qEnvironmentVariable("QT_QPA_PLATFORM") == QStringLiteral("offscreen")) {
        if (!configuration.isValid() || !QDir::setCurrent(configuration.path()))
            return 1;
        QFile file(QStringLiteral("screen.json"));
        const QByteArray screen = R"({"windowFrameMargins": false, "screens": [
            {"name": "baseline", "x": 0, "y": 0, "width": 1536, "height": 835}]})";
        if (!file.open(QIODevice::WriteOnly) || file.write(screen) != screen.size())
            return 1;
        file.close();
        qputenv("QT_QPA_PLATFORM", "offscreen:configfile=screen.json");
    }
    QApplication app(argc, argv);
    mervin::keepWindowsOnScreen(app);
    app.setAttribute(Qt::AA_Use96Dpi, true);
    if (!QDir::setCurrent(workingDirectory))
        return 1;
    TstTranslationLayout test;
    return QTest::qExec(&test, argc, argv);
}
#include "tst_translation_layout.moc"
