/***************************************************************************
 * Copyright (C) 2014 by Renaud Guezennec                                   *
 * https://rolisteam.org/contact                      *
 *                                                                          *
 *  This file is part of DiceParser                                         *
 *                                                                          *
 * DiceParser is free software; you can redistribute it and/or modify       *
 * it under the terms of the GNU General Public License as published by     *
 * the Free Software Foundation; either version 2 of the License, or        *
 * (at your option) any later version.                                      *
 *                                                                          *
 * This program is distributed in the hope that it will be useful,          *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the             *
 * GNU General Public License for more details.                             *
 *                                                                          *
 * You should have received a copy of the GNU General Public License        *
 * along with this program; if not, write to the                            *
 * Free Software Foundation, Inc.,                                          *
 * 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.                 *
 ***************************************************************************/
#include "diceparser/parsingtoolbox.h"

#include <QDebug>

#include "booleancondition.h"
#include "node/numbernode.h"
#include "node/stringnode.h"
#include "node/variablenode.h"
#include "operationcondition.h"
#include "range.h"
#include "validatorlist.h"
bool ParsingToolBox::readDiceLogicOperator(QString& str, Dice::ConditionOperator& op)
{
    QString longKey;
    auto const& keys= m_conditionOperation.keys();
    for(const QString& tmp : keys)
    {
        if(str.startsWith(tmp))
        {
            if(longKey.size() < tmp.size())
            {
                longKey= tmp;
            }
        }
    }
    if(longKey.size() > 0)
    {
        str= str.remove(0, longKey.size());
        op= m_conditionOperation.value(longKey);
        return true;
    }

    return false;
}

bool ParsingToolBox::readArithmeticOperator(QString& str, Dice::ArithmeticOperator& op)
{

    auto it= std::find_if(m_arithmeticOperation.begin(), m_arithmeticOperation.end(),
                          [str](const std::pair<QString, Dice::ArithmeticOperator>& pair)
                          { return str.startsWith(pair.first); });
    if(it == m_arithmeticOperation.end())
        return false;

    op= it->second;
    str= str.remove(0, it->first.size());
    return true;
}

bool ParsingToolBox::readLogicOperator(QString& str, Dice::CompareOperator& op)
{
    QString longKey;
    auto const& keys= m_logicOp.keys();
    for(const QString& tmp : keys)
    {
        if(str.startsWith(tmp))
        {
            if(longKey.size() < tmp.size())
            {
                longKey= tmp;
            }
        }
    }
    if(longKey.size() > 0)
    {
        str= str.remove(0, longKey.size());
        op= m_logicOp.value(longKey);
        return true;
    }

    return false;
}

bool ParsingToolBox::readOperand(QString& str, ExecutionNode*& node)
{
    qint64 intValue= 1;
    QString resultStr;
    if(readDynamicVariable(str, intValue))
    {
        VariableNode* variableNode= new VariableNode();
        variableNode->setIndex(static_cast<quint64>(intValue - 1));
        variableNode->setData(&m_startNodes);
        node= variableNode;
        return true;
    }
    else if(readNumber(str, intValue))
    {
        NumberNode* numberNode= new NumberNode();
        numberNode->setNumber(intValue);
        node= numberNode;
        return true;
    }
    else if(readString(str, resultStr))
    {
        StringNode* strNode= new StringNode();
        strNode->setString(resultStr);
        node= strNode;
        return true;
    }
    return false;
}

Validator* ParsingToolBox::readValidator(QString& str, bool hasSquare)
{
    Validator* returnVal= nullptr;
    auto opCompare= readConditionType(str);
    Dice::CompareOperator myLogicOp{Dice::CompareOperator::Equal};
    readLogicOperator(str, myLogicOp);

    Dice::ConditionOperator condiOp{Dice::ConditionOperator::Modulo};
    bool hasDiceLogicOperator= readDiceLogicOperator(str, condiOp);
    ExecutionNode* operandNode= nullptr;
    if(hasDiceLogicOperator)
    {
        if(readOperand(str, operandNode))
        {
            OperationCondition* condition= new OperationCondition();
            condition->setConditionType(opCompare);
            condition->setValueNode(operandNode);
            Validator* valid= readValidator(str, hasSquare);
            BooleanCondition* boolC= dynamic_cast<BooleanCondition*>(valid);
            if(nullptr != boolC)
            {
                condition->setBoolean(boolC);
                returnVal= condition;
            }
            else
            {
                delete condition;
            }
        }
    }
    else if(readOperand(str, operandNode))
    {
        bool isRange= false;
        if(str.startsWith("..") && hasSquare)
        {
            str= str.remove(0, 2);
            qint64 end= 0;
            if(readNumber(str, end))
            {
                str= str.remove(0, 1);
                qint64 start= operandNode->getScalarResult();
                Range* range= new Range();
                range->setConditionType(opCompare);
                if(start > end)
                    qDebug() << "ERRORRR";
                range->setValue(start, end);
                returnVal= range;
                isRange= true;
            }
        }

        if(!isRange)
        {
            BooleanCondition* condition= new BooleanCondition();
            condition->setConditionType(opCompare);
            condition->setValueNode(operandNode);
            condition->setOperator(myLogicOp);
            returnVal= condition;
        }
    }
    return returnVal;
}

Dice::ConditionType ParsingToolBox::readConditionType(QString& str)
{
    Dice::ConditionType type= Dice::OnEach;
    if(str.startsWith('.'))
    {
        str= str.remove(0, 1);
        type= Dice::OneOfThem;
    }
    else if(str.startsWith('?'))
    {
        str= str.remove(0, 1);
        type= Dice::OnEachValue;
    }
    else if(str.startsWith('*'))
    {
        str= str.remove(0, 1);
        type= Dice::AllOfThem;
    }
    else if(str.startsWith(':'))
    {
        str= str.remove(0, 1);
        type= Dice::OnScalar;
    }
    return type;
}

ValidatorList* ParsingToolBox::readValidatorList(QString& str)
{
    bool expectSquareBrasket= false;
    if((str.startsWith("[")))
    {
        str= str.remove(0, 1);
        expectSquareBrasket= true;
    }
    ValidatorList* result{nullptr};
    Validator* tmp= readValidator(str, expectSquareBrasket);
    Dice::LogicOperation opLogic;

    QList<Dice::LogicOperation> operators;
    QList<Validator*> validatorList;
    bool isOK{true};
    while(nullptr != tmp)
    {
        bool hasOperator= readLogicOperation(str, opLogic);
        if(hasOperator)
        {
            operators.append(opLogic);
            validatorList.append(tmp);
            tmp= readValidator(str, expectSquareBrasket);
        }
        else
        {
            if((expectSquareBrasket) && (str.startsWith("]")))
            {
                str= str.remove(0, 1);
                isOK= true;
            }
            else
            {
                // addError(Dice::ERROR_CODE::BAD_SYNTAXE,
                //        QStringLiteral("Syntax Error: no closing square bracket: %1").arg(str));
            }
            validatorList.append(tmp);
            tmp= nullptr;
        }
    }

    if(!validatorList.isEmpty() && isOK)
    {
        result= new ValidatorList();
        result->setOperationList(operators);
        result->setValidators(validatorList);
    }

    return result;
}
bool ParsingToolBox::readLogicOperation(QString& str, Dice::LogicOperation& op)
{
    QString longKey;
    auto const& keys= m_logicOperation.keys();
    for(auto& tmp : keys)
    {
        if(str.startsWith(tmp))
        {
            if(longKey.size() < tmp.size())
            {
                longKey= tmp;
            }
        }
    }
    if(longKey.size() > 0)
    {
        str= str.remove(0, longKey.size());
        op= m_logicOperation.value(longKey);
        return true;
    }

    return false;
}

bool ParsingToolBox::readDiceOperator(QString& str, DiceOperator& op)
{
    QStringList listKey= m_mapDiceOp.keys();
    for(const QString& key : std::as_const(listKey))
    {
        if(str.startsWith(key, Qt::CaseInsensitive))
        {
            str= str.remove(0, key.size());
            op= m_mapDiceOp.value(key);
            return true;
        }
    }
    return false;
}

