// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "occurencecountnode.h"
#include "result/diceresult.h"
#include "result/stringresult.h"
#include "validatorlist.h"
#include <QList>

OccurenceCountNode::OccurenceCountNode() : ExecutionNode("%1 [label=\"OccurenceCountNode\"]") {}

void OccurenceCountNode::run(ExecutionNode* previous)
{
    if(isValid(!previous, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No Previous node")))
        return;

    m_previousNode= previous;
    std::map<qint64, qint64> mapOccurence;

    DiceResult* previousDiceResult= dynamic_cast<DiceResult*>(m_previousNode->getResult());
    if(isValid(!previousDiceResult, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No Valid result")))
        return;

    auto const& diceList= previousDiceResult->getResultList();
    QList<qint64> vec;

    for(auto dice : diceList)
    {
        auto val= dice->getValue();

        vec << val;
        auto it= mapOccurence.find(val);
        if(it == mapOccurence.end())
            mapOccurence[val]= 1;
        else
            mapOccurence[val]+= 1;
    }

    std::sort(vec.begin(), vec.end());
    if(!m_nextNode)
        runForStringResult(mapOccurence, vec);
    else
        runForDiceResult(mapOccurence);
}

ExecutionNode* OccurenceCountNode::getCopy() const
{
    return nullptr;
}
qint64 OccurenceCountNode::getPriority() const
{
    qint64 priority= 0;

    if(nullptr != m_previousNode)
    {
        priority= m_previousNode->getPriority();
    }
    return priority;
}

qint64 OccurenceCountNode::getWidth() const
{
    return m_width;
}

void OccurenceCountNode::setWidth(const qint64& width)
{
    m_width= width;
}

qint64 OccurenceCountNode::getHeight() const
{
    return m_height;
}

void OccurenceCountNode::setHeight(const qint64& height)
{
    m_height= height;
}

ValidatorList* OccurenceCountNode::getValidatorList() const
{
    return m_validatorList;
}

void OccurenceCountNode::setValidatorList(ValidatorList* validatorlist)
{
    m_validatorList= validatorlist;
}
void OccurenceCountNode::runForStringResult(const std::map<qint64, qint64>& mapOccurence, QList<qint64>& vec)
{
    m_stringResult= new StringResult();
    m_result= m_stringResult;
    QStringList list;
    for(auto key : mapOccurence)
    {
        if(nullptr != m_validatorList)
        {
            Die die;
            die.insertRollValue(key.first);
            if(!m_validatorList->hasValid(&die, true))
                continue;
        }

        if(key.second < m_width)
            continue;

        if(key.first >= m_height)
            list << QStringLiteral("%1x%2").arg(key.second).arg(key.first);
    }

    QStringList resultList;
    std::for_each(vec.begin(), vec.end(), [&resultList](qint64 val) { resultList << QString::number(val); });

    QString result;

    if(!list.isEmpty())
        result= list.join(',');
    else
        result= QObject::tr("No matching result");

    m_stringResult->addText(QStringLiteral("%1 - [%2]").arg(result).arg(resultList.join(',')));
    m_stringResult->finished();
}
void OccurenceCountNode::runForDiceResult(const std::map<qint64, qint64>& mapOccurence)
{
    m_diceResult= new DiceResult();
    m_result= m_diceResult;
    QStringList list;
    for(auto key : mapOccurence)
    {
        if(nullptr != m_validatorList)
        {
            Die die;
            die.insertRollValue(key.first);
            if(!m_validatorList->hasValid(&die, true))
                continue;
        }

        if(key.second < m_width)
            continue;

        if(key.first >= m_height)
        {
            // list << QStringLiteral("%1x%2").arg(key.second).arg(key.first);
            Die* die= new Die();
            die->insertRollValue(key.second * key.first);
            m_diceResult->insertResult(die);
        }
    }
}
