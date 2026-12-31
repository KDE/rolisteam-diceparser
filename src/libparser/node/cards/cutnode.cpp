// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "cutnode.h"
#include "diceparser/cardtools.h"

#include <QRandomGenerator>

CutNode::CutNode() : AbstractCardNode("%1 [label=\"CutNode\"]") {}

void CutNode::run(ExecutionNode* previous)
{
    runCardSelection();

    m_previousNode= previous;

    auto previous_result= getPreviousCardResult(previous);

    if(isValid(!previous_result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No valid card result")))
        return;

    m_result->setPrevious(previous_result);

    m_cardResult->setCards(previous_result->cards());
    m_cardResult->setDeck(previous_result->deck());
    m_cardResult->setOriginDeck(previous_result->originDeck());
    auto cardCount= m_cardResult->deckCount();
    int p= 0;

    if(cardCount > 0)
    {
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
    }

    decks::cut(p, *m_cardResult);
}

qint64 CutNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}

ExecutionNode* CutNode::getCopy() const
{
    auto p= new CutNode();
    p->setPosition(m_position, m_index);
    return p;
}

void CutNode::setPosition(Dice::DeckPosition pos, qint64 index)
{
    m_position= pos;
    m_index= index;
}