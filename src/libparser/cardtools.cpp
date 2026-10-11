// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "diceparser/cardtools.h"

#include <QRandomGenerator>

namespace decks
{
bool insert(int index, const QStringList& cards, CardResult& result)
{
    auto origin= CardResult::originDeck();
    if(std::all_of(std::begin(cards), std::end(cards), [origin](const QString& card) { return origin.contains(card); }))
        return false;

    auto list= result.deck();
    auto listc= result.cards();

    int i= 0;
    for(auto const& card : cards)
    {
        list.insert(index + i, card);
        listc.removeAll(card);
        i++;
    }

    result.setDeck(list);
    result.setCards(listc);

    return true;
}

void reset(CardResult& result)
{
    auto origin= CardResult::originDeck();
    result.setCards(origin);
}

void cut(int index, CardResult& result)
{
    auto list= result.deck();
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

bool draw(int count, CardResult& result, int remplacementIndex, int from)
{
    auto list= result.deck();
    auto listc= result.cards();

    QStringList res;

    for(int i= count - 1; i >= 0; --i)
        res.prepend(list.takeAt(from + i));

    for(int i= 0; i <= count && remplacementIndex >= 0; ++i)
        list.insert(from + i, res.at(i));

    listc.append(res);

    result.setDeck(list);
    result.setCards(listc);

    return true;
}
} // namespace decks