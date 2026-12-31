#include "dialogs/PrintDialog.h"

#include "dialogs/LayoutMinimum.h"
#include "dialogs/PrintPasswordDialog.h"
#include "io/Background.h"
#include "print/PageRange.h"
#include "print/PrintServer.h"
#include "print/PrintPreviewWidget.h"
#include "render/Document.h"
#include "ui/Icons.h"
#include "ui/Theme.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFileDialog>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QKeySequence>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPageSize>
#include <QPaintEngine>
#include <QPrinter>
#include <QPrinterInfo>
#include <QPushButton>
#include <QRadioButton>
#include <QScopeGuard>
#include <QScreen>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QStandardPaths>
#include <QStyleOptionComboBox>
#include <QStylePainter>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <limits>
#include <system_error>
#include <utility>
#include <vector>

using mervin::printing::Alignment;
using mervin::printing::ColourMode;
using mervin::printing::PageLayoutMode;
using mervin::printing::PageOrientation;
using mervin::printing::ScaleMode;

namespace {
// The settings column fits English at this width. A longer translation widens it.
constexpr int kSettingsWidth = 390;
constexpr int kDefaultPaperSizeRole = Qt::UserRole + 1;
// How long the chosen printer's QPrinter may take before the preview says what it waits
// for. A quicker answer keeps the previous preview, without a flash.
constexpr int kWaitingNoticeMs = 300;
constexpr QPageSize::PageSizeId kCommonSizes[] = {
    QPageSize::A3, QPageSize::A4, QPageSize::A5, QPageSize::B4, QPageSize::B5,
    QPageSize::Letter, QPageSize::Legal, QPageSize::Tabloid, QPageSize::Executive,
};

// Converts saved semantic duplex choices without losing the native binding edge.
QPrinter::DuplexMode nativeDuplex(mervin::printing::DuplexMode mode)
{
    using mervin::printing::DuplexMode;
    switch (mode) {
    case DuplexMode::None: return QPrinter::DuplexNone;
    case DuplexMode::Auto: return QPrinter::DuplexAuto;
    case DuplexMode::LongSide: return QPrinter::DuplexLongSide;
    case DuplexMode::ShortSide: return QPrinter::DuplexShortSide;
    }
    return QPrinter::DuplexNone;
}

QPageSize savedPaperSize(const mervin::printing::Preferences &saved)
{
    return saved.paperMillimeters.isEmpty()
        ? QPageSize(saved.paperPoints, QPageSize::Point, QString(), QPageSize::ExactMatch)
        : mervin::printing::restoreCustomMetricPaper(saved.paperMillimeters);
}

bool samePaper(const QPageSize &current, const QPageSize &paper)
{
    // QPageSize equality includes the driver name and key but omits the Windows paper ID.
    return current == paper && current.windowsId() == paper.windowsId();
}

bool pageMatches(const QPrinter &printer, const QPageSize &paper, QPageLayout::Orientation orientation)
{
    const QPageLayout layout = printer.pageLayout();
    return layout.isValid() && layout.orientation() == orientation
        && (printer.paintEngine()->type() == QPaintEngine::Windows
                ? samePaper(layout.pageSize(), paper) : layout.pageSize().isEquivalentTo(paper));
}

bool applyPage(QPrinter &printer, const QPageSize &paper, QPageLayout::Orientation orientation,
               bool marginsMayBeStale)
{
    QPageLayout layout = printer.pageLayout();
    bool refreshMargins = false;
    if (printer.paintEngine()->type() == QPaintEngine::Windows) {
        refreshMargins = marginsMayBeStale;
        // An invalid layout can report Landscape even on a portrait device.
        if (!layout.isValid() || layout.orientation() != orientation) {
            const QMarginsF previous = layout.minimumMargins();
            printer.setPageOrientation(orientation);
            layout = printer.pageLayout();
            // Unpatched Qt updates the limits only on a paper change.
            refreshMargins = refreshMargins || layout.minimumMargins() == previous;
        }
    }
    if ((refreshMargins || !samePaper(layout.pageSize(), paper))
        && !printer.setPageSize(paper))
        return false;
    if (printer.pageLayout().orientation() != orientation)
        printer.setPageOrientation(orientation);
    return pageMatches(printer, paper, orientation);
}

bool applyMargins(QPrinter &printer, const QMarginsF &preferred, QPageLayout::Unit units)
{
    const QPageLayout current = printer.pageLayout();
    if (!current.isValid())
        return false;
    QPageLayout target = current;
    target.setUnits(units);
    if (!target.setMargins(preferred, QPageLayout::OutOfBoundsPolicy::Clamp))
        return false;
    if (current.units() == units && current.margins() == target.margins())
        return true;
    return printer.setPageMargins(target.margins(), units) && printer.pageLayout().isValid();
}

// Once keepWidth() has run, asks for no more width than it did then, so a longer name
// found later is shortened here and shown in full in the open list.
class PrinterCombo : public QComboBox
{
public:
    using QComboBox::QComboBox;

    void keepWidth()
    {
        width_ = sizeHint().width();
        minimumWidth_ = minimumSizeHint().width();
    }

    QSize sizeHint() const override
    {
        QSize size = QComboBox::sizeHint();
        if (width_ > 0)
            size.setWidth(qMin(size.width(), width_));
        return size;
    }

    QSize minimumSizeHint() const override
    {
        QSize size = QComboBox::minimumSizeHint();
        if (minimumWidth_ > 0)
            size.setWidth(qMin(size.width(), minimumWidth_));
        return size;
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QStylePainter painter(this);
        painter.setPen(palette().color(QPalette::Text));
        QStyleOptionComboBox option;
        initStyleOption(&option);
        painter.drawComplexControl(QStyle::CC_ComboBox, option);
        const int available = style()->subControlRect(QStyle::CC_ComboBox, &option,
                                                      QStyle::SC_ComboBoxEditField, this).width();
        // Styles may inset the text by up to 2 pixels on each side.
        if (fontMetrics().horizontalAdvance(option.currentText) > available)
            option.currentText = fontMetrics().elidedText(option.currentText, Qt::ElideRight,
                                                          available - 4);
        painter.drawControl(QStyle::CE_ComboBoxLabel, option);
    }

private:
    int width_ = 0;
    int minimumWidth_ = 0;
};
} // namespace

QPageSize mervin::printing::PaperCapabilities::acceptedPaper(const QPageSize &paper) const
{
    if (!paper.isValid())
        return {};
    for (const QPageSize &reported : supported) {
        if (samePaper(reported, paper))
            return reported;
    }
    for (const QPageSize &reported : supported) {
        if (reported.key() == paper.key() && reported.isEquivalentTo(paper))
            return reported;
    }
    if (supported.isEmpty() && !custom)
        return paper;
    if (!custom)
        return {};
    // Ordinary named sizes may also fit a variable-size device. A driver-specific
    // variant key, however, must be explicitly reported, even at the same dimensions.
    if (paper.id() != QPageSize::Custom && paper.key() != QPageSize(paper.id()).key())
        return {};
    const QSizeF size = paper.size(QPageSize::Point);
    const QSizeF low = minimum.size(QPageSize::Point);
    const QSizeF high = maximum.size(QPageSize::Point);
    if ((minimum.isValid() && (size.width() < low.width() || size.height() < low.height()))
        || (maximum.isValid() && (size.width() > high.width() || size.height() > high.height())))
        return {};
    return paper;
}

QPageSize mervin::printing::PaperCapabilities::defaultPaper(const QPageSize &reported,
                                                            const QPageSize &previous) const
{
    for (const QPageSize &candidate : {reported, previous, QPageSize(QPageSize::A4)}) {
        const QPageSize paper = acceptedPaper(candidate);
        if (paper.isValid())
            return paper;
    }
    return !custom && supported.size() == 1 ? supported.first() : QPageSize();
}

PrintDialog::PrintDialog(QPrinter *printer, mervin::RenderEngine *engine,
                         mervin::Document *document, int rotation,
                         QPageLayout::Orientation initialOrientation, int currentPage,
                         const QString &suggestedFileName, QWidget *parent, PaperQuery paperQuery,
                         std::optional<mervin::printing::PrinterList> available,
                         PrinterCheck printerCheck, PrinterSwitch printerSwitch,
                         PrinterLookup printerLookup, PrinterPreparer preparer,
                         mervin::printing::PrinterPreparation *preparation,
                         std::optional<mervin::printing::Preferences> saved)
    : QDialog(parent)
    , printer_(printer)
    , given_(printer)
    , preparation_(preparation)
    , preparer_(std::move(preparer))
    , pageCount_(document ? document->pageCount() : 0)
    , currentPage_(qBound(1, currentPage, qMax(1, pageCount_)))
    , suggestedFileName_(suggestedFileName)
    , initialOrientation_(initialOrientation)
    , paperQuery_(std::move(paperQuery))
    , printerCheck_(std::move(printerCheck))
    , printerSwitch_(std::move(printerSwitch))
    , printerLookup_(std::move(printerLookup))
{
    //: Dialog title.
    setWindowTitle(tr("Print"));
    setObjectName(QStringLiteral("printDialog"));

    auto *layout = new QVBoxLayout(this);
    auto *body = new QHBoxLayout;
    layout->addLayout(body, 1);

    // Keep settings reachable on short screens while the preview fits its available area.
    auto *settingsScroll = settingsScroll_ = new QScrollArea(this);
    settingsScroll->setObjectName(QStringLiteral("printSettingsScroll"));
    settingsScroll->setWidgetResizable(true);
    settingsScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    settingsScroll->setFrameShape(QFrame::NoFrame);
    settingsScroll->setFixedWidth(kSettingsWidth); // widened below if the settings need it
    auto *settings = new QWidget(settingsScroll);
    auto *settingsLayout = new QVBoxLayout(settings);
    settingsLayout->setContentsMargins(0, 0, 10, 0);
    settingsScroll->setWidget(settings);
    body->addWidget(settingsScroll);

    auto *printerBox = new QGroupBox(tr("Printer"), settings);
    auto *printerForm = new QFormLayout(printerBox);
    auto *printerCombo = new PrinterCombo(printerBox);
    printerCombo_ = printerCombo;
    printerCombo_->setObjectName(QStringLiteral("printPrinter"));
    // Include full printer names when calculating the settings column's width.
    printerCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    const mervin::printing::Printers printers = available
        ? available->printers : mervin::printing::printersFrom(QPrinterInfo::availablePrinters());
    for (const mervin::printing::Printer &found : printers) {
        if (found.info)
            printers_.insert(found.name, *found.info);
    }
    // Supplied printers come with the default printer they were found with.
    const QString currentName = printer_ && !printer_->printerName().isEmpty() ? printer_->printerName()
        : available ? available->defaultName : QPrinterInfo::defaultPrinterName();
    defaultName_ = available ? available->defaultName : currentName;
    for (const mervin::printing::Printer &found : printers) {
        printerCombo_->addItem(printerLabel(found), found.name);
        if (found.name == currentName)
            printerCombo_->setCurrentIndex(printerCombo_->count() - 1);
    }
    if (printers.isEmpty())
        showNoPrinters();
    //: Label of the printer list.
    printerForm->addRow(tr("Name:"), printerCombo_);

    paperSizeCombo_ = new QComboBox(printerBox);
    paperSizeCombo_->setObjectName(QStringLiteral("printPaperSize"));
    const QPageSize currentSize = printer_ ? printer_->pageLayout().pageSize() : QPageSize();
    for (QPageSize::PageSizeId id : kCommonSizes)
        paperSizeCombo_->addItem(QPageSize(id).name(), QVariant::fromValue(QPageSize(id)));
    selectPaperSize(currentSize);
    printerForm->addRow(tr("Paper size:"), paperSizeCombo_);

    printToFile_ = new QCheckBox(tr("Print to a PDF file instead"), printerBox);
    printToFile_->setObjectName(QStringLiteral("printToFile"));
    printToFile_->setChecked(printers.isEmpty()
                             || (printer_ && printer_->outputFormat() == QPrinter::PdfFormat));
    printToFile_->setEnabled(!printers.isEmpty());
    printerCombo_->setEnabled(!printToFile_->isChecked());
    printerForm->addRow(QString(), printToFile_);
    connect(printToFile_, &QCheckBox::toggled, printerCombo_, &QWidget::setDisabled);
    settingsLayout->addWidget(printerBox);

    // Group-box parents keep orientation and page-selection radios independent.
    auto *orientationBox = new QGroupBox(tr("Orientation"), settings);
    auto *orientationRow = new QHBoxLayout(orientationBox);
    portraitRadio_ = new QRadioButton(tr("Portrait"), orientationBox);
    portraitRadio_->setObjectName(QStringLiteral("printPortrait"));
    landscapeRadio_ = new QRadioButton(tr("Landscape"), orientationBox);
    landscapeRadio_->setObjectName(QStringLiteral("printLandscape"));
    orientationRow->addWidget(portraitRadio_);
    orientationRow->addWidget(landscapeRadio_);
    orientationRow->addStretch();
    if (initialOrientation == QPageLayout::Landscape)
        landscapeRadio_->setChecked(true);
    else
        portraitRadio_->setChecked(true);
    settingsLayout->addWidget(orientationBox);

    //: Group heading over the choice of which pages to print.
    auto *pagesBox = new QGroupBox(tr("Pages"), settings);
    auto *pagesLayout = new QVBoxLayout(pagesBox);
    // A one-page document names its page rather than a range.
    QString allLabel;
    if (pageCount_ > 1) {
        //: %1 is the document's last page.
        allLabel = tr("All pages (page 1-%1)").arg(pageCount_);
    } else {
        allLabel = tr("All pages (page 1)");
    }
    allPagesRadio_ = new QRadioButton(allLabel, pagesBox);
    allPagesRadio_->setObjectName(QStringLiteral("printAllPages"));
    allPagesRadio_->setChecked(true);
    pagesLayout->addWidget(allPagesRadio_);
    //: %1 is the page number shown in the viewer.
    currentPageRadio_ = new QRadioButton(tr("Current page (page %1)").arg(currentPage_), pagesBox);
    currentPageRadio_->setObjectName(QStringLiteral("printCurrentPage"));
    pagesLayout->addWidget(currentPageRadio_);

    auto *rangeRow = new QHBoxLayout;
    // The row reads "Pages from [first] to [last]": a radio button, a spin box,
    // a label and another spin box, so the sentence comes in two pieces.
    //: Radio button followed by a page number field, then "to" and another
    //: page number field: "Pages from [1] to [12]".
    rangeRadio_ = new QRadioButton(tr("Pages from"), pagesBox);
    rangeRadio_->setObjectName(QStringLiteral("printPageRange"));
    fromSpin_ = new QSpinBox(pagesBox);
    fromSpin_->setObjectName(QStringLiteral("printFromPage"));
    fromSpin_->setRange(1, qMax(1, pageCount_));
    fromSpin_->setValue(1);
    toSpin_ = new QSpinBox(pagesBox);
    toSpin_->setObjectName(QStringLiteral("printToPage"));
    toSpin_->setRange(1, qMax(1, pageCount_));
    toSpin_->setValue(qMax(1, pageCount_));
    mervin::Theme::useSteppedSpinBox(fromSpin_);
    mervin::Theme::useSteppedSpinBox(toSpin_);
    rangeRow->addWidget(rangeRadio_);
    rangeRow->addWidget(fromSpin_);
    //: Between the two page number fields of "Pages from [1] to [12]".
    rangeRow->addWidget(new QLabel(tr("to"), pagesBox));
    rangeRow->addWidget(toSpin_);
    rangeRow->addStretch();
    pagesLayout->addLayout(rangeRow);
    fromSpin_->setEnabled(false);
    toSpin_->setEnabled(false);
    connect(rangeRadio_, &QRadioButton::toggled, fromSpin_, &QWidget::setEnabled);
    connect(rangeRadio_, &QRadioButton::toggled, toSpin_, &QWidget::setEnabled);
    connect(fromSpin_, &QSpinBox::valueChanged, this, [this](int value) {
        if (value > toSpin_->value())
            toSpin_->setValue(value);
    });
    connect(toSpin_, &QSpinBox::valueChanged, this, [this](int value) {
        if (value < fromSpin_->value())
            fromSpin_->setValue(value);
    });

    auto *customRow = new QHBoxLayout;
    //: Page selection option: print the pages typed in the field next to it.
    customRadio_ = new QRadioButton(tr("Custom", "page selection"), pagesBox);
    customRadio_->setObjectName(QStringLiteral("printCustomPages"));
    customEdit_ = new QLineEdit(pagesBox);
    customEdit_->setObjectName(QStringLiteral("printPages"));
    customEdit_->setPlaceholderText(tr("e.g. 1-3, 5, 8-10"));
    customRow->addWidget(customRadio_);
    customRow->addWidget(customEdit_, 1);
    pagesLayout->addLayout(customRow);
    connect(customEdit_, &QLineEdit::textEdited, this, [this] {
        typingPages_ = true;
        customRadio_->setChecked(true);
    });
    settingsLayout->addWidget(pagesBox);

    //: Group for arranging a source PDF page on the physical printed sheet.
    auto *pageLayoutBox = new QGroupBox(tr("Page layout"), settings);
    auto *pageLayout = new QVBoxLayout(pageLayoutBox);
    pageLayoutCombo_ = new QComboBox(pageLayoutBox);
    pageLayoutCombo_->setObjectName(QStringLiteral("printPageLayout"));
    pageLayoutCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    //: Print layout option. Each selected PDF page appears once on its own sheet.
    pageLayoutCombo_->addItem(tr("One per sheet"), static_cast<int>(PageLayoutMode::Single));
    //: Print layout option. Repeat each selected PDF page in a grid on its own sheet,
    //: rather than arranging different source pages together.
    pageLayoutCombo_->addItem(tr("Repeat page"), static_cast<int>(PageLayoutMode::Repeat));
    pageLayout->addWidget(pageLayoutCombo_);
    repeatOptions_ = new QWidget(pageLayoutBox);
    auto *repeatLayout = new QVBoxLayout(repeatOptions_);
    repeatLayout->setContentsMargins(0, 0, 0, 0);
    auto *dimensions = new QWidget(repeatOptions_);
    auto *dimensionLayout = new QGridLayout(dimensions);
    dimensionLayout->setContentsMargins(0, 0, 0, 0);
    dimensionLayout->setSizeConstraint(QLayout::SetMinimumSize);
    rowsSpin_ = new QSpinBox(dimensions);
    rowsSpin_->setObjectName(QStringLiteral("printRows"));
    rowsSpin_->setRange(1, 8);
    rowsSpin_->setValue(2);
    mervin::Theme::useSteppedSpinBox(rowsSpin_);
    auto *rowsLabel = new QLabel(tr("Rows"), dimensions);
    rowsLabel->setBuddy(rowsSpin_);
    dimensionLayout->addWidget(rowsLabel, 0, 0);
    dimensionLayout->addWidget(rowsSpin_, 1, 0);
    dimensionLayout->addWidget(new QLabel(QStringLiteral("×"), dimensions), 1, 1, Qt::AlignCenter);
    columnsSpin_ = new QSpinBox(dimensions);
    columnsSpin_->setObjectName(QStringLiteral("printColumns"));
    columnsSpin_->setRange(1, 8);
    columnsSpin_->setValue(4);
    mervin::Theme::useSteppedSpinBox(columnsSpin_);
    auto *columnsLabel = new QLabel(tr("Columns"), dimensions);
    columnsLabel->setBuddy(columnsSpin_);
    dimensionLayout->addWidget(columnsLabel, 0, 2);
    dimensionLayout->addWidget(columnsSpin_, 1, 2);
    dimensionLayout->setColumnStretch(0, 1);
    dimensionLayout->setColumnStretch(2, 1);
    repeatLayout->addWidget(dimensions);
    auto *pageOrientationForm = new QFormLayout;
    pageOrientationCombo_ = new QComboBox(repeatOptions_);
    pageOrientationCombo_->setObjectName(QStringLiteral("printPageOrientation"));
    pageOrientationCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    //: Repeated-page orientation option. Keep the page's current viewer rotation.
    pageOrientationCombo_->addItem(tr("As shown"), static_cast<int>(PageOrientation::AsShown));
    pageOrientationCombo_->addItem(tr("Portrait"), static_cast<int>(PageOrientation::Portrait));
    pageOrientationCombo_->addItem(tr("Landscape"), static_cast<int>(PageOrientation::Landscape));
    //: Orientation of each repeated source page, independent of the physical paper orientation.
    pageOrientationForm->addRow(tr("Page orientation:"), pageOrientationCombo_);
    repeatLayout->addLayout(pageOrientationForm);
    repeatCountLabel_ = new QLabel(repeatOptions_);
    repeatCountLabel_->setObjectName(QStringLiteral("printRepeatCount"));
    repeatCountLabel_->setWordWrap(true);
    repeatLayout->addWidget(repeatCountLabel_);
    pageLayout->addWidget(repeatOptions_);
    settingsLayout->addWidget(pageLayoutBox);

    auto *optionsBox = new QGroupBox(tr("Options"), settings);
    auto *optionsForm = new QFormLayout(optionsBox);
    copiesSpin_ = new QSpinBox(optionsBox);
    copiesSpin_->setObjectName(QStringLiteral("printCopies"));
    copiesSpin_->setRange(1, 999);
    //: Tooltip for the Copies control, distinct from repetitions within one sheet.
    copiesSpin_->setToolTip(tr("Copies of the complete print job."));
    mervin::Theme::useSteppedSpinBox(copiesSpin_);
    optionsForm->addRow(tr("Copies:"), copiesSpin_);

    colorCombo_ = new QComboBox(optionsBox);
    colorCombo_->setObjectName(QStringLiteral("printColour"));
    //: Colour mode option: print in colour.
    colorCombo_->addItem(tr("Colour"), static_cast<int>(ColourMode::Colour));
    colorCombo_->addItem(tr("Grayscale"), static_cast<int>(ColourMode::Grayscale));
    colorCombo_->addItem(tr("Black and white"), static_cast<int>(ColourMode::BlackAndWhite));
    optionsForm->addRow(tr("Colour:"), colorCombo_);

    qualityCombo_ = new QComboBox(optionsBox);
    qualityCombo_->setObjectName(QStringLiteral("printQuality"));
    //: Print quality option. dpi is dots per inch.
    qualityCombo_->addItem(tr("Draft (150 dpi)"), 150);
    qualityCombo_->addItem(tr("Normal (300 dpi)"), 300);
    qualityCombo_->addItem(tr("High (600 dpi)"), 600);
    qualityCombo_->setCurrentIndex(1);
    optionsForm->addRow(tr("Quality:"), qualityCombo_);

    auto *scaleRow = new QHBoxLayout;
    scaleCombo_ = new QComboBox(optionsBox);
    scaleCombo_->setObjectName(QStringLiteral("printScale"));
    scaleCombo_->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    scaleCombo_->addItem(tr("Fit to page"), static_cast<int>(ScaleMode::FitToPage));
    scaleCombo_->addItem(tr("Actual size"), static_cast<int>(ScaleMode::ActualSize));
    //: Scale option: print at the percentage set next to it.
    scaleCombo_->addItem(tr("Custom", "scale"), static_cast<int>(ScaleMode::Custom));
    scalePercentSpin_ = new QSpinBox(optionsBox);
    scalePercentSpin_->setObjectName(QStringLiteral("printScalePercent"));
    scalePercentSpin_->setRange(10, 400);
    scalePercentSpin_->setValue(100);
    scalePercentSpin_->setSuffix(QStringLiteral(" %")); // a unit symbol, not translated
    mervin::Theme::useSteppedSpinBox(scalePercentSpin_);
    scalePercentSpin_->setEnabled(false);
    scaleRow->addWidget(scaleCombo_, 1);
    scaleRow->addWidget(scalePercentSpin_);
    optionsForm->addRow(tr("Scale:"), scaleRow);
    connect(scaleCombo_, &QComboBox::currentIndexChanged, this, [this] {
        const QSignalBlocker blocker(scalePercentSpin_);
        const auto mode = static_cast<ScaleMode>(scaleCombo_->currentData().toInt());
        scalePercentSpin_->setEnabled(mode == ScaleMode::Custom);
        scalePercentSpin_->setSpecialValueText(QString());
        if (mode == ScaleMode::Custom) {
            scalePercentSpin_->setRange(10, 400);
            scalePercentSpin_->setValue(customScalePercent_);
        } else if (mode == ScaleMode::ActualSize) {
            scalePercentSpin_->setValue(100);
        } else {
            scalePercentSpin_->clear();
        }
    });
    connect(scalePercentSpin_, &QSpinBox::valueChanged, this, [this](int value) {
        if (scaleCombo_->currentData().toInt() == static_cast<int>(ScaleMode::Custom))
            customScalePercent_ = value;
    });

    alignmentCombo_ = new QComboBox(optionsBox);
    alignmentCombo_->setObjectName(QStringLiteral("printAlignment"));
    alignmentCombo_->addItem(tr("Centered"), static_cast<int>(Alignment::Centered));
    alignmentCombo_->addItem(tr("Centered vertically"),
                             static_cast<int>(Alignment::CenteredVertically));
    alignmentCombo_->addItem(tr("Centered horizontally"),
                             static_cast<int>(Alignment::CenteredHorizontally));
    alignmentCombo_->addItem(tr("Top left"), static_cast<int>(Alignment::TopLeft));
    optionsForm->addRow(tr("Alignment:"), alignmentCombo_);

    twoSidedCheck_ = new QCheckBox(tr("Print on both sides"), optionsBox);
    twoSidedCheck_->setObjectName(QStringLiteral("printTwoSided"));
    if (printer_)
        takePrinterDefaults(*printer_);
    else
        updateDuplexControl();
    optionsForm->addRow(tr("Two-sided:"), twoSidedCheck_);
    settingsLayout->addWidget(optionsBox);
    settingsLayout->addStretch();
    // The column is fixed so the preview gets the rest. When a translation makes
    // the settings wider than it, widen it rather than clip them, keeping room for
    // the vertical scroll bar.
    settingsScroll->ensurePolished();
    const int scrollBarWidth = settingsScroll->verticalScrollBar()->sizeHint().width();
    settingsScroll->setFixedWidth(
        qMax(kSettingsWidth, settings->minimumSizeHint().width() + scrollBarWidth));

    auto *divider = new QFrame(this);
    divider->setFrameShape(QFrame::VLine);
    body->addWidget(divider);
    auto *previewColumn = new QVBoxLayout;
    body->addLayout(previewColumn, 1);
    //: Heading over the print preview.
    auto *previewTitle = new QLabel(tr("Preview"), this);
    QFont titleFont = previewTitle->font();
    titleFont.setBold(true);
    previewTitle->setFont(titleFont);
    previewTitle->setContentsMargins(8, 4, 8, 4);
    previewColumn->addWidget(previewTitle);
    preview_ = new mervin::PrintPreviewWidget(engine, document, rotation, this);
    preview_->setObjectName(QStringLiteral("printPreview"));
    preview_->setMinimumSize(300, 240);
    previewColumn->addWidget(preview_, 1);

    auto *navigation = new QHBoxLayout;
    previousButton_ = new QPushButton(this);
    previousButton_->setObjectName(QStringLiteral("printPreviousPage"));
    previousButton_->setAccessibleName(tr("Previous preview page"));
    previousButton_->setFixedSize(30, 30);
    previousButton_->setAutoDefault(false);
    mervin::icons::setButtonGlyph(previousButton_, mervin::icons::Glyph::PrevPage, 16);
    navigation->addWidget(previousButton_);
    pageLabel_ = new QLabel(this);
    pageLabel_->setObjectName(QStringLiteral("printPageLabel"));
    pageLabel_->setAlignment(Qt::AlignCenter);
    // Large page numbers and translated selection summaries may need two lines.
    pageLabel_->setWordWrap(true);
    pageLabel_->setMinimumWidth(140);
    navigation->addWidget(pageLabel_, 1);
    nextButton_ = new QPushButton(this);
    nextButton_->setObjectName(QStringLiteral("printNextPage"));
    nextButton_->setAccessibleName(tr("Next preview page"));
    nextButton_->setFixedSize(30, 30);
    nextButton_->setAutoDefault(false);
    mervin::icons::setButtonGlyph(nextButton_, mervin::icons::Glyph::NextPage, 16);
    navigation->addWidget(nextButton_);
    previewColumn->addLayout(navigation);

    auto *previewFooter = new QVBoxLayout;
    paperLabel_ = new QLabel(this);
    paperLabel_->setObjectName(QStringLiteral("printPaperLabel"));
    paperLabel_->setWordWrap(true);
    previewFooter->addWidget(paperLabel_);
    marginNote_ = new QLabel(this);
    marginNote_->setWordWrap(true);
    marginNote_->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    previewFooter->addWidget(marginNote_);
    previewColumn->addLayout(previewFooter);

    auto *buttons = new QHBoxLayout;
    auto *systemButton = systemButton_ = new QPushButton(tr("Print using system dialogue…"), this);
    buttons->addWidget(systemButton);
    buttons->addStretch();
    auto *cancelButton = new QPushButton(tr("Cancel"), this);
    cancelButton->setObjectName(QStringLiteral("printCancel"));
    cancelButton->setAutoDefault(false);
    buttons->addWidget(cancelButton);
    //: Button: starts printing.
    printButton_ = new QPushButton(tr("Print"), this);
    printButton_->setObjectName(QStringLiteral("printConfirm"));
    printButton_->setDefault(true);
    printButton_->setEnabled(false);
    buttons->addWidget(printButton_);
    systemButton->setObjectName(QStringLiteral("printSystemDialog"));
    systemButton->setEnabled(!printers.isEmpty());
    systemButton->setAutoDefault(false);
    systemButton->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_P));
    connect(systemButton, &QPushButton::clicked, this, &PrintDialog::useSystemDialogue);
    connect(printButton_, &QPushButton::clicked, this, &PrintDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &PrintDialog::reject);
    layout->addLayout(buttons);

    previewTimer_ = new QTimer(this);
    previewTimer_->setSingleShot(true);
    previewTimer_->setInterval(100);
    connect(previewTimer_, &QTimer::timeout, this, [this] {
        if (previewPending_)
            refreshPreview();
    });
    connect(this, &QDialog::finished, previewTimer_, &QTimer::stop);
    waitingNotice_ = new QTimer(this);
    waitingNotice_->setSingleShot(true);
    waitingNotice_->setInterval(kWaitingNoticeMs);
    connect(waitingNotice_, &QTimer::timeout, this, [this] {
        if (waiting()) {
            noticeShown_ = true;
            preview_->clear(waitingNotice(printerCombo_->currentData().toString()));
        }
    });
    connect(printerCombo_, &QComboBox::currentIndexChanged, this, [this] {
        if (preparation_) {
            destinationChosen_ = true;
            printerSelectionChanged_ = true;
            if (printToFile_->isChecked()) {
                if (printer_)
                    return;
            } else {
                paperChosen_ = false;
                restorePreviewPaper_ = false;
            }
            requestDevice();
            return;
        }
        // A choice made while Print waits for an answer about a gone printer ends Print.
        if (resume_ != Resume::None && !replacing_) {
            resume_ = Resume::None;
            finishCommitting(false);
        }
        printerSelectionChanged_ = true;
        unswitchable_.clear();
        defaultPaperFor_.clear();
        updateDuplexControl();
        endUnwantedPassword();
        // QPrinter can carry the previous device's paper size across setPrinterName().
        // Select the driver's default before any refresh applies the dialog's options.
        whenReady([this] {
            printerSelectionChanged_ = true;
            // Under Print to file nothing waits for the printer, whose details may be
            // unread, and reading them here would ask the print server on this thread. The
            // paper stays, and its default applies once they arrive (see prepared()).
            const QString name = printerCombo_->currentData().toString();
            if (preparer_ && printToFile_->isChecked() && !name.isEmpty()
                && !printers_.contains(name)) {
                defaultPaperFor_ = name;
                schedulePreview();
                return;
            }
            refreshDefaultPaper(selectedPrinterDefaultPageSize(),
                                paperSizeCombo_->currentData().value<QPageSize>());
            schedulePreview();
        });
    });
    for (QComboBox *combo : {paperSizeCombo_, colorCombo_, qualityCombo_,
                            scaleCombo_, alignmentCombo_, pageOrientationCombo_})
        connect(combo, &QComboBox::currentIndexChanged, this, &PrintDialog::schedulePreview);
    for (QSpinBox *spin : {copiesSpin_, fromSpin_, toSpin_, scalePercentSpin_})
        connect(spin, &QSpinBox::valueChanged, this, &PrintDialog::schedulePreview);
    connect(pageLayoutCombo_, &QComboBox::currentIndexChanged, this, [this] {
        updatePageLayoutControls();
        schedulePreview();
    });
    for (QSpinBox *spin : {rowsSpin_, columnsSpin_}) {
        connect(spin, &QSpinBox::valueChanged, this, [this] {
            updatePageLayoutControls();
            schedulePreview();
        });
    }
    for (QRadioButton *radio : {portraitRadio_, landscapeRadio_, allPagesRadio_,
                               currentPageRadio_, rangeRadio_, customRadio_}) {
        connect(radio, &QRadioButton::toggled, this, [this](bool checked) {
            if (checked)
                schedulePreview();
        });
    }
    connect(customEdit_, &QLineEdit::textChanged, this, [this] {
        queuePreview(false);
        typingPages_ = false;
    });
    // QLineEdit emits textEdited just before textChanged, and QSpinBox applies typed
    // text from its own earlier textChanged connection. Changes made in between come
    // from typing, while arrow steps and wheel turns emit neither signal.
    for (QSpinBox *spin : {fromSpin_, toSpin_}) {
        if (auto *edit = spin->findChild<QLineEdit *>(QString(), Qt::FindDirectChildrenOnly)) {
            connect(edit, &QLineEdit::textEdited, this, [this] { typingPages_ = true; });
            connect(edit, &QLineEdit::textChanged, this, [this] { typingPages_ = false; });
        }
    }
    connect(printToFile_, &QCheckBox::toggled, this, [this](bool toFile) {
        if (preparation_) {
            destinationChosen_ = true;
            const bool returningToSavedPrinter = !toFile && savedDeviceChoices_
                && !savedDeviceChoices_->printToFile
                && savedDeviceChoices_->printerName == printerCombo_->currentData().toString();
            if (printer_ && !returningToSavedPrinter)
                restorePreviewPaper_ = false;
            requestDevice(DeviceRequest::ToggleFile);
            return;
        }
        if (resume_ != Resume::None) {
            resume_ = Resume::None;
            finishCommitting(false);
        }
        updateDuplexControl();
        endUnwantedPassword();
        whenReady([this] {
            refreshPaperSizes(paperSizeCombo_->currentData().value<QPageSize>());
            schedulePreview();
        });
    });
    connect(twoSidedCheck_, &QCheckBox::toggled, this, [this](bool checked) {
        twoSidedRequested_ = checked;
        schedulePreview();
    });
    // A paper the user picks replaces a printer's default that waits for its details.
    const auto choosePaper = [this] {
        defaultPaperFor_.clear();
        if (preparation_) {
            destinationChosen_ = true;
            paperChosen_ = true;
            restorePreviewPaper_ = false;
        }
    };
    connect(paperSizeCombo_, &QComboBox::activated, this, choosePaper);
    connect(previousButton_, &QPushButton::clicked, this, [this] {
        if (previewIndex_ > 0) {
            --previewIndex_;
            refreshPreview();
        }
    });
    connect(nextButton_, &QPushButton::clicked, this, [this] {
        if (previewIndex_ + 1 < pages_.size()) {
            ++previewIndex_;
            refreshPreview();
        }
    });

    const QRect screenArea = screen() ? screen()->availableGeometry() : QRect(0, 0, 1280, 900);
    resize(qMin(1180, screenArea.width() - 60), qMin(800, screenArea.height() - 80));
    updatePageLayoutControls();
    // The settings column has its width now. Printers found later must not widen it.
    printerCombo->keepWidth();
    if (preparation_) {
        connect(paperSizeCombo_, &QComboBox::currentIndexChanged, this, choosePaper);
        copiesSpin_->installEventFilter(this);
        connect(copiesSpin_, &QSpinBox::valueChanged, this, [this] { copiesEdited_ = true; });
        if (auto *edit = copiesSpin_->findChild<QLineEdit *>(QString(), Qt::FindDirectChildrenOnly)) {
            edit->installEventFilter(this);
            connect(edit, &QLineEdit::textEdited, this, [this] { copiesEdited_ = true; });
        }
        const auto chooseColour = [this] { colourEdited_ = true; };
        connect(colorCombo_, &QComboBox::currentIndexChanged, this, chooseColour);
        connect(colorCombo_, &QComboBox::activated, this, chooseColour);
        connect(twoSidedCheck_, &QCheckBox::toggled, this, [this] { duplexEdited_ = true; });
        connect(this, &QDialog::finished, this, [this](int result) {
            closed_ = true;
            preparation_->cancel(this);
            if (result != QDialog::Accepted) {
                printer_ = nullptr;
                device_.reset();
            }
        });
        connect(printerCombo_, &QComboBox::activated, this, [this] {
            destinationChosen_ = true;
            if (checkFailed_)
                checkDestinations();
        });
        checkDestinations();
        if (saved)
            restorePreferences(*saved);
        else
            requestDevice();
    } else {
        refreshDefaultPaper(currentSize);
        refreshPreview();
    }
    // Wrapped selection captions must not push navigation over the preview.
    mervin::followLayoutMinimum(*this, QSize(800, 480));
    if (!preparation_) {
        opening_ = Opening{preferences(), std::nullopt, false};
        // Input can reach an open list outside the dialog's widget tree.
        qApp->installEventFilter(this);
    }
}

// The first input stops a search from restoring all choices. Composing a number in
// Copies counts even before the text changes. A held key repeating, as the Ctrl+P
// that opened the dialog, and a modifier alone are no input.
bool PrintDialog::eventFilter(QObject *watched, QEvent *event)
{
    bool input = false;
    switch (event->type()) {
    case QEvent::KeyPress: {
        const auto *key = static_cast<QKeyEvent *>(event);
        switch (key->key()) {
        case Qt::Key_Shift: case Qt::Key_Control: case Qt::Key_Meta: case Qt::Key_Alt:
        case Qt::Key_AltGr: case Qt::Key_Super_L: case Qt::Key_Super_R: case Qt::Key_Hyper_L:
        case Qt::Key_Hyper_R: case Qt::Key_CapsLock: case Qt::Key_NumLock:
        case Qt::Key_ScrollLock:
            break;
        default:
            input = !key->isAutoRepeat();
        }
        break;
    }
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::Wheel:
    case QEvent::TabletPress:
    case QEvent::TouchBegin:
        input = true;
        break;
    case QEvent::InputMethod: {
        const auto *method = static_cast<QInputMethodEvent *>(event);
        input = !method->commitString().isEmpty() || !method->preeditString().isEmpty();
        if (input && preparation_ && (watched == copiesSpin_ || watched->parent() == copiesSpin_))
            copiesEdited_ = true;
        break;
    }
    default:
        break;
    }
    if (input && !preparation_) {
        for (QObject *object = watched; object; object = object->parent()) {
            // Answering the print server's password request changes nothing here.
            if (qobject_cast<mervin::PrintPasswordDialog *>(object))
                break;
            if (object == this) {
                openedWith_.reset();
                endOpening();
                break;
            }
        }
    }
    return QDialog::eventFilter(watched, event);
}

void PrintDialog::endOpening()
{
    opening_.reset();
    if (!openedWith_)
        qApp->removeEventFilter(this);
}

QString PrintDialog::printerLabel(const mervin::printing::Printer &printer)
{
    if (printer.description.isEmpty() || printer.description == printer.name)
        return printer.name;
    //: A printer in the list: %1 is its name, %2 its description.
    return tr("%1 (%2)").arg(printer.name, printer.description);
}

void PrintDialog::showNoPrinters()
{
    printerCombo_->addItem(tr("No printers available"));
}

void PrintDialog::searchEndedWithoutList()
{
    endOpening();
}

void PrintDialog::checkDestinations()
{
    checking_ = true;
    checkFailed_ = false;
    enablePrint(previewValid_);
    systemButton_->setEnabled(false);
    preparation_->recheck(this, [this](const auto &list) { rechecked(list); });
}

void PrintDialog::rechecked(const std::optional<mervin::printing::PrinterList> &list)
{
    if (closed_)
        return;
    checking_ = false;
    checkFailed_ = !list;
    if (!list) {
        if (!printToFile_->isChecked())
            refreshPreview();
        else
            enablePrint(previewValid_);
        return;
    }

    const QString previous = printerCombo_->currentData().toString();
    const bool wasFile = printToFile_->isChecked();
    defaultName_ = list->defaultName;
    {
        const QSignalBlocker names(printerCombo_), file(printToFile_);
        applyPrinters(*list);
        const auto &saved = savedDeviceChoices_;
        const QString wanted = destinationChosen_ ? previous
            : saved && printerCombo_->findData(saved->printerName) >= 0 ? saved->printerName
                                                                        : defaultName_;
        int index = printerCombo_->findData(wanted);
        if (index < 0)
            index = printerCombo_->findData(defaultName_);
        printerCombo_->setCurrentIndex(qMax(0, index));
        const bool toFile = list->printers.isEmpty()
            || (destinationChosen_ ? wasFile : saved && saved->printToFile);
        printToFile_->setChecked(toFile);
        printerCombo_->setEnabled(!toFile);
        updateDuplexControl();
    }
    const QString selected = printerCombo_->currentData().toString();
    const bool toFile = printToFile_->isChecked();
    if (wasFile != toFile || (!toFile && previous != selected)) {
        if (!wasFile && destinationChosen_ && previous != selected) {
            unavailable_ = previous;
            printerSelectionChanged_ = true;
        }
        requestDevice();
    } else {
        systemButton_->setEnabled(printer_ && !selected.isEmpty());
        if (!previewValid_ && !previewPending_)
            refreshPreview();
        else
            enablePrint(previewValid_);
    }
}

void PrintDialog::enablePrint(bool valid)
{
    previewValid_ = valid;
    printButton_->setEnabled(valid && !checking_ && (!checkFailed_ || printToFile_->isChecked()));
}

void PrintDialog::requestDevice(DeviceRequest request, const QString &notice)
{
    const bool pdf = printToFile_->isChecked() && request != DeviceRequest::SystemDialogue;
    const QString name = pdf ? QString() : printerCombo_->currentData().toString();
    const bool reuse = device_ && deviceName_ == name;
    if (device_)
        previousPaper_ = paperSizeCombo_->currentData().value<QPageSize>();
    if (!pdf && checkFailed_)
        checkDestinations();
    auto apply = [this, name, request, pdf, reuse, notice](
                     mervin::printing::PrinterPreparation::Device ready) {
        if (closed_)
            return;
        if (!ready->printer || (pdf ? ready->printer->outputFormat() != QPrinter::PdfFormat
                                    : !onPrinter(*ready->printer, name))) {
            deviceUnavailable(name);
            return;
        }
        device_ = std::move(ready);
        deviceName_ = name;
        printer_ = device_->printer.get();
        if (unavailable_ == name)
            unavailable_.clear();
        paperSizeCombo_->setEnabled(true);
        systemButton_->setEnabled(!checking_ && !checkFailed_
                                  && !printerCombo_->currentData().toString().isEmpty());
        if (!pdf && !reuse)
            singleSidedPrinters_.remove(name);
        updateDuplexControl();
        if (!pdf && !savedDeviceChoices_) {
            const QSignalBlocker copies(copiesSpin_), colour(colorCombo_);
            takePrinterDefaults(*printer_);
        } else if (!reuse && (!pdf || restorePreviewPaper_ || !nativeSettings_.layout.isValid())) {
            preferredMargins_ = printer_->pageLayout().margins(QPageLayout::Point);
        }
        if (request == DeviceRequest::SystemDialogue) {
            refreshPaperSizes(previousPaper_);
            useSystemDialogue();
            return;
        }
        if (restorePreviewPaper_) {
            const auto &saved = *savedDeviceChoices_;
            finishRestore(saved, !saved.printerName.isEmpty()
                                 && printerCombo_->findData(saved.printerName) < 0);
        } else {
            if (pdf)
                refreshDefaultPaper(previousPaper_, printer_->pageLayout().pageSize());
            else if (request == DeviceRequest::ToggleFile && paperChosen_ && previousPaper_.isValid())
                refreshPaperSizes(previousPaper_);
            else
                refreshDefaultPaper(device_->defaultPaper, previousPaper_);
            refreshPreview();
        }
        if (!unavailable_.isEmpty())
            showPrinterGone(std::exchange(unavailable_, QString()));
        else if (previewValid_ && !notice.isEmpty())
            preview_->clear(notice);
    };
    if (reuse) {
        apply(std::move(device_));
        return;
    }
    printer_ = nullptr;
    device_.reset();
    if (preparation_->request(this, name, std::move(apply)))
        return;
    enablePrint(false);
    systemButton_->setEnabled(false);
    paperSizeCombo_->setEnabled(false);
    updateDuplexControl();
    if (paperSizeCombo_->currentIndex() < 0 || paperSizeCombo_->currentData().isValid()) {
        const QSignalBlocker blocked(paperSizeCombo_);
        // Keep the stock for PDF output while the disabled list shows a placeholder.
        //: Placeholder for the paper size while Mervin loads the selected printer’s settings.
        paperSizeCombo_->insertItem(0, tr("Loading…"));
        paperSizeCombo_->setCurrentIndex(0);
    }
    paperLabel_->clear();
    refreshPreview();
}

void PrintDialog::deviceUnavailable(const QString &name)
{
    if (device_)
        previousPaper_ = paperSizeCombo_->currentData().value<QPageSize>();
    printer_ = nullptr;
    device_.reset();
    enablePrint(false);
    systemButton_->setEnabled(false);
    paperSizeCombo_->setEnabled(false);
    updateDuplexControl();
    if (name.isEmpty()) {
        const QSignalBlocker blocked(paperSizeCombo_);
        paperSizeCombo_->clear();
        refreshPreview();
        return;
    }
    if (unavailable_.isEmpty())
        unavailable_ = name;
    printerSelectionChanged_ = true;
    {
        const QSignalBlocker names(printerCombo_), file(printToFile_);
        replaceSelectedPrinter(name);
        printerCombo_->setEnabled(!printToFile_->isChecked());
    }
    requestDevice();
}

mervin::printing::PrinterPreparation::Device PrintDialog::takeDevice()
{
    printer_ = nullptr;
    return std::move(device_);
}

void PrintDialog::updatePrinters(const mervin::printing::PrinterList &list)
{
    if (preparation_) {
        rechecked(list);
        return;
    }
    if (committing_) {
        deferred_ = list;
        return;
    }
    const auto closeUnwanted = qScopeGuard([this] { endUnwantedPassword(); });
    unswitchable_.clear();
    const std::optional<Opening> opening = std::exchange(opening_, std::nullopt);
    endOpening();
    const bool untouched = opening && preferences() == opening->shown;
    const bool hadPrinters = !printerCombo_->itemData(0).toString().isEmpty();
    defaultName_ = list.defaultName;
    refreshCapabilities(list.printers);
    applyPrinters(list);
    // A printer Qt could not switch to is asked about again after a new list.
    if (waiting())
        whenReady([] {});
    if (!untouched || list.printers.isEmpty())
        return;
    // The dialog may have opened from a list that lacked these printers. Show what it
    // would have opened with from this one.
    if (!hadPrinters) {
        const QString name = printerCombo_->currentData().toString();
        if (!preparer_) {
            QPrinter fresh(printerInfo(name), QPrinter::HighResolution);
            showOpenedWithPrinters(opening->saved, &fresh);
        } else {
            // Shown once the printer's new QPrinter arrives, if the user changed nothing.
            openedWith_ = OpenedWith{name, opening->saved, preferences()};
            qApp->installEventFilter(this);
            if (!preparing_.contains(name))
                startPreparation(name);
        }
    } else if (opening->saved && opening->savedPrinterMissing
             && printerCombo_->findData(opening->saved->printerName) >= 0)
        restorePreferences(*opening->saved);
}

QPageSize PrintDialog::initializePaper(QPrinter &fresh, const QPrinterInfo &info)
{
    QPageSize paper;
    if (fresh.paintEngine()->type() == QPaintEngine::Windows)
        paper = fresh.pageLayout().pageSize();
    setDefaultPaper(fresh, paper.isValid() ? paper : info.defaultPageSize());
    return fresh.pageLayout().pageSize();
}

void PrintDialog::setDefaultPaper(QPrinter &printer, const QPageSize &paper)
{
    const QPageLayout layout = printer.pageLayout();
    // Qt can leave zero margin limits for Windows forms it cannot map. It also
    // enables collation after creating the device context, pending the first reset.
    const bool initialize = printer.paintEngine()->type() == QPaintEngine::Windows
        && (layout.minimumMargins().isNull() || printer.copyCount() > 1);
    const QPageSize size = paper.isValid() ? paper : layout.pageSize();
    if (size.isValid() && (initialize || !samePaper(layout.pageSize(), size)))
        printer.setPageSize(size);
}

void PrintDialog::takePrinterDefaults(const QPrinter &printer)
{
    preferredMargins_ = printer.pageLayout().margins(QPageLayout::Point);
    nativeSettings_ = {printer.pageLayout(), printer.copyCount(), printer.colorMode(),
                       printer.duplex(), QPrinter::AllPages, 1, qMax(1, pageCount_)};
    nativeSettings_.layout.setOrientation(initialOrientation_);
    if (preparation_ && printToFile_->isChecked())
        return;
    if (!copiesEdited_)
        copiesSpin_->setValue(qMax(1, nativeSettings_.copies));
    if (!colourEdited_)
        colorCombo_->setCurrentIndex(nativeSettings_.colour == QPrinter::GrayScale ? 1 : 0);
    if (!duplexEdited_) {
        using mervin::printing::DuplexMode;
        duplexMode_ = nativeSettings_.duplex == QPrinter::DuplexAuto ? DuplexMode::Auto
            : nativeSettings_.duplex == QPrinter::DuplexShortSide ? DuplexMode::ShortSide
                                                                  : DuplexMode::LongSide;
        twoSidedRequested_ = nativeSettings_.duplex != QPrinter::DuplexNone;
    }
    updateDuplexControl();
}

// Shows what a dialog opened with the listed printers shows: the printer QPrinter
// chooses, already selected, with the defaults of a new QPrinter on it, as Print
// configures that QPrinter, and then `saved` on top.
void PrintDialog::showOpenedWithPrinters(const std::optional<mervin::printing::Preferences> &saved,
                                         QPrinter *fresh)
{
    const QPrinterInfo info = printerInfo(printerCombo_->currentData().toString());
    if (fresh)
        initializePaper(*fresh, info);
    else
        setDefaultPaper(*given_, info.defaultPageSize());
    const QPrinter &printer = fresh ? *fresh : *given_;
    {
        // One change, as restorePreferences() makes it. Half-applied defaults must not
        // reach the preview or the QPrinter.
        const QSignalBlocker copies(copiesSpin_), colour(colorCombo_), twoSided(twoSidedCheck_),
            toFile(printToFile_);
        takePrinterDefaults(printer);
        if (!saved || !saved->printToFile) {
            printToFile_->setChecked(false);
            printerCombo_->setEnabled(true);
            updateDuplexControl();
            refreshDefaultPaper(printer.pageLayout().pageSize());
        }
    }
    printerSelectionChanged_ = false;
    if (saved)
        restorePreferences(*saved);
    else
        refreshPreview();
}

// A list can bring a printer's details. Paper sizes and default paper sizes read from
// older details are read again, and the selected printer's paper list changes only when
// they differ. The
// selected printer keeps its details when the list lacks them, and another printer has
// them read again when it is chosen.
void PrintDialog::refreshCapabilities(const mervin::printing::Printers &printers)
{
    const QString selected = printerCombo_->currentData().toString();
    for (const mervin::printing::Printer &found : printers) {
        if (found.info)
            printers_.insert(found.name, *found.info);
        else if (found.name != selected)
            dropDetails(found.name);
        if (!found.info && found.name == selected)
            continue;
        if (const int index = printerCombo_->findData(found.name); index >= 0)
            printerCombo_->setItemData(index, QVariant(), kDefaultPaperSizeRole);
        if (found.name != selected) {
            paperCapabilities_.remove(found.name);
            continue;
        }
        const auto cached = paperCapabilities_.constFind(found.name);
        if (cached == paperCapabilities_.cend())
            continue;
        const PaperCapabilities old = cached.value();
        paperCapabilities_.remove(found.name);
        const PaperCapabilities &current = selectedPaperCapabilities();
        if (current == old || printToFile_->isChecked())
            continue;
        const QPageSize chosen = paperSizeCombo_->currentData().value<QPageSize>();
        const QPageSize paper = supportedPaperOrDefault(chosen);
        refreshPaperSizes(paper);
        if (!samePaper(paper, chosen))
            schedulePreview();
    }
}

void PrintDialog::applyPrinters(const mervin::printing::PrinterList &list)
{
    const mervin::printing::Printers &printers = list.printers;
    const auto listed = [&printers](const QString &name) {
        return std::ranges::any_of(printers, [&name](const auto &found) { return found.name == name; });
    };
    // The placeholder for no printers is the only item without a printer name.
    const bool hadPrinters = !printerCombo_->itemData(0).toString().isEmpty();
    bool same = hadPrinters ? printerCombo_->count() == printers.size() : printers.isEmpty();
    for (qsizetype i = 0; same && hadPrinters && i < printers.size(); ++i) {
        same = printerCombo_->itemData(int(i)).toString() == printers.at(i).name
               && printerCombo_->itemText(int(i)) == printerLabel(printers.at(i));
    }
    if (same)
        return;

    const QString selected = hadPrinters ? printerCombo_->currentData().toString() : QString();
    {
        // Removing an item before the selected one moves the selection's index.
        const QSignalBlocker blocker(printerCombo_);
        for (int i = printerCombo_->count() - 1; i >= 0; --i) {
            const QString name = printerCombo_->itemData(i).toString();
            if (name.isEmpty() ? !printers.isEmpty() : !listed(name) && name != selected) {
                printerCombo_->removeItem(i);
                dropDetails(name);
                paperCapabilities_.remove(name);
            }
        }
        int previous = -1;
        for (const mervin::printing::Printer &found : printers) {
            int index = printerCombo_->findData(found.name);
            if (index < 0) {
                index = previous + 1;
                printerCombo_->insertItem(index, printerLabel(found), found.name);
            } else if (printerCombo_->itemText(index) != printerLabel(found)) {
                printerCombo_->setItemText(index, printerLabel(found));
            }
            if (found.info)
                printers_.insert(found.name, *found.info);
            previous = index;
        }
    }
    if (!printers.isEmpty()) {
        printToFile_->setEnabled(true);
        systemButton_->setEnabled(true);
    }
    if (hadPrinters && listed(selected))
        return;
    replaceSelectedPrinter(selected);
}

// Leaves `removed` out of the list and selects the default printer, the first one left,
// or Print to file, as when a search no longer finds it.
void PrintDialog::replaceSelectedPrinter(const QString &removed)
{
    QStringList names;
    for (int i = 0; i < printerCombo_->count(); ++i) {
        const QString name = printerCombo_->itemData(i).toString();
        if (!name.isEmpty() && name != removed)
            names.append(name);
    }
    dropDetails(removed);
    paperCapabilities_.remove(removed);
    if (names.isEmpty()) {
        {
            const QSignalBlocker blocker(printerCombo_);
            printerCombo_->clear();
            for (const QString &name : printers_.keys())
                dropDetails(name);
            paperCapabilities_.clear();
            showNoPrinters();
        }
        printToFile_->setChecked(true);
        printToFile_->setEnabled(false);
        systemButton_->setEnabled(false);
        return;
    }
    const int index = printerCombo_->findData(names.contains(defaultName_) ? defaultName_
                                                                           : names.first());
    if (printToFile_->isChecked()) {
        // Print to file stays selected. Only a later native handoff uses the printer.
        const QSignalBlocker blocker(printerCombo_);
        printerCombo_->setCurrentIndex(index);
        updateDuplexControl();
        printerSelectionChanged_ = true;
    } else {
        printerCombo_->setCurrentIndex(index);
    }
    if (const int gone = printerCombo_->findData(removed); gone >= 0 && !removed.isEmpty()) {
        const QSignalBlocker blocker(printerCombo_);
        printerCombo_->removeItem(gone);
    }
}

// Print must not go to another printer than the one shown. Qt keeps a QPrinter on its
// previous printer when asked for one that no longer exists. A queue removed after the
// switch is left to the print job, which asks the print server away from the GUI thread.
bool PrintDialog::onPrinter(const QPrinter &printer, const QString &name) const
{
    if (printerCheck_)
        return printerCheck_(printer, name);
    return printer.outputFormat() == QPrinter::NativeFormat && printer.printerName() == name;
}

// Puts the QPrinter on the selected printer, or on the printer that replaces it as when a
// search no longer finds it, until one takes it or none is left. `gone` receives the first
// printer that could not be used. A printer Qt could not switch to earlier is asked about
// again, as it may be back. With a preparer, that answer and the QPrinter of a replacing
// printer can arrive later, and Print or the system dialogue button goes on then. They use
// the paper shown at the press, so a printer's default paper that still waits for its
// details is dropped.
PrintDialog::Use PrintDialog::useSelectedPrinter(QString *gone)
{
    if (preparation_) {
        const QString name = printerCombo_->currentData().toString();
        if (printer_ && !name.isEmpty() && onPrinter(*printer_, name))
            return Use::Ready;
        deviceUnavailable(name);
        return Use::Failed;
    }
    defaultPaperFor_.clear();
    for (;;) {
        const QString name = printerCombo_->currentData().toString();
        if (!preparer_) {
            if (switchPrinter(name, true))
                return Use::Ready;
        } else if (!name.isEmpty()) {
            if (usePreparedFor(name))
                return Use::Ready;
            if (preparing_.contains(name))
                return Use::Waiting;
            if (!askedAgain_.contains(name)) {
                askedAgain_.insert(name);
                startPreparation(name);
                updateWaiting();
                return Use::Waiting;
            }
        }
        if (name.isEmpty())
            return Use::Failed;
        if (gone->isEmpty())
            *gone = name;
        replacing_ = true;
        replaceSelectedPrinter(name);
        replacing_ = false;
    }
}

void PrintDialog::useSystemDialogue()
{
    if (preparation_) {
        if (closed_ || checking_ || checkFailed_ || !printer_ || committing_
            || printerCombo_->currentData().toString().isEmpty())
            return;
        if (printToFile_->isChecked() && deviceName_.isEmpty()) {
            requestDevice(DeviceRequest::SystemDialogue);
            return;
        }
    }
    // A press ignored while Print or this button waits must not take the other's turn.
    const bool resumed = resume_ == Resume::SystemDialogue;
    if (resumed)
        resume_ = Resume::None;
    if (!resumed && (committing_ || waiting()))
        return;
    endOpening();
    committing_ = true;
    if (!resumed) {
        askedAgain_.clear();
        commitGone_.clear();
    }
    bool accepted = false;
    bool later = false;
    const auto finish = qScopeGuard([this, &accepted, &later] {
        if (!later)
            finishCommitting(accepted);
    });
    // The system dialogue opens on the selected printer, or on the printer that
    // replaces it when it is gone.
    const Use use = useSelectedPrinter(&commitGone_);
    if (use == Use::Waiting) {
        resume_ = Resume::SystemDialogue;
        later = true;
        schedulePreview();
        return;
    }
    if (use == Use::Failed) {
        if (!commitGone_.isEmpty())
            showPrinterGone(std::exchange(commitGone_, QString()));
        return;
    }
    commitGone_.clear();
    // On a PDF QPrinter, which only tests let through, clearing the file name
    // would make Qt look for a printer itself.
    if (printer_->outputFormat() == QPrinter::NativeFormat)
        printer_->setOutputFileName(QString());
    const auto failed = [this](const QString &message) {
        if (preparation_ && printToFile_->isChecked()) {
            requestDevice(DeviceRequest::ToggleFile, message);
            return;
        }
        if (refreshPreview())
            preview_->clear(message);
    };
    const QPageLayout &layout = nativeSettings_.layout;
    const PaperCapabilities &capabilities = selectedPaperCapabilities();
    const QPageSize chosen = paperSizeCombo_->currentData().value<QPageSize>();
    QPageSize paper;
    if (printerSelectionChanged_) {
        paper = capabilities.defaultPaper(selectedPrinterDefaultPageSize(), chosen);
    } else if (!layout.isValid() && savedDeviceChoices_ && !savedDeviceChoices_->printToFile) {
        paper = savedPrinterPaper(*savedDeviceChoices_, savedPaperSize(*savedDeviceChoices_));
    } else {
        paper = supportedPaperOrDefault(layout.pageSize());
    }
    if (!paper.isValid())
        paper = capabilities.acceptedPaper(chosen);
    if (!paper.isValid()
        || !applyJobOptions(nativeSettings_.copies, nativeSettings_.colour,
                            nativeSettings_.duplex, paper, layout.orientation())) {
        failed(printerSettingsError(paper));
        return;
    }
    // Windows can reject a whole layout for unlisted paper, and Qt considers
    // distinct forms with the same dimensions equivalent when checking the result.
    if (!applyPage(*printer_, paper, layout.orientation(), refreshPaperMargins_)
        && (printerSelectionChanged_ || !samePaper(layout.pageSize(), paper)
            || !printer_->setPageLayout(layout)
            || !pageMatches(*printer_, paper, layout.orientation()))) {
        failed(printerSettingsError(paper));
        return;
    }
    refreshPaperMargins_ = false;
    if (!printerSelectionChanged_) {
        const bool fullPage = layout.mode() == QPageLayout::FullPageMode;
        if (printer_->fullPage() != fullPage)
            printer_->setFullPage(fullPage);
    }
    const bool useSavedMargins = !printerSelectionChanged_ && layout.isValid();
    const QMarginsF margins = useSavedMargins ? layout.margins() : preferredMargins_;
    const auto units = useSavedMargins ? layout.units() : QPageLayout::Point;
    if (!applyMargins(*printer_, margins, units)) {
        failed(tr("The selected paper size cannot use these printer margins."));
        return;
    }
    printer_->setFromTo(nativeSettings_.from, nativeSettings_.to);
    printer_->setPrintRange(nativeSettings_.range);
    const QString windowsPrinter = printer_->paintEngine()->type() == QPaintEngine::Windows
        ? printerCombo_->currentData().toString() : QString();
    systemHandoff_ = SystemHandoff{paper, capabilities, windowsPrinter};
    accepted = true;
    QDialog::accept();
}

// Whether the selected printer's QPrinter is still to come, which the dialog's choices
// that need it wait for. Not for a printer that could not be found, whose choices use the
// previous QPrinter until Print asks again, as without a preparer.
bool PrintDialog::waiting() const
{
    if (preparation_)
        return !printer_;
    if (!preparer_ || printToFile_->isChecked())
        return false;
    const QString name = printerCombo_->currentData().toString();
    if (name.isEmpty())
        return false;
    if (!reread_.contains(name)
        && (onPrinter(*printer_, name) || onPrinter(*given_, name)
            || (prepared_ && onPrinter(*prepared_, name))))
        return false;
    return name != unswitchable_ || preparing_.contains(name);
}

// Runs `step` now, or once the selected printer's QPrinter has arrived, after the steps
// that already wait. When nothing waits any more, as after a choice of Print to file or of
// a printer whose QPrinter is there, the steps that waited run first.
void PrintDialog::whenReady(std::function<void()> step)
{
    if (!waiting()) {
        const auto waited = std::exchange(whenReady_, nullptr);
        updateWaiting();
        if (waited)
            waited();
        step();
        return;
    }
    if (whenReady_) {
        whenReady_ = [first = std::move(whenReady_), then = std::move(step)] {
            first();
            then();
        };
    } else {
        whenReady_ = std::move(step);
    }
    updateWaiting();
    schedulePreview();
}

// Starts preparing the selected printer's QPrinter when it waits for one, and shows the
// waiting: the paper sizes and the system dialogue button wait at once, the notice in the
// preview only once the answer is late, so a quick one shows no flash.
void PrintDialog::updateWaiting()
{
    const bool wait = waiting();
    if (wait) {
        const QString name = printerCombo_->currentData().toString();
        if (!preparing_.contains(name))
            startPreparation(name);
        if (noticeShown_)
            preview_->clear(waitingNotice(name));
        else if (!waitingNotice_->isActive())
            waitingNotice_->start();
    } else {
        waitingNotice_->stop();
        noticeShown_ = false;
    }
    paperSizeCombo_->setEnabled(!wait);
    systemButton_->setEnabled(!wait && !printerCombo_->itemData(0).toString().isEmpty());
}

// Forgets the details read for `name`, a printer that is not selected. With a preparer,
// choosing it again prepares a new QPrinter for it, which reads its details again on that
// thread, as without a preparer they are read again on this one.
void PrintDialog::dropDetails(const QString &name)
{
    printers_.remove(name);
    singleSidedPrinters_.remove(name);
    if (preparer_)
        reread_.insert(name);
}

// Puts the QPrinter on `name` when the given or the prepared one prints on it. Asks nobody.
bool PrintDialog::usePreparedFor(const QString &name)
{
    if (reread_.contains(name))
        return false;
    for (QPrinter *candidate : {printer_, given_, prepared_.get()}) {
        if (candidate && onPrinter(*candidate, name)) {
            printer_ = candidate;
            return true;
        }
    }
    return false;
}

void PrintDialog::startPreparation(const QString &name)
{
    preparing_.insert(name);
    const auto known = printers_.constFind(name);
    std::optional<QPrinterInfo> details;
    if (known != printers_.cend() && !known->isNull())
        details = *known;
    const QPointer<PrintDialog> self(this);
    // On the preparing thread: the request goes to this dialog, which asks while it still
    // waits for this printer. A dialog that is gone drops it, which refuses it.
    auto answer = [self, name](const mervin::printing::PasswordRequest &request) {
        return mervin::printing::PasswordAsk::wait(
            [&](std::shared_ptr<mervin::printing::PasswordAsk> ask) {
                mervin::background::post(self, [self, name, request, ask = std::move(ask)] {
                    if (self)
                        self->askPassword(name, request, ask);
                });
            });
    };
    preparer_.start(name, details, this, std::move(answer),
                    [self, name](std::shared_ptr<Preparation> result) {
        if (self)
            self->prepared(name, std::move(result));
    });
}

// A QPrinter prepared for `name` arrived. It changes nothing unless `name` is still the
// selected printer, and Print to file is not selected (see wanted()). Otherwise it is
// dropped, and choosing that printer again prepares another. The default paper of a
// printer chosen under Print to file, which waits for its details, applies only once they
// arrive here with Print to file no longer selected.
void PrintDialog::prepared(const QString &name, std::shared_ptr<Preparation> result)
{
    preparing_.remove(name);
    const bool opened = openedWith_ && openedWith_->printer == name;
    if (!wanted(name)) {
        if (opened) {
            openedWith_.reset();
            endOpening();
        }
        // Print or the system dialogue button waits for no other answer, so it ends.
        if (resume_ != Resume::None
            && !preparing_.contains(printerCombo_->currentData().toString())) {
            resume_ = Resume::None;
            finishCommitting(false);
        }
        return;
    }
    // Details read now replace none read before, as when an earlier preparation of the
    // printer failed.
    const bool replace = printers_.contains(name) && printers_.value(name).isNull()
                         && !result->details.isNull();
    if (!printers_.contains(name))
        printers_.insert(name, result->details);
    reread_.remove(name);
    const bool usable = result->printer && onPrinter(*result->printer, name);
    if (usable) {
        prepared_ = std::move(result->printer);
        printer_ = prepared_.get();
        if (unswitchable_ == name)
            unswitchable_.clear();
    } else {
        unswitchable_ = name;
    }
    // With the QPrinter in place nothing waits any more, so no refresh here starts another
    // preparation. The paper sizes and default paper read from the missing details are read
    // again, as a list with new details does. A paper the printer does not offer ends a
    // Print that waited, so the change shows first.
    if (replace) {
        const QPageSize chosen = paperSizeCombo_->currentData().value<QPageSize>();
        refreshCapabilities({{name, QString(), result->details}});
        const QPageSize now = paperSizeCombo_->currentData().value<QPageSize>();
        if (resume_ != Resume::None && !(now == chosen)) {
            resume_ = Resume::None;
            finishCommitting(false);
        }
    }
    if (opened) {
        const OpenedWith shown = *std::exchange(openedWith_, std::nullopt);
        endOpening();
        // Only while the user has changed nothing since the search, as the search did.
        // Without a QPrinter for the printer, the defaults come from the given one, and the
        // saved choices still apply.
        if (preferences() == shown.shown)
            showOpenedWithPrinters(shown.saved, usable ? printer_ : nullptr);
        return;
    }
    // While the user picked no other paper or printer and pressed neither Print nor the
    // system dialogue button since the choice, which is when it would have applied.
    if (defaultPaperFor_ == name && !printToFile_->isChecked()
        && !printers_.value(name).isNull()) {
        defaultPaperFor_.clear();
        refreshDefaultPaper(selectedPrinterDefaultPageSize(),
                            paperSizeCombo_->currentData().value<QPageSize>());
    }
    updateWaiting();
    if (auto step = std::exchange(whenReady_, nullptr))
        step();
    // Print and the system dialogue button take resume_ themselves.
    switch (resume_) {
    case Resume::Print:
        accept();
        break;
    case Resume::SystemDialogue:
        useSystemDialogue();
        break;
    case Resume::None:
        schedulePreview();
        break;
    }
}

// Whether a QPrinter prepared for `name` is still of use: `name` is the selected printer,
// and Print to file is not selected unless the first search's showing or Print or the
// system dialogue button waits for it.
bool PrintDialog::wanted(const QString &name) const
{
    return printerCombo_->currentData().toString() == name
           && (!printToFile_->isChecked() || (openedWith_ && openedWith_->printer == name)
               || resume_ != Resume::None);
}

// The print server asks for a password while `name`'s QPrinter is prepared. Asks in a
// dialog over this one, but only while it still waits for that printer, and refuses
// otherwise. Another request of the same preparation after Cancel is refused without
// asking (answeringPasswords()).
void PrintDialog::askPassword(const QString &name, const mervin::printing::PasswordRequest &request,
                              const std::shared_ptr<mervin::printing::PasswordAsk> &ask)
{
    if (!isVisible() || !preparing_.contains(name) || !wanted(name)) {
        ask->give(std::nullopt);
        return;
    }
    const QPointer<PrintDialog> self(this);
    const QPointer<mervin::PrintPasswordDialog> asking(
        new mervin::PrintPasswordDialog(name, request, this));
    asking->setWindowModality(Qt::WindowModal);
    asking_ = asking;
    passwordFor_ = name;
    const bool accepted = asking->exec() == QDialog::Accepted;
    std::optional<mervin::printing::Credentials> credentials;
    if (accepted && asking && self && wanted(name))
        credentials = asking->takeCredentials();
    delete asking.data(); // closing this dialog meanwhile deletes it with its parent
    ask->give(std::move(credentials));
}

// Closes an open password request, which refuses it, once its printer is no longer the
// one the dialog waits for, as after a new list or another choice.
void PrintDialog::endUnwantedPassword()
{
    if (asking_ && !wanted(passwordFor_))
        asking_->reject();
}

QString PrintDialog::waitingNotice(const QString &name) const
{
    // The preview is at least this wide, so the name fits at any dialog size.
    const QString shown = preview_->fontMetrics().elidedText(
        name, Qt::ElideMiddle, preview_->minimumWidth() - 40);
    //: Shown in the print preview area after the user chose a printer, while the print
    //: server has not yet given that printer's settings, such as its paper sizes, which
    //: can take a while for a printer on the network or a print server that does not
    //: answer. %1 is the printer's name. Print waits until then.
    return tr("Waiting for the print server to give the settings of %1.")
        .arg(QChar(0x2068) + shown + QChar(0x2069));
}

// Each failed switch asks the print server again. Retry only after a new selection,
// a new list or an explicit print request, as a missing queue can take time to confirm.
bool PrintDialog::switchPrinter(const QString &name, bool again)
{
    const bool selected = !name.isEmpty() && onPrinter(*printer_, name);
    if (!selected && (name.isEmpty() || again || name != unswitchable_)) {
        if (printerSwitch_)
            printerSwitch_(*printer_, name);
        else
            printer_->setPrinterName(name);
    }
    if (selected || onPrinter(*printer_, name)) {
        if (!selected && printer_->paintEngine()->type() == QPaintEngine::Windows)
            refreshPaperMargins_ = true;
        if (name == unswitchable_)
            unswitchable_.clear();
        return true;
    }
    unswitchable_ = name;
    return false;
}

// Shows the notice for `name` in place of the preview until the next change or Print.
void PrintDialog::showPrinterGone(const QString &name)
{
    // The switch can leave Print disabled until its preview update, which the notice
    // replaces, so validate now.
    refreshPreview();
    preview_->clear(printerGoneNotice(name));
    ignorePrintUntil_.setRemainingTime(QApplication::doubleClickInterval());
}

void PrintDialog::finishCommitting(bool accepted)
{
    committing_ = false;
    const auto list = std::exchange(deferred_, std::nullopt);
    if (list && !accepted)
        updatePrinters(*list);
}

QString PrintDialog::printerGoneNotice(const QString &name) const
{
    // The preview is at least this wide, so the name fits at any dialog size.
    const QString shown = preview_->fontMetrics().elidedText(
        name, Qt::ElideMiddle, preview_->minimumWidth() - 40);
    //: Says that a printer no longer exists, for example because it was removed or
    //: left the network. %1 is the printer's name. Shown in the print preview area
    //: after Print or the system dialogue button found it gone, when the dialog has
    //: already selected another printer, or Print to file when none is left. Also
    //: shown in a message after a print job found it gone, when nothing was printed.
    return tr("The printer %1 is no longer available.")
        .arg(QChar(0x2068) + shown + QChar(0x2069));
}

// Wait for the native frame and settings viewport before measuring their height.
// Restoring a minimized window must preserve the user's chosen size.
void PrintDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (!event->spontaneous()) {
        QTimer::singleShot(0, this, [this] {
            growToFitSettings();
            preview_->renderNow();
        });
    }
}

// Use available desktop height before scrolling without raising the scrollable
// minimum or shrinking a window the user has already enlarged.
void PrintDialog::growToFitSettings()
{
    if (!isVisible() || isMaximized() || isFullScreen() || isMinimized() || !screen())
        return;
    layout()->activate();
    QWidget *settings = settingsScroll_->widget();
    settings->layout()->activate();
    const int contentHeight = settings->hasHeightForWidth()
        ? settings->heightForWidth(settings->width()) : settings->sizeHint().height();
    const int requiredHeight = height() + contentHeight - settingsScroll_->viewport()->height();
    const int frameHeight = frameGeometry().height() - height();
    const int availableHeight = screen()->availableGeometry().height()
        - (frameHeight > 0 ? frameHeight : 60);
    const int preferredHeight = qMin(requiredHeight, availableHeight);
    if (preferredHeight > height())
        resize(width(), preferredHeight);
}

mervin::printing::Settings PrintDialog::printSettings() const
{
    mervin::printing::Settings settings;
    settings.scaleMode = static_cast<ScaleMode>(scaleCombo_->currentData().toInt());
    settings.scalePercent = customScalePercent_;
    settings.alignment = static_cast<Alignment>(alignmentCombo_->currentData().toInt());
    settings.colourMode = static_cast<ColourMode>(colorCombo_->currentData().toInt());
    settings.qualityDpi = qualityCombo_->currentData().toInt();
    settings.layoutMode = static_cast<PageLayoutMode>(pageLayoutCombo_->currentData().toInt());
    settings.rows = rowsSpin_->value();
    settings.columns = columnsSpin_->value();
    settings.pageOrientation = static_cast<PageOrientation>(pageOrientationCombo_->currentData().toInt());
    return settings;
}

void PrintDialog::SystemHandoff::rememberDestination(mervin::printing::Preferences &saved,
                                                     const QString &printer, bool pdf,
                                                     const QPageLayout &layout,
                                                     const QPageSize &reprintPaper) const
{
    QPageSize selected = layout.pageSize();
    if (!pdf && !windowsPrinter.isEmpty() && printer == windowsPrinter
        && reprintPaper.isValid() && samePaper(reprintPaper, paper)
        && capabilities.custom && capabilities.minimum.isValid()) {
        const QSize gap = capabilities.minimum.sizePoints() - selected.sizePoints();
        if (qMax(gap.width(), gap.height()) == 1 && !capabilities.acceptedPaper(selected).isValid())
            selected = paper;
    }
    saved.setDestination(printer, pdf, selected);
    saved.orientation = layout.orientation();
}

mervin::printing::Preferences PrintDialog::preferences() const
{
    using mervin::printing::PageSelection;
    mervin::printing::Preferences saved;
    saved.setDestination(printerCombo_->currentData().toString(), printToFile_->isChecked(),
                         paperSizeCombo_->currentData().value<QPageSize>());
    saved.orientation = landscapeRadio_->isChecked() ? QPageLayout::Landscape
                                                     : QPageLayout::Portrait;
    saved.pageSelection = customRadio_->isChecked() ? PageSelection::Custom
        : rangeRadio_->isChecked() ? PageSelection::Range
        : currentPageRadio_->isChecked() ? PageSelection::Current : PageSelection::All;
    saved.fromPage = fromSpin_->value();
    saved.toPage = toSpin_->value();
    saved.customPages = customEdit_->text();
    saved.copies = copiesSpin_->value();
    saved.settings = printSettings();
    saved.duplex = twoSidedCheck_->isChecked() ? duplexMode_
                                               : mervin::printing::DuplexMode::None;
    return saved;
}

void PrintDialog::restorePreferences(const mervin::printing::Preferences &saved)
{
    using mervin::printing::PageSelection;
    // Apply a complete snapshot before refreshing. Intermediate selections must not
    // reset printer paper, change range endpoints or overwrite the custom scale.
    const QList<QObject *> controls{
        printerCombo_, printToFile_, paperSizeCombo_, portraitRadio_, landscapeRadio_,
        allPagesRadio_, currentPageRadio_, rangeRadio_, customRadio_, fromSpin_, toSpin_,
        customEdit_, copiesSpin_, colorCombo_, qualityCombo_, scaleCombo_, scalePercentSpin_,
        alignmentCombo_, twoSidedCheck_, pageLayoutCombo_, rowsSpin_, columnsSpin_,
        pageOrientationCombo_};
    std::vector<QSignalBlocker> blockers;
    blockers.reserve(controls.size());
    for (QObject *control : controls)
        blockers.emplace_back(control);

    unswitchable_.clear();
    const int printerIndex = printerCombo_->findData(saved.printerName);
    const bool printerMissing = printerIndex < 0 && !saved.printerName.isEmpty();
    if (printerIndex >= 0 && printerIndex != printerCombo_->currentIndex()) {
        printerSelectionChanged_ = true;
        printerCombo_->setCurrentIndex(printerIndex);
    }
    const bool hasPrinter = !printerCombo_->currentData().toString().isEmpty();
    printToFile_->setChecked(saved.printToFile || !hasPrinter);
    printerCombo_->setEnabled(!printToFile_->isChecked());

    (saved.orientation == QPageLayout::Landscape ? landscapeRadio_ : portraitRadio_)
        ->setChecked(true);
    copiesSpin_->setValue(saved.copies);
    duplexMode_ = saved.duplex == mervin::printing::DuplexMode::None
        ? mervin::printing::DuplexMode::LongSide : saved.duplex;
    twoSidedRequested_ = saved.duplex != mervin::printing::DuplexMode::None;
    updateDuplexControl();

    const auto select = [](QComboBox *combo, int value) {
        const int index = combo->findData(value);
        if (index >= 0)
            combo->setCurrentIndex(index);
    };
    select(colorCombo_, static_cast<int>(saved.settings.colourMode));
    select(qualityCombo_, saved.settings.qualityDpi);
    select(alignmentCombo_, static_cast<int>(saved.settings.alignment));
    select(scaleCombo_, static_cast<int>(saved.settings.scaleMode));
    select(pageLayoutCombo_, static_cast<int>(saved.settings.layoutMode));
    rowsSpin_->setValue(saved.settings.rows);
    columnsSpin_->setValue(saved.settings.columns);
    select(pageOrientationCombo_, static_cast<int>(saved.settings.pageOrientation));
    updatePageLayoutControls();
    customScalePercent_ = qBound(10, saved.settings.scalePercent, 400);
    scalePercentSpin_->setSpecialValueText(QString());
    scalePercentSpin_->setRange(10, 400);
    scalePercentSpin_->setValue(printSettings().scaleMode == ScaleMode::ActualSize
                                   ? 100 : customScalePercent_);
    scalePercentSpin_->setEnabled(printSettings().scaleMode == ScaleMode::Custom);

    fromSpin_->setValue(saved.fromPage);
    toSpin_->setValue(qMax(fromSpin_->value(), saved.toPage));
    customEdit_->setText(saved.customPages);
    QRadioButton *selection = allPagesRadio_;
    switch (saved.pageSelection) {
    case PageSelection::All: break;
    case PageSelection::Current: selection = currentPageRadio_; break;
    case PageSelection::Range: selection = rangeRadio_; break;
    case PageSelection::Custom: selection = customRadio_; break;
    }
    selection->setChecked(true);
    fromSpin_->setEnabled(rangeRadio_->isChecked());
    toSpin_->setEnabled(rangeRadio_->isChecked());
    nativeSettings_.copies = copiesSpin_->value();
    nativeSettings_.colour = printSettings().colourMode == ColourMode::Colour
        ? QPrinter::Color : QPrinter::GrayScale;
    nativeSettings_.duplex = nativeDuplex(saved.duplex);
    nativeSettings_.range = saved.pageSelection == PageSelection::Range ? QPrinter::PageRange
        : saved.pageSelection == PageSelection::Current ? QPrinter::CurrentPage : QPrinter::AllPages;
    nativeSettings_.from = rangeRadio_->isChecked() ? fromSpin_->value() : 1;
    nativeSettings_.to = rangeRadio_->isChecked() ? toSpin_->value() : qMax(1, pageCount_);
    if (opening_)
        opening_ = Opening{preferences(), saved, printerMissing};
    if (preparation_) {
        nativeSettings_.layout.setOrientation(saved.orientation);
        savedDeviceChoices_ = saved;
        restorePreviewPaper_ = true;
        requestDevice();
        return;
    }
    // The paper depends on the printer's paper sizes, which can wait for its QPrinter.
    whenReady([this, saved, printerMissing] { finishRestore(saved, printerMissing); });
}

QPageSize PrintDialog::savedPrinterPaper(const mervin::printing::Preferences &saved,
                                         const QPageSize &paper)
{
    const PaperCapabilities &capabilities = selectedPaperCapabilities();
    const QString name = printerCombo_->currentData().toString();
    const bool samePrinter = !saved.printToFile && !name.isEmpty() && saved.printerName == name;
    const bool hasForm = samePrinter
        && (!saved.paperName.isEmpty() || saved.paperWindowsId > 0);
    const auto matches = [&](const QPageSize &size) {
        return size.key() == saved.paperKey && size.isEquivalentTo(paper);
    };
    const auto matchesLegacyForm = [&](const QPageSize &size) {
        if (!samePrinter || size.id() != QPageSize::Custom)
            return false;
        if (hasForm && (size.name() != saved.paperName
                        || size.windowsId() != saved.paperWindowsId))
            return false;
        // Older preferences contain Qt's standard size even when the driver reports another.
        const auto standard = QPageSize::id(size.windowsId());
        return standard != QPageSize::Custom && QPageSize::key(standard) == saved.paperKey
            && QPageSize::size(standard, QPageSize::Point) == saved.paperPoints;
    };
    QPageSize match;
    bool ambiguous = false;
    QPageSize named;
    int namedCount = 0;
    for (const QPageSize &size : capabilities.supported) {
        const bool direct = matches(size);
        if (!direct && !matchesLegacyForm(size))
            continue;
        if (hasForm && size.name() == saved.paperName) {
            if (qMax(0, size.windowsId()) == saved.paperWindowsId) {
                match = size;
                ambiguous = false;
                break;
            }
            named = size;
            ++namedCount;
        }
        if (match.isValid())
            ambiguous = true;
        if (!match.isValid() || (direct && !matches(match)))
            match = size;
    }
    if (ambiguous && namedCount == 1 && !saved.paperName.isEmpty()) {
        match = named;
    } else if (ambiguous) {
        const QPageSize preferred = onPrinter(*printer_, name)
            ? printer_->pageLayout().pageSize() : selectedPrinterDefaultPageSize();
        if ((matches(preferred) || matchesLegacyForm(preferred))
            && std::ranges::any_of(capabilities.supported, [&](const QPageSize &size) {
                   return samePaper(size, preferred);
               }))
            match = preferred;
    }
    return supportedPaperOrDefault(match.isValid() ? match : paper);
}

void PrintDialog::finishRestore(const mervin::printing::Preferences &saved, bool printerMissing)
{
    QPageSize paper = savedPaperSize(saved);
    if (preparation_)
        paperChosen_ = paper.isValid();
    if (!printToFile_->isChecked()) {
        paper = savedPrinterPaper(saved, paper);
    } else if (!paper.isValid()) {
        paper = printer_->pageLayout().pageSize();
    }
    {
        const QSignalBlocker blocker(paperSizeCombo_);
        refreshPaperSizes(paper);
    }
    // Keep custom page order intact. A document that lost a selected page shows
    // the existing validation error instead of silently printing different pages.
    refreshPreview();
    // A temporary PDF preview cannot supply the saved printer's form or margins.
    if (preparation_ && printToFile_->isChecked() && (!saved.printToFile || !paperChosen_)) {
        nativeSettings_.layout = {};
    } else if (paper.isValid()) {
        nativeSettings_.layout = printer_->pageLayout();
        nativeSettings_.layout.setPageSize(paper);
    }
    nativeSettings_.layout.setOrientation(saved.orientation);
    printerSelectionChanged_ = false;
    if (opening_)
        opening_ = Opening{preferences(), saved, printerMissing};
}

// Keeps repeat-only controls and scale wording consistent without changing saved values.
void PrintDialog::updatePageLayoutControls()
{
    const bool repeat = pageLayoutCombo_->currentData().toInt() == static_cast<int>(PageLayoutMode::Repeat);
    const bool expanding = repeat && repeatOptions_->isHidden();
    repeatOptions_->setVisible(repeat);
    //: %1 is rows times columns, for example 8. Each source page is repeated this many
    //: times on its own sheet. The Copies control separately repeats the whole job.
    repeatCountLabel_->setText(tr("Copies per sheet: %1")
                                  .arg(QLocale().toString(rowsSpin_->value() * columnsSpin_->value())));
    //: Scale option. Fit each source page inside one cell of the repeat grid.
    const QString fitCell = tr("Fit to cell");
    scaleCombo_->setItemText(scaleCombo_->findData(static_cast<int>(ScaleMode::FitToPage)),
                             repeat ? fitCell : tr("Fit to page"));
    // The settings column has a fixed width. Reserve the updated caption before
    // measuring it, including when a longer translation replaces Fit to page.
    scaleCombo_->setMinimumWidth(scaleCombo_->sizeHint().width());
    //: Preview-only dashed boundaries show grid cells and the printable area.
    const QString guides = tr("Dashed guides are not printed");
    marginNote_->setText(repeat ? guides : tr("Dashed line shows the printable area"));
    settingsScroll_->widget()->layout()->activate();
    const int minimum = settingsScroll_->widget()->minimumSizeHint().width()
        + settingsScroll_->verticalScrollBar()->sizeHint().width();
    settingsScroll_->setFixedWidth(qMax(settingsScroll_->width(), minimum));
    // Only adding controls requests more height. Row-count edits and ordinary
    // preview updates must preserve a user's manually reduced window size.
    if (expanding && isVisible())
        QTimer::singleShot(0, this, &PrintDialog::growToFitSettings);
}

QList<int> PrintDialog::resolvePages(QString *error) const
{
    error->clear();
    if (pageCount_ < 1) {
        *error = tr("This document has no pages to print.");
        return {};
    }
    if (customRadio_->isChecked())
        return PageRange::parse(customEdit_->text(), pageCount_, error);
    if (currentPageRadio_->isChecked())
        return {currentPage_};
    const int first = rangeRadio_->isChecked() ? fromSpin_->value() : 1;
    const int last = rangeRadio_->isChecked() ? toSpin_->value() : pageCount_;
    QList<int> pages;
    for (int page = first; page <= last; ++page)
        pages.append(page);
    return pages;
}

void PrintDialog::schedulePreview()
{
    queuePreview(!typingPages_);
}

// Refreshes at once when no change arrived during the last interval, then waits for a
// pause and refreshes once more if further changes arrived meanwhile.
void PrintDialog::queuePreview(bool leading)
{
    // Validate page edits immediately so the previous selection cannot stay printable.
    QString error;
    const QList<int> pages = resolvePages(&error);
    if (pages != pages_) {
        pages_ = pages;
        previewIndex_ = 0;
    }
    updateNavigation();
    enablePrint(false);
    if (pages_.isEmpty()) {
        previewTimer_->stop();
        previewPending_ = false;
        preview_->clear(error);
        if (printSettings().scaleMode == ScaleMode::FitToPage)
            scalePercentSpin_->clear();
        return;
    }
    if (leading && isVisible() && !previewTimer_->isActive())
        refreshPreview();
    else
        previewPending_ = true;
    previewTimer_->start();
}

std::future<QList<QPrinterInfo>> PrintDialog::findPrinters()
{
    const auto search = [] { return QPrinterInfo::availablePrinters(); };
#ifdef Q_OS_LINUX
    // Qt creates its print support on first use without locking, so create it here.
    mervin::printing::loadPrintSupport();
    try {
        return std::async(std::launch::async, search);
    } catch (const std::system_error &) {
    }
#endif
    // Qt's Windows print devices share an unlocked list with the caller's QPrinter.
    return std::async(std::launch::deferred, search);
}

PrintDialog::PrinterPreparer PrintDialog::backgroundPreparer()
{
    PrinterPreparer preparer;
    preparer.start = [](const QString &name, std::optional<QPrinterInfo> details,
                        QPointer<QObject> context, mervin::printing::PasswordAnswer answer,
                        std::function<void(std::shared_ptr<Preparation>)> done) {
        // It can wait for a print server that does not answer, so nothing waits for it.
        mervin::background::startUnawaited([=] {
            auto result = std::make_shared<Preparation>();
            bool declined = false;
            mervin::printing::answeringPasswords(
                [&](const mervin::printing::PasswordRequest &request) {
                    auto credentials = answer(request);
                    declined = declined || !credentials;
                    return credentials;
                },
                [&] {
                    result->details = details ? *details : QPrinterInfo::printerInfo(name);
                    // QPrinter looks for a printer itself without one.
                    if (!result->details.isNull())
                        result->printer = std::make_unique<QPrinter>(result->details,
                                                                     QPrinter::HighResolution);
                });
            // Without the password, Qt may have built it, and read its details, without the
            // print server's answers.
            if (declined) {
                result->printer.reset();
                result->details = QPrinterInfo();
            }
            // A dialog that is gone drops it, which destroys its QPrinter.
            mervin::background::post(context, [done, result] { done(result); });
        });
    };
    return preparer;
}

std::unique_ptr<QPrinter> PrintDialog::takePrinter()
{
    if (!prepared_ || printer_ != prepared_.get())
        return nullptr;
    printer_ = given_;
    return std::move(prepared_);
}

// Details a list lacks are read once, when needed, which asks the print server.
QPrinterInfo PrintDialog::printerInfo(const QString &name)
{
    auto found = printers_.constFind(name);
    if (found == printers_.cend()) {
        found = printers_.insert(name, printerLookup_ ? printerLookup_(name)
                                                      : QPrinterInfo::printerInfo(name));
    }
    return found.value();
}

// Query only the selected device and cache even an unavailable default for this dialog.
QPageSize PrintDialog::selectedPrinterDefaultPageSize()
{
    if (preparation_)
        return device_->defaultPaper;
    QVariant cached = printerCombo_->currentData(kDefaultPaperSizeRole);
    if (!cached.isValid()) {
        const QString name = printerCombo_->currentData().toString();
        const QPageSize size = name.isEmpty() ? QPageSize()
            : printerInfo(name).defaultPageSize();
        cached = QVariant::fromValue(size);
        printerCombo_->setItemData(printerCombo_->currentIndex(), cached, kDefaultPaperSizeRole);
    }
    return cached.value<QPageSize>();
}

// PDF aliases share a row. A printer can offer different named forms at the same size.
void PrintDialog::selectPaperSize(const QPageSize &size, bool keepExisting)
{
    if (!size.isValid())
        return;
    const bool namedForms = printToFile_ && !printToFile_->isChecked()
        && !selectedPaperCapabilities().supported.isEmpty();
    for (int index = 0; index < paperSizeCombo_->count(); ++index) {
        const QPageSize existing = paperSizeCombo_->itemData(index).value<QPageSize>();
        if (namedForms && existing.name() != size.name())
            continue;
        if (existing.key() == size.key() && existing.isEquivalentTo(size)) {
            if (keepExisting)
                return;
            // QStandardItem skips equal values even when their Windows paper IDs differ.
            if (existing == size && existing.windowsId() != size.windowsId())
                paperSizeCombo_->setItemData(index, QVariant());
            paperSizeCombo_->setItemData(index, QVariant::fromValue(size));
            paperSizeCombo_->setItemText(index, size.name());
            paperSizeCombo_->setCurrentIndex(index);
            return;
        }
    }
    paperSizeCombo_->insertItem(0, size.name(), QVariant::fromValue(size));
    paperSizeCombo_->setCurrentIndex(0);
}

// Queries only selected native devices and keeps even absent metadata for this dialog.
const PrintDialog::PaperCapabilities &PrintDialog::selectedPaperCapabilities()
{
    if (preparation_)
        return device_->paper;
    const QString name = printerCombo_->currentData().toString();
    auto found = paperCapabilities_.constFind(name);
    if (found == paperCapabilities_.cend()) {
        PaperCapabilities capabilities;
        if (paperQuery_) {
            capabilities = paperQuery_(name);
        } else if (!name.isEmpty()) {
            const QPrinterInfo info = printerInfo(name);
            capabilities = {info.supportedPageSizes(), info.supportsCustomPageSizes(),
                            info.minimumPhysicalPageSize(), info.maximumPhysicalPageSize()};
        }
        found = paperCapabilities_.insert(name, std::move(capabilities));
    }
    return found.value();
}

QPageSize PrintDialog::supportedPaperOrDefault(const QPageSize &preferred)
{
    const PaperCapabilities &capabilities = selectedPaperCapabilities();
    const QPageSize accepted = capabilities.acceptedPaper(preferred);
    return accepted.isValid() ? accepted : capabilities.defaultPaper(selectedPrinterDefaultPageSize());
}

void PrintDialog::refreshDefaultPaper(const QPageSize &reported, const QPageSize &previous)
{
    if (printToFile_->isChecked())
        refreshPaperSizes(reported.isValid() ? reported : previous);
    else
        refreshPaperSizes(selectedPaperCapabilities().defaultPaper(reported, previous));
}

// Offers native driver media or the common PDF choices, retaining an explicit choice
// for validation instead of silently substituting a different sheet.
void PrintDialog::refreshPaperSizes(const QPageSize &preferred)
{
    const QSignalBlocker blocked(paperSizeCombo_);
    if (printToFile_->isChecked()) {
        // Keep the available stock, folding printer-specific variants back into one PDF size.
        QList<QPageSize> sizes;
        for (int i = paperSizeCombo_->count() - 1; i >= 0; --i)
            sizes.append(paperSizeCombo_->itemData(i).value<QPageSize>());
        paperSizeCombo_->clear();
        for (const QPageSize &size : sizes)
            selectPaperSize(size, true);
        for (QPageSize::PageSizeId id : kCommonSizes) {
            if (paperSizeCombo_->findData(QVariant::fromValue(QPageSize(id))) < 0)
                selectPaperSize(QPageSize(id));
        }
        selectPaperSize(preferred.isValid() ? preferred : QPageSize(QPageSize::A4));
        return;
    }
    const PaperCapabilities &capabilities = selectedPaperCapabilities();
    paperSizeCombo_->clear();
    if (capabilities.supported.isEmpty() && !capabilities.custom) {
        for (QPageSize::PageSizeId id : kCommonSizes)
            paperSizeCombo_->addItem(QPageSize(id).name(), QVariant::fromValue(QPageSize(id)));
    } else {
        // Identically named variants use the first reported ID unless one is selected.
        for (const QPageSize &paper : capabilities.supported)
            selectPaperSize(paper, true);
        if (capabilities.custom) {
            for (QPageSize::PageSizeId id : kCommonSizes) {
                const QPageSize paper = capabilities.acceptedPaper(QPageSize(id));
                if (paper.isValid())
                    selectPaperSize(paper, true);
            }
        }
    }
    const QPageSize accepted = capabilities.acceptedPaper(preferred);
    if (accepted.isValid())
        selectPaperSize(accepted);
    else if (preferred.isValid())
        selectPaperSize(preferred);
    else {
        paperSizeCombo_->setCurrentIndex(-1);
        nativeSettings_.layout = QPageLayout({}, nativeSettings_.layout.orientation(), {});
    }
}

QString PrintDialog::printerSettingsError(const QPageSize &paper) const
{
    if (paper.isValid()) {
        //: Shown in the print preview when the printer rejects the combination of settings.
        return tr("Could not apply the printer settings.");
    }
    if (paperSizeCombo_->currentIndex() < 0) {
        //: Shown in the print preview when the printer has no usable default and the user must choose a paper size.
        return tr("Choose a paper size.");
    }
    return tr("This printer does not support the selected paper size.");
}

void PrintDialog::updateDuplexControl()
{
    const bool supported = !singleSidedPrinters_.contains(printerCombo_->currentData().toString());
    const QSignalBlocker blocker(twoSidedCheck_);
    twoSidedCheck_->setChecked(supported && twoSidedRequested_);
    twoSidedCheck_->setEnabled(printer_ && supported && !printToFile_->isChecked());
}

bool PrintDialog::applyJobOptions(int copies, QPrinter::ColorMode colour,
                                  QPrinter::DuplexMode duplex, const QPageSize &paper,
                                  QPageLayout::Orientation orientation)
{
    const bool windows = printer_->paintEngine()->type() == QPaintEngine::Windows;
    const bool changeCopies = printer_->copyCount() != copies;
    if (changeCopies)
        printer_->setCopyCount(copies);
    const bool changeColour = printer_->colorMode() != colour;
    if (changeColour)
        printer_->setColorMode(colour);
    // Windows resolves automatic binding against the current orientation, which
    // can still belong to the previous sheet or to a failed driver reset.
    if (windows && duplex == QPrinter::DuplexAuto)
        duplex = orientation == QPageLayout::Landscape
            ? QPrinter::DuplexShortSide : QPrinter::DuplexLongSide;
    if (duplex != QPrinter::DuplexNone
        && singleSidedPrinters_.contains(printerCombo_->currentData().toString()))
        duplex = QPrinter::DuplexNone;
    const auto previous = printer_->duplex();
    const bool changeDuplex = previous != duplex;
    // Without a default sheet, establish a valid layout before testing whether
    // the driver ignores duplex or invalidates the layout during a reset.
    if (windows && changeDuplex && previous == QPrinter::DuplexNone
        && !printer_->pageLayout().isValid()) {
        if (!applyPage(*printer_, paper, orientation, refreshPaperMargins_))
            return false;
        refreshPaperMargins_ = false;
    }
    if (changeDuplex)
        printer_->setDuplex(duplex);
    if (!windows || !(changeCopies || changeColour || changeDuplex))
        return true;
    if (printer_->copyCount() != copies || printer_->colorMode() != colour)
        return false;
    const auto actual = printer_->duplex();
    if (actual == duplex)
        return true;
    // Windows ignores unsupported duplex without resetting the device. A failed
    // reset leaves an invalid layout and must still block the job.
    if (previous != QPrinter::DuplexNone || actual != QPrinter::DuplexNone
        || !printer_->pageLayout().isValid())
        return false;
    const QString name = printerCombo_->currentData().toString();
    if (onPrinter(*printer_, name)) {
        singleSidedPrinters_.insert(name);
        updateDuplexControl();
    }
    return true;
}

bool PrintDialog::applyPrinterSettings(QString *error)
{
    // Changing devices can reset driver properties. Read them only after the switch.
    const bool toFile = printToFile_->isChecked();
    const QString name = printerCombo_->currentData().toString();
    if (toFile) {
        if (printer_->outputFormat() != QPrinter::PdfFormat) {
            if (!printer_->outputFileName().isEmpty())
                printer_->setOutputFileName(QString());
            printer_->setOutputFormat(QPrinter::PdfFormat);
        }
    } else {
        if (name.isEmpty()) {
            *error = tr("Choose a printer or print to a PDF file.");
            return false;
        }
        // Only a printer name switches the QPrinter. Leaving PDF output any other way
        // makes Qt look for a printer itself, which without a default printer is a full
        // search. A printer Qt cannot switch to leaves it on PDF output until Print. With
        // a preparer, the QPrinter prepared for the printer takes its place instead.
        if (preparer_)
            usePreparedFor(name);
        else if (!preparation_)
            switchPrinter(name);
    }
    if (printer_->fullPage())
        printer_->setFullPage(false);
    QPageSize paper = paperSizeCombo_->currentData().value<QPageSize>();
    if (!toFile)
        paper = selectedPaperCapabilities().acceptedPaper(paper);
    const auto orientation = landscapeRadio_->isChecked() ? QPageLayout::Landscape
                                                         : QPageLayout::Portrait;
    const auto colour = printSettings().colourMode == ColourMode::Colour
        ? QPrinter::Color : QPrinter::GrayScale;
    const auto duplex = !toFile && twoSidedCheck_->isChecked()
        ? nativeDuplex(duplexMode_) : QPrinter::DuplexNone;
    // A failed Windows reset leaves the rejected settings in the driver. Correct
    // them before retrying the sheet, then use the resulting margin limits.
    if (!paper.isValid()
        || !applyJobOptions(copiesSpin_->value(), colour, duplex, paper, orientation)
        || !applyPage(*printer_, paper, orientation, refreshPaperMargins_)) {
        paperLabel_->clear();
        *error = printerSettingsError(paper);
        return false;
    }
    refreshPaperMargins_ = false;

    if (!applyMargins(*printer_, preferredMargins_, QPageLayout::Point)) {
        *error = tr("The selected paper size cannot use these printer margins.");
        return false;
    }
    return true;
}

bool PrintDialog::refreshPreview()
{
    previewTimer_->stop();
    previewPending_ = false;
    QString error;
    const QList<int> pages = resolvePages(&error);
    if (pages != pages_) {
        pages_ = pages;
        previewIndex_ = 0;
    }
    updateNavigation();
    if (preparation_ && checkFailed_ && !printToFile_->isChecked()) {
        //: Shown in the print preview when Windows could not confirm the available printers. No print job has been sent.
        preview_->clear(tr("Could not check the printer list."));
        enablePrint(false);
        return false;
    }
    if (preparation_ && !printer_) {
        if (pages_.isEmpty())
            preview_->clear(error);
        else if (paperSizeCombo_->count() == 0)
            preview_->clear(tr("Choose a printer or print to a PDF file."));
        else
            preview_->clear(paperSizeCombo_->currentText());
        enablePrint(false);
        return false;
    }
    if (!pages_.isEmpty() && waiting()) {
        // The previous preview stays until the printer's QPrinter arrives.
        enablePrint(false);
        updateWaiting();
        return false;
    }
    if (pages_.isEmpty() || !applyPrinterSettings(&error)) {
        preview_->clear(error);
        if (printSettings().scaleMode == ScaleMode::FitToPage)
            scalePercentSpin_->clear();
        enablePrint(false);
        return false;
    }

    const QPageLayout pageLayout = printer_->pageLayout();
    const QSizeF size = pageLayout.fullRect(QPageLayout::Millimeter).size();
    const QLocale locale;
    const auto dimension = [&locale](double value) {
        return locale.toString(value, 'f', qAbs(value - qRound(value)) < 0.05 ? 0 : 1);
    };
    // "A4 · Portrait · 210 × 297 mm". Only the paper name and orientation are
    // words; the unit symbol and the separators are not translated.
    const QString paperSize =
        QStringLiteral("%1 × %2 mm").arg(dimension(size.width()), dimension(size.height()));
    paperLabel_->setText(QStringList{pageLayout.pageSize().name(),
                                     pageLayout.orientation() == QPageLayout::Landscape
                                         ? tr("Landscape")
                                         : tr("Portrait"),
                                     paperSize}
                             .join(QStringLiteral(" · ")));
    auto previewSettings = printSettings();
    if (printer_->resolution() > 0)
        previewSettings.qualityDpi = qMin(previewSettings.qualityDpi, printer_->resolution());
    preview_->setPage(pages_.at(previewIndex_) - 1, pageLayout, previewSettings);
    if (previewSettings.scaleMode != ScaleMode::Custom) {
        const QSignalBlocker blocker(scalePercentSpin_);
        const double percent = preview_->scale() * 100;
        if (percent > 0) {
            // Automatic placement is not limited by the custom input's 10–400% range.
            const int rounded = qRound(qMin(percent, double(std::numeric_limits<int>::max())));
            scalePercentSpin_->setRange(0, qMax(400, rounded));
            // A nonzero fit must not appear as 0%, even for unusually large pages.
            scalePercentSpin_->setSpecialValueText(
                rounded == 0 ? locale.toString(percent, 'g', 3) + QStringLiteral(" %") : QString());
            scalePercentSpin_->setValue(rounded);
        } else {
            scalePercentSpin_->clear();
        }
    }
    enablePrint(true);
    return true;
}

void PrintDialog::updateNavigation()
{
    previewIndex_ = qBound(0, previewIndex_, qMax(0, static_cast<int>(pages_.size()) - 1));
    previousButton_->setEnabled(!pages_.isEmpty() && previewIndex_ > 0);
    nextButton_->setEnabled(!pages_.isEmpty() && previewIndex_ + 1 < pages_.size());
    if (pages_.isEmpty()) {
        pageLabel_->setText(tr("No pages selected"));
    } else if (allPagesRadio_->isChecked()) {
        //: Under the preview: %1 is the page shown, %2 the document's page count.
        pageLabel_->setText(tr("Page %1 of %2").arg(pages_.at(previewIndex_)).arg(pageCount_));
    } else {
        //: Under the preview: %1 is the page shown, which is number %2 of the
        //: %3 pages selected for printing.
        pageLabel_->setText(tr("Page %1 · %2 of %3 selected")
                                .arg(pages_.at(previewIndex_)).arg(previewIndex_ + 1)
                                .arg(pages_.size()));
    }
}

void PrintDialog::accept()
{
    if (preparation_ && (closed_ || checking_ || (checkFailed_ && !printToFile_->isChecked())))
        return;
    const bool resumed = resume_ == Resume::Print;
    if (resumed)
        resume_ = Resume::None;
    if (!resumed && (!ignorePrintUntil_.hasExpired() || committing_ || waiting()))
        return;
    // Pressing Print is the user's choice, which a later search must not redo.
    endOpening();
    committing_ = true;
    if (!resumed) {
        askedAgain_.clear();
        commitGone_.clear();
    }
    bool accepted = false;
    bool later = false;
    const auto finish = qScopeGuard([this, &accepted, &later] {
        if (!later)
            finishCommitting(accepted);
    });
    // The options apply to the printer the QPrinter is on, so it switches first.
    if (!printToFile_->isChecked()) {
        const auto use = useSelectedPrinter(&commitGone_);
        if (preparation_ && use == Use::Failed)
            return;
        if (use == Use::Waiting) {
            resume_ = Resume::Print;
            later = true;
            schedulePreview();
            return;
        }
        if (!commitGone_.isEmpty()) {
            showPrinterGone(std::exchange(commitGone_, QString()));
            return;
        }
    }
    // Flush pending edits before opening the file picker or handing off to the printer.
    if (!refreshPreview()) {
        if (customRadio_->isChecked())
            customEdit_->setFocus();
        return;
    }
    if (printToFile_->isChecked()) {
        QString directory = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
        if (directory.isEmpty())
            directory = QDir::homePath();
        //: Default file name, without ".pdf", when the document has none.
        const QString base = suggestedFileName_.isEmpty() ? tr("document") : suggestedFileName_;
        const QString suggested = QDir(directory).filePath(base + QStringLiteral(".pdf"));
        // The output must match the choices shown when the picker opened.
        const QString path = QFileDialog::getSaveFileName(this, tr("Print to file"), suggested,
                                                         //: File type filter. Keep "(*.pdf)".
                                                         tr("PDF files (*.pdf)"), nullptr,
                                                         QFileDialog::DontConfirmOverwrite);
        if (path.isEmpty())
            return;
        printer_->setOutputFileName(path);
    }
    accepted = true;
    QDialog::accept();
}
