// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "bind.h"

BindNode::BindNode() : ExecutionNode("%1 [label=\"Bind Node\"]"), m_diceResult(new DiceResult())
{
    m_result= m_diceResult;
}
void BindNode::run(ExecutionNode* previous)
{
    m_previousNode= previous;
    if(nullptr == m_previousNode)
        return;

    if(!m_startList)
        return;

    m_result->setPrevious(previous->getResult());
    for(auto start : *m_startList)
    {
        ExecutionNode* last= getLatestNode(start);
        if(!last)
            continue;

        auto tmpResult= last->getResult();
        QSet<Result*> alreadyVisited;
        while(nullptr != tmpResult && !alreadyVisited.contains(tmpResult))
        {
            alreadyVisited.insert(tmpResult);
            DiceResult* dice= dynamic_cast<DiceResult*>(tmpResult);

            if(nullptr != dice)
            {
                m_diceResult->setHomogeneous(false);
                auto list= dice->getResultList();
                for(int i= 0; i < list.size(); ++i)
                {
                    auto die= list[i];

                    if(!die)
                        continue;

                    if(!die->hasBeenDisplayed())
                    {
                        Die* tmpdie= new Die(*die);
                        die->displayed();
                        m_diceResult->getResultList().append(tmpdie);
                    }
                }
            }
            tmpResult= tmpResult->getPrevious();
        }
    }
}
ExecutionNode* BindNode::getLatestNode(ExecutionNode* node)
{
    ExecutionNode* next= node;
    // guard against a cyclic "next" chain (corrupted tree)
    QSet<const ExecutionNode*> visited;
    visited.insert(next);
    while(nullptr != next->getNextNode() && (next->getNextNode() != this)
          && !visited.contains(next->getNextNode()))
    {
        next= next->getNextNode();
        visited.insert(next);
    }
    return next;
}

qint64 BindNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_previousNode)
    {
        priority= m_previousNode->getPriority();
    }
    return priority;
}
ExecutionNode* BindNode::getCopy() const
{
    BindNode* node= new BindNode();
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}

std::vector<ExecutionNode*>* BindNode::getStartList() const
{
    return m_startList;
}

void BindNode::setStartList(std::vector<ExecutionNode*>* startList)
{
    m_startList= startList;
}
