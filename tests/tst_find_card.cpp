#include "ui/FindCard.h"
#include "ui/PanelStack.h"

#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QLabel>
#include <QKeyEvent>
#include <QLineEdit>
#include <QMouseEvent>
#include <QSignalSpy>
#include <QTest>
#include <QToolButton>

using mervin::FindCard;

// The find card is the whole of find in document: it must open ready for typing,
// search a kept query again when it comes back, close on Escape, step with Enter,
// and keep the caret in the field when the user clicks an option. It talks to the
// viewer only through signals, so these tests drive it with no document.
class TstFindCard : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();

    void openWithPresetSearchesAtOnce();
    void reopeningSearchesTheKeptQuery();
    void openingAnOpenCardDoesNotSearchAgain();
    void escapeInTheFieldCloses();
    void enterStepsOnlyAfterTheQueryIsSearched();
    void steppingSearchesPendingTextFirst();
    void openingTheCardKeepsOtherPanelsInPlace();
    void aCardOverAMatchMovesToTheBottomRight_data();
    void aCardOverAMatchMovesToTheBottomRight();
    void aCardAsideStaysAboveWidgetsAddedLater();
    void draggingACardAsideMovesItFromWhereItIs();
    void clickingAnOptionKeepsTheCaretInTheField();
    void countShowsMatchesOrNoResults();
    void pasteTrimsOuterWhitespace();
    void typingPreservesOuterWhitespace();
    void dismissCancelsThePendingQuery();
    void wholeWordAndPendingPreviousSearchTheCurrentText();
    void keysOutsideTheFieldStayInsideTheCard();

private:
    QWidget *viewport_ = nullptr;
    mervin::PanelStack *stack_ = nullptr;
    FindCard *card_ = nullptr;

    QLineEdit *field() const { return card_->findChild<QLineEdit *>(QStringLiteral("findField")); }
    QCheckBox *checkBox(const QString &text) const
    {
        for (QCheckBox *box : card_->findChildren<QCheckBox *>())
            if (box->text() == text)
                return box;
        return nullptr;
    }
};

void TstFindCard::init()
{
    // A stand-in for the viewer's viewport: the card is its child, as in TabPage.
    // It takes focus on click like the viewer does, so a click that the card lets
    // through would move focus out of the field here too.
    viewport_ = new QWidget;
    viewport_->setFocusPolicy(Qt::StrongFocus);
    viewport_->resize(1000, 500);
    stack_ = new mervin::PanelStack(viewport_, viewport_);
    card_ = new FindCard(viewport_);
    card_->setStack(stack_);
    stack_->addPanel(card_);
    viewport_->show();
    QVERIFY(QTest::qWaitForWindowExposed(viewport_));
}

void TstFindCard::cleanup()
{
    delete viewport_;
    viewport_ = nullptr;
}

void TstFindCard::openWithPresetSearchesAtOnce()
{
    QSignalSpy search(card_, &FindCard::searchChanged);
    QSignalSpy opened(card_, &FindCard::openChanged);
    QVERIFY(!card_->isOpen());

    card_->open(QStringLiteral("clause"));

    QVERIFY(card_->isOpen());
    QCOMPARE(opened.count(), 1);
    QCOMPARE(opened.at(0).at(0).toBool(), true);
    // A preset is the selected text: search it now, without the typing debounce.
    QCOMPARE(search.count(), 1);
    QCOMPARE(search.at(0).at(0).toString(), QStringLiteral("clause"));
    QCOMPARE(field()->selectedText(), QStringLiteral("clause"));
}

void TstFindCard::reopeningSearchesTheKeptQuery()
{
    QSignalSpy search(card_, &FindCard::searchChanged);
    QSignalSpy opened(card_, &FindCard::openChanged);
    card_->open();
    field()->setText(QStringLiteral("invoice"));
    QTRY_COMPARE(search.count(), 1); // debounced while typing

    card_->dismiss();
    QVERIFY(!card_->isOpen());
    QCOMPARE(opened.count(), 2);
    QCOMPARE(opened.at(1).at(0).toBool(), false);
    QCOMPARE(card_->query(), QStringLiteral("invoice")); // the query is kept

    // Closing cleared the highlights, so opening again has to search again.
    card_->open();
    QCOMPARE(search.count(), 2);
    QCOMPARE(search.at(1).at(0).toString(), QStringLiteral("invoice"));
}

void TstFindCard::openingAnOpenCardDoesNotSearchAgain()
{
    card_->open(QStringLiteral("term"));
    QSignalSpy search(card_, &FindCard::searchChanged);
    QSignalSpy opened(card_, &FindCard::openChanged);

    // Ctrl+F while the card is open only selects the query again: re-searching
    // would throw away the current match position.
    card_->open();

    QVERIFY(search.isEmpty());
    QVERIFY(opened.isEmpty());
    QCOMPARE(field()->selectedText(), QStringLiteral("term"));
}

void TstFindCard::escapeInTheFieldCloses()
{
    card_->open(QStringLiteral("term"));
    QSignalSpy opened(card_, &FindCard::openChanged);

    QTest::keyClick(field(), Qt::Key_Escape);

    QVERIFY(!card_->isOpen());
    QCOMPARE(opened.count(), 1);
    QCOMPARE(opened.at(0).at(0).toBool(), false);
}

void TstFindCard::enterStepsOnlyAfterTheQueryIsSearched()
{
    card_->open();
    QSignalSpy search(card_, &FindCard::searchChanged);
    QSignalSpy next(card_, &FindCard::findNext);
    QSignalSpy prev(card_, &FindCard::findPrev);

    // Enter right after typing searches now instead of waiting for the debounce,
    // and does not step: there is nothing to step through yet.
    QTest::keyClicks(field(), QStringLiteral("rate"));
    QTest::keyClick(field(), Qt::Key_Return);
    QCOMPARE(search.count(), 1);
    QVERIFY(next.isEmpty());

    card_->setResultCount(1, 3);
    QTest::keyClick(field(), Qt::Key_Return);
    QCOMPARE(next.count(), 1);
    QTest::keyClick(field(), Qt::Key_Return, Qt::ShiftModifier);
    QCOMPARE(prev.count(), 1);
    QCOMPARE(search.count(), 1);
}

void TstFindCard::steppingSearchesPendingTextFirst()
{
    card_->open(QStringLiteral("old"));
    card_->setResultCount(1, 4);
    QSignalSpy search(card_, &FindCard::searchChanged);
    QSignalSpy next(card_, &FindCard::findNext);

    // F3 and the chevrons go through next(). Right after typing, stepping would
    // walk the previous query's matches, so the new text is searched instead.
    field()->setText(QStringLiteral("new"));
    card_->next();
    QCOMPARE(search.count(), 1);
    QCOMPARE(search.at(0).at(0).toString(), QStringLiteral("new"));
    QVERIFY(next.isEmpty());

    card_->next();
    QCOMPARE(next.count(), 1);
}

void TstFindCard::openingTheCardKeepsOtherPanelsInPlace()
{
    // A narrower panel below the card in the same stack, like the Measure panel.
    auto *panel = new QWidget(viewport_);
    panel->setFixedSize(300, 120);
    stack_->addPanel(panel);
    panel->show();
    stack_->relayout();
    const int rightEdge = panel->geometry().right();
    QCOMPARE(rightEdge, viewport_->width() - 12 - 1); // 12px from the viewport edge

    card_->open();
    QVERIFY(card_->width() > panel->width());
    // The stack is right-aligned: the wider card must not drag the panel left.
    QCOMPARE(panel->geometry().right(), rightEdge);
    QCOMPARE(card_->geometry().right(), rightEdge);
    QVERIFY(panel->geometry().top() > card_->geometry().bottom());
}

void TstFindCard::aCardOverAMatchMovesToTheBottomRight_data()
{
    QTest::addColumn<QString>("match");
    QTest::addColumn<bool>("panelInTheCorner");
    QTest::addColumn<bool>("aside");
    QTest::newRow("under the card") << QStringLiteral("card") << false << true;
    QTest::newRow("under the card and the corner") << QStringLiteral("right edge") << false << false;
    QTest::newRow("clear of the card") << QStringLiteral("left") << false << false;
    QTest::newRow("another panel in the corner") << QStringLiteral("card") << true << false;
}

// A match under the card that the viewer cannot scroll clear moves the card to the bottom
// right, with the same insets, and the typing stays. It stays where it is when the match
// would be under it there too, or another panel is there. A clear match puts it back.
void TstFindCard::aCardOverAMatchMovesToTheBottomRight()
{
    QFETCH(QString, match);
    QFETCH(bool, panelInTheCorner);
    QFETCH(bool, aside);
    QWidget *panel = nullptr;
    if (panelInTheCorner) {
        panel = new QWidget(viewport_);
        panel->setFixedSize(300, 400);
        stack_->addPanel(panel);
        panel->show();
    }
    viewport_->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(viewport_));
    card_->open(QStringLiteral("term"));
    QVERIFY(field()->hasFocus());
    const QRect usual = card_->geometry();
    const QRect panelPlace = panel ? panel->geometry() : QRect();
    const QRectF cover = match == QStringLiteral("card") ? QRectF(usual.center(), QSizeF(40, 10))
        : match == QStringLiteral("right edge") ? QRectF(usual.right() - 20, 0, 10, viewport_->height())
        : QRectF(10, usual.top(), 40, 10);

    stack_->keepClearOf(card_, cover);

    QCOMPARE(stack_->isAside(card_), aside);
    if (aside) {
        QCOMPARE(card_->geometry().right(), usual.right());
        QCOMPARE(viewport_->height() - 1 - card_->geometry().bottom(), usual.top());
        QVERIFY(!QRectF(card_->geometry()).intersects(cover));
    } else {
        QCOMPARE(card_->geometry(), usual);
    }
    QCOMPARE(stack_->stackGeometry(card_), usual);
    if (panel)
        QCOMPARE(panel->geometry(), panelPlace);
    QVERIFY(field()->hasFocus());
    QCOMPARE(field()->text(), QStringLiteral("term"));

    stack_->keepClearOf(card_, QRectF(10, usual.top(), 40, 10));
    QVERIFY(!stack_->isAside(card_));
    QCOMPARE(card_->geometry(), usual);
    QVERIFY(field()->hasFocus());
}

// A form field editor made after the card moved aside, as when a page scrolls into view,
// must not cover the card.
void TstFindCard::aCardAsideStaysAboveWidgetsAddedLater()
{
    card_->open(QStringLiteral("term"));
    stack_->keepClearOf(card_, QRectF(card_->geometry().center(), QSizeF(40, 10)));
    QVERIFY(stack_->isAside(card_));
    auto *editor = new QLineEdit(viewport_);
    editor->setGeometry(card_->geometry());
    editor->show();
    QWidget *top = viewport_->childAt(card_->geometry().center());
    QVERIFY(top == card_ || card_->isAncestorOf(top));
}

// Dragging the card from the corner moves it from there, with the rest of the stack.
void TstFindCard::draggingACardAsideMovesItFromWhereItIs()
{
    card_->open(QStringLiteral("term"));
    stack_->keepClearOf(card_, QRectF(card_->geometry().center(), QSizeF(40, 10)));
    QVERIFY(stack_->isAside(card_));
    const QRect corner = card_->geometry();
    const QPoint body(2, 2);
    QVERIFY(!card_->childAt(body));
    const QPoint global(500, 500);
    const QPoint delta(-60, -40);
    QMouseEvent press(QEvent::MouseButtonPress, body, global, Qt::LeftButton, Qt::LeftButton, {});
    QCoreApplication::sendEvent(card_, &press);
    QMouseEvent move(QEvent::MouseMove, body + delta, global + delta, Qt::NoButton, Qt::LeftButton, {});
    QCoreApplication::sendEvent(card_, &move);
    QMouseEvent release(QEvent::MouseButtonRelease, body + delta, global + delta, Qt::LeftButton,
                        Qt::NoButton, {});
    QCoreApplication::sendEvent(card_, &release);

    QVERIFY(!stack_->isAside(card_));
    QCOMPARE(card_->geometry(), corner.translated(delta));
}

void TstFindCard::clickingAnOptionKeepsTheCaretInTheField()
{
    viewport_->activateWindow();
    QVERIFY(QTest::qWaitForWindowActive(viewport_));
    card_->open(QStringLiteral("term"));
    QVERIFY(field()->hasFocus());
    QSignalSpy search(card_, &FindCard::searchChanged);

    QCheckBox *matchCase = checkBox(QStringLiteral("Match case"));
    QVERIFY(matchCase);
    QTest::mouseClick(matchCase, Qt::LeftButton, {}, QPoint(4, matchCase->height() / 2));

    QVERIFY(matchCase->isChecked());
    QCOMPARE(search.count(), 1);
    QCOMPARE(search.at(0).at(1).toBool(), true);
    // The bug this pins: a click used to move focus to the checkbox, so the next
    // keystroke went nowhere and the field lost its active look.
    QVERIFY(field()->hasFocus());
}

void TstFindCard::countShowsMatchesOrNoResults()
{
    card_->open();
    auto *count = card_->findChild<QLabel *>(QStringLiteral("findCount"));
    QVERIFY(count);
    QToolButton *next = nullptr;
    for (QToolButton *b : card_->findChildren<QToolButton *>())
        if (b->toolTip().startsWith(QStringLiteral("Next match")))
            next = b;
    QVERIFY(next);

    card_->setResultCount(0, 0); // empty field: no count at all
    QVERIFY(count->text().isEmpty());
    QVERIFY(!next->isEnabled());

    field()->setText(QStringLiteral("zzz"));
    card_->setResultCount(0, 0);
    QCOMPARE(count->text(), QStringLiteral("No results"));
    QVERIFY(!next->isEnabled());

    card_->setResultCount(2, 5);
    QCOMPARE(count->text(), QStringLiteral("2 of 5"));
    QVERIFY(next->isEnabled());
    // The count sits inside the field, and typed text stops short of it.
    QVERIFY(field()->textMargins().right() > count->width());
}

// The field is a SearchLineEdit, shared with the Recent page: a pasted line
// searches for its text, not for the newline copied with it.
void TstFindCard::pasteTrimsOuterWhitespace()
{
    card_->open();
    QApplication::clipboard()->setText(QStringLiteral("  annual report  \n"));
    field()->setText(QStringLiteral("find: "));
    field()->setCursorPosition(field()->text().size());
    QTest::keyClick(field(), Qt::Key_V, Qt::ControlModifier);

    QCOMPARE(field()->text(), QStringLiteral("find: annual report"));
}

void TstFindCard::typingPreservesOuterWhitespace()
{
    card_->open();
    QTest::keyClicks(field(), QStringLiteral("  annual report  "));

    QCOMPARE(field()->text(), QStringLiteral("  annual report  "));
}

/// A closed card must not restart highlights when its typing debounce expires.
void TstFindCard::dismissCancelsThePendingQuery()
{
    card_->open();
    QSignalSpy searched(card_, &FindCard::searchChanged);
    QTest::keyClicks(field(), QStringLiteral("pending"));
    card_->dismiss();
    // Observe beyond the documented 200 ms typing debounce.
    QVERIFY(!searched.wait(350));
    QVERIFY(searched.isEmpty());
    card_->open();
    QCOMPARE(searched.count(), 1);
    QCOMPARE(searched.first().at(0).toString(), QStringLiteral("pending"));
}

void TstFindCard::wholeWordAndPendingPreviousSearchTheCurrentText()
{
    card_->open(QStringLiteral("old"));
    QSignalSpy searched(card_, &FindCard::searchChanged);
    QSignalSpy previous(card_, &FindCard::findPrev);
    auto *whole = checkBox(QStringLiteral("Whole word"));
    QVERIFY(whole);
    QTest::mouseClick(whole, Qt::LeftButton, {}, QPoint(4, whole->height() / 2));
    QCOMPARE(searched.count(), 1);
    QCOMPARE(searched.first(), QVariantList({QStringLiteral("old"), false, true}));
    field()->selectAll();
    QTest::keyClicks(field(), QStringLiteral("replacement"));
    QTest::keyClick(field(), Qt::Key_Return, Qt::ShiftModifier);
    QCOMPARE(searched.count(), 2);
    QCOMPARE(searched.last(), QVariantList({QStringLiteral("replacement"), false, true}));
    QVERIFY(previous.isEmpty());
    QTest::keyClick(field(), Qt::Key_Return, Qt::ShiftModifier);
    QCOMPARE(previous.count(), 1);
}

/// Unused keys must not reach page actions when a tabbed-to control has focus.
void TstFindCard::keysOutsideTheFieldStayInsideTheCard()
{
    class KeyObserver : public QObject
    {
    public:
        int presses = 0;
        bool eventFilter(QObject *, QEvent *event) override
        {
            if (event->type() == QEvent::KeyPress)
                ++presses;
            return false;
        }
    } observer;
    viewport_->installEventFilter(&observer);
    card_->open(QStringLiteral("term"));
    auto *whole = checkBox(QStringLiteral("Whole word"));
    QVERIFY(whole);
    whole->setFocus(Qt::TabFocusReason);
    QTest::keyClick(whole, Qt::Key_Backspace);
    QCOMPARE(observer.presses, 0);
    QVERIFY(card_->isOpen());
    QCOMPARE(card_->query(), QStringLiteral("term"));
    QSignalSpy opened(card_, &FindCard::openChanged);
    QTest::keyClick(whole, Qt::Key_Escape);
    QVERIFY(!card_->isOpen());
    QCOMPARE(opened.count(), 1);
    QCOMPARE(opened.first().at(0).toBool(), false);
    QCOMPARE(observer.presses, 0);
}

QTEST_MAIN(TstFindCard)
#include "tst_find_card.moc"
