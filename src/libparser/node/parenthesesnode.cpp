// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "parenthesesnode.h"

ParenthesesNode::ParenthesesNode() : ExecutionNode("%1 [label=\"ParenthesesNode\"]"), m_internalNode(nullptr) {}
void ParenthesesNode::setInternelNode(ExecutionNode* node)
{
    m_internalNode= node;
}
void ParenthesesNode::run(ExecutionNode* previous)
{
    m_previousNode= previous;
    if(!m_internalNode)
        return;

    m_internalNode->execute(this);
    ExecutionNode* temp= m_internalNode;
    // guard against a cyclic "next" chain (corrupted tree)
    QSet<const ExecutionNode*> visited;
    visited.insert(temp);
    while(nullptr != temp->getNextNode() && !visited.contains(temp->getNextNode()))
    {
        temp= temp->getNextNode();
        visited.insert(temp);
    }
    m_result= temp->getResult();

    if(!m_nextNode)
        return;

    auto pNext= m_nextNode->getPriority();

    if(!m_previousNode)
        return;

    auto previousNextNode= m_previousNode->getNextNode();
    if(pNext < getPriority() && previousNextNode != this)
    {
        m_previousNode->setNextNode(m_nextNode);
        m_nextNode= nullptr;
    }
}

qint64 ParenthesesNode::getPriority() const
{
    qint64 priority= 3;
    return priority;
}
ExecutionNode* ParenthesesNode::getCopy() const
{
    ParenthesesNode* node= new ParenthesesNode();
    if(nullptr != m_internalNode)
    {
        node->setInternelNode(m_internalNode->getCopy());
    }
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}

void ParenthesesNode::generateDotTree(QString& s)
{
    auto str= toString(true);
    if(s.contains(str))
        return;
    s.append(str);
    s.append(";\n");

    if(nullptr != m_internalNode)
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append(m_internalNode->toString(false));
        s.append("[label=\"internal\"];\n");
        m_internalNode->generateDotTree(s);
    }

    if(nullptr != m_nextNode)
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append(m_nextNode->toString(false));
        s.append(" [label=\"next\"];\n");
        //        s.append(" [label=\"nextNode\"];\n");
        m_nextNode->generateDotTree(s);
    }
    else
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append("nullptr;\n");
    }
    if(nullptr != m_result)
    {
        s.append(toString(false));
        s.append(" ->");
        s.append(m_result->toString(false));
        s.append(" [label=\"Result\", style=\"dashed\"];\n");
        if(nullptr == m_nextNode)
            m_result->generateDotTree(s);
    }
}
