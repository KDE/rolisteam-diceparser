// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SPLITNODE_H
#define SPLITNODE_H

#include "node/executionnode.h"
#include "result/diceresult.h"

/**
 * @brief The SplitNode class is an ExecutionNode. It is dedicated to split result of one dice into one dimension array.
 */
class SplitNode : public ExecutionNode
{
public:
    SplitNode();
    void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;

private:
    DiceResult* m_diceResult;
};

#endif // NUMBERNODE_H
