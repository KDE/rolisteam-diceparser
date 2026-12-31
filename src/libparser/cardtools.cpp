// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "diceparser/cardtools.h"

#include <QRandomGenerator>

// Deck operations work on the two lists held by a CardResult:
//   deck()  the cards still available in the deck,
//   cards() the hand, i.e. the cards drawn so far.
// The initial content of the deck is kept in CardResult::originDeck() and is
// used by reset() and to validate insert().

namespace decks
{
// Returns the cards of the hand back into the deck at the given position.
// Every card must be known to the hand and must not already be in the deck,
// otherwise the operation would duplicate a card and is refused.
bool insert(int index, const QStringList& cards, CardResult& result)
{
    auto list= result.deck();
    auto listc= result.cards();

    for(const auto& card : std::as_const(cards))
    {
        if(!listc.contains(card) || list.contains(card))
            return false;
    }

    int i= 0;
    for(const auto& card : std::as_const(cards))
    {
        list.insert(qBound(0, index + i, list.size()), card);
        listc.removeAll(card);
        i++;
    }

    result.setDeck(list);
    result.setCards(listc);

    return true;
}

// Restores the deck to its initial state and empties the hand.
void reset(CardResult& result)
{
    result.setDeck(result.originDeck());
    result.setCards({});
}

// Moves the first `index` cards of the deck to the bottom, keeping the
// relative order of the other cards. A non positive index (or an index beyond
// the deck) leaves the deck unchanged.
void cut(int index, CardResult& result)
{
    auto list= result.deck();
    if(index <= 0 || list.isEmpty())
        return;

    index= qMin(index, list.size());
    QStringList moved= list.mid(0, index);
    list.remove(0, index);
    list.append(moved);
    result.setDeck(list);
}

void clear(CardResult& result, bool full)
{
    if(full)
        result.setDeck({});
    result.setCards({});
}

void shuffle(CardResult& result)
{
    auto list= result.deck();
    std::shuffle(std::begin(list), std::end(list), *QRandomGenerator::global());
    result.setDeck(list);
}

// Draws `count` cards starting at the position `from`. The drawn cards are
// moved from the deck to the hand. When a replacement position is given
// (>= 0), the drawn cards are also put back into the deck, starting at that
// position, e.g. to look at cards without removing them from the deck.
// Returns false when the request does not fit in the current deck.
bool draw(int count, CardResult& result, int remplacementIndex, int from)
{
    auto list= result.deck();
    auto listc= result.cards();

    if(count <= 0 || from < 0 || from + count > list.size())
        return false;

    QStringList res;
    // Each removal shifts the next card into the 'from' slot.
    for(int i= 0; i < count; ++i)
        res.append(list.takeAt(from));

    if(remplacementIndex >= 0)
    {
        int pos= qBound(0, remplacementIndex, list.size());
        for(int i= 0; i < res.size(); ++i)
            list.insert(qMin(pos + i, list.size()), res.at(i));
    }

    listc.append(res);

    result.setDeck(list);
    result.setCards(listc);

    return true;
}
} // namespace decks