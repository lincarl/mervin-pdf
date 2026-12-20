#include "dialogs/ExtractDialog.h"

#include "dialogs/ContentScroll.h"
#include "dialogs/ExtractStrip.h"
#include "dialogs/LayoutMinimum.h"
#include "dialogs/RowList.h"
#include "io/SaveCheck.h"
#include "security/PageOps.h"
#include "security/QpdfWorker.h"
#include "ui/Icons.h"
#include "ui/TextLayout.h"
#include "ui/Theme.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QPointer>
#include <QSignalBlocker>
#include <QStyle>
#include <QTimer>
#include <QVBoxLayout>

namespace mervin {

namespace {
constexpr int kWidth = 820;
constexpr int kHeight = 560;
constexpr int kMinWidth = 660;
constexpr int kMinHeight = 480;
constexpr int kColCount = 56;  // Initial width; RowList also measures captions and values.
constexpr int kColOutput = 74; // Initial width, as in Merge.
constexpr int kPasswordWidth = 260;
// A field's frame and padding around its text (Theme: 1px border, 8px padding,
// plus the line edit's own 2px margin, on each side).
constexpr int kFieldPadding = 24;
constexpr int kBrowseMinWidth = 84;

QHBoxLayout *row()
{
    auto *h = new QHBoxLayout;
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(8);
    return h;
}
} // namespace

/// Counts source pages on a worker, retrying only with a supplied open password.
ExtractDialog::Probe ExtractDialog::probeSource(const QString &path, const QString &knownPassword)
{
    Probe result;
    result.status = PageOps::probe(path, &result.pageCount, {}, &result.error);
    if (result.status == PageOps::Status::NeedsPassword && !knownPassword.isEmpty()) {
        result.status = PageOps::probe(path, &result.pageCount, knownPassword, &result.error);
        if (result.status == PageOps::Status::Ok)
            result.password = knownPassword;
    }
    return result;
}

/// Builds the editor from completed source facts and optional retained choices.
ExtractDialog::ExtractDialog(const Source &source, QWidget *parent,
                             const std::optional<Choices> &choices)
    : QDialog(parent)
    , source_(source)
    , plan_(source.path, source.viewerPageCount, source.mode, source.canonicalPath)
{
    const bool deleting = source.mode == ExtractPlan::Mode::Delete;
    if (deleting) {
        //: Title of the Delete pages window. %1 is the document's file name, like
        //: "report.pdf". The window writes a new file without the chosen pages.
        setWindowTitle(tr("Delete pages from %1").arg(QFileInfo(source.path).fileName()));
    } else {
        setWindowTitle(tr("Extract Pages"));
    }

    const Probe &probe = source.probe;
    const bool needsPassword = probe.status == PageOps::Status::NeedsPassword;
    readError_ = probe.status == PageOps::Status::Failed;
    readErrorDetail_ = probe.error;
    password_ = probe.password;
    if (probe.status == PageOps::Status::Ok && probe.pageCount > 0)
        plan_.setPageCount(probe.pageCount);
    plan_.setOpenFiles(source.openPaths);
    saveCheck_ = new SaveCheck(this);
    connect(saveCheck_, &SaveCheck::slow, this, &ExtractDialog::showProblem);

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(12, 12, 12, 12);
    outer->setSpacing(0); // the gaps between rows are set one by one below
    auto *content = new QWidget(this);
    auto *layout = new QVBoxLayout(content);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ── Rows + button column (Merge's arrangement, without its hint lines) ───
    // Pages to delete have no order, so Delete has no grips, moves or Output column.
    auto *middle = row();
    auto *listSide = new QVBoxLayout;
    listSide->setContentsMargins(0, 0, 0, 0);
    listSide->setSpacing(4);
    list_ = new RowList(kColCount, deleting ? 0 : kColOutput, this, !deleting);
    list_->setObjectName(QStringLiteral("extractList"));
    listSide->addWidget(list_->makeHeader([this](QWidget *header, QHBoxLayout *columns) {
        //: Column caption over the page range fields. The next label, "of %1",
        //: follows it in a lighter style and reads "Pages of 31".
        columns->addWidget(new QLabel(tr("Pages"), header));
        of_ = new QLabel(header);
        of_->setObjectName(QStringLiteral("extractOf"));
        columns->addWidget(of_, 1);
    }));
    if (!deleting) {
        list_->onRowDropped = [this](int from, int gap) {
            // The drop arrives inside QDrag::exec(), whose grip is still on the stack:
            // move the plan now, rebuild the widgets on the next turn.
            const int landed = plan_.moveToGap(from, gap);
            if (landed >= 0)
                QTimer::singleShot(0, this, [this, landed] { rebuild(landed, Focus::Keep); });
        };
        list_->onMove = [this](int delta) { moveCurrent(delta); };
    }
    list_->onRemove = [this] { removeCurrent(); };
    connect(list_, &QListWidget::currentRowChanged, this, [this] { syncCurrentRow(true); });
    listSide->addWidget(list_, 1);
    middle->addLayout(listSide, 1);

    // The side buttons take no focus from a click, so the caret stays in the row
    // being edited and Enter still extracts.
    auto *side = new QVBoxLayout;
    side->setContentsMargins(0, 0, 0, 0);
    side->setSpacing(6);
    const auto sideButton = [this, side](const QString &text, const QIcon &icon = {}) {
        auto *b = new QPushButton(icon, text, this);
        b->setFocusPolicy(Qt::TabFocus);
        side->addWidget(b);
        return b;
    };
    //: Button: adds an empty row below the selected one.
    connect(sideButton(tr("&Add Range")), &QPushButton::clicked, this, &ExtractDialog::addRange);
    if (!deleting) {
        upBtn_ = sideButton(tr("Move &Up"));
        connect(upBtn_, &QPushButton::clicked, this, [this] { moveCurrent(-1); });
        downBtn_ = sideButton(tr("Move &Down"));
        connect(downBtn_, &QPushButton::clicked, this, [this] { moveCurrent(1); });
    }
    // In Delete pages each row's own ✕ takes the row away. A Remove button there
    // read as deleting pages.
    if (!deleting) {
        side->addSpacing(6);
        //: Button: removes the selected row.
        removeBtn_ = sideButton(tr("&Remove"),
                                icons::glyph(icons::Glyph::Delete, Theme::iconInk(palette())));
        removeBtn_->setObjectName(QStringLiteral("extractRemove"));
        connect(removeBtn_, &QPushButton::clicked, this, &ExtractDialog::removeCurrent);
    }
    side->addStretch(1);
    middle->addLayout(side, 0);
    layout->addLayout(middle, 1); // extra height goes to the rows
    layout->addSpacing(8);

    // ── The result strip ─────────────────────────────────────────────────────
    strip_ = new ExtractStrip(this);
    strip_->setObjectName(QStringLiteral("extractStrip"));
    strip_->setMode(source.mode);
    strip_->setSource(source.doc, source.engine);
    // Resizing refolds from scratch: it is one of the two ways an expanded fold
    // closes (editing its run is the other, see refresh).
    connect(strip_, &ExtractStrip::viewportResized, this, [this] {
        expanded_.clear();
        refresh();
    });
    connect(strip_, &ExtractStrip::foldActivated, this, &ExtractDialog::expand);
    connect(strip_, &ExtractStrip::removeClicked, this, &ExtractDialog::removeCells);
    connect(strip_, &ExtractStrip::toggleClicked, this, &ExtractDialog::togglePage);
    connect(strip_, &ExtractStrip::currentCellChanged, this, &ExtractDialog::updateActions);
    connect(strip_, &ExtractStrip::rowPicked, this, [this](int row) { list_->setCurrentRow(row); });
    layout->addWidget(strip_);
    // The rows and the strip scroll when the work area is too short for them. The
    // result, its problems and the destination stay beside the buttons.
    auto *scroll = new ContentScroll(content, 4, this);
    scroll->setObjectName(QStringLiteral("extractContent"));
    outer->addWidget(scroll, 1);
    outer->addSpacing(6);

    // Strip actions: the context menu, and their keys while the strip has focus.
    const auto stripAction = [this](const QString &text) {
        auto *a = new QAction(text, strip_);
        a->setShortcutContext(Qt::WidgetWithChildrenShortcut);
        a->setShortcutVisibleInContextMenu(true);
        strip_->addAction(a);
        return a;
    };
    const auto onCurrentCell = [this](void (ExtractDialog::*act)(const ExtractPlan::Cell &)) {
        return [this, act] {
            if (const ExtractPlan::Cell *c = strip_->currentCell())
                (this->*act)(*c);
        };
    };
    if (deleting) {
        // One of the two shows, as the current page needs. Space toggles, like a
        // check box; Delete and Backspace only delete.
        //: Context menu item of a page in the Delete pages strip. It marks the page
        //: to be left out of the new file.
        deleteAct_ = stripAction(tr("Delete Page"));
        deleteAct_->setShortcuts({QKeySequence(Qt::Key_Delete), QKeySequence(Qt::Key_Backspace),
                                  QKeySequence(Qt::Key_Space)});
        connect(deleteAct_, &QAction::triggered, this, onCurrentCell(&ExtractDialog::togglePage));
        //: Context menu item of a page marked for deletion in the Delete pages
        //: strip. It takes the mark away, so the new file keeps the page.
        keepAct_ = stripAction(tr("Keep Page"));
        keepAct_->setShortcut(QKeySequence(Qt::Key_Space));
        connect(keepAct_, &QAction::triggered, this, onCurrentCell(&ExtractDialog::togglePage));
    } else {
        //: Context menu item of a page in the strip: takes it out of the extract.
        removeAct_ = stripAction(tr("Remove"));
        removeAct_->setShortcuts({QKeySequence(Qt::Key_Delete), QKeySequence(Qt::Key_Backspace)});
        connect(removeAct_, &QAction::triggered, this, onCurrentCell(&ExtractDialog::removeCells));
        expandAct_ = stripAction(QString());
        expandAct_->setShortcut(QKeySequence(Qt::Key_Space));
        connect(expandAct_, &QAction::triggered, this, [this] {
            if (const ExtractPlan::Cell *c = strip_->currentCell())
                expand(c->run);
        });
    }

    // ── Summary and the reserved error line ──────────────────────────────────
    summary_ = new QLabel(this);
    summary_->setObjectName(QStringLiteral("extractSummary"));
    // Summaries can include an unsaved-changes warning in a long translation.
    summary_->setWordWrap(true);
    summary_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    outer->addWidget(summary_);
    outer->addSpacing(2);
    error_ = new QLabel(this);
    error_->setObjectName(QStringLiteral("extractError"));
    // A long reason, such as a translated "Row 2: Page 40 is out of range (1-31).",
    // wraps onto a second line and takes the room from the rows.
    error_->setWordWrap(true);
    error_->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    // Reserved even when empty, so nothing below moves as the rows go in and out
    // of validity.
    error_->setMinimumHeight(error_->fontMetrics().lineSpacing());
    outer->addWidget(error_);
    outer->addSpacing(8);

    // ── Password (only for an encrypted file, so the layout never shifts) ────
    QLabel *passwordLabel = nullptr;
    if (needsPassword) {
        auto *pwRow = row();
        passwordLabel = new QLabel(tr("Pass&word:"), this);
        passwordEdit_ = new QLineEdit(this);
        passwordEdit_->setObjectName(QStringLiteral("extractPassword"));
        passwordEdit_->setEchoMode(QLineEdit::Password);
        passwordEdit_->setPlaceholderText(tr("This PDF is encrypted"));
        // Wider only when a translated placeholder would not fit.
        passwordEdit_->setFixedWidth(RowList::widthFor(kPasswordWidth, font(),
                                                       {passwordEdit_->placeholderText()},
                                                       kFieldPadding));
        passwordLabel->setBuddy(passwordEdit_);
        connect(passwordEdit_, &QLineEdit::textEdited, this, [this] {
            passwordRejected_ = false;
            refresh();
        });
        pwRow->addWidget(passwordLabel);
        pwRow->addWidget(passwordEdit_);
        pwRow->addStretch(1);
        outer->addLayout(pwRow);
        outer->addSpacing(8);
    }

    // ── Save as ──────────────────────────────────────────────────────────────
    auto *saveRow = row();
    auto *saveLabel = new QLabel(tr("&Save as:"), this);
    output_ = new QLineEdit(this);
    output_->setObjectName(QStringLiteral("extractOutput"));
    saveLabel->setBuddy(output_);
    connect(output_, &QLineEdit::textEdited, this, [this] {
        // Latch on any edit, including the one that empties the field (Merge's
        // rule: tracking emptiness instead refilled a field the user had just
        // cleared). setText() does not emit textEdited, so refresh cannot trip it.
        outputEdited_ = true;
        writeError_.clear(); // a new destination deserves a fresh attempt
        refresh();
    });
    auto *browse = new QPushButton(tr("&Browse…"), this);
    browse->setObjectName(QStringLiteral("extractBrowse"));
    browse->setMinimumWidth(kBrowseMinWidth);
    browse->setFocusPolicy(Qt::TabFocus); // as the side buttons: a click keeps Enter on Extract
    connect(browse, &QPushButton::clicked, this, &ExtractDialog::browseForOutput);
    saveRow->addWidget(saveLabel);
    saveRow->addWidget(output_, 1);
    saveRow->addWidget(browse);
    outer->addLayout(saveRow);
    outer->addSpacing(10);
    // The field labels share the wider one's width, so the fields line up.
    if (passwordLabel) {
        const int w = qMax(passwordLabel->sizeHint().width(), saveLabel->sizeHint().width());
        passwordLabel->setFixedWidth(w);
        saveLabel->setFixedWidth(w);
    }

    // ── Buttons ──────────────────────────────────────────────────────────────
    auto *buttonRow = row();
    openWhenDone_ = new QCheckBox(tr("&Open when done"), this);
    openWhenDone_->setObjectName(QStringLiteral("extractOpenWhenDone"));
    openWhenDone_->setChecked(source.openWhenDone);
    buttonRow->addWidget(openWhenDone_);
    buttonRow->addStretch(1);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, this);
    if (deleting) {
        //: Button: writes a new file without the listed pages. The original file
        //: keeps every page.
        acceptBtn_ = buttons->addButton(tr("Delete pages"), QDialogButtonBox::AcceptRole);
    } else {
        //: Button: writes the extracted pages to a new file.
        acceptBtn_ = buttons->addButton(tr("Extract"), QDialogButtonBox::AcceptRole);
    }
    acceptBtn_->setObjectName(QStringLiteral("extractAccept"));
    acceptBtn_->setDefault(true);
    connect(buttons, &QDialogButtonBox::accepted, this, &ExtractDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &ExtractDialog::reject);
    buttonRow->addWidget(buttons);
    outer->addLayout(buttonRow);

    // One row, selected, so typing replaces it and Enter extracts it: the page Save
    // Page As was opened for, or every page, first to last. Delete starts on the
    // page in view, since deleting the page being read is the common case.
    const int last = qMax(1, plan_.pageCount());
    if (choices) {
        for (const QString &spec : choices->specs)
            plan_.append(spec);
        outputEdited_ = choices->outputEdited;
        defaultName_ = plan_.fileName();
        output_->setText(choices->output);
        openWhenDone_->setChecked(choices->openWhenDone);
        password_ = choices->password;
        if (passwordEdit_)
            passwordEdit_->setText(choices->password);
        passwordRejected_ = choices->failure == Choices::Failure::Password;
        if (choices->failure == Choices::Failure::Read) {
            readError_ = true;
            readErrorDetail_ = choices->error;
        } else if (choices->failure != Choices::Failure::Password) {
            writeError_ = failureText(*choices, source.mode);
            writeErrorDetail_ = choices->error;
        }
    } else if (source.seedPage) {
        plan_.append(QString::number(qBound(0, *source.seedPage, last - 1) + 1));
    } else if (deleting) {
        plan_.append(QString());
    } else {
        plan_.append(last > 1 ? QStringLiteral("1-%1").arg(last) : QStringLiteral("1"));
    }
    rebuild(0, Focus::SelectAll);

    resize(kWidth, kHeight);
    followLayoutMinimum(*this, QSize(kMinWidth, kMinHeight));
}

bool ExtractDialog::openWhenDone() const
{
    return openWhenDone_->isChecked();
}

void ExtractDialog::rebuild(int selectRow, Focus focus, bool reveal)
{
    if (focus == Focus::Keep) {
        const QWidget *f = focusWidget();
        focus = f && list_->isAncestorOf(f) ? Focus::Field : Focus::Keep;
    }
    // The old fields outlive clear() until the next event-loop turn (deleteLater),
    // still connected: the new generation makes them ignore their own edits.
    ++fieldsGen_;
    split_.reset(); // its rows, if still pending, are gone with the fields
    specs_.clear();
    list_->clear();
    for (int i = 0; i < plan_.count(); ++i) {
        list_->addRow([this, i](QWidget *rowWidget, QHBoxLayout *columns) {
            auto *spec = new QLineEdit(plan_.spec(i), rowWidget);
            spec->setObjectName(QStringLiteral("extractRowSpec"));
            spec->setPlaceholderText(tr("e.g. 5-7"));
            fitPlaceholder(*spec);
            spec->setToolTip(tr("One page or range, like 5 or 5-7."));
            // Rebuilt wholesale on every change of rows, so this build-time index
            // is valid while the field's generation is current.
            connect(spec, &QLineEdit::textChanged, this,
                    [this, i, gen = fieldsGen_](const QString &text) {
                        if (gen == fieldsGen_)
                            specChanged(i, text);
                        else if (split_ && split_->gen == gen && split_->row == i)
                            split_->text = text; // typed before the split ran: split this
                    });
            columns->addWidget(spec, 1);
            specs_ << spec;
        });
    }
    // The strip gets the new cells first, so revealing the current row in it
    // scrolls to the right ones.
    refresh();
    const int current = qMin(selectRow, plan_.count() - 1);
    if (current >= 0) {
        {
            // Quiet, so `reveal` alone decides whether the strip scrolls.
            const QSignalBlocker quiet(list_);
            list_->setCurrentRow(current);
        }
        list_->scrollToItem(list_->item(current));
        syncCurrentRow(reveal);
    }
    if (current < 0 || focus == Focus::Keep)
        return;
    QLineEdit *field = specs_.at(current);
    field->setFocus();
    if (focus == Focus::SelectAll)
        field->selectAll();
    else
        field->end(false);
}

void ExtractDialog::specChanged(int row, const QString &text)
{
    if (!text.contains(QLatin1Char(',')) && !text.contains(QLatin1Char(';'))) {
        plan_.setSpec(row, text);
        refresh(); // only the derived columns change: the field keeps its caret
        strip_->ensureRowVisible(row);
        return;
    }
    // A comma or semicolon: the split rebuilds the rows, deleting the field being
    // typed in, so it waits for the next event-loop turn. Keys already queued for
    // this field only change the text it will split: the field is now stale.
    split_ = PendingSplit{row, fieldsGen_, text};
    ++fieldsGen_;
    QTimer::singleShot(0, this, &ExtractDialog::applySplit);
}

void ExtractDialog::applySplit()
{
    if (!split_)
        return; // already applied, or dropped by a rebuild in between
    const PendingSplit split = *split_;
    const QStringList pieces = ExtractPlan::splitPieces(split.text);
    plan_.setSpec(split.row, pieces.first());
    for (int k = 1; k < pieces.size(); ++k)
        plan_.insert(split.row + k, pieces.at(k));
    rebuild(split.row + int(pieces.size()) - 1, Focus::Field);
}

void ExtractDialog::addRange()
{
    const int at = list_->currentRow() < 0 ? plan_.count() : list_->currentRow() + 1;
    plan_.insert(at, QString());
    rebuild(at, Focus::Field);
}

void ExtractDialog::moveCurrent(int delta)
{
    const int to = plan_.move(list_->currentRow(), delta);
    if (to >= 0)
        rebuild(to, Focus::Keep);
}

void ExtractDialog::removeCurrent()
{
    const int i = list_->currentRow();
    if (i < 0)
        return;
    plan_.remove(i);
    rebuild(i, Focus::Keep);
}

void ExtractDialog::removeCells(const ExtractPlan::Cell &cell)
{
    const int next = plan_.removeFromRow(cell.row, cell.first, cell.last);
    pendingFlat_ = cell.firstFlat; // the cell that slides into its place
    rebuild(next, Focus::Keep);
}

void ExtractDialog::togglePage(const ExtractPlan::Cell &cell)
{
    if (cell.kind != ExtractPlan::Cell::Kind::Page)
        return;
    const int row = cell.deleted ? plan_.keepPage(cell.page) : plan_.deletePage(cell.page);
    pendingFlat_ = cell.firstFlat; // the page itself stays current
    rebuild(row >= 0 ? row : list_->currentRow(), Focus::Keep, false);
}

void ExtractDialog::expand(const ExtractPlan::RunKey &run)
{
    if (!expanded_.contains(run))
        expanded_.append(run);
    if (const ExtractPlan::Cell *c = strip_->currentCell())
        pendingFlat_ = c->firstFlat;
    refresh();
}

void ExtractDialog::updateActions()
{
    const ExtractPlan::Cell *c = strip_->currentCell();
    if (deleteAct_) {
        // A hidden action's shortcut does not fire, so Space reaches only the one shown.
        const bool deleted = c && c->deleted;
        deleteAct_->setVisible(c && !deleted);
        deleteAct_->setEnabled(c && !deleted);
        keepAct_->setVisible(deleted);
        keepAct_->setEnabled(deleted);
        return;
    }
    removeAct_->setEnabled(c != nullptr);
    const bool fold = c && c->kind == ExtractPlan::Cell::Kind::Fold;
    expandAct_->setVisible(fold);
    expandAct_->setEnabled(fold);
    if (fold) {
        //: Context menu item of a tile standing in for hidden pages. %1 is their
        //: range, like "14-30".
        expandAct_->setText(tr("Show Pages %1").arg(plan_.caption(*c)));
    }
}

void ExtractDialog::syncCurrentRow(bool reveal)
{
    const int cur = list_->currentRow();
    if (upBtn_) {
        upBtn_->setEnabled(cur > 0);
        downBtn_->setEnabled(cur >= 0 && cur < plan_.count() - 1);
        removeBtn_->setEnabled(cur >= 0);
    }
    // With one row every cell is that row's, so marking it would say nothing.
    strip_->setHighlightedRow(plan_.count() > 1 ? cur : -1);
    if (reveal)
        strip_->ensureRowVisible(cur);
}

void ExtractDialog::refresh()
{
    // Save as first: the error line and the button read it. Native separators, as
    // in Merge: a '/' path reads as generated, not local. The check steps the
    // default past a name in use when it answers.
    if (!outputEdited_ && plan_.fileName() != defaultName_) {
        defaultName_ = plan_.fileName();
        output_->setText(QDir::toNativeSeparators(plan_.plainOutputPath()));
    }
    if (output_->text() != checking_)
        checkOutput();

    const QList<ExtractPlan::RowText> texts = plan_.rowTexts();
    for (int i = 0; i < specs_.size() && i < texts.size(); ++i) {
        list_->setRowTexts(i, texts.at(i).count, texts.at(i).output);
        // Red outline for text that does not parse, not for an empty row.
        QLineEdit *spec = specs_.at(i);
        const bool bad = plan_.isBadText(i);
        if (spec->property("invalid").toBool() != bad) {
            spec->setProperty("invalid", bad);
            spec->style()->unpolish(spec);
            spec->style()->polish(spec);
        }
    }

    // The strip: an expansion lasts until its run is edited away.
    expanded_.removeIf([this](const ExtractPlan::RunKey &run) { return !plan_.hasRun(run); });
    ExtractStrip::Content content;
    content.cells = plan_.cells(ExtractStrip::metrics(), strip_->viewport()->width(), expanded_);
    for (const ExtractPlan::Cell &c : content.cells) {
        content.captions << plan_.caption(c);
        content.toolTips << plan_.describe(c);
    }
    int current = 0;
    if (pendingFlat_)
        current = *pendingFlat_;
    else if (const ExtractPlan::Cell *c = strip_->currentCell())
        current = c->firstFlat;
    pendingFlat_.reset();
    strip_->setContent(content, current);
    syncCurrentRow(false);

    //: Follows the "Pages" column caption, reading "Pages of 31". %1 is the
    //: source document's page count.
    of_->setText(tr("of %1").arg(plan_.pageCount()));
    QString summary = plan_.summaryText();
    if (!summary.isEmpty() && source_.hasUnsavedEdits) {
        // qpdf writes from the file on disk.
        //: %1 is the result sentence, like "Result: 4 pages, in the order shown."
        summary = tr("%1 Unsaved changes are not included.").arg(summary);
    }
    summary_->setText(summary);

    showProblem();
}

void ExtractDialog::showProblem()
{
    // A disabled Extract always has its reason on the error line. A failed write
    // shows there too but leaves Extract enabled, so closing the file in the
    // program that holds it and pressing Extract again is enough.
    const QString planReason = planProblem();
    const std::optional<QString> saveAsReason =
        planReason.isEmpty() ? saveAsProblem() : std::optional<QString>(QString());
    // A slow check of the text, or the one Extract asked for when pressed, says so
    // and holds Extract.
    if (planReason.isEmpty() && saveCheck_->isSlow() && (!saveAsReason || pressed_)) {
        error_->setText(SaveCheck::checkingText());
        error_->setToolTip({});
        acceptBtn_->setEnabled(false);
        saveAsReasonShown_ = true;
        return;
    }
    // Until the Save as check answers, a reason about Save as stays up, so typing
    // in it does not make the line flicker. Any other reason no longer applies, and
    // Extract waits for the check when pressed.
    if (!saveAsReason && saveAsReasonShown_)
        return;
    const QString why = planReason.isEmpty() ? saveAsReason.value_or(QString()) : planReason;
    saveAsReasonShown_ = planReason.isEmpty() && !why.isEmpty();
    const bool showWrite = why.isEmpty() && !writeError_.isEmpty();
    error_->setText(showWrite ? writeError_ : why);
    error_->setToolTip(showWrite ? writeErrorDetail_ : readError_ ? readErrorDetail_ : QString());
    acceptBtn_->setEnabled(why.isEmpty());
}

void ExtractDialog::checkOutput()
{
    checking_ = output_->text();
    const bool stepDefault = !outputEdited_;
    saveCheck_->run(
        [plan = plan_, text = checking_, stepDefault] {
            Checked checked{text, {}};
            if (stepDefault)
                checked.text = QDir::toNativeSeparators(plan.defaultOutputPath());
            checked.facts = plan.examine(checked.text);
            return checked;
        },
        [this](const Checked &checked) {
            if (!outputEdited_ && checked.text != output_->text()) {
                // The default, past a name in use. Text selected for typing over
                // stays selected.
                const bool selected = output_->selectedText() == output_->text();
                output_->setText(checked.text);
                if (selected)
                    output_->selectAll();
                checking_ = checked.text;
            }
            checked_ = checked;
            showProblem();
            // Extract writes what it was pressed for. The default Save as can have
            // stepped past a name in use meanwhile, which the user did not choose.
            if (const auto pressed = std::exchange(pressed_, std::nullopt)) {
                const ExtractPlan::Job job = plan_.job(output_->text());
                if (pressed->pages == job.pages && pressed->mode == job.mode
                    && (pressed->path == job.path || !outputEdited_))
                    write();
            }
        });
}

std::optional<QString> ExtractDialog::problem() const
{
    const QString planReason = planProblem();
    if (!planReason.isEmpty())
        return planReason;
    return saveAsProblem();
}

QString ExtractDialog::planProblem() const
{
    if (readError_) {
        if (readErrorDetail_ == PageOps::xfaTransformationError()
            || readErrorDetail_ == qpdfWorker::failureText())
            return readErrorDetail_;
        if (plan_.mode() == ExtractPlan::Mode::Delete) {
            //: The viewer shows the document, but qpdf, which writes the new file,
            //: cannot read it.
            return tr("This PDF cannot be read for deleting pages.");
        }
        return tr("This PDF cannot be read for extraction.");
    }
    const QString planError = plan_.errorText();
    if (!planError.isEmpty())
        return planError;
    if (passwordEdit_ && passwordEdit_->text().isEmpty())
        return tr("Enter the password for this PDF.");
    if (passwordRejected_)
        return tr("That password is not correct.");
    return {};
}

std::optional<QString> ExtractDialog::saveAsProblem() const
{
    const QString text = output_->text();
    if (text.trimmed().isEmpty())
        return plan_.destinationError(text, {});
    if (!checked_ || checked_->text != text)
        return std::nullopt;
    return plan_.destinationError(text, checked_->facts);
}

/// Applies a chosen destination only if the editor survives its picker.
void ExtractDialog::browseForOutput()
{
    //: Title of the file picker for the new file Delete pages writes.
    const QString title = plan_.mode() == ExtractPlan::Mode::Delete ? tr("Save Edited Copy")
                                                                     : tr("Save Extracted Pages");
    const QPointer<ExtractDialog> self(this);
    const QPointer<QFileDialog> picker = new QFileDialog(this, title);
    picker->setAcceptMode(QFileDialog::AcceptSave);
    picker->setFileMode(QFileDialog::AnyFile);
    picker->setWindowModality(Qt::WindowModal);
    picker->selectFile(plan_.resolvePath(output_->text()));
    //: File type filter. Keep "(*.pdf)".
    picker->setNameFilter(tr("PDF documents (*.pdf)"));
    const bool accepted = picker->exec() == QDialog::Accepted;
    const QStringList files = accepted && picker ? picker->selectedFiles() : QStringList{};
    delete picker.data();
    if (!self || files.isEmpty() || files.first().isEmpty())
        return;
    const QString picked = files.first();
    output_->setText(QDir::toNativeSeparators(picked));
    outputEdited_ = true;
    writeError_.clear();
    refresh();
}

void ExtractDialog::accept()
{
    applySplit(); // Enter queued behind a comma judges the rows the field shows
    if (const std::optional<QString> why = problem(); why && !why->isEmpty())
        return; // Enter with a disabled Extract does nothing
    pressed_ = plan_.job(output_->text());
    checkOutput();
}

/// Formats retained worker failures for the dialog or a hidden-owner notice.
QString ExtractDialog::failureText(const Choices &choices, ExtractPlan::Mode mode)
{
    if ((choices.failure == Choices::Failure::Read || choices.failure == Choices::Failure::Write)
        && (choices.error == PageOps::xfaTransformationError()
            || choices.error == qpdfWorker::failureText()))
        return choices.error;
    switch (choices.failure) {
    case Choices::Failure::None:
        return {};
    case Choices::Failure::Password:
        return tr("That password is not correct.");
    case Choices::Failure::Read:
        return mode == ExtractPlan::Mode::Delete
            ? tr("This PDF cannot be read for deleting pages.")
            : tr("This PDF cannot be read for extraction.");
    case Choices::Failure::Source:
        return mode == ExtractPlan::Mode::Delete
            ? QCoreApplication::translate("mervin::ExtractPlan",
                "The edited copy cannot replace the document it comes from.")
            : QCoreApplication::translate("mervin::ExtractPlan",
                "The extract cannot replace the document it comes from.");
    case Choices::Failure::Destination:
        return QCoreApplication::translate("mervin::ExtractPlan",
            "That file is open in a tab. Choose another name.");
    case Choices::Failure::ChangedCount:
        //: The source file changed its number of pages after the dialog's
        //: initial probe. The user's ranges remain and need another review.
        return tr("The page count changed. Check the ranges and try again.");
    case Choices::Failure::Write:
        if (mode == ExtractPlan::Mode::Delete) {
            //: %1 is the new file's name. "Delete pages" is the button's text.
            return tr("Could not write \"%1\". If another program has it open, close "
                      "it and press Delete pages again, or choose another name.")
                .arg(QFileInfo(choices.output).fileName());
        }
        //: %1 is the new file's name.
        return tr("Could not write \"%1\". If another program has it open, close it "
                  "and press Extract again, or choose another name.")
            .arg(QFileInfo(choices.output).fileName());
    }
    return {};
}

/// Copies the current plan and editable fields for asynchronous writing or retry.
ExtractDialog::Choices ExtractDialog::choices() const
{
    return {plan_.specs(), output_->text(), password_, outputEdited_, openWhenDone(),
            Choices::Failure::None, {}};
}

/// Captures an accepted plan after destination checks and overwrite approval.
void ExtractDialog::write()
{
    if (const std::optional<QString> why = problem(); !why || !why->isEmpty())
        return;
    const ExtractPlan::Job job = plan_.job(output_->text());
    const QPointer<ExtractDialog> self(this);
    if (checked_->facts.exists) {
        const QPointer<QMessageBox> question = new QMessageBox(QMessageBox::Question,
            windowTitle(),
            //: %1 is a file path.
            tr("\"%1\" already exists. Replace it?").arg(QDir::toNativeSeparators(job.path)),
            QMessageBox::Yes | QMessageBox::No, this);
        question->setDefaultButton(QMessageBox::No);
        question->setWindowModality(Qt::WindowModal);
        const bool replace = question->exec() == QMessageBox::Yes;
        delete question.data();
        if (!self || !replace)
            return;
    }
    if (passwordEdit_)
        password_ = passwordEdit_->text();
    job_ = job;
    QDialog::accept();
}

} // namespace mervin
