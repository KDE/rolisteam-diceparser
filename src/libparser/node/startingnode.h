// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef STARTINGNODE_H
#define STARTINGNODE_H

#include "executionnode.h"

/**
 * @brief The StartingNode class is an ExecutionNode, StartingNode is dedicated to be the first node
 * in the execution tree.
 */
class StartingNode : public ExecutionNode
{
public:
    /**
     * @brief StartingNode
     */
    StartingNode();
    /**
     * @brief run
     */
    virtual void run(ExecutionNode*);
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const;
    /**
     * @brief getCopy
     * @return
     */
    virtual ExecutionNode* getCopy() const;
};

#endif // STARTINGNODE_H
