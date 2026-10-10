// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef MERGENODE_H
#define MERGENODE_H

#include "node/executionnode.h"
#include "result/diceresult.h"

/**
 * @brief The MergeNode class is an ExecutionNode. It is dedicated to merge result of several commands.
 */
class MergeNode : public ExecutionNode
{
public:
    MergeNode(std::vector<ExecutionNode*>& startList);
    void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;

private:
    ExecutionNode* getLatestNode(ExecutionNode* node);

private:
    std::vector<ExecutionNode*>& m_startList;
    DiceResult* m_diceResult= nullptr;
};

#endif // NUMBERNODE_H
