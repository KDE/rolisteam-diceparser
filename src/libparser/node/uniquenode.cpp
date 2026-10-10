// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "uniquenode.h"

UniqueNode::UniqueNode() : ExecutionNode("%1 [label=\"UniqueNode Node\"]"), m_diceResult(new DiceResult())
{
    m_result= m_diceResult;
}
void UniqueNode::run(ExecutionNode* previous)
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

    auto const& resultList= dice->getResultList();
    std::vector<qint64> formerValues;
    formerValues.reserve(resultList.size());
    for(auto& oldDie : resultList)
    {
        auto value= oldDie->getValue();
        auto it= std::find(formerValues.begin(), formerValues.end(), value);

        if(it == formerValues.end())
        {
            auto die= new Die(*oldDie);
            m_diceResult->insertResult(die);
            formerValues.push_back(value);
        }
        oldDie->displayed();
    }
}

qint64 UniqueNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}
ExecutionNode* UniqueNode::getCopy() const
{
    UniqueNode* node= new UniqueNode();
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}
