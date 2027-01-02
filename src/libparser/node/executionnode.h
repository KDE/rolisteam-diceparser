// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef EXECUTIONNODE_H
#define EXECUTIONNODE_H

#include "result/result.h"
#include <diceparser/diceparser_global.h>
#include <diceparser/diceparserhelper.h>

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QSet>
#include <functional>
/**
 * @brief The ExecutionNode class
 */
class DICEPARSER_EXPORT ExecutionNode
{
    Q_DECLARE_TR_FUNCTIONS(ExecutionNode)
public:
    /**
     * @brief ExecutionNode
     */
    ExecutionNode(const QString& label= QString());
    /**
     * @brief ~ExecutionNode
     */
    virtual ~ExecutionNode();

    virtual void execute(ExecutionNode* previous= nullptr);
    /**
     * @brief run
     * @param previous
     */
    virtual void run(ExecutionNode* previous= nullptr)= 0;
    /**
     * @brief getResult
     * @return
     */
    virtual Result* getResult();
    /**
     * @brief setNextNode
     */
    virtual void setNextNode(ExecutionNode*);
    /**
     * @brief getNextNode
     * @return
     */
    ExecutionNode* getNextNode();
    /**
     * @brief getPreviousNode
     * @return
     */
    virtual ExecutionNode* getPreviousNode() const;
    void setPreviousNode(ExecutionNode* node);
    /**
     * @brief getInternalNode
     * Returns the head of the internal (sub-)expression chain managed by this
     * node or nullptr when the node does not manage any internal chain.
     * @return
     */
    virtual ExecutionNode* getInternalNode() const { return nullptr; }
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool withLabel) const;
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const= 0;
    /**
     * @brief getErrorList
     * @return
     *
     * Collects the execution errors of this node and of every node down
     * the "next" chain. The downstream chain is walked exactly once per
     * node (an earlier version re-walked it once per error key, which is
     * exponential in the chain depth when several error codes are set).
     * A cyclic "next" chain (which can only appear if the tree was
     * corrupted at runtime) is detected and reported as an
     * ENDLESS_LOOP_ERROR instead of recursing forever.
     */
    virtual QMap<Dice::ERROR_CODE, QString> getExecutionErrorMap();

    /**
     * @brief generateDotTree
     */
    virtual void generateDotTree(QString&);

    /**
     * @brief getHelp
     * @return
     */
    virtual QString getHelp();

    /**
     * @brief getCopy
     * @return should return a copy of that node.
     */
    virtual ExecutionNode* getCopy() const= 0;

    virtual qint64 getScalarResult();

    bool isValid(bool condition, Dice::ERROR_CODE code, const QString& errorTxt, bool error= true);

    /**
     * @brief mergeSubtreeErrors
     * Merges the execution errors of the downstream chain into m_errors.
     * @param onPath nodes currently on the recursion path; a node met a
     * second time while on the path means a cycle in the "next" chain,
     * which is reported as ENDLESS_LOOP_ERROR and stops the walk.
     * Subclasses with extra sub-chains (e.g. ScalarOperatorNode with its
     * internal expression chain) override this to merge those chains too.
     */
    virtual void mergeSubtreeErrors(QSet<const ExecutionNode*>& onPath);

    /**
     * @brief getErrors
     * @return the execution errors recorded on this node (const view)
     */
    const QMap<Dice::ERROR_CODE, QString>& getErrors() const
    {
        return m_errors;
    }

protected:
    /**
     * @brief previous
     */
    ExecutionNode* m_previousNode= nullptr;
    /**
     * @brief m_result
     */
    Result* m_result= nullptr;
    /**
     * @brief m_nextNode
     */
    ExecutionNode* m_nextNode= nullptr;
    /**
     * @brief m_errors
     */
    QMap<Dice::ERROR_CODE, QString> m_errors;
    QMap<Dice::ERROR_CODE, QString> m_warnings;
    QString m_id;
    QString m_label;
};

/**
 * @brief walkResultPreviousChain
 * Walks the Result::getPrevious() chain, calling fn for each result.
 * The walk stops as soon as a result is visited a second time, so a
 * corrupted/cyclic "previous" chain cannot turn the walk into an
 * endless loop.
 * @param start first result of the chain (may be null)
 * @param fn called for each visited result
 * @return true if a cycle was detected, false if the chain ended normally.
 */
bool DICEPARSER_EXPORT walkResultPreviousChain(Result* start, std::function<void(Result*)>&& fn);

#endif // EXECUTIONNODE_H
