// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef FORLOOPNODE_H
#define FORLOOPNODE_H

#include "executionnode.h"
#include "result/diceresult.h"
#include <memory>

class MockNode : public ExecutionNode
{
public:
    MockNode();
    void run(ExecutionNode* node);
    void setResult(Result* result);
    QString toString(bool withLabel) const;
    qint64 getPriority() const;
    ExecutionNode* getCopy() const;
};

class ForLoopNode : public ExecutionNode
{
public:
    ForLoopNode();
    ~ForLoopNode();
    void run(ExecutionNode* previous);

    void setInternal(ExecutionNode* internal);

    QString toString(bool withLabel) const;
    qint64 getPriority() const;
    ExecutionNode* getCopy() const;

private:
    std::unique_ptr<ExecutionNode> m_internal;
    DiceResult* m_diceResult;
    // stable "previous" node passed to the internal chain during run():
    // the internal nodes store it in their m_previousNode, so it must outlive
    // the run() call (a stack-local MockNode used to leave dangling pointers)
    MockNode m_mockNode;
    DiceResult m_mockDiceResult;
};

#endif // FORLOOPNODE_H
