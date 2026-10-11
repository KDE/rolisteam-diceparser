// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "operationcondition.h"

#include "utils.h"

OperationCondition::OperationCondition()
    : m_operator(Dice::ConditionOperator::Modulo), m_boolean(nullptr), m_value(nullptr)
{
}
OperationCondition::~OperationCondition()
{
    if(m_value != nullptr)
    {
        delete m_value;
        m_value= nullptr;
    }
}
BooleanCondition* OperationCondition::getBoolean() const
{
    return m_boolean;
}

void OperationCondition::setBoolean(BooleanCondition* boolean)
{
    m_boolean= boolean;
}

qint64 OperationCondition::hasValid(Die* b, bool recursive, bool unhighlight) const
{
    if(nullptr == m_boolean)
    {
        return 0;
    }
    QList<qint64> listValues;
    if(recursive)
    {
        listValues= b->getListValue();
    }
    else
    {
        listValues.append(b->getLastRolledValue());
    }

    qint64 sum= 0;
    for(qint64& value : listValues)
    {
        switch(m_operator)
        {
        case Dice::ConditionOperator::Modulo:
        {
            Die die;
            die.setMaxValue(b->getMaxValue());
            auto valueScalar= valueToScalar();
            if(valueScalar == 0)
                valueScalar= 1;
            die.insertRollValue(value % valueScalar);
            sum+= m_boolean->hasValid(&die, recursive, false) ? 1 : 0;
        }
        break;
        }
    }
    if((unhighlight) && (sum == 0))
    {
        b->setHighlighted(false);
    }
    else
    {
        b->setHighlighted(true);
    }

    return sum;
}

/*ValidatorResult OperationCondition::hasValidResult(Result* result, bool recursive, bool unhighlight) const
{
    if(!result)
        return {};

    ValidatorResult res;

    switch(getConditionType())
    {
    case Dice::OnEach:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        for(auto const& die : std::as_const(diceResult->getResultList()))
        {
            auto score= hasValid(die, recursive, unhighlight);
            if(score)
            {
                res.appendValidDice(die, score);
            }
        }
    }
    break;
    case Dice::OnEachValue:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        for(auto const& die : std::as_const(diceResult->getResultList()))
        {
            auto score= hasValid(die, true, unhighlight);
            if(score)
            {
                res.appendValidDice(die, score);
            }
        }
    }
    break;
    case Dice::OneOfThem:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        auto diceList= diceResult->getResultList();
        auto any= std::any_of(diceList.begin(), diceList.end(), [this, recursive, unhighlight](Die* die)
                              { return hasValid(die, recursive, unhighlight); });
        if(any)
        {
            res.setAllTrue(true);
            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    case Dice::AllOfThem:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        auto diceList= diceResult->getResultList();
        auto all= std::all_of(diceList.begin(), diceList.end(), [this, recursive, unhighlight](Die* die)
                              { return hasValid(die, recursive, unhighlight); });
        if(all)
        {
            res.setAllTrue(true);
            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    case Dice::OnScalar:
    {
        Die die;
        auto scalar= result->getResult(Dice::RESULT_TYPE::SCALAR).toInt();
        die.insertRollValue(scalar);
        if(hasValid(&die, recursive, unhighlight))
        {
            res.setAllTrue(true);
            DiceResult* diceResult= Dice::Utils::getDiceResult(result);
            if(nullptr == diceResult)
                break;

            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    }

    return res;
}*/

void OperationCondition::setOperator(Dice::ConditionOperator m)
{
    m_operator= m;
}

void OperationCondition::setValueNode(ExecutionNode* node)
{
    m_value= node;
}

QString OperationCondition::toString()
{
    QString str("");
    switch(m_operator)
    {
    case Dice::ConditionOperator::Modulo:
        str.append(QStringLiteral("\\%"));
        break;
    }
    return QStringLiteral("[%1%2%3]").arg(str).arg(valueToScalar()).arg(m_boolean->toString());
}
Dice::CONDITION_STATE OperationCondition::isValidRangeSize(const std::pair<qint64, qint64>& range) const
{
    Dice::CONDITION_STATE valid= Dice::CONDITION_STATE::REACHABLE;

    auto rangeIsClose= (range.first == range.second);

    Die die;
    die.insertRollValue(range.first);

    if(nullptr == m_boolean)
        return Dice::CONDITION_STATE::ERROR_STATE;

    if(rangeIsClose && m_boolean->hasValid(&die, false, false))
        valid= Dice::CONDITION_STATE::ALWAYSTRUE;
    else if(rangeIsClose && !m_boolean->hasValid(&die, false, false))
        valid= Dice::CONDITION_STATE::UNREACHABLE;

    return valid;
}

Validator* OperationCondition::getCopy() const
{
    OperationCondition* val= new OperationCondition();
    val->setOperator(m_operator);
    val->setValueNode(m_value->getCopy());
    BooleanCondition* boolean= dynamic_cast<BooleanCondition*>(m_boolean->getCopy());
    val->setBoolean(boolean);
    return val;
}

qint64 OperationCondition::valueToScalar() const
{
    if(m_value == nullptr)
        return 0;

    m_value->run(nullptr);
    auto result= m_value->getResult();
    if(result)
        return result->getResult(Dice::RESULT_TYPE::SCALAR).toInt();
    return 0;
}

const std::set<qint64>& OperationCondition::getPossibleValues(const std::pair<qint64, qint64>& range)
{
    if(nullptr == m_boolean)
        return m_values;

    for(qint64 i= std::min(range.first, range.second); i <= std::max(range.first, range.second); ++i)
    {
        auto valueScalar= valueToScalar();
        auto val= i % valueScalar;
        Die die;
        die.insertRollValue(val);
        if(m_boolean->hasValid(&die, false, false))
            m_values.insert(i);
    }
    return m_values;
}
