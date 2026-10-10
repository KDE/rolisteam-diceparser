// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "numbernode.h"

NumberNode::NumberNode() : m_scalarResult(new ScalarResult())
{
    m_result= m_scalarResult;
}
NumberNode::~NumberNode()
{
    /*if( nullptr != m_scalarResult)
    {
        delete m_scalarResult;
        m_scalarResult = nullptr;
    }*/
}

void NumberNode::run(ExecutionNode* previous)
{
    if(!previous)
        return;

    m_previousNode= previous;
    m_result->setPrevious(previous->getResult());
}

void NumberNode::setNumber(qint64 a)
{
    m_scalarResult->setValue(a);
    m_number= a;
}
QString NumberNode::toString(bool withLabel) const
{
    return withLabel ? QString("%1 [label=\"NumberNode %2\"]").arg(m_id).arg(m_number) :
                       ExecutionNode::toString(withLabel);
}
qint64 NumberNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_nextNode)
    {
        priority= m_nextNode->getPriority();
    }
    return priority;
}
ExecutionNode* NumberNode::getCopy() const
{
    NumberNode* node= new NumberNode();
    node->setNumber(m_number);
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}
