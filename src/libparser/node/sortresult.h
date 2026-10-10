// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SORTRESULT_H
#define SORTRESULT_H

#include "executionnode.h"
#include "result/diceresult.h"
/**
 * @brief The SortResultNode class is an ExecutionNode, and it is dedicated to sort dice list.
 * The sort is made by hand, using half-interval search algorithm.
 */
class SortResultNode : public ExecutionNode
{
public:
    /**
     * @brief SortResultNode
     */
    SortResultNode();
    /**
     * @brief run
     */
    virtual void run(ExecutionNode*);

    /**
     * @brief setSortAscending
     * @param asc
     */
    void setSortAscending(bool asc);
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool wl) const;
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

private:
    bool m_ascending;
    DiceResult* m_diceResult;
};

#endif // SORTRESULT_H
