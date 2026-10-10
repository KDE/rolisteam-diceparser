// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef JUMPBACKWARDNODE_H
#define JUMPBACKWARDNODE_H

#include "executionnode.h"
#include "result/diceresult.h"
/**
 * @brief The JumpBackwardNode class is dedicated to change the previous dice of one dice option.
 */
class JumpBackwardNode : public ExecutionNode
{
public:
    /**
     * @brief JumpBackwardNode allows to get result from remote node in the execution tree.
     */
    JumpBackwardNode();
    virtual ~JumpBackwardNode();
    /**
     * @brief run - performs the actions
     * @param previous
     */
    virtual void run(ExecutionNode* previous= nullptr) override;
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const override;
    /**
     * @brief generateDotTree
     * @param s
     */
    virtual void generateDotTree(QString& s) override;
    /**
     * @brief getCopy
     * @return
     */
    virtual ExecutionNode* getCopy() const override;
    virtual void execute(ExecutionNode* previous= nullptr) override;

private:
    DiceResult* m_diceResult;
    ExecutionNode* m_backwardNode;
};

#endif // JUMPBACKWARDNODE_H
