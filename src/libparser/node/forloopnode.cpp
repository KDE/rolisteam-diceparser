// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "forloopnode.h"

#include "die.h"

MockNode::MockNode() {}

void MockNode::run(ExecutionNode* node)
{
    return;
}

void MockNode::setResult(Result* result)
{
    m_result= result;
}

QString MockNode::toString(bool) const
{
    return {};
};
qint64 MockNode::getPriority() const
{
    return 0;
}
ExecutionNode* MockNode::getCopy() const
{
    return new MockNode();
}
// end mocknode

ForLoopNode::ForLoopNode() : m_diceResult(new DiceResult) {}

ForLoopNode::~ForLoopNode()
{
    // m_mockNode.m_result points to m_mockDiceResult (a member, not heap
    // allocated): clear it so ~ExecutionNode does not delete it
    m_mockNode.setResult(nullptr);
}

void ForLoopNode::setInternal(ExecutionNode* node)
{
    m_internal.reset(node);
}

void ForLoopNode::run(ExecutionNode* previous)
{
    if(nullptr != previous)
    {
        auto prevResult= dynamic_cast<DiceResult*>(previous->getResult());
        if(nullptr != prevResult)
        {
            m_diceResult->setPrevious(prevResult);
            QList<Die*> diceList= prevResult->getResultList();
            for(Die* dice : diceList)
            {
                // stable members (not stack locals): the internal nodes keep
                // m_mockNode in their m_previousNode after run() returns
                m_mockDiceResult.clear();
                m_mockDiceResult.insertResult(dice);
                m_mockNode.setResult(&m_mockDiceResult);
                m_internal->run(&m_mockNode);

                auto tmp= m_internal.get();
                // guard against a cyclic "next" chain (corrupted tree)
                QSet<const ExecutionNode*> visited;
                visited.insert(tmp);
                while(nullptr != tmp->getNextNode() && !visited.contains(tmp->getNextNode()))
                {
                    tmp= tmp->getNextNode();
                    visited.insert(tmp);
                }
                Result* internalResult= tmp->getResult();
                if(nullptr == internalResult)
                {
                    isValid(false, Dice::ERROR_CODE::NO_VALID_RESULT,
                            tr("The internal instruction of the for loop returned no result"));
                    m_mockNode.setResult(nullptr);
                    m_mockDiceResult.clear();
                    dice->displayed();
                    continue;
                }
                auto value= internalResult->getResult(Dice::RESULT_TYPE::SCALAR).toInt();

                Die* neodie= new Die();
                *neodie= *dice;
                neodie->setValue(value);
                m_diceResult->insertResult(neodie);
                m_mockNode.setResult(nullptr);
                m_mockDiceResult.clear();
                dice->displayed();
            }
        }
    }
    m_result= m_diceResult;
    if(m_nextNode != nullptr)
        m_nextNode->run(this);
}

qint64 ForLoopNode::getPriority() const
{
    return 2;
}

QString ForLoopNode::toString(bool withLabel) const
{
    if(withLabel)
    {
        return QString("%1 [label=\"ForLoopNode Node\"]").arg(m_id);
    }
    else
    {
        return m_id;
    }
}

ExecutionNode* ForLoopNode::getCopy() const
{
    auto node= new ForLoopNode();
    if(m_internal)
    {
        node->setInternal(m_internal->getCopy());
    }
    return node;
}
