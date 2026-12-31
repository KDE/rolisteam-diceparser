// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Renaud Guezennec
// SPDX - License - Identifier : GPL-3.0-or-later
#include "deckselector.h"

DeckSelector::DeckSelector() : ExecutionNode("%1 [label=\"DeckSelector\"]"), m_cardResult(new CardResult)
{
    m_result= m_cardResult;
}

void DeckSelector::run(ExecutionNode* previous)
{
    /*if(isValid(m_dictDeck.isEmpty() || !m_dictDeck.isValid(), Dice::ERROR_CODE::CARDS_NO_DECK_LIST,
               tr("Deck list is empty or invalid.")))
        return;

    m_previousNode= previous;
    if(isValid(!m_previousNode, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No valid previous node")))
        return;
    auto previous_result= m_previousNode->getResult();
    if(isValid(!previous_result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No valid result")))
        return;

    m_result->setPrevious(m_previousNode->getResult());*/

    if(m_deckName.isEmpty())
        m_deckName= m_dictDeck.key(0);

    /*QString name;
    if(previous_result->hasResultOfType(Dice::RESULT_TYPE::SCALAR))
    {
        auto idx= previous_result->getResult(Dice::RESULT_TYPE::SCALAR).toInt() - 1;
        name= m_dictDeck.key(idx);
    }
    else if(previous_result->hasResultOfType(Dice::RESULT_TYPE::STRING))
        name= previous_result->getStringResult();*/

    if(isValid(!m_dictDeck.contains(m_deckName), Dice::ERROR_CODE::CARD_DECK_UNFOUND, tr("Deck can't be found!")))
        return;

    m_cardResult->setCards({});
    m_cardResult->setDeck(m_dictDeck.value(m_deckName));
    m_cardResult->setOriginDeck(m_dictDeck.value(m_deckName));
}

qint64 DeckSelector::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}
ExecutionNode* DeckSelector::getCopy() const
{
    auto p= new DeckSelector();
    p->setDictDeck(m_dictDeck);
    return p;
}

void DeckSelector::setDictDeck(const OrderedKeyValue<QString, QStringList>& deck)
{
    m_dictDeck= deck;
}

void DeckSelector::setDeckName(const QString& name)
{
    m_deckName= name;
}