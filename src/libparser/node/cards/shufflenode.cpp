// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "cards/shufflenode.h"
#include "diceparser/cardtools.h"

ShuffleNode::ShuffleNode() : AbstractCardNode("%1 [label=\"Shuffle\"]")
{
    m_result= m_cardResult;
}

void ShuffleNode::run(ExecutionNode* previous)
{
    runCardSelection();

    m_previousNode= previous;

    auto previous_result= getPreviousCardResult(previous);

    if(isValid(!previous_result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No card result")))
        return;

    m_result->setPrevious(previous_result);

    m_cardResult->setCards(previous_result->cards());
    m_cardResult->setDeck(previous_result->deck());
    m_cardResult->setOriginDeck(previous_result->originDeck());

    decks::shuffle(*m_cardResult);
}

qint64 ShuffleNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}

ExecutionNode* ShuffleNode::getCopy() const
{
    return new ShuffleNode();
}