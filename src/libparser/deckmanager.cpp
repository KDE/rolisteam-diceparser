// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "deckmanager.h"

#include <algorithm>

DeckManager::DeckManager() {}

DeckManager::DeckManager(const QList<QString>& cards)
{

    m_cards.reserve(cards.size());
    for(const auto& card : cards)
        m_cards.append(card);
}

void DeckManager::clear()
{
    m_cards.clear();
}

int DeckManager::size() const
{
    return m_cards.size();
}

bool DeckManager::isEmpty() const
{
    return m_cards.isEmpty();
}

const QList<QString>& DeckManager::cards() const
{
    return m_cards;
}

void DeckManager::shuffle()
{
    std::shuffle(m_cards.begin(), m_cards.end(), *QRandomGenerator::global());
}

void DeckManager::insertOnTop(const QString& card)
{
    m_cards.prepend(card);
}

void DeckManager::insertAtBottom(const QString& card)
{
    m_cards.append(card);
}

void DeckManager::insertRandom(const QString& card)
{
    const int index= QRandomGenerator::global()->bounded(m_cards.size() + 1);

    m_cards.insert(index, card);
}

void DeckManager::insert(int index, const QString& card)
{
    index= std::clamp(index, 0, static_cast<int>(m_cards.size()));

    m_cards.insert(index, card);
}

QString DeckManager::top() const
{
    if(m_cards.isEmpty())
        return {};

    return m_cards.first();
}

QString DeckManager::peekRandom() const
{
    if(m_cards.isEmpty())
        return {};

    const int index= randomIndex();
    return m_cards.at(index);
}

QString DeckManager::drawRandom()
{
    if(m_cards.isEmpty())
        return {};

    const int index= randomIndex();
    QString card= m_cards.takeAt(index);
    return card;
}

QString DeckManager::drawTop()
{
    if(m_cards.isEmpty())
        return {};

    QString card= m_cards.takeFirst();

    return card;
}
