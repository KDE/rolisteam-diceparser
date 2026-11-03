/*************************************************************************
 *   Copyright (C) 2009 by Renaud Guezennec                              *
 *                                                                       *
 *   https://rolisteam.org/                                           *
 *                                                                       *
 *   rolisteam is free software; you can redistribute it and/or modify   *
 *   it under the terms of the GNU General Public License as published   *
 *   by the Free Software Foundation; either version 2 of the License,   *
 *   or (at your option) any later version.                              *
 *                                                                       *
 *   This program is distributed in the hope that it will be useful,     *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of      *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the       *
 *   GNU General Public License for more details.                        *
 *                                                                       *
 *   You should have received a copy of the GNU General Public License   *
 *   along with this program; if not, write to the                       *
 *   Free Software Foundation, Inc.,                                     *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.           *
 *************************************************************************/
#include "listsetrollnode.h"
#include "die.h"

#include <QDebug>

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
    for(quint64 i= 0; i < diceCount; ++i)
    {
        QStringList rollResult;
        Die* die= new Die();
        computeFacesNumber(die);
        die->roll();
        m_diceResult->insertResult(die);
        getValueFromDie(die, rollResult);
        for(auto const& str : std::as_const(rollResult))
        {
            m_stringResult->addText(str);
        }
    }
    m_stringResult->finished();
}
void ListSetRollNode::setListValue(QStringList lirs)
{
    m_values= lirs;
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
void ListSetRollNode::computeFacesNumber(Die* die)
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
}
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
