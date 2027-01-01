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

#include <QJsonArray>
#include <QJsonObject>
#include <QRegularExpression>

#include <algorithm>
#include <numeric>
#include <set>

#include "node/executionnode.h"
#include "result/diceresult.h"
ExecutionNode* ParsingToolBox::getLeafNode(ExecutionNode* start)
{
    if(nullptr == start)
        return nullptr;

    ExecutionNode* next= start;
    // guard against a cyclic "next" chain (corrupted tree)
    QSet<const ExecutionNode*> visited;
    visited.insert(next);
    while(nullptr != next->getNextNode() && !visited.contains(next->getNextNode()))
    {
        next= next->getNextNode();
        visited.insert(next);
    }
    return next;
}

QStringList ParsingToolBox::allFirstResultAsString(bool& hasAlias) const
{
    // QStringList allResult;
    QStringList stringListResult;
    for(auto node : m_startNodes)
    {
        auto stringPair= hasResultOfType(Dice::RESULT_TYPE::STRING, node);
        auto scalarPair= hasResultOfType(Dice::RESULT_TYPE::SCALAR, node);
        if(stringPair.first)
        {
            stringListResult << stringPair.second.toString();
            hasAlias= true;
        }
        else if(scalarPair.first)
        {
            stringListResult << number(scalarPair.second.toReal());
            hasAlias= true;
        }
    }
    return stringListResult;
}
std::pair<bool, QVariant> ParsingToolBox::hasResultOfType(Dice::RESULT_TYPE type, ExecutionNode* node,
                                                          bool notthelast) const
{
    bool hasValidResult= false;
    QVariant var;
    ExecutionNode* next= ParsingToolBox::getLeafNode(node);
    Result* result= next->getResult();
    if(walkResultPreviousChain(result,
                               [&](Result* result)
                               {
                                   if(hasValidResult)
                                       return;

                                   bool lastResult= false;
                                   if(notthelast)
                                       lastResult= (nullptr == result->getPrevious());

                                   if(result->hasResultOfType(type) && !lastResult)
                                   {
                                       hasValidResult= true;
                                       var= result->getResult(type);
                                   }
                               }))
    {
        node->isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                      QObject::tr("Endless loop detected in the result chain"));
    }
    return {hasValidResult, var};
}

QList<qreal> ParsingToolBox::scalarResultsFromEachInstruction() const
{
    QList<qreal> resultValues;
    std::set<QString> alreadyVisitedNode;
    for(auto node : m_startNodes)
    {
        ExecutionNode* next= ParsingToolBox::getLeafNode(node);
        Result* result= next->getResult();
        bool scalarDone= false;
        if(walkResultPreviousChain(result,
                                   [&](Result* result)
                                   {
                                       if(scalarDone)
                                           return;

                                       if(result->hasResultOfType(Dice::RESULT_TYPE::SCALAR))
                                       {
                                           if(alreadyVisitedNode.find(result->getId()) == alreadyVisitedNode.end())
                                           {
                                               resultValues << result->getResult(Dice::RESULT_TYPE::SCALAR).toReal();
                                               alreadyVisitedNode.insert(result->getId());
                                           }
                                           scalarDone= true;
                                       }
                                   }))
        {
            node->isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                          QObject::tr("Endless loop detected in the result chain"));
        }
    }
    return resultValues;
}

QList<qreal> ParsingToolBox::sumOfDiceResult() const
{
    QList<qreal> resultValues;
    for(auto node : m_startNodes)
    {
        qreal resultValue= 0;
        ExecutionNode* next= ParsingToolBox::getLeafNode(node);
        Result* result= next->getResult();
        bool found= false;
        if(walkResultPreviousChain(result,
                                   [&](Result* result)
                                   {
                                       if(found)
                                           return;

                                       if(result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
                                       {
                                           DiceResult* myDiceResult= dynamic_cast<DiceResult*>(result);
                                           if(nullptr != myDiceResult)
                                           {
                                               for(auto& die : myDiceResult->getResultList())
                                               {
                                                   resultValue+= die->getValue();
                                               }
                                               found= true;
                                           }
                                       }
                                   }))
        {
            node->isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                          QObject::tr("Endless loop detected in the result chain"));
        }
        resultValues << resultValue;
    }
    return resultValues;
}

std::pair<QString, QString> ParsingToolBox::finalScalarResult() const
{
    QString scalarText;
    QString lastScalarText;
    auto listDie= diceResultFromEachInstruction();
    if(hasIntegerResultNotInFirst())
    {
        QStringList strLst;
        auto listScalar= scalarResultsFromEachInstruction();
        for(auto val : std::as_const(listScalar))
        {
            strLst << number(val);
        }
        scalarText= QString("%1").arg(strLst.join(','));
        lastScalarText= strLst.last();
    }
    else if(!listDie.isEmpty())
    {
        auto values= sumOfDiceResult();
        QStringList strLst;
        for(auto val : std::as_const(values))
        {
            strLst << number(val);
        }
        scalarText= QString("%1").arg(strLst.join(','));
    }
    return {scalarText, lastScalarText};
}

bool ParsingToolBox::hasIntegerResultNotInFirst() const
{
    bool result= false;
    for(auto node : m_startNodes)
    {
        result|= hasResultOfType(Dice::RESULT_TYPE::SCALAR, node, true).first;
    }
    return result;
}

bool ParsingToolBox::hasDiceResult() const
{
    bool result= false;
    for(auto node : m_startNodes)
    {
        result|= hasResultOfType(Dice::RESULT_TYPE::DICE_LIST, node).first;
    }
    return result;
}
bool ParsingToolBox::hasStringResult() const
{
    bool result= false;
    for(auto node : m_startNodes)
    {
        result|= hasResultOfType(Dice::RESULT_TYPE::STRING, node).first;
    }
    return result;
}

QList<ExportedDiceResult> ParsingToolBox::diceResultFromEachInstruction() const
{
    QList<ExportedDiceResult> resultList;
    for(auto start : m_startNodes)
    {
        resultList.append(ParsingToolBox::finalDiceResultFromInstruction(start));
    }
    return resultList;
}

QStringList listOfDiceResult(const QList<ExportedDiceResult>& list, bool removeDouble= false)
{
    QStringList listOfDiceResult;
    std::set<QString> alreadyAdded;
    for(const auto& map : list)
    {
        for(auto key : map.keys())
        {
            auto listOfList= map.value(key);
            for(auto dice : std::as_const(listOfList))
            {
                QString stringVal;
                for(const auto& val : dice)
                {
                    if(removeDouble && (alreadyAdded.end() != alreadyAdded.find(val.uuid())))
                        continue;

                    alreadyAdded.insert(val.uuid());

                    qint64 total= 0;
                    QStringList dicelist;
                    for(auto score : val.result())
                    {
                        total+= score;
                        dicelist << QString::number(score);
                    }
                    if(val.result().size() > 1)
                    {
                        stringVal= QString("%1 [%2]").arg(total).arg(dicelist.join(','));
                        listOfDiceResult << stringVal;
                    }
                    else
                    {
                        listOfDiceResult << QString::number(total);
                    }
                }
            }
        }
    }
    return listOfDiceResult;
}

QString ParsingToolBox::finalStringResult(std::function<QString(const QString&, const QString&, bool)> colorize,
                                          bool removeUnhighlighted) const
{
    bool ok;
    QStringList allStringlist= allFirstResultAsString(ok);
    auto listFull= diceResultFromEachInstruction();

    QList<std::pair<int, QStringList>> placeHolderInfo;
    QStringList resultWithPlaceHolder;
    int i= 0;
    std::for_each(allStringlist.begin(), allStringlist.end(),
                  [&resultWithPlaceHolder, &placeHolderInfo, &i](const QString& sub)
                  {
                      static QRegularExpression ex("%[1-3]?|\\$-?[1-9]+|@-?[1-9]+");
                      if(sub.contains(ex))
                      {
                          resultWithPlaceHolder.append(sub);
                          auto pair= std::make_pair(i, QStringList{sub});
                          placeHolderInfo.append(pair);
                      }
                      ++i;
                  });
    auto stringResult= resultWithPlaceHolder.isEmpty() ? allStringlist.join(",") : resultWithPlaceHolder.join(",");

    auto pairScalar= finalScalarResult();
    auto diceListResult= listOfDiceResult(diceResultFromEachInstruction(), true).join(",").trimmed();

    stringResult.replace("%1", pairScalar.first);
    stringResult.replace("%2", diceListResult);
    stringResult.replace("%3", pairScalar.second);
    stringResult.replace("\\n", "\n");

    QMap<Dice::ERROR_CODE, QString> errorMap;
    stringResult= ParsingToolBox::replaceVariableToValue(stringResult, allStringlist, errorMap);

    // replacePlaceHolderToValue() rebuilds the output from the original
    // instruction strings stored in placeHolderInfo (it needs the instruction
    // id to resolve the negative "@-N" placeholders), ignoring the processed
    // stringResult except as a fallback. Apply the same substitutions to those
    // strings as well, otherwise the rebuilt output loses the "\n" -> newline
    // conversion and the "$N" variable values (regression).
    for(auto& info : placeHolderInfo)
    {
        for(auto& sub : info.second)
        {
            sub.replace("%1", pairScalar.first);
            sub.replace("%2", diceListResult);
            sub.replace("%3", pairScalar.second);
            sub.replace("\\n", "\n");
            sub= ParsingToolBox::replaceVariableToValue(sub, allStringlist, errorMap);
        }
    }

    stringResult= ParsingToolBox::replacePlaceHolderToValue(stringResult, listFull, removeUnhighlighted,
                                                            placeHolderInfo, colorize, errorMap);
    return stringResult;
}

QString ParsingToolBox::number(qreal value)
{
    if(value > 1000000)
        return QString::number(value, 'f', 20);
    else
        return QString::number(value);
}

ExportedDiceResult ParsingToolBox::finalDiceResultFromInstruction(ExecutionNode* start)
{
    ExecutionNode* next= ParsingToolBox::getLeafNode(start);
    Result* result= next->getResult();
    ExportedDiceResult nodeResult;
    std::set<QString> alreadyAdded;
    if(walkResultPreviousChain(result,
                               [&](Result* result)
                               {
                                   if(result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
                                   {
                                       DiceResult* diceResult= dynamic_cast<DiceResult*>(result);
                                       QList<HighLightDice> list;
                                       quint64 faces= 0;
                                       for(auto& die : diceResult->getResultList())
                                       {
                                           faces= die->getFaces();
                                           HighLightDice hlDice(die->getListValue(), die->isHighlighted(), die->getColor(),
                                                                die->hasBeenDisplayed(), die->getFaces(), die->getUuid());
                                           if(alreadyAdded.find(die->getUuid()) == alreadyAdded.end() && !hlDice.displayed())
                                           {
                                               list.append(hlDice);
                                               alreadyAdded.insert(die->getUuid());
                                           }
                                       }
                                       if(!list.isEmpty())
                                       {
                                           auto vals= nodeResult.value(faces);
                                           vals.append(list);
                                           nodeResult.insert(faces, vals);
                                       }
                                   }
                               }))
    {
        start->isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                       QObject::tr("Endless loop detected in the result chain"));
    }
    return nodeResult;
}

ExportedDiceResult ParsingToolBox::allDiceResultFromInstruction(ExecutionNode* start)
{
    ExecutionNode* next= ParsingToolBox::getLeafNode(start);
    Result* result= next->getResult();
    ExportedDiceResult nodeResult;
    std::set<QString> alreadyAdded;
    if(walkResultPreviousChain(result,
                               [&](Result* result)
                               {
                                   if(result->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
                                   {
                                       DiceResult* diceResult= dynamic_cast<DiceResult*>(result);
                                       QList<HighLightDice> list;
                                       quint64 faces= 0;
                                       for(auto& die : diceResult->getResultList())
                                       {
                                           faces= die->getFaces();
                                           HighLightDice hlDice(die->getListValue(), die->isHighlighted(), die->getColor(),
                                                                die->hasBeenDisplayed(), die->getFaces(), die->getUuid());
                                           if(alreadyAdded.find(die->getUuid()) == alreadyAdded.end())
                                           {
                                               list.append(hlDice);
                                               alreadyAdded.insert(die->getUuid());
                                           }
                                       }
                                       if(!list.isEmpty())
                                       {
                                           auto vals= nodeResult.value(faces);
                                           vals.append(list);
                                           nodeResult.insert(faces, vals);
                                       }
                                   }
                               }))
    {
        start->isValid(false, Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                       QObject::tr("Endless loop detected in the result chain"));
    }
    return nodeResult;
}

void ParsingToolBox::addResultInJson(QJsonObject& obj, Dice::RESULT_TYPE type, const QString& key, ExecutionNode* start,
                                     bool b)
{
    auto pair= hasResultOfType(type, start, b);
    if(pair.first)
        obj[key]= QJsonValue::fromVariant(pair.second);
}

void ParsingToolBox::addDiceResultInJson(
    QJsonObject& obj, ExecutionNode* start,
    std::function<QString(const QString& value, const QString& color, bool highlighted)> colorize)
{
    QJsonArray diceValues;
    auto result= ParsingToolBox::allDiceResultFromInstruction(start);
    for(auto listOfList : result.values())
    {
        for(auto listDiceResult : listOfList)
        {
            for(auto hlDice : listDiceResult)
            {
                QJsonObject diceObj;
                diceObj["face"]= static_cast<qreal>(hlDice.faces());
                diceObj["color"]= hlDice.color();
                diceObj["displayed"]= hlDice.displayed();
                diceObj["string"]= colorize(hlDice.getResultString(), hlDice.color(), hlDice.isHighlighted());
                diceObj["highlight"]= hlDice.isHighlighted();
                diceObj["uuid"]= hlDice.uuid();
                auto val= hlDice.result();
                if(!val.isEmpty())
                {
                    diceObj["value"]= std::accumulate(val.begin(), val.end(), 0);
                    if(val.size() > 1)
                    {
                        QJsonArray intValues;
                        std::transform(val.begin(), val.end(), std::back_inserter(intValues),
                                       [](qint64 val) { return static_cast<int>(val); });
                        diceObj["subvalues"]= intValues;
                    }
                }
                diceValues.append(diceObj);
            }
        }
    }
    if(!diceValues.isEmpty())
        obj["diceval"]= diceValues;
}

