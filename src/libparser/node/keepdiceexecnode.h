// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef KEEPDICEEXECNODE_H
#define KEEPDICEEXECNODE_H

#include "executionnode.h"
#include "result/diceresult.h"
/**
 * @brief The KeepDiceExecNode class splits the dice result to get the m_numberOfDice dice from the beginning of the
 * dice result. Usually the pervious node of an KeepDiceExecNode is an SortNode.
 */
class KeepDiceExecNode : public ExecutionNode
{
public:
    KeepDiceExecNode();
    virtual ~KeepDiceExecNode();

    virtual void run(ExecutionNode* previous);
    virtual void setDiceKeepNumber(ExecutionNode* valueNode);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;

private:
    ExecutionNode* m_numberOfDiceNode= nullptr;
    DiceResult* m_diceResult;
};

#endif // KEEPDICEEXECNODE_H
