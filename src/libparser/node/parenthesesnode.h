// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef PARENTHESESNODE_H
#define PARENTHESESNODE_H

#include "executionnode.h"
/**
 * @brief The ParenthesesNode class is an ExecutionNode. It is dedicated to manage expression which was inside
 * ParenthesesNode. It is acting just like an StartingNode by for an internal execution tree.
 */
class ParenthesesNode : public ExecutionNode
{
public:
    ParenthesesNode();
    virtual void run(ExecutionNode* previous= nullptr);

    void setInternelNode(ExecutionNode* node);
    /**
     * @brief getInternalNode
     * @return
     */
    ExecutionNode* getInternalNode() const override { return m_internalNode; }
    virtual qint64 getPriority() const override;
    virtual ExecutionNode* getCopy() const override;
    virtual void generateDotTree(QString&) override;

private:
    ExecutionNode* m_internalNode;
};

#endif // PARENTHESESNODE_H
