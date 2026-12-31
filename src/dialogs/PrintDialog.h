#pragma once

#include "print/PrintLayout.h"
#include "print/PrintPreferences.h"
#include "print/PrintServer.h"
#include "print/PrinterPreparation.h"
#include "print/PrinterSearch.h"

#include <QDeadlineTimer>
#include <QDialog>
#include <QHash>
#include <QList>
#include <QMarginsF>
#include <QPageLayout>
#include <QPageSize>
#include <QPrinter>
#include <QPrinterInfo>
#include <QPointer>
#include <QSet>
#include <QString>

#include <functional>
#include <future>
#include <memory>
#include <optional>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QPageSize;
class QPushButton;
class QRadioButton;
class QScrollArea;
class QSpinBox;
class QTimer;

namespace mervin {
class Document;
class PrintPreviewWidget;
class RenderEngine;
}

// The document and any supplied printer must outlive this dialog. With exclusive
// preparation, supply a null printer and take the device on acceptance.
class PrintDialog : public QDialog
{
    Q_OBJECT

public:
    using PaperCapabilities = mervin::printing::PaperCapabilities;
    using PaperQuery = std::function<PaperCapabilities(const QString &)>;
    // Whether `printer` prints on the printer named `printerName`. Tests replace it, as
    // their printers do not exist.
    using PrinterCheck = std::function<bool(const QPrinter &printer, const QString &printerName)>;
    // Asks Qt to put `printer` on the printer named `printerName`, which asks the print
    // server. Tests replace it to count these requests.
    using PrinterSwitch = std::function<void(QPrinter &printer, const QString &printerName)>;
    // Reads the details of the printer named `printerName`, which asks the print server.
    // Tests replace it, as their printers do not exist, and to count these reads.
    using PrinterLookup = std::function<QPrinterInfo(const QString &printerName)>;

    // A QPrinter prepared for a printer, with the details it was built from. Null when
    // the printer could not be found, or the print server's password request was not
    // answered.
    struct Preparation
    {
        std::unique_ptr<QPrinter> printer;
        QPrinterInfo details;
    };
    // Prepares the QPrinter for a chosen printer away from the GUI thread, as building it
    // asks the print server, which for a printer it discovered on the network asks that
    // printer too.
    struct PrinterPreparer
    {
        // Prepares one for the printer `name`, from `details` when given, on another thread,
        // where `answer` answers the print server's password requests, and then calls
        // `done` on the GUI thread unless `context` is gone.
        std::function<void(const QString &name, std::optional<QPrinterInfo> details,
                           QPointer<QObject> context, mervin::printing::PasswordAnswer answer,
                           std::function<void(std::shared_ptr<Preparation>)> done)> start;

        explicit operator bool() const { return bool(start); }
    };
    // Prepares on a background thread. Use it only where Qt's print devices may be built
    // on another thread while the GUI thread uses its own, as with CUPS on Linux.
    static PrinterPreparer backgroundPreparer();

    // Supplied printers, and the default printer among them, replace the dialog's own
    // search. With exclusive preparation, pass saved choices here so the first
    // device request goes to the saved destination.
    PrintDialog(QPrinter *printer, mervin::RenderEngine *engine, mervin::Document *document,
                int rotation, QPageLayout::Orientation initialOrientation, int currentPage,
                const QString &suggestedFileName, QWidget *parent = nullptr,
                PaperQuery paperQuery = {},
                std::optional<mervin::printing::PrinterList> printers = std::nullopt,
                PrinterCheck printerCheck = {}, PrinterSwitch printerSwitch = {},
                PrinterLookup printerLookup = {}, PrinterPreparer preparer = {},
                mervin::printing::PrinterPreparation *preparation = nullptr,
                std::optional<mervin::printing::Preferences> saved = std::nullopt);

    mervin::printing::PrinterPreparation::Device takeDevice();

    // With a preparer, the QPrinter the dialog prepared for the chosen printer, which
    // replaces the one it was given. Null while the given one is in use.
    std::unique_ptr<QPrinter> takePrinter();

    // Applies a newer search to the open dialog without resizing it. Added printers
    // join the list and removed ones leave it, and when the selected printer is gone,
    // the dialog switches to the default printer, the first one left, or Print to file,
    // as choosing it by hand would. The details a list brings replace those read
    // earlier, and the selected printer's paper list changes when they give other paper
    // sizes. Without details in the list, the selected printer keeps its own and another
    // printer has them read again when it is chosen. A list with no changes changes
    // nothing shown. Until the user's first input in the dialog, and while every choice
    // is still as the dialog opened, the first search also shows what the dialog would
    // have opened with when it opened without printers, and restores the saved choices
    // when it opened without their printer. While Print or the system dialogue button is
    // handled, the newest search waits and applies only if the dialog stays open.
    void updatePrinters(const mervin::printing::PrinterList &list);
    // A search ended without a list, so the next one changes no more than any other.
    void searchEndedWithoutList();

    // Each search can wait for network discovery. On Linux it runs on another thread,
    // so a caller can construct its QPrinter in the meantime. Elsewhere, and when no
    // thread can start, it runs on the calling thread when the result is requested.
    static std::future<QList<QPrinterInfo>> findPrinters();

    // Use only on a new QPrinter. The Windows engine already resolved the default
    // form, but setPrinterName() can carry over the previous printer's form.
    static QPageSize initializePaper(QPrinter &fresh, const QPrinterInfo &info);
    static void setDefaultPaper(QPrinter &printer, const QPageSize &paper);

    // Valid after exec() == Accepted, when useSystemDialog() == false.
    QList<int> selectedPages() const { return pages_; } // 1-based, in print order
    mervin::printing::Settings printSettings() const;

    // Captures dialog choices without the output filename or computed automatic scale.
    mervin::printing::Preferences preferences() const;
    // Restores saved choices against this document and the available printers. The
    // first search after opening can restore them again (see updatePrinters()).
    void restorePreferences(const mervin::printing::Preferences &preferences);

    struct SystemHandoff
    {
        QPageSize paper;
        PaperCapabilities capabilities;
        QString windowsPrinter;

        void rememberDestination(mervin::printing::Preferences &saved, const QString &printer,
                                 bool pdf, const QPageLayout &layout,
                                 const QPageSize &reprintPaper) const;
    };

    // The caller should open the native print dialog instead of using this selection.
    bool useSystemDialog() const { return systemHandoff_.has_value(); }
    std::optional<SystemHandoff> systemHandoff() const { return systemHandoff_; }

private:
    void showEvent(QShowEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;
    void endOpening();
    void growToFitSettings();
    void accept() override;
    QList<int> resolvePages(QString *error) const;
    QPrinterInfo printerInfo(const QString &name);
    static QString printerLabel(const mervin::printing::Printer &printer);
    void applyPrinters(const mervin::printing::PrinterList &list);
    void replaceSelectedPrinter(const QString &removed);
    void takePrinterDefaults(const QPrinter &printer);
    void checkDestinations();
    void rechecked(const std::optional<mervin::printing::PrinterList> &list);
    enum class DeviceRequest { SelectPrinter, ToggleFile, SystemDialogue };
    void requestDevice(DeviceRequest request = DeviceRequest::SelectPrinter,
                       const QString &notice = {});
    void deviceUnavailable(const QString &name);
    void enablePrint(bool valid);
    void showOpenedWithPrinters(const std::optional<mervin::printing::Preferences> &saved,
                                QPrinter *fresh);
    void refreshCapabilities(const mervin::printing::Printers &printers);
    bool onPrinter(const QPrinter &printer, const QString &name) const;
    enum class Use { Ready, Failed, Waiting };
    Use useSelectedPrinter(QString *gone);
    void useSystemDialogue();
    bool waiting() const;
    void updateWaiting();
    void whenReady(std::function<void()> step);
    bool usePreparedFor(const QString &name);
    void dropDetails(const QString &name);
    void startPreparation(const QString &name);
    void prepared(const QString &name, std::shared_ptr<Preparation> result);
    bool wanted(const QString &name) const;
    void askPassword(const QString &name, const mervin::printing::PasswordRequest &request,
                     const std::shared_ptr<mervin::printing::PasswordAsk> &ask);
    void endUnwantedPassword();
    QString waitingNotice(const QString &name) const;
    QPageSize savedPrinterPaper(const mervin::printing::Preferences &saved,
                                const QPageSize &paper);
    void finishRestore(const mervin::printing::Preferences &saved, bool printerMissing);
    bool switchPrinter(const QString &name, bool again = false);
    QString printerGoneNotice(const QString &name) const;
    void showPrinterGone(const QString &name);
    void finishCommitting(bool accepted);
    void showNoPrinters();
    QPageSize selectedPrinterDefaultPageSize();
    const PaperCapabilities &selectedPaperCapabilities();
    QPageSize supportedPaperOrDefault(const QPageSize &preferred);
    void refreshDefaultPaper(const QPageSize &reported, const QPageSize &previous = {});
    void refreshPaperSizes(const QPageSize &preferred);
    void selectPaperSize(const QPageSize &size, bool keepExisting = false);
    void updatePageLayoutControls();
    void schedulePreview();
    void queuePreview(bool leading);
    bool refreshPreview();
    void updateDuplexControl();
    bool applyJobOptions(int copies, QPrinter::ColorMode colour, QPrinter::DuplexMode duplex,
                         const QPageSize &paper, QPageLayout::Orientation orientation);
    bool applyPrinterSettings(QString *error);
    QString printerSettingsError(const QPageSize &paper) const;
    void updateNavigation();

    QPrinter *printer_;
    QPrinter *given_; // non-owning
    mervin::printing::PrinterPreparation *preparation_;
    mervin::printing::PrinterPreparation::Device device_;
    QString deviceName_;
    QPageSize previousPaper_;
    QString unavailable_;
    bool checking_ = false;
    bool checkFailed_ = false;
    bool closed_ = false;
    bool previewValid_ = false;
    bool destinationChosen_ = false;
    std::optional<mervin::printing::Preferences> savedDeviceChoices_;
    bool restorePreviewPaper_ = false;
    bool paperChosen_ = false;
    bool copiesEdited_ = false;
    bool colourEdited_ = false;
    bool duplexEdited_ = false;
    // Set only with a preparer, which then puts the QPrinter on another printer.
    PrinterPreparer preparer_;
    std::unique_ptr<QPrinter> prepared_;
    QSet<QString> reread_; // printers whose details were dropped, to be prepared anew
    // The printer whose default paper waits for its details, chosen under Print to file.
    QString defaultPaperFor_;
    QSet<QString> preparing_;
    // What waits for the selected printer's QPrinter, in the order it would have run.
    std::function<void()> whenReady_;
    QTimer *waitingNotice_ = nullptr;
    bool noticeShown_ = false;
    // Print or the system dialogue button, pressed while a gone printer is asked about
    // again, goes on once the answer arrives.
    enum class Resume { None, Print, SystemDialogue } resume_ = Resume::None;
    QSet<QString> askedAgain_; // printers asked about again while Print is handled
    QString commitGone_; // the first printer Print found gone, across those answers
    bool replacing_ = false;
    // The first search found printers for a dialog that opened without them, and showing
    // what it would have opened with waits for this printer's QPrinter.
    struct OpenedWith
    {
        QString printer;
        std::optional<mervin::printing::Preferences> saved;
        mervin::printing::Preferences shown;
    };
    std::optional<OpenedWith> openedWith_;
    // The open password request of a printer that is prepared, and that printer.
    QPointer<QDialog> asking_;
    QString passwordFor_;
    int pageCount_ = 1;
    int currentPage_ = 1;
    int previewIndex_ = 0; // index into pages_, including repeated custom pages
    int customScalePercent_ = 100;
    QString suggestedFileName_;
    QPageLayout::Orientation initialOrientation_;
    QMarginsF preferredMargins_;
    QList<int> pages_;
    std::optional<SystemHandoff> systemHandoff_;
    bool printerSelectionChanged_ = false;
    bool refreshPaperMargins_ = false;
    bool previewPending_ = false;
    // Set while typed page numbers are applied, which wait for a pause before rendering.
    bool typingPages_ = false;
    // Live preview changes the printer. The system dialogue needs the saved
    // settings or printer defaults from before those edits.
    struct NativeSettings
    {
        QPageLayout layout;
        int copies = 1;
        QPrinter::ColorMode colour = QPrinter::Color;
        QPrinter::DuplexMode duplex = QPrinter::DuplexNone;
        QPrinter::PrintRange range = QPrinter::AllPages;
        int from = 1;
        int to = 1;
    } nativeSettings_;
    mervin::printing::DuplexMode duplexMode_ = mervin::printing::DuplexMode::LongSide;
    bool twoSidedRequested_ = false;
    QSet<QString> singleSidedPrinters_;
    PaperQuery paperQuery_;
    QHash<QString, PaperCapabilities> paperCapabilities_;
    QHash<QString, QPrinterInfo> printers_;
    PrinterCheck printerCheck_;
    PrinterSwitch printerSwitch_;
    PrinterLookup printerLookup_;
    QString defaultName_; // the default printer of the newest search
    QString unswitchable_; // the printer Qt last could not switch the QPrinter to
    // The choices the dialog opened with, and the saved choices restored then, until
    // the first search arrives or ends without a list, the user's first input in the
    // dialog or Print.
    struct Opening
    {
        mervin::printing::Preferences shown;
        std::optional<mervin::printing::Preferences> saved;
        bool savedPrinterMissing = false; // saved choices name a printer the list lacked
    };
    std::optional<Opening> opening_;
    // Set while Print or the system dialogue button is handled. Qt's password dialog for
    // the print server, which choosing a printer can open, and the file picker deliver
    // searches meanwhile, and the newest one waits.
    bool committing_ = false;
    std::optional<mervin::printing::PrinterList> deferred_;
    // A second press of Print right after it switched away from a gone printer is part
    // of the first, so the switch's notice is not printed past unread.
    QDeadlineTimer ignorePrintUntil_;

    QComboBox *printerCombo_ = nullptr;
    QComboBox *paperSizeCombo_ = nullptr;
    QScrollArea *settingsScroll_ = nullptr;
    QComboBox *pageLayoutCombo_ = nullptr;
    QWidget *repeatOptions_ = nullptr;
    QSpinBox *rowsSpin_ = nullptr;
    QSpinBox *columnsSpin_ = nullptr;
    QComboBox *pageOrientationCombo_ = nullptr;
    QLabel *repeatCountLabel_ = nullptr;
    QLabel *marginNote_ = nullptr;
    QRadioButton *portraitRadio_ = nullptr;
    QRadioButton *landscapeRadio_ = nullptr;
    QSpinBox *copiesSpin_ = nullptr;
    QRadioButton *allPagesRadio_ = nullptr;
    QRadioButton *currentPageRadio_ = nullptr;
    QRadioButton *rangeRadio_ = nullptr;
    QRadioButton *customRadio_ = nullptr;
    QLineEdit *customEdit_ = nullptr;
    QSpinBox *fromSpin_ = nullptr;
    QSpinBox *toSpin_ = nullptr;
    QComboBox *colorCombo_ = nullptr;
    QComboBox *qualityCombo_ = nullptr;
    QComboBox *scaleCombo_ = nullptr;
    QSpinBox *scalePercentSpin_ = nullptr;
    QComboBox *alignmentCombo_ = nullptr;
    QCheckBox *twoSidedCheck_ = nullptr;
    QCheckBox *printToFile_ = nullptr;
    mervin::PrintPreviewWidget *preview_ = nullptr;
    QTimer *previewTimer_ = nullptr;
    QLabel *pageLabel_ = nullptr;
    QLabel *paperLabel_ = nullptr;
    QPushButton *previousButton_ = nullptr;
    QPushButton *nextButton_ = nullptr;
    QPushButton *printButton_ = nullptr;
    QPushButton *systemButton_ = nullptr;
};
