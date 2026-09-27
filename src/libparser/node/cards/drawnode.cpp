// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "cards/drawnode.h"
#include "diceparser/cardtools.h"

#include <QRandomGenerator>

DrawCardNode::DrawCardNode() : AbstractCardNode("%1 [label=\"DrawCardNode\"]") {}

void DrawCardNode::run(ExecutionNode* previous)
{
    runCardSelection();

    // previous node
    m_previousNode= previous;
    if(isValid(!m_previousNode, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No valid previous node")))
        return;

    auto previous_result= m_previousNode->getResult();
    if(isValid(!previous_result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No result from previous node")))
        return;

    auto num= previous_result->getResult(Dice::RESULT_TYPE::SCALAR).toReal();

    isValid(num <= 0, Dice::ERROR_CODE::NO_DICE_TO_ROLL, QObject::tr("No card to draw"));

    m_result->setPrevious(previous_result);

    // selectDeck Node
    auto deckResult= getPreviousCardResult(previous);
    if(isValid(!deckResult, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No result from previous node")))
        return;

    m_cardResult->setCards(deckResult->cards());
    m_cardResult->setDeck(deckResult->deck());

    int from= 0;
    int r= -1;
    auto cardCount= m_cardResult->deckCount();

    switch(m_position)
    {
    case Dice::DeckPosition::TopDeck:
        break;
    case Dice::DeckPosition::MiddleDeck:
        from= (cardCount - 1) / 2;
        break;
    case Dice::DeckPosition::BottomDeck:
        from= cardCount - 1;
        break;
    case Dice::DeckPosition::AtPosition:
        from= m_index;
        break;
    case Dice::DeckPosition::Random:
        from= QRandomGenerator::global()->bounded(cardCount);
        break;
    }

    if(isValid(from >= cardCount, Dice::ERROR_CODE::CARDS_OUT_OF_RANGE, tr("Draw card failed at %1").arg(from)))
        return;

    switch(m_replacement)
    {
    case Dice::DeckReplacement::None:
        break;
    case Dice::DeckReplacement::OnPreviousPos:
        r= from;
        break;
    case Dice::DeckReplacement::OnTop:
        r= 0;
        break;
    case Dice::DeckReplacement::OnBottom:
        r= cardCount - 1;
        break;
    case Dice::DeckReplacement::AtPosition:
        r= m_index;
        break;
    case Dice::DeckReplacement::OnRandomPos:
        r= QRandomGenerator::global()->bounded(cardCount);
        break;
    }

    if(isValid(r >= cardCount, Dice::ERROR_CODE::CARDS_OUT_OF_RANGE,
               tr("Replacement after draw card failed at %1").arg(r)))
        return;

    auto b= decks::draw(num, *m_cardResult, r, from);

    if(isValid(!b, Dice::ERROR_CODE::CARDS_DRAW_FAILDED,
               tr("Draw action failed: count:%1 - from:%2 - replacement:%3").arg(num).arg(from).arg(r)))
        return;
}

qint64 DrawCardNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}

ExecutionNode* DrawCardNode::getCopy() const
{
    auto p= new DrawCardNode();
    p->setParameters(m_position, m_replacement, m_index);
    return p;
}

void DrawCardNode::setParameters(Dice::DeckPosition pos, Dice::DeckReplacement replacement, int index)
{
    m_position= pos;
    m_replacement= replacement;
    m_index= index;
}