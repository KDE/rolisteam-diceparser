// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "cardresult.h"

CardResult::CardResult()
{
    m_resultTypes= (static_cast<int>(Dice::RESULT_TYPE::CARDS) | static_cast<int>(Dice::RESULT_TYPE::STRING));
}

QVariant CardResult::getResult(Dice::RESULT_TYPE type)
{
    if(type == Dice::RESULT_TYPE::CARDS)
        return m_cards;

    if(type == Dice::RESULT_TYPE::STRING)
        return m_cards.join(",");

    return {};
}

qint64 CardResult::deckCount() const
{
    return m_deck.size();
}

QString CardResult::toString(bool wl)
{
    if(wl)
    {
        return QStringLiteral("%3 [label=\"CardResult - Cards:%1, Deck:%2\", shape=\"box\"]")
            .arg(m_cards.join(","), m_deck.join(','), m_id);
    }
    else
    {
        return m_id;
    }
}

void CardResult::setCards(const QStringList& list)
{
    m_cards= list;
}

QStringList CardResult::cards() const
{
    return m_cards;
}

void CardResult::setDeck(const QStringList& list)
{
    m_deck= list;
}

QStringList CardResult::deck() const
{
    return m_deck;
}

Result* CardResult::getCopy() const
{
    auto r= new CardResult();
    r->setCards(m_cards);
    r->setDeck(m_deck);
    r->setOriginDeck(m_originCards);
    r->m_id= m_id;
    r->setPrevious(getPrevious());
    return r;
}

void CardResult::clear()
{
    m_cards.clear();
}

QStringList CardResult::originDeck() const
{
    return m_originCards;
}

void CardResult::setOriginDeck(const QStringList& cards)
{
    m_originCards= cards;
}