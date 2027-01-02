// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SCALAROPERATORNODE_H
#define SCALAROPERATORNODE_H

#include <QChar>
#include <QMap>

#include "die.h"
#include "executionnode.h"
#include "result/scalarresult.h"

/**
 * @brief The ScalarOperatorNode class
 */
class ScalarOperatorNode : public ExecutionNode
{
public:
    /**
     * @brief The ArithmeticOperator enum
     */
    // enum ArithmeticOperator {PLUS,MINUS,DIVIDE,MULTIPLICATION};
    /**
     * @brief ScalarOperatorNode
     */
    ScalarOperatorNode();
    /**
     * @brief ~ScalarOperatorNode
     */
    virtual ~ScalarOperatorNode();
    /**
     * @brief run
     */
    virtual void run(ExecutionNode*) override;
    /**
     * @brief setInternalNode
     * @param node
     */
    void setInternalNode(ExecutionNode* node);
    /**
     * @brief toString
     * @param wl
     * @return
     */
    virtual QString toString(bool wl) const override;
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const override;
    /**
     * @brief generateDotTree
     * @param s
     */
    void generateDotTree(QString& s) override;
    /**
     * @brief mergeSubtreeErrors
     * Merges the errors of the internal expression chain and of the
     * downstream "next" chain (see ExecutionNode::mergeSubtreeErrors).
     */
    virtual void mergeSubtreeErrors(QSet<const ExecutionNode*>& onPath) override;
    /**
     * @brief getArithmeticOperator
     * @return
     */
    Dice::ArithmeticOperator getArithmeticOperator() const;
    /**
     * @brief setArithmeticOperator
     * @param arithmeticOperator
     */
    void setArithmeticOperator(const Dice::ArithmeticOperator& arithmeticOperator);

    /**
     * @brief getCopy
     * @return
     */
    virtual ExecutionNode* getCopy() const override;

    void setNextNode(ExecutionNode* node) override;

    /**
     * @brief getInternalNode
     * @return
     */
    ExecutionNode* getInternalNode() const override { return m_internalNode; }

private:
    /**
     * @brief add
     * @return
     */
    static qint64 add(qreal, qreal);
    /**
     * @brief substract
     * @return
     */
    static qint64 substract(qreal, qreal);
    /**
     * @brief divide not static because of error management
     * @return
     */
    qreal divide(qreal, qreal);
    /**
     * @brief multiple
     * @return
     */
    static qint64 multiple(qreal, qreal);

    static qint64 pow(qreal a, qreal b);

private:
    ExecutionNode* m_internalNode;
    ScalarResult* m_scalarResult;
    Dice::ArithmeticOperator m_arithmeticOperator;
};

#endif // SCALAROPERATORNODE_H
