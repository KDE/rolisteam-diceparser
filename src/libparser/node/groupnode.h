// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef GROUPNODE_H
#define GROUPNODE_H

#include "node/executionnode.h"
#include "result/scalarresult.h"
#include "result/stringresult.h"
#include <QList>

class DieGroup : public QList<qint64>
{
public:
    int getSum() const;
    void removeValue(DieGroup);

    int getLost() const;

    qint64 getExceptedValue() const;
    void setExceptedValue(qint64 exceptedValue);

    void sort();

private:
    qint64 m_exceptedValue= 0;
};
/**
 * @brief The GroupNode class is an ExecutionNode.
 */
class GroupNode : public ExecutionNode
{
public:
    GroupNode(bool complexOutput= false);
    void run(ExecutionNode* previous) override;
    virtual qint64 getPriority() const override;
    virtual ExecutionNode* getCopy() const override;

    int getGroupValue() const;
    void setGroupValue(qint64 groupValue);

    QList<DieGroup> getGroup(DieGroup);

protected:
    bool composeWithPrevious(DieGroup previous, qint64 first, qint64 current, DieGroup& addValue);

private:
    DieGroup findPerfect(DieGroup values, int count, int currentValue) const;
    DieGroup findCombo(DieGroup values, int count, int currentValue) const;

private:
    ScalarResult* m_scalarResult;
    StringResult* m_stringResult;
    qint64 m_groupValue;
    QList<DieGroup> m_groupsList;
    bool m_complexOutput= false;
};

#endif // GROUPNODE_H
