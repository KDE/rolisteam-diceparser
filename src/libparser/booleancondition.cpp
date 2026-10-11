// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "booleancondition.h"

#include "die.h"

Dice::CONDITION_STATE testEqual(bool insideRange, const std::pair<qint64, qint64>& range)
{
    if(!insideRange)
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(insideRange && (range.first == range.second))
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

Dice::CONDITION_STATE testGreatherThan(qint64 value, const std::pair<qint64, qint64>& range)
{
    if(value >= std::max(range.first, range.second))
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(value < std::min(range.first, range.second))
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

Dice::CONDITION_STATE testLesserThan(qint64 value, const std::pair<qint64, qint64>& range)
{
    if(value <= std::min(range.first, range.second))
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(value > std::max(range.first, range.second))
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

Dice::CONDITION_STATE testGreaterOrEqual(qint64 value, const std::pair<qint64, qint64>& range)
{
    if(value > std::max(range.first, range.second))
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(value <= std::min(range.first, range.second))
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

Dice::CONDITION_STATE testLesserOrEqual(qint64 value, const std::pair<qint64, qint64>& range)
{
    if(value < std::min(range.first, range.second))
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(value >= std::max(range.first, range.second))
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

Dice::CONDITION_STATE testDifferent(bool inside, const std::pair<qint64, qint64>& range)
{
    if(inside && (range.first == range.second))
        return Dice::CONDITION_STATE::UNREACHABLE;
    else if(!inside)
        return Dice::CONDITION_STATE::ALWAYSTRUE;
    else
        return Dice::CONDITION_STATE::REACHABLE;
}

BooleanCondition::BooleanCondition() : m_operator(Dice::CompareOperator::Equal) {}

BooleanCondition::~BooleanCondition()
{
    if(m_value != nullptr)
    {
        delete m_value;
        m_value= nullptr;
    }
}

ValidatorResult BooleanCondition::hasValidResult(Result* r, bool recursive, bool unhighlight) const
{
    if(!r)
        return {};

    ValidatorResult res;
    Dice::RESULT_TYPE type= Dice::RESULT_TYPE::NONE;
    auto val= getValueResult(type);

    if(type != Dice::RESULT_TYPE::STRING)
        return Validator::hasValidResult(r, recursive, unhighlight);

    auto valStr= val.toString();
    auto stringRes= r->getResult(type).toString().split(",");

    auto computeValid= [this](const QString& valStr, const QString& v)
    {
        auto sum= 0;
        switch(m_operator)
        {
        case Dice::CompareOperator::Equal:
            sum+= (valStr == v) ? 1 : 0;
            break;
        case Dice::CompareOperator::GreaterThan:
            sum+= (valStr > v) ? 1 : 0;
            break;
        case Dice::CompareOperator::LesserThan:
            sum+= (valStr < v) ? 1 : 0;
            break;
        case Dice::CompareOperator::GreaterOrEqual:
            sum+= (valStr >= v) ? 1 : 0;
            break;
        case Dice::CompareOperator::LesserOrEqual:
            sum+= (valStr <= v) ? 1 : 0;
            break;
        case Dice::CompareOperator::Different:
            sum+= (valStr != v) ? 1 : 0;
            break;
        }
        return sum;
    };

    for(auto const& v : std::as_const(stringRes))
    {
        auto sum= computeValid(valStr, v);
        res.appendValidString(v, sum);
    }

    return res;

    /*switch(type)
    {
    case Dice::RESULT_TYPE::NONE:
    case Dice::RESULT_TYPE::DICE_LIST: // impossible cases
        break;

    case Dice::RESULT_TYPE::SCALAR:
    {
        if(r->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST) || (r->hasResultOfType(Dice::RESULT_TYPE::SCALAR)))
        {
            auto resultVar= r->getResult(Dice::RESULT_TYPE::DICE_LIST).toList();
            for(auto const& v : std::as_const(resultVar))
            {
                auto d= v.value<Die*>();
                res+= hasValid(d, recursive, unhighlight);
            }
        }
    }
    case Dice::RESULT_TYPE::STRING:
    {
        if(r->hasResultOfType(Dice::RESULT_TYPE::STRING))
        {
            auto resultVar= r->getResult(Dice::RESULT_TYPE::STRING).toString().split(",");
            auto valStr= val.toString();
            for(auto const& v : std::as_const(resultVar))
            {
                switch(m_operator)
                {
                case Dice::CompareOperator::Equal:
                    res+= (valStr == v) ? 1 : 0;
                    break;
                case Dice::CompareOperator::GreaterThan:
                    res+= (valStr > v) ? 1 : 0;
                    break;
                case Dice::CompareOperator::LesserThan:
                    res+= (valStr < v) ? 1 : 0;
                    break;
                case Dice::CompareOperator::GreaterOrEqual:
                    res+= (valStr >= v) ? 1 : 0;
                    break;
                case Dice::CompareOperator::LesserOrEqual:
                    res+= (valStr <= v) ? 1 : 0;
                    break;
                case Dice::CompareOperator::Different:
                    res+= (valStr != v) ? 1 : 0;
                    break;
                }
            }
        }
    }
    case Dice::RESULT_TYPE::CARDS:
        break;
    }*/
}

qint64 BooleanCondition::hasValid(Die* b, bool recursive, bool unhighlight) const
{
    if(!b)
        return 0;
    QList<qint64> listValues;
    if(m_conditionType == Dice::OnEachValue)
    {
        listValues.append(b->getValue());
    }
    else if(recursive)
    {
        listValues= b->getListValue();
    }
    else
    {
        listValues.append(b->getLastRolledValue());
    }

    qint64 sum= 0;
    auto valueScalar= valueToScalar();
    for(qint64& value : listValues)
    {
        switch(m_operator)
        {
        case Dice::CompareOperator::Equal:
            sum+= (value == valueScalar) ? 1 : 0;
            break;
        case Dice::CompareOperator::GreaterThan:
            sum+= (value > valueScalar) ? 1 : 0;
            break;
        case Dice::CompareOperator::LesserThan:
            sum+= (value < valueScalar) ? 1 : 0;
            break;
        case Dice::CompareOperator::GreaterOrEqual:
            sum+= (value >= valueScalar) ? 1 : 0;
            break;
        case Dice::CompareOperator::LesserOrEqual:
            sum+= (value <= valueScalar) ? 1 : 0;
            break;
        case Dice::CompareOperator::Different:
            sum+= (value != valueScalar) ? 1 : 0;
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

void BooleanCondition::setOperator(Dice::CompareOperator m)
{
    m_operator= m;
}

void BooleanCondition::setValueNode(ExecutionNode* v)
{
    m_value= v;
}

QString BooleanCondition::toString()
{
    QString str("");
    switch(m_operator)
    {
    case Dice::CompareOperator::Equal:
        str.append(QStringLiteral("="));
        break;
    case Dice::CompareOperator::GreaterThan:
        str.append(QStringLiteral(">"));
        break;
    case Dice::CompareOperator::LesserThan:
        str.append(QStringLiteral("<"));
        break;
    case Dice::CompareOperator::GreaterOrEqual:
        str.append(QStringLiteral(">="));
        break;
    case Dice::CompareOperator::LesserOrEqual:
        str.append(QStringLiteral("<="));
        break;
    case Dice::CompareOperator::Different:
        str.append(QStringLiteral("!="));
        break;
    }
    return QStringLiteral("[%1%2]").arg(str).arg(valueToScalar());
}

Dice::CONDITION_STATE BooleanCondition::isValidRangeSize(const std::pair<qint64, qint64>& range) const
{
    Dice::CONDITION_STATE state;
    auto valueScalar= valueToScalar();
    qint64 boundValue= qBound(std::min(range.first, range.second), valueScalar, std::max(range.first, range.second));
    bool isInsideRange= (boundValue == valueScalar);
    switch(m_operator)
    {
    case Dice::CompareOperator::Equal:
        state= testEqual(isInsideRange, range); //(isInsideRange && (range.first != range.second)) ? ;
        break;
    case Dice::CompareOperator::GreaterThan:
        state= testGreatherThan(valueScalar, range);
        break;
    case Dice::CompareOperator::LesserThan:
        state= testLesserThan(valueScalar, range);
        break;
    case Dice::CompareOperator::GreaterOrEqual:
        state= testGreaterOrEqual(valueScalar, range);
        break;
    case Dice::CompareOperator::LesserOrEqual:
        state= testLesserOrEqual(valueScalar, range);
        break;
    case Dice::CompareOperator::Different:
        state= testDifferent(isInsideRange, range);
        break;
    }
    return state;
}
Validator* BooleanCondition::getCopy() const
{
    BooleanCondition* val= new BooleanCondition();
    val->setOperator(m_operator);
    val->setValueNode(m_value->getCopy());
    return val;
}

QVariant BooleanCondition::getValueResult(Dice::RESULT_TYPE& type) const
{
    if(m_value == nullptr)
        return 0;

    m_value->execute(nullptr);
    auto result= m_value->getResult();
    if(result)
    {
        if(result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
        {
            type= Dice::RESULT_TYPE::DICE_LIST;
            return result->getResult(Dice::RESULT_TYPE::DICE_LIST);
        }
        else if(result->hasResultOfType(Dice::RESULT_TYPE::SCALAR))
        {
            type= Dice::RESULT_TYPE::SCALAR;
            return result->getResult(Dice::RESULT_TYPE::SCALAR);
        }
        else if(result->hasResultOfType(Dice::RESULT_TYPE::STRING))
        {
            type= Dice::RESULT_TYPE::STRING;
            return result->getResult(Dice::RESULT_TYPE::STRING);
        }
    }
    else
        return 0;
}

qint64 BooleanCondition::valueToScalar() const
{
    if(m_value == nullptr)
        return 0;

    m_value->execute(nullptr);
    auto result= m_value->getResult();
    if(result)
        return result->getResult(Dice::RESULT_TYPE::SCALAR).toInt();
    else
        return 0;
}
