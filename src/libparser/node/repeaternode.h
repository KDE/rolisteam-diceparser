// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef REPEATER_NODE_H
#define REPEATER_NODE_H

#include "node/executionnode.h"

class RepeaterNode : public ExecutionNode
{
public:
    RepeaterNode();
    void run(ExecutionNode* previous) override;
    virtual qint64 getPriority() const override;

    virtual ExecutionNode* getCopy() const override;

    void setCommand(const std::vector<ExecutionNode*>& node);
    void setTimeNode(ExecutionNode* times);
    void setSumAll(bool b);

    virtual void generateDotTree(QString& s) override;

private:
    std::vector<ExecutionNode*> m_cmd;
    std::vector<std::vector<ExecutionNode*>> m_startingNodes;
    ExecutionNode* m_times= nullptr;
    bool m_sumAll= false;
};

#endif // REPEATER_NODE_H
