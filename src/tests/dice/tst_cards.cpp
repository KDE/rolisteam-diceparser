// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#include <memory>

#include <QtCore/QCoreApplication>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtTest/QtTest>

#include "diceparser/diceparser.h"
#include "diceparser/diceparserhelper.h"
#include "diceparser/directaccessdatastructure.h"
#include "diceparser/cardtools.h"

#include "result/cardresult.h"

//
// Card deck tests: the low level operations of the decks:: namespace are
// exercised directly on a CardResult, and the card commands (C/z/w/q/v) are
// run end to end through DiceParser. The hand of a card command is the STRING
// result of the leaf node (the drawn cards joined with a comma); the deck
// state itself is observed indirectly by drawing from it afterwards.
//

namespace
{
constexpr const char* C1= "c1";
constexpr const char* C2= "c2";
constexpr const char* C3= "c3";
constexpr const char* C4= "c4";
constexpr const char* C5= "c5";

QStringList fiveCards()
{
    return QStringList{QString::fromLatin1(C1), QString::fromLatin1(C2), QString::fromLatin1(C3),
                       QString::fromLatin1(C4), QString::fromLatin1(C5)};
}

// The deck dictionary shared by the end to end tests: "five" holds 5 cards and
// "two" holds 2 cards.
const OrderedKeyValue<QString, QStringList>& cardDeckDict()
{
    static OrderedKeyValue<QString, QStringList> dict;
    if(dict.isEmpty())
    {
        dict.append(QStringLiteral("five"), fiveCards());
        dict.append(QStringLiteral("two"), QStringList{QStringLiteral("t1"), QStringLiteral("t2")});
    }
    return dict;
}

// Parse + execute a card command. The hand (the drawn cards) is returned as a
// list; false is returned when the command fails to parse or to run.
bool runCardCommand(const QString& cmd, QStringList& hand)
{
    DiceParser parser;
    parser.setDeckDict(cardDeckDict());
    if(!parser.parseLine(cmd))
        return false;
    parser.start();
    if(!parser.humanReadableError().isEmpty())
        return false;
    bool hasAlias= false;
    auto strings= parser.stringResultFromEachInstruction(hasAlias);
    hand= strings.value(0).split(',', Qt::SkipEmptyParts);
    return true;
}

// Same as runCardCommand but expects success, failing the test otherwise.
void requireCardCommand(const QString& cmd, const QStringList& expectedHand)
{
    QStringList hand;
    QVERIFY2(runCardCommand(cmd, hand), qPrintable(QStringLiteral("command failed: ") + cmd));
    QCOMPARE(hand.join(','), expectedHand.join(','));
}

// Same as runCardCommand but expects failure.
void requireCardCommandFails(const QString& cmd)
{
    QStringList hand;
    QVERIFY2(!runCardCommand(cmd, hand), qPrintable(QStringLiteral("command should have failed: ") + cmd));
}
} // namespace

class TestCards : public QObject
{
    Q_OBJECT

private slots:
    // decks:: level
    void drawTest();
    void drawWithReplacementTest();
    void drawFailureTest();
    void insertTest();
    void insertFailureTest();
    void cutTest();
    void shuffleTest();
    void resetTest();
    void clearTest();
    void cardResultCopyTest();

    // end to end, through DiceParser
    void drawCommandTest();
    void drawPositionCommandTest();
    void replacementCommandTest();
    void shuffleCommandTest();
    void cutCommandTest();
    void resetCommandTest();
    void insertCommandTest();
    void errorCommandTest();
    void multiDeckTest();
    void chainedDrawCommandTest();
    void caseInsensitiveCommandTest();
    void chainedOperationCommandTest();
    void degenerateDeckCommandTest();
    void standaloneCommandTest();
};

// ---------------------------------------------------------------------------
// decks::draw
// ---------------------------------------------------------------------------
void TestCards::drawTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());

    // Draw from the top of the deck.
    QVERIFY(decks::draw(2, result));
    QCOMPARE(result.cards().join(','), QStringLiteral("c1,c2"));
    QCOMPARE(result.deck().join(','), QStringLiteral("c3,c4,c5"));

    // Draw from an arbitrary position: each removal shifts the next card into
    // the 'from' slot.
    QVERIFY(decks::draw(1, result, -1, 1));
    QCOMPARE(result.cards().join(','), QStringLiteral("c1,c2,c4"));
    QCOMPARE(result.deck().join(','), QStringLiteral("c3,c5"));

    // Draw everything that is left.
    QVERIFY(decks::draw(2, result, -1, 0));
    QCOMPARE(result.cards().join(','), QStringLiteral("c1,c2,c4,c3,c5"));
    QCOMPARE(result.deck().join(','), QString());
}

void TestCards::drawWithReplacementTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());

    // Draw 2 cards from the bottom and put them back on top of the deck: the
    // deck keeps every card, the hand gains the drawn ones.
    QVERIFY(decks::draw(2, result, 0, 3));
    QCOMPARE(result.cards().join(','), QStringLiteral("c4,c5"));
    QCOMPARE(result.deck().join(','), QStringLiteral("c4,c5,c1,c2,c3"));

    // Draw 1 card and put it back at position 2.
    QVERIFY(decks::draw(1, result, 2, 0));
    QCOMPARE(result.cards().join(','), QStringLiteral("c4,c5,c4"));
    QCOMPARE(result.deck().join(','), QStringLiteral("c5,c1,c4,c2,c3"));

    // A replacement position beyond the deck is clamped: the drawn card moves
    // from the top to the bottom of the deck.
    QVERIFY(decks::draw(1, result, 99, 0));
    QCOMPARE(result.cards().join(','), QStringLiteral("c4,c5,c4,c5"));
    QCOMPARE(result.deck().join(','), QStringLiteral("c1,c4,c2,c3,c5"));
}

void TestCards::drawFailureTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());

    // A non positive count or a request that does not fit in the deck fails
    // and leaves the result untouched.
    QVERIFY(!decks::draw(0, result));
    QVERIFY(!decks::draw(-2, result));
    QVERIFY(!decks::draw(6, result));
    QVERIFY(!decks::draw(2, result, -1, 4)); // 4 + 2 > 5
    QVERIFY(!decks::draw(1, result, -1, -1));

    QCOMPARE(result.cards(), QStringList());
    QCOMPARE(result.deck(), fiveCards());
}

// ---------------------------------------------------------------------------
// decks::insert
// ---------------------------------------------------------------------------
void TestCards::insertTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());

    // Return the hand to the top of the deck.
    QVERIFY(decks::draw(2, result));
    QVERIFY(decks::insert(0, result.cards(), result));
    QCOMPARE(result.deck(), fiveCards());
    QCOMPARE(result.cards(), QStringList());

    // Insert a single card in the middle of the deck.
    QVERIFY(decks::draw(1, result));
    QVERIFY(decks::insert(2, result.cards(), result));
    QCOMPARE(result.deck().join(','), QStringLiteral("c2,c3,c1,c4,c5"));
    QCOMPARE(result.cards(), QStringList());

    // Several cards are inserted one after the other at the given position.
    CardResult other;
    other.setDeck(QStringList{QStringLiteral("d1"), QStringLiteral("d2")});
    other.setCards(QStringList{QStringLiteral("x1"), QStringLiteral("x2")});
    QVERIFY(decks::insert(1, other.cards(), other));
    QCOMPARE(other.deck().join(','), QStringLiteral("d1,x1,x2,d2"));
    QCOMPARE(other.cards(), QStringList());

    // An empty list is a no-op.
    auto deckBeforeNoOp= result.deck();
    QVERIFY(decks::insert(0, {}, result));
    QCOMPARE(result.deck(), deckBeforeNoOp);
}

void TestCards::insertFailureTest()
{
    CardResult result;
    result.setDeck(QStringList{QStringLiteral("c1"), QStringLiteral("c2")});
    result.setOriginDeck(fiveCards());
    result.setCards(QStringList{QStringLiteral("c9")});

    // A card which is not in the hand is refused...
    QVERIFY(!decks::insert(0, QStringList{QStringLiteral("c9"), QStringLiteral("c8")}, result));
    // ...and so is a card which is already in the deck.
    QVERIFY(!decks::insert(0, QStringList{QStringLiteral("c1")}, result));

    // A refused insert changes nothing.
    QCOMPARE(result.deck().join(','), QStringLiteral("c1,c2"));
    QCOMPARE(result.cards().join(','), QStringLiteral("c9"));
}

// ---------------------------------------------------------------------------
// decks::cut
// ---------------------------------------------------------------------------
void TestCards::cutTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());
    result.setCards(QStringList{QStringLiteral("h1")});

    // The first 2 cards move to the bottom of the deck.
    decks::cut(2, result);
    QCOMPARE(result.deck().join(','), QStringLiteral("c3,c4,c5,c1,c2"));
    // The hand is untouched by a cut.
    QCOMPARE(result.cards().join(','), QStringLiteral("h1"));

    // A non positive index is a no-op.
    decks::cut(0, result);
    decks::cut(-3, result);
    QCOMPARE(result.deck().join(','), QStringLiteral("c3,c4,c5,c1,c2"));

    // An index beyond the deck is clamped: moving every card keeps the order.
    decks::cut(10, result);
    QCOMPARE(result.deck().join(','), QStringLiteral("c3,c4,c5,c1,c2"));

    // Cutting a single card moves it to the bottom.
    decks::cut(1, result);
    QCOMPARE(result.deck().join(','), QStringLiteral("c4,c5,c1,c2,c3"));

    // An empty deck does not crash.
    CardResult empty;
    decks::cut(2, empty);
    QCOMPARE(empty.deck(), QStringList());
}

// ---------------------------------------------------------------------------
// decks::shuffle
// ---------------------------------------------------------------------------
void TestCards::shuffleTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());
    result.setCards(QStringList{QStringLiteral("h1")});

    decks::shuffle(result);

    // The shuffle keeps every card, in some order, and the hand is untouched.
    QCOMPARE(result.deck().size(), 5);
    auto sorted= result.deck();
    std::sort(sorted.begin(), sorted.end());
    QCOMPARE(sorted, fiveCards());
    QCOMPARE(result.cards().join(','), QStringLiteral("h1"));

    // Shuffling an empty deck is safe.
    CardResult empty;
    decks::shuffle(empty);
    QCOMPARE(empty.deck(), QStringList());
}

// ---------------------------------------------------------------------------
// decks::reset
// ---------------------------------------------------------------------------
void TestCards::resetTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());

    // Draw a few cards, cut the deck, then reset: the deck is back to its
    // initial state and the hand is empty.
    QVERIFY(decks::draw(2, result));
    decks::cut(2, result);
    decks::reset(result);
    QCOMPARE(result.deck(), fiveCards());
    QCOMPARE(result.cards(), QStringList());

    // The origin deck is the one which is restored, not the current deck.
    CardResult other;
    other.setDeck(QStringList{QStringLiteral("d1"), QStringLiteral("d2")});
    other.setOriginDeck(QStringList{QStringLiteral("o1"), QStringLiteral("o2"), QStringLiteral("o3")});
    decks::reset(other);
    QCOMPARE(other.deck().join(','), QStringLiteral("o1,o2,o3"));
}

// ---------------------------------------------------------------------------
// decks::clear
// ---------------------------------------------------------------------------
void TestCards::clearTest()
{
    CardResult result;
    result.setDeck(fiveCards());
    result.setOriginDeck(fiveCards());
    result.setCards(QStringList{QStringLiteral("c1")});

    // A partial clear only empties the hand.
    decks::clear(result, false);
    QCOMPARE(result.cards(), QStringList());
    QCOMPARE(result.deck(), fiveCards());

    // A full clear empties the deck as well.
    decks::clear(result, true);
    QCOMPARE(result.deck(), QStringList());
}

// ---------------------------------------------------------------------------
// CardResult: the copy keeps the whole state (deck, hand and origin deck).
// ---------------------------------------------------------------------------
void TestCards::cardResultCopyTest()
{
    CardResult result;
    result.setDeck(QStringList{QStringLiteral("c1"), QStringLiteral("c2")});
    result.setOriginDeck(fiveCards());
    result.setCards(QStringList{QStringLiteral("c1")});

    auto copy= static_cast<CardResult*>(result.getCopy());
    QVERIFY(copy != nullptr);
    QCOMPARE(copy->deck().join(','), QStringLiteral("c1,c2"));
    QCOMPARE(copy->cards().join(','), QStringLiteral("c1"));
    QCOMPARE(copy->originDeck(), fiveCards());
    QCOMPARE(copy->deckCount(), 2);

    // Two results keep independent origin decks: resetting one does not
    // restore the deck of the other.
    CardResult a;
    a.setDeck(QStringList{QStringLiteral("a1"), QStringLiteral("a2")});
    a.setOriginDeck(QStringList{QStringLiteral("a1"), QStringLiteral("a2")});
    CardResult b;
    b.setDeck(QStringList{QStringLiteral("b1")});
    b.setOriginDeck(QStringList{QStringLiteral("b1")});

    decks::reset(a);
    decks::reset(b);
    QCOMPARE(a.deck().join(','), QStringLiteral("a1,a2"));
    QCOMPARE(b.deck().join(','), QStringLiteral("b1"));
}

// ---------------------------------------------------------------------------
// End to end: draw commands. C draws, the count comes from the preceding
// number (a standalone C draws a single card).
// ---------------------------------------------------------------------------
void TestCards::drawCommandTest()
{
    requireCardCommand(QStringLiteral("C\"five\""), QStringList{QStringLiteral("c1")});
    requireCardCommand(QStringLiteral("1C\"five\""), QStringList{QStringLiteral("c1")});
    requireCardCommand(QStringLiteral("2C\"five\""), QStringList{QStringLiteral("c1"), QStringLiteral("c2")});
    requireCardCommand(QStringLiteral("4C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2"), QStringLiteral("c3"),
                                   QStringLiteral("c4")});
    requireCardCommand(QStringLiteral("5C\"five\""), fiveCards());
}

// ---------------------------------------------------------------------------
// End to end: the [position] parameter of a draw. "" / - / _ / * / | are
// top / middle / bottom / random / at-position.
// ---------------------------------------------------------------------------
void TestCards::drawPositionCommandTest()
{
    // Bottom and middle.
    requireCardCommand(QStringLiteral("1C\"five\"[_]"), QStringList{QStringLiteral("c5")});
    requireCardCommand(QStringLiteral("1C\"five\"[-]"), QStringList{QStringLiteral("c3")});

    // At a given position.
    requireCardCommand(QStringLiteral("2C\"five\"[|1]"),
                       QStringList{QStringLiteral("c2"), QStringLiteral("c3")});

    // A position too close to the bottom is pulled back so the whole block
    // still fits into the deck.
    requireCardCommand(QStringLiteral("2C\"five\"[_]"),
                       QStringList{QStringLiteral("c4"), QStringLiteral("c5")});
    requireCardCommand(QStringLiteral("1C\"five\"[|9]"), QStringList{QStringLiteral("c5")});

    // A random draw returns exactly one card of the deck.
    QStringList hand;
    QVERIFY(runCardCommand(QStringLiteral("1C\"five\"[*]"), hand));
    QCOMPARE(hand.size(), 1);
    QVERIFY(fiveCards().contains(hand.first()));
}

// ---------------------------------------------------------------------------
// End to end: the [position,replacement] parameters. ° puts the drawn cards
// back on top of the deck (they stay in the hand as well).
// ---------------------------------------------------------------------------
void TestCards::replacementCommandTest()
{
    // Draw 2 from the bottom with replacement on top: the deck keeps every
    // card, so the following draw of 5 cards returns the 2 looked at cards
    // plus the 5 of the deck.
    requireCardCommand(QStringLiteral("2C\"five\"[_,°]5C\"five\""),
                       QStringList{QStringLiteral("c4"), QStringLiteral("c5"), QStringLiteral("c4"),
                                   QStringLiteral("c5"), QStringLiteral("c1"), QStringLiteral("c2"),
                                   QStringLiteral("c3")});

    // An unknown position character falls back to the top, p puts the drawn
    // card back at its original position.
    requireCardCommand(QStringLiteral("1C\"five\"[°,p]"), QStringList{QStringLiteral("c1")});

    // OnBottom: the drawn card is put back at the bottom of the deck, so the
    // deck is unchanged and the following draw returns the original deck.
    requireCardCommand(QStringLiteral("1C\"five\"[_,_]5C\"five\""),
                       QStringList{QStringLiteral("c5"), QStringLiteral("c1"), QStringLiteral("c2"),
                                   QStringLiteral("c3"), QStringLiteral("c4"), QStringLiteral("c5")});

    // OnPreviousPos: the card is put back where it was drawn from (here the
    // middle of the deck), the deck is unchanged.
    requireCardCommand(QStringLiteral("1C\"five\"[-,p]5C\"five\""),
                       QStringList{QStringLiteral("c3"), QStringLiteral("c1"), QStringLiteral("c2"),
                                   QStringLiteral("c3"), QStringLiteral("c4"), QStringLiteral("c5")});
}

// ---------------------------------------------------------------------------
// End to end: shuffle (w) keeps every card of the deck.
// ---------------------------------------------------------------------------
void TestCards::shuffleCommandTest()
{
    QStringList hand;
    QVERIFY(runCardCommand(QStringLiteral("w\"five\"5C\"five\""), hand));
    QCOMPARE(hand.size(), 5);
    auto sorted= hand;
    std::sort(sorted.begin(), sorted.end());
    QCOMPARE(sorted, fiveCards());

    // A standalone shuffle produces no card in the hand and no error.
    requireCardCommand(QStringLiteral("w\"five\""), QStringList());
}

// ---------------------------------------------------------------------------
// End to end: cut (q) moves the first cards of the deck to the bottom. The
// optional [position] parameter selects where the cut happens.
// ---------------------------------------------------------------------------
void TestCards::cutCommandTest()
{
    // Middle cut of 5 cards: the first 2 move to the bottom.
    requireCardCommand(QStringLiteral("q\"five\"5C\"five\""),
                       QStringList{QStringLiteral("c3"), QStringLiteral("c4"), QStringLiteral("c5"),
                                   QStringLiteral("c1"), QStringLiteral("c2")});

    // Bottom cut: only the last card moves to the bottom.
    requireCardCommand(QStringLiteral("q\"five\"[_]5C\"five\""),
                       QStringList{QStringLiteral("c5"), QStringLiteral("c1"), QStringLiteral("c2"),
                                   QStringLiteral("c3"), QStringLiteral("c4")});

    // Cut at a given position.
    requireCardCommand(QStringLiteral("q\"five\"[|1]5C\"five\""),
                       QStringList{QStringLiteral("c2"), QStringLiteral("c3"), QStringLiteral("c4"),
                                   QStringLiteral("c5"), QStringLiteral("c1")});

    // A standalone cut produces no card in the hand and no error.
    requireCardCommand(QStringLiteral("q\"five\""), QStringList());
}

// ---------------------------------------------------------------------------
// End to end: reset (v) restores the initial deck and empties the hand.
// ---------------------------------------------------------------------------
void TestCards::resetCommandTest()
{
    requireCardCommand(QStringLiteral("2C\"five\"v\"five\"2C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2")});
    requireCardCommand(QStringLiteral("3C\"five\"v\"five\"5C\"five\""), fiveCards());

    // A reset empties the hand.
    requireCardCommand(QStringLiteral("2C\"five\"v\"five\""), QStringList());
}

// ---------------------------------------------------------------------------
// End to end: insert (z) returns the cards of the hand to the deck.
// ---------------------------------------------------------------------------
void TestCards::insertCommandTest()
{
    // The hand goes back to the top of the deck, the next draw sees the
    // restored deck.
    requireCardCommand(QStringLiteral("2C\"five\"Z\"five\"3C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2"), QStringLiteral("c3")});
    requireCardCommand(QStringLiteral("2C\"five\"Z\"five\"5C\"five\""), fiveCards());

    // Draw from the bottom, insert the hand back: the deck now starts with the
    // 2 drawn cards.
    requireCardCommand(QStringLiteral("2C\"five\"[_]Z\"five\"5C\"five\""),
                       QStringList{QStringLiteral("c4"), QStringLiteral("c5"), QStringLiteral("c1"),
                                   QStringLiteral("c2"), QStringLiteral("c3")});

    // Inserting with an empty hand is a no-op.
    requireCardCommand(QStringLiteral("2C\"five\"Z\"five\"Z\"five\""), QStringList());
}

// ---------------------------------------------------------------------------
// End to end: the error paths report a readable error and no result.
// ---------------------------------------------------------------------------
void TestCards::errorCommandTest()
{
    // Drawing more cards than the deck holds.
    {
        DiceParser parser;
        parser.setDeckDict(cardDeckDict());
        QVERIFY(parser.parseLine(QStringLiteral("6C\"five\"")));
        parser.start();
        QVERIFY(!parser.errorMap().isEmpty());
        QVERIFY(parser.humanReadableError().contains(QStringLiteral("only 5 card")));
    }

    // Drawing zero card.
    {
        DiceParser parser;
        parser.setDeckDict(cardDeckDict());
        QVERIFY(parser.parseLine(QStringLiteral("0C\"five\"")));
        parser.start();
        QVERIFY(!parser.errorMap().isEmpty());
        QVERIFY(parser.humanReadableError().contains(QStringLiteral("No card to draw")));
    }

    // An unknown deck name is reported (the deck selector lives outside of the
    // node chain, its error must still surface).
    {
        DiceParser parser;
        parser.setDeckDict(cardDeckDict());
        QVERIFY(parser.parseLine(QStringLiteral("C\"missing\"")));
        parser.start();
        QVERIFY(!parser.errorMap().isEmpty());
        QVERIFY(parser.humanReadableError().contains(QStringLiteral("Deck can't be found")));
    }

    // A card command without a deck name does not parse.
    requireCardCommandFails(QStringLiteral("C"));

    // A draw larger than the deck fails through the helper as well.
    requireCardCommandFails(QStringLiteral("9C\"five\""));
    requireCardCommandFails(QStringLiteral("C\"missing\""));
}

// ---------------------------------------------------------------------------
// End to end: several decks can be used side by side, each parser keeps its
// own deck dictionary and its own deck state.
// ---------------------------------------------------------------------------
void TestCards::multiDeckTest()
{
    requireCardCommand(QStringLiteral("1C\"five\""), QStringList{QStringLiteral("c1")});
    requireCardCommand(QStringLiteral("2C\"two\""), QStringList{QStringLiteral("t1"), QStringLiteral("t2")});

    // A reset only restores the deck of the command it belongs to.
    DiceParser parser;
    parser.setDeckDict(cardDeckDict());
    QVERIFY(parser.parseLine(QStringLiteral("1C\"five\"v\"five\"1C\"five\"")));
    parser.start();
    QVERIFY(parser.humanReadableError().isEmpty());
    bool hasAlias= false;
    auto strings= parser.stringResultFromEachInstruction(hasAlias);
    QCOMPARE(strings.value(0), QStringLiteral("c1"));
}

// ---------------------------------------------------------------------------
// End to end: consecutive draws. The hand accumulates and each draw consumes
// the deck left by the previous one.
// ---------------------------------------------------------------------------
void TestCards::chainedDrawCommandTest()
{
    requireCardCommand(QStringLiteral("2C\"five\"2C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2"),
                                   QStringLiteral("c3"), QStringLiteral("c4")});
    requireCardCommand(QStringLiteral("1C\"five\"1C\"five\"1C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2"), QStringLiteral("c3")});

    // The second draw can carry a position parameter: 3 cards are taken from
    // the top, then the 2 remaining ones from the bottom.
    requireCardCommand(QStringLiteral("3C\"five\"2C\"five\"[_]"), fiveCards());
}

// ---------------------------------------------------------------------------
// End to end: the operation characters are case insensitive (z, w, q, v). The
// draw character is not tested in lowercase: 'c' is the reserved Count option
// of the dice syntax.
// ---------------------------------------------------------------------------
void TestCards::caseInsensitiveCommandTest()
{
    // Lowercase insert: draw one card, put it back on top of the deck, draw
    // two: the returned card is drawn again, the hand holds c1 and c2.
    requireCardCommand(QStringLiteral("1C\"five\"z\"five\"2C\"five\""),
                       QStringList{QStringLiteral("c1"), QStringLiteral("c2")});

    // Uppercase reset: the reset empties the hand, the following draw starts
    // again from the first card of the deck.
    requireCardCommand(QStringLiteral("1C\"five\"V\"five\"1C\"five\""),
                       QStringList{QStringLiteral("c1")});

    // Uppercase cut: the middle cut of 5 cards moves the first 2 to the bottom.
    requireCardCommand(QStringLiteral("Q\"five\"2C\"five\""),
                       QStringList{QStringLiteral("c3"), QStringLiteral("c4")});

    // Uppercase shuffle: the deck keeps all of its cards.
    QStringList hand;
    QVERIFY(runCardCommand(QStringLiteral("W\"five\"5C\"five\""), hand));
    QCOMPARE(hand.size(), 5);
    auto sorted= hand;
    std::sort(sorted.begin(), sorted.end());
    QCOMPARE(sorted, fiveCards());
}

// ---------------------------------------------------------------------------
// End to end: operations chained together act on the same deck state.
// ---------------------------------------------------------------------------
void TestCards::chainedOperationCommandTest()
{
    // A cut followed by a reset: the reset restores the initial deck.
    requireCardCommand(QStringLiteral("q\"five\"v\"five\"5C\"five\""), fiveCards());

    // Draw 2 from the bottom (the deck holds c1,c2,c3), cut it in the middle
    // (1 card moves to the bottom: c2,c3,c1) then draw everything.
    requireCardCommand(QStringLiteral("2C\"five\"[_]q\"five\"3C\"five\""),
                       QStringList{QStringLiteral("c4"), QStringLiteral("c5"), QStringLiteral("c2"),
                                   QStringLiteral("c3"), QStringLiteral("c1")});

    // Shuffle, draw 2, insert them back and draw 5: the hand holds the 5
    // cards of the deck in some order.
    QStringList hand;
    QVERIFY(runCardCommand(QStringLiteral("w\"five\"2C\"five\"Z\"five\"5C\"five\""), hand));
    QCOMPARE(hand.size(), 5);
    auto sorted= hand;
    std::sort(sorted.begin(), sorted.end());
    QCOMPARE(sorted, fiveCards());
}

// ---------------------------------------------------------------------------
// End to end: degenerate decks and clamped positions.
// ---------------------------------------------------------------------------
void TestCards::degenerateDeckCommandTest()
{
    // Drawing everything empties the deck: the next draw fails.
    requireCardCommandFails(QStringLiteral("5C\"five\"5C\"five\""));

    // A draw which does not fit in the remaining deck fails.
    requireCardCommandFails(QStringLiteral("2C\"five\"[|3]5C\"five\""));

    // A position beyond the deck is clamped: drawing 5 cards from position 9
    // returns the whole deck.
    requireCardCommand(QStringLiteral("5C\"five\"[|9]"), fiveCards());

    // Drawing a single card from a position beyond the deck returns the last
    // card.
    requireCardCommand(QStringLiteral("1C\"five\"[|5]"), QStringList{QStringLiteral("c5")});
}

// ---------------------------------------------------------------------------
// End to end: standalone operations do not fail and produce no card.
// ---------------------------------------------------------------------------
void TestCards::standaloneCommandTest()
{
    requireCardCommand(QStringLiteral("v\"five\""), QStringList());
    requireCardCommand(QStringLiteral("z\"five\""), QStringList());
}

QTEST_MAIN(TestCards)
#include "tst_cards.moc"