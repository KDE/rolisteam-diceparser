// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef BINDNODE_H
#define BINDNODE_H

#include "node/executionnode.h"
#include "result/diceresult.h"

/**
 * @brief The MergeNode class is an ExecutionNode. It is dedicated to merge result of several commands.
 */
class BindNode : public ExecutionNode
{
public:
    BindNode();
    void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;
    std::vector<ExecutionNode*>* getStartList() const;
    void setStartList(std::vector<ExecutionNode*>* startList);

private:
    ExecutionNode* getLatestNode(ExecutionNode* node);

private:
    DiceResult* m_diceResult;
    std::vector<ExecutionNode*>* m_startList{nullptr};
};

#endif // NUMBERNODE_H
