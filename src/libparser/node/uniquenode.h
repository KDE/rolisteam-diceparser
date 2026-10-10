// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef UNIQUENODE_H
#define UNIQUENODE_H

#include "node/executionnode.h"
#include "result/diceresult.h"

/**
 * @brief The UniqueNode class is an ExecutionNode. It is dedicated to unique result of one dice into one dimension
 * array.
 */
class UniqueNode : public ExecutionNode
{
public:
    UniqueNode();
    void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;

private:
    DiceResult* m_diceResult;
};

#endif // NUMBERNODE_H
