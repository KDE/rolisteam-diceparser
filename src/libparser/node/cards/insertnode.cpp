// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "insertnode.h"
#include "diceparser/cardtools.h"

#include <QRandomGenerator>

InsertNode::InsertNode() : AbstractCardNode("%1 [label=\"InsertNode\"]") {}

void InsertNode::run(ExecutionNode* previous)
{
    m_previousNode= previous;
    if(isValid(!m_previousNode, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No valid previous node")))
        return;
    auto previous_result= m_previousNode->getResult();
    if(isValid(!previous_result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No card result")))
        return;

    m_result->setPrevious(previous_result);

    auto cardData= previous_result->getResult(Dice::RESULT_TYPE::STRING).toString().split(",");

    auto previous_card_result= getPreviousCardResult(previous);

    if(previous_card_result)
    {
        m_cardResult->setCards(previous_card_result->cards());
        m_cardResult->setDeck(previous_card_result->deck());
    }

    int p= 0;
    auto cardCount= m_cardResult->deckCount();

    switch(m_position)
    {
    case Dice::DeckPosition::TopDeck:
        break;
    case Dice::DeckPosition::MiddleDeck:
        p= (cardCount - 1) / 2;
        break;
    case Dice::DeckPosition::BottomDeck:
        p= cardCount - 1;
        break;
    case Dice::DeckPosition::AtPosition:
        p= m_index;
        break;
    case Dice::DeckPosition::Random:
        p= QRandomGenerator::global()->bounded(cardCount);
        break;
    }

    if(isValid(p >= cardCount, Dice::ERROR_CODE::CARDS_OUT_OF_RANGE, tr("Insert card failed at %1").arg(p)))
        return;

    auto b= decks::insert(p, m_cards, *m_cardResult);

    if(isValid(!b, Dice::ERROR_CODE::CARDS_INSERT_FAILDED, tr("Unknown cards")))
        return;
}

qint64 InsertNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}

ExecutionNode* InsertNode::getCopy() const
{
    auto p= new InsertNode();
    p->setParameters(m_position, m_cards, m_index);
    return p;
}

void InsertNode::setParameters(Dice::DeckPosition pos, const QStringList& card, int index)
{
    m_position= pos;
    m_cards= card;
    m_index= index;
}