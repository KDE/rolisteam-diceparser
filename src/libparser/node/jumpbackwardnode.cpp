// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "jumpbackwardnode.h"
#include <QDebug>

JumpBackwardNode::JumpBackwardNode() : ExecutionNode("%1 [label=\"JumpBackwardNode\"]")
{
    m_previousNode= nullptr;
    m_backwardNode= nullptr;
    m_diceResult= new DiceResult();
    m_result= m_diceResult;
}

JumpBackwardNode::~JumpBackwardNode()
{
    delete m_diceResult;
}

qint64 JumpBackwardNode::getPriority() const
{
    return 4;
}

namespace {
/**
 * @brief Scans an internal expression chain for the most recently executed dice
 * result.
 *
 * An internal chain is executed from its head to its tail, and a chain node's
 * own internal subtree runs while the node itself runs, i.e. before the
 * successors of the node in the chain. The last dice result met by this scan is
 * therefore the pool which was rolled last: the pool nearest to the "@"
 * operator.
 *
 * @param chain head of the internal chain to scan (may be null)
 * @param self the "@" node: it is never a valid target because its own result
 * is still empty while it runs
 * @param visited nodes already scanned, acting as a cycle guard
 * @return the node owning the most recently executed dice result, or nullptr
 */
ExecutionNode* mostRecentDiceNode(ExecutionNode* chain, ExecutionNode* self,
                                  QSet<const ExecutionNode*>& visited)
{
    ExecutionNode* best= nullptr;
    ExecutionNode* node= chain;
    while(nullptr != node && !visited.contains(node))
    {
        visited.insert(node);
        if(node != self)
        {
            // the internal subtree of a node runs before the successors of the
            // node in the chain: scan it first, then the result of the node
            ExecutionNode* internalDiceNode= mostRecentDiceNode(node->getInternalNode(), self, visited);
            if(nullptr != internalDiceNode)
                best= internalDiceNode;
            // a node without previous node has not been executed yet: its
            // pre-built result must not be mistaken for a rolled pool
            if(nullptr != node->getPreviousNode())
            {
                Result* result= node->getResult();
                if(nullptr != result && result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
                    best= node;
            }
        }
        node= node->getNextNode();
    }
    return best;
}
} // namespace

void JumpBackwardNode::generateDotTree(QString& s)
{
    s.append(toString(true));
    s.append(";\n");

    if(nullptr != m_backwardNode)
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append(m_backwardNode->toString(false));
        s.append("[label=\"backward\"];\n");
        // m_backwardNode->generateDotTree(s);
    }

    if(nullptr != m_nextNode)
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append(m_nextNode->toString(false));
        s.append("[label=\"next\"];\n");
        m_nextNode->generateDotTree(s);
    }
    else
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append("nullptr;\n");

        if(nullptr != m_result)
        {
            s.append(toString(false));
            s.append(" ->");
            s.append(m_result->toString(false));
            s.append(" [label=\"Result\"];\n");
            m_result->generateDotTree(s);
        }
    }
}

void JumpBackwardNode::run(ExecutionNode* previous)
{
    m_previousNode= previous;
    ExecutionNode* parent= previous;
    bool found= false;
    // int i = 3;
    Result* result= nullptr;
    // guard against a cyclic "previous" chain (corrupted tree): without it
    // the walk would never terminate
    QSet<const ExecutionNode*> visited;
    while((nullptr != parent) && (!found) && !visited.contains(parent))
    {
        visited.insert(parent);

        // The nearest dice pool may hang off the internal subtree of a node on
        // the spine instead of being on the spine itself: with the flat wiring
        // produced by the operator priority handling, the right operand of an
        // operator node lives in its internal subtree. That operand ran after
        // the left one, so its pool is the nearest one: scan the internal
        // subtree before climbing any further.
        QSet<const ExecutionNode*> internalVisited;
        ExecutionNode* internalDiceNode= mostRecentDiceNode(parent->getInternalNode(), this, internalVisited);
        if(nullptr != internalDiceNode)
        {
            found= true;
            m_backwardNode= internalDiceNode;
            result= internalDiceNode->getResult();
            break;
        }

        result= parent->getResult();
        if(nullptr != result)
        {
            //--i;
            if(/*(i==0)&&*/ (result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST)))
            {
                found= true;
                m_backwardNode= parent;
            }
            else
            {
                JumpBackwardNode* jpNode= dynamic_cast<JumpBackwardNode*>(parent);
                if(nullptr != jpNode)
                {
                    found= true;
                    m_backwardNode= parent;
                }
            }
        }
        if(!found)
        {
            parent= parent->getPreviousNode();
        }
    }

    if(!found && nullptr != result)
    {
        // The previous node spine did not lead to any dice result. This happens
        // when the dice pool is nested deep enough to be unreachable from the
        // spine and from the internal subtrees of the spine nodes, e.g. behind
        // several layers of parentheses. The pool is still reachable through the
        // result previous chain: the first dice result met while walking that
        // chain backwards is the most recently executed pool, i.e. the nearest
        // one to the "@" operator.
        Result* nearestDiceResult= nullptr;
        walkResultPreviousChain(result,
                                [&](Result* chainedResult)
                                {
                                    if(nullptr == nearestDiceResult &&
                                       chainedResult->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
                                        nearestDiceResult= chainedResult;
                                });
        if(nullptr != nearestDiceResult)
        {
            found= true;
            result= nearestDiceResult;
        }
    }

    if(isValid(!result, Dice::ERROR_CODE::DIE_RESULT_EXPECTED,
               tr(" The @ operator expects dice result. Please check the documentation to fix your command.")))
        return;

    DiceResult* diceResult= dynamic_cast<DiceResult*>(result);
    if(nullptr != diceResult)
    {
        for(auto& die : diceResult->getResultList())
        {
            Die* tmpdie= new Die(*die);
            m_diceResult->insertResult(tmpdie);
            die->displayed();
        }
    }

    if(m_result && previous)
        m_result->setPrevious(previous->getResult());

    if(m_nextNode)
        m_nextNode->execute(this);

    if(!diceResult)
        return;

    for(int i= 0; i < diceResult->getResultList().size(); ++i)
    {
        Die* tmp= diceResult->getResultList().at(i);
        Die* tmp2= m_diceResult->getResultList().at(i);
        if(tmp->isHighlighted())
        {
            tmp2->setHighlighted(true);
        }
    }
}

ExecutionNode* JumpBackwardNode::getCopy() const
{
    JumpBackwardNode* node= new JumpBackwardNode();
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}

void JumpBackwardNode::execute(ExecutionNode* previous)
{
    run(previous);
}
