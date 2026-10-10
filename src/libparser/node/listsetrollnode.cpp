// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "listsetrollnode.h"
#include "die.h"

#include <QDebug>
#include <QRandomGenerator>

QStringList getRandomValues(const QStringList& list, int count, bool allowDuplicates)
{
    QStringList result;

    if(list.isEmpty() || count <= 0)
        return result;

    if(allowDuplicates)
    {
        // Random selection with replacement
        for(int i= 0; i < count; ++i)
        {
            int index= QRandomGenerator::global()->bounded(list.size());
            result.append(list.at(index));
        }
    }
    else
    {
        // Random selection without replacement
        if(count > list.size())
            count= list.size();

        QStringList shuffled= list;

        // Fisher-Yates shuffle
        for(int i= shuffled.size() - 1; i > 0; --i)
        {
            int j= QRandomGenerator::global()->bounded(i + 1);
            shuffled.swapItemsAt(i, j);
        }

        result= shuffled.mid(0, count);
    }

    return result;
}

ListSetRollNode::ListSetRollNode() : m_diceResult(new DiceResult()), m_stringResult(new StringResult()), m_unique(false)
{
    m_result= m_stringResult;
}
ListSetRollNode::~ListSetRollNode()
{
    if(nullptr != m_diceResult)
    {
        delete m_diceResult;
        m_diceResult= nullptr;
    }
}

QStringList ListSetRollNode::getList() const
{
    return m_values;
}
QString ListSetRollNode::toString(bool wl) const
{
    return wl ? QString("%1 [label=\"ListSetRoll list:%2\"]").arg(m_id, m_values.join(",")) :
                ExecutionNode::toString(wl);
}
qint64 ListSetRollNode::getPriority() const
{
    qint64 priority= 4;
    return priority;
}
void ListSetRollNode::run(ExecutionNode* previous)
{
    m_previousNode= previous;
    if(isValid(!previous, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No Previous node")))
        return;

    Result* result= previous->getResult();
    if(isValid(!result, Dice::ERROR_CODE::NO_VALID_RESULT, tr("No Valid result")))
        return;

    quint64 diceCount= result->getResult(Dice::RESULT_TYPE::SCALAR).toReal();

    if(isValid(diceCount > static_cast<quint64>(m_values.size()) && m_unique, Dice::ERROR_CODE::TOO_MANY_DICE,
               tr("More unique values asked than possible values (L operator)")))
        return;

    m_result->setPrevious(result);
    QStringList rollResult= getRandomValues(m_values, diceCount, !m_unique);
    /*for(quint64 i= 0; i < diceCount; ++i)
    {

        // Die* die= new Die();
        // computeFacesNumber(die);
        // die->roll();
        // m_diceResult->insertResult(die);
        // getValueFromDie(die, rollResult);
        for(auto const& str : std::as_const(rollResult))
        {
            m_stringResult->addText(str);
        }
    }*/
    for(auto const& str : std::as_const(rollResult))
    {
        m_stringResult->addText(str);
    }
    m_stringResult->finished();
}
void ListSetRollNode::setListValue(QStringList lirs)
{
    m_values= lirs;

    std::optional<int> max;

    for(const auto& p : std::as_const(m_values))
    {
        bool ok= false;
        auto numVal= p.toInt(&ok);
        if(ok)
        {
            if(!max.has_value())
                max= numVal;
            else
                max= std::max(numVal, max.value());
        }
    }

    if(max.has_value())
        m_stringResult->setMaxValue(max.value());
}
void ListSetRollNode::setUnique(bool u)
{
    m_unique= u;
}
void ListSetRollNode::setNoComma(bool b)
{
    if(m_stringResult)
        m_stringResult->setNoComma(b);
}
void ListSetRollNode::setRangeList(QList<Range>& ranges)
{
    m_rangeList= ranges;
}
/*void ListSetRollNode::computeFacesNumber(Die* die)
{
    if(m_rangeList.isEmpty())
    {
        die->setMaxValue(m_values.size());
    }
    else
    {
        Q_ASSERT(m_values.size() == m_rangeList.size());
        qint64 max;
        int i= 0;
        for(Range& range : m_rangeList)
        {
            if(((i == 0) || (max < range.getEnd())) && (range.isFullyDefined()))
            {
                max= range.getEnd();
            }
            ++i;
        }
        die->setMaxValue(max);
    }
}
void ListSetRollNode::getValueFromDie(Die* die, QStringList& rollResult)
{
    if(m_rangeList.isEmpty())
    {
        if(die->getValue() - 1 < m_values.size())
        {
            auto str= m_values[die->getValue() - 1];
            // Safety cap: roll until a value not already in the result. If
            // more unique values are requested than the list can produce,
            // this would loop forever on unlucky rolls; cap it and report an
            // error instead of hanging.
            constexpr int kMaxUniqueRolls= 100000;
            int uniqueRollCount= 0;
            while(m_unique && rollResult.contains(str))
            {
                if(++uniqueRollCount > kMaxUniqueRolls)
                {
                    isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                            QObject::tr("Unique-roll loop exceeded %1 iterations; not enough unique values")
                                .arg(kMaxUniqueRolls));
                    break;
                }
                die->roll(false);
                if(die->getValue() - 1 >= m_values.size())
                    break;
                str= m_values[die->getValue() - 1];
            }
            if(die->getValue() - 1 < m_values.size())
                rollResult << m_values[die->getValue() - 1];
        }
    }
    else
    {
        Q_ASSERT(m_values.size() == m_rangeList.size());
        // Safety cap: the die's range spans up to the largest range end, but
        // only values inside a valid range are accepted. If the valid ranges
        // are sparse relative to that span, each roll has a tiny chance of
        // being accepted and this loop can run for a very long time (effectively
        // hanging). Cap the number of rolls and report an error instead.
        constexpr int kMaxRolls= 100000;
        int rollCount= 0;
        bool found= false;
        while(!found)
        {
            if(++rollCount > kMaxRolls)
            {
                isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                        QObject::tr("Roll loop exceeded %1 iterations; the valid ranges are too sparse")
                            .arg(kMaxRolls));
                break;
            }
            int i= 0;
            for(Range& range : m_rangeList)
            {
                auto it= std::find(m_rangeIndexResult.begin(), m_rangeIndexResult.end(), i);
                auto isValidRange= range.hasValid(die, false);
                if((isValidRange && !m_unique) || (isValidRange && it == m_rangeIndexResult.end()))
                {
                    m_rangeIndexResult.push_back(i);
                    rollResult << m_values[i];
                    found= true;
                }
                ++i;
            }
            if(!found)
            {
                die->roll(false);
            }
        }
    }
}*/
ExecutionNode* ListSetRollNode::getCopy() const
{
    ListSetRollNode* node= new ListSetRollNode();
    QList<Range> dataList= m_rangeList;
    node->setRangeList(dataList);
    node->setUnique(m_unique);
    node->setListValue(m_values);
    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}
