// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "splitnode.h"

SplitNode::SplitNode() : ExecutionNode("%1 [label=\"SplitNode Node\"]"), m_diceResult(new DiceResult())
{
    m_result= m_diceResult;
}
void SplitNode::run(ExecutionNode* previous)
{
    if(isValid(!previous, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No Previous node")))
        return;
    m_previousNode= previous;

    m_result->setPrevious(previous->getResult());

    Result* tmpResult= previous->getResult();
    if(isValid(!tmpResult, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No Valid result")))
        return;

    DiceResult* dice= dynamic_cast<DiceResult*>(tmpResult);
    if(isValid(!dice, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No Valid dice result")))
        return;

    for(auto& oldDie : dice->getResultList())
    {
        oldDie->displayed();
        m_diceResult->setOperator(oldDie->getOp());
        for(qint64& value : oldDie->getListValue())
        {
            Die* tmpdie= new Die();
            tmpdie->insertRollValue(value);
            tmpdie->setBase(oldDie->getBase());
            tmpdie->setMaxValue(oldDie->getMaxValue());
            tmpdie->setValue(value);
            tmpdie->setOp(oldDie->getOp());
            m_diceResult->insertResult(tmpdie);
        }
    }
}

qint64 SplitNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}
ExecutionNode* SplitNode::getCopy() const
{
    SplitNode* node= new SplitNode();
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}
