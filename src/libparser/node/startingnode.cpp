// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "startingnode.h"
#include <QDebug>

StartingNode::StartingNode() : ExecutionNode("%1 [label=\"StartingNode\"]") {}
void StartingNode::run(ExecutionNode*)
{
    m_previousNode= nullptr;
    /*if(nullptr != m_nextNode)
    {
        m_nextNode->run(this);
    }*/
}

qint64 StartingNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}
ExecutionNode* StartingNode::getCopy() const
{
    StartingNode* node= new StartingNode();
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}
