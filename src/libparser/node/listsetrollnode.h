// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef LISTSETROLLNODE_H
#define LISTSETROLLNODE_H

#include <QStringList>

#include "executionnode.h"
#include "range.h"
#include "result/diceresult.h"
#include "result/stringresult.h"
/**
 * @brief The ListSetRollNode class is dedicated to pick up item from list.
 */
class ListSetRollNode : public ExecutionNode
{
public:
    ListSetRollNode();
    virtual ~ListSetRollNode();
    virtual void run(ExecutionNode* previous= nullptr);
    virtual QString toString(bool) const;
    virtual qint64 getPriority() const;
    QStringList getList() const;

    void setListValue(QStringList);
    void setUnique(bool);
    void setNoComma(bool);
    void setRangeList(QList<Range>&);
    virtual ExecutionNode* getCopy() const;
    std::pair<qint64, qint64> getRange() const;

private:
    //void getValueFromDie(Die* die, QStringList& rollResult);
    //void computeFacesNumber(Die* die);

private:
    QStringList m_values;
    DiceResult* m_diceResult;
    StringResult* m_stringResult;
    std::vector<int> m_rangeIndexResult;
    bool m_unique;
    QList<Range> m_rangeList;
};

#endif // LISTSETROLLNODE_H
