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

#include <algorithm>
QString ParsingToolBox::replaceVariableToValue(const QString& source, QStringList values,
                                               QMap<Dice::ERROR_CODE, QString>& errorMap)
{
    QString result= source;

    int start= source.size() - 1;
    bool valid= true;
    do
    {
        auto ref= readVariableFromString(source, start);
        if(!ref.isValid())
        {
            // No more "$N" references in the source: stop the scan. (The
            // sentinel returned by readVariableFromString has resultIndex -1
            // and must not be treated as an out-of-range variable.)
            valid= false;
            continue;
        }

        // Variables are 1-based ($1 is the first instruction). A negative
        // index is relative to the end ($-1 is the last result), mirroring
        // the "@" placeholder handling. Resolve to a 0-based position and
        // reject anything out of range: $0 and $-N past the start used to
        // slip past the old "> size" check and abort in QList::operator[].
        auto zeroBased= ref.resultIndex() > 0
                           ? ref.resultIndex() - 1
                           : values.size() + ref.resultIndex();
        if(zeroBased < 0 || zeroBased >= values.size())
        {
            auto error= QString("No valid value at index: $%1").arg(ref.resultIndex());
            errorMap.insert(Dice::ERROR_CODE::INVALID_INDEX, error);
            return error;
        }

        result.remove(ref.position(), ref.length());
        auto val= values[zeroBased];

        if(ref.subIndex() >= 0)
        {
            auto valSplit= val.split(",");
            if(ref.subIndex() < valSplit.size())
                val= valSplit[ref.subIndex()];
        }

        if(ref.digitNumber() != 0)
        {
            auto realVal= QString("%1").arg(val, ref.digitNumber(), QChar('0'));
            result.insert(ref.position(), realVal);
        }
        else
        {
            result.insert(ref.position(), val);
        }
    } while(valid);

    return result;
}

QString ParsingToolBox::replacePlaceHolderFromJson(const QString& source, const QJsonObject& obj)
{
    QStringList resultList;
    auto instructions= obj["instructions"].toArray();
    std::vector<std::vector<std::pair<int, QList<QStringList>>>> instructionResult;
    for(auto inst : std::as_const(instructions))
    {
        std::vector<std::pair<int, QList<QStringList>>> map;
        auto obj= inst.toObject();
        auto vals= obj["diceval"].toArray();
        int lastFace= -1;
        for(auto const& valRef : std::as_const(vals))
        {
            auto diceObj= valRef.toObject();
            auto face= diceObj["face"].toInt();
            auto it= std::find_if(std::begin(map), std::end(map),
                                  [face](const std::pair<int, QList<QStringList>>& val) { return val.first == face; });

            auto realVal= diceObj["string"].toString();
            if(lastFace == -1 || lastFace != face)
            {
                QList<QStringList> listOfList;
                listOfList << (QStringList() << realVal);
                map.push_back({face, listOfList});
            }
            else if(lastFace == face)
            {
                auto& valList= it->second.last();
                valList.append(realVal);
            }
            lastFace= face;
        }
        instructionResult.push_back(map);
    }
    std::transform(std::begin(instructionResult), std::end(instructionResult), std::back_inserter(resultList),
                   [](const std::vector<std::pair<int, QList<QStringList>>>& map)
                   {
                       QStringList valuesStr;
                       auto multiKey= (map.size() > 1);
                       for(const auto& item : map)
                       {
                           auto face= item.first;
                           auto valueList= item.second;
                           QStringList strs;
                           for(const auto& list : valueList)
                           {
                               strs << list.join(",");
                           }
                           if(!multiKey)
                               valuesStr << strs.join(",");
                           else
                               valuesStr << QString("d%1:(%2)").arg(face).arg(strs.join(","));
                       }
                       return valuesStr.join(" - ");
                   });

    QString result= source;
    int start= source.size() - 1;
    bool valid= true;
    do
    {
        auto ref= readPlaceHolderFromString(source, start);
        if(ref.isValid())
        {
            auto index= ref.resultIndex() - 1;
            // Out-of-range reference: leave the placeholder untouched
            // instead of aborting in QList::operator[].
            if(index >= 0 && index < resultList.size())
            {
                result.remove(ref.position(), ref.length());
                auto val= resultList[index];
                result.insert(ref.position(), val);
            }
        }
        else
        {
            valid= false;
        }
    } while(valid);

    return result;
}

QString ParsingToolBox::replacePlaceHolderToValue(const QString& source, const QList<ExportedDiceResult>& list,
                                                  bool removeUnhighlighted,
                                                  QList<std::pair<int, QStringList>> inst2Result,
                                                  std::function<QString(const QString&, const QString&, bool)> colorize,
                                                  QMap<Dice::ERROR_CODE, QString>& errorMap)
{
    // qDebug() << "replacePlaceHolderToValue:" << source;
    /*for(auto& result : list)
        for(auto [key, value] : result.asKeyValueRange())
            for(auto const& resultList : value)
                for(auto const& diceResult : resultList)
                    qDebug() << "result:" << diceResult.getResultString() << diceResult.faces();*/

    QStringList resultList;
    std::transform(
        std::begin(list), std::end(list), std::back_inserter(resultList),
        [removeUnhighlighted, colorize](const ExportedDiceResult& dice)
        {
            QStringList valuesStr;
            if(dice.size() == 1)
            {
                auto values= dice.values();
                std::transform(
                    std::begin(values), std::end(values), std::back_inserter(valuesStr),
                    [removeUnhighlighted, colorize](const QList<ListDiceResult>& dice)
                    {
                        QStringList textList;
                        std::transform(
                            std::begin(dice), std::end(dice), std::back_inserter(textList),
                            [removeUnhighlighted, colorize](const ListDiceResult& dice)
                            {
                                QStringList list;
                                ListDiceResult values= dice;
                                if(removeUnhighlighted)
                                {
                                    values.clear();
                                    std::copy_if(std::begin(dice), std::end(dice), std::back_inserter(values),
                                                 [](const HighLightDice& hl) { return hl.isHighlighted(); });
                                }

                                std::transform(std::begin(values), std::end(values), std::back_inserter(list),
                                               [colorize](const HighLightDice& hl)
                                               { return colorize(hl.getResultString(), {}, hl.isHighlighted()); });
                                return list.join(",");
                            });
                        textList.removeAll(QString());
                        return textList.join(",");
                    });
            }
            else if(dice.size() > 1)
            {
                for(auto key : dice.keys())
                {
                    auto list= dice.value(key);
                    for(auto values : list)
                    {
                        QStringList textVals;
                        std::transform(std::begin(values), std::end(values), std::back_inserter(textVals),
                                       [](const HighLightDice& dice) { return dice.getResultString(); });
                        valuesStr.append(QString("d%1 [%2]").arg(key).arg(textVals.join(",")));
                    }
                }
            }
            return valuesStr.join(",");
        });

    QString result;
    // qDebug() << "replacePlaceHolderToValue @@@:" << result << start << resultList << inst2Result;

    for(auto const& pair : inst2Result)
    {
        // auto placeHolders= findAllPlaceHolder(pair.second.join(","), resultList.size());
        auto instId= pair.first;
        auto list= pair.second.join(",");
        int start= list.size() - 1;
        bool valid= true;
        bool validResult= false;
        do
        {
            auto ref= readPlaceHolderFromString(list, start);

            if(!ref.isValid())
                break;

            auto index= ref.resultIndex() < 0 ? instId + ref.resultIndex() : ref.resultIndex();
            // An out-of-range placeholder (e.g. @9 with only 8 instructions)
            // used to abort in QList::operator[]; report it and leave the
            // placeholder untouched instead.
            if(index < 1 || index > resultList.size())
            {
                auto error= QString("No valid value at index: @%1").arg(ref.resultIndex());
                errorMap.insert(Dice::ERROR_CODE::INVALID_INDEX, error);
                break;
            }

            list.remove(ref.position(), ref.length());
            auto val= resultList[index - 1];
            list.insert(ref.position(), val);
            validResult= true;
        } while(valid);

        if(validResult)
        {
            if(result.isEmpty())
                result= list;
            else
                result= QStringList{result, list}.join(" ,");
        }
    }

    if(result.isEmpty())
        return source;

    return result;
}
void ParsingToolBox::readSubtitutionParameters(SubtituteInfo& info, QString& rest)
{
    auto sizeS= rest.size();
    if(rest.startsWith("{"))
    {
        rest= rest.remove(0, 1);
        qint64 number;
        if(readNumber(rest, number))
        {
            if(rest.startsWith("}"))
            {
                rest= rest.remove(0, 1);
                info.setDigitNumber(static_cast<int>(number));
            }
        }
    }
    if(rest.startsWith("["))
    {
        rest= rest.remove(0, 1);
        qint64 number;
        if(readNumber(rest, number))
        {
            if(rest.startsWith("]"))
            {
                rest= rest.remove(0, 1);
                info.setSubIndex(static_cast<int>(number));
            }
        }
    }
    info.setLength(info.length() + sizeS - rest.size());
}

SubtituteInfo ParsingToolBox::readVariableFromString(const QString& source, int& start)
{
    bool found= false;
    SubtituteInfo info;
    int i= start;
    for(; i >= 0 && !found; --i)
    {
        if(source.at(i) == '$')
        {
            auto rest= source.mid(i + 1, 1 + start - i);
            qint64 number;
            if(readNumber(rest, number))
            {
                auto len= QString::number(number).size() - 1;
                readSubtitutionParameters(info, rest);
                info.setLength(info.length() + len);
                info.setResultIndex(static_cast<int>(number));
                info.setPosition(i);
                found= true;
            }
        }
    }
    start= i;
    return info;
}

/*QList<SubtituteInfo> ParsingToolBox::findAllPlaceHolder(const QString& source, int instructionCount)
{
    for(int i = instructionCount - 1; i>= 0; --i)
    {

    }
}*/

SubtituteInfo ParsingToolBox::readPlaceHolderFromString(const QString& source, int& start)
{
    bool found= false;
    SubtituteInfo info;
    int i= start;
    for(; i >= 0 && !found; --i)
    {
        if(source.at(i) == '@')
        {
            auto rest= source.mid(i + 1, 1 + start - i);
            qint64 number;
            if(readNumber(rest, number))
            {
                auto len= QString::number(number).size() - 1;
                readSubtitutionParameters(info, rest);
                info.setLength(info.length() + len);
                info.setResultIndex(static_cast<int>(number));
                info.setPosition(i);
                found= true;
            }
        }
    }
    start= i;
    return info;
}

SubtituteInfo::SubtituteInfo() {}

bool SubtituteInfo::isValid() const
{
    return !(m_position + m_resultIndex < 0);
}

int SubtituteInfo::length() const
{
    return m_length;
}

void SubtituteInfo::setLength(int length)
{
    m_length= length;
}

int SubtituteInfo::resultIndex() const
{
    return m_resultIndex;
}

void SubtituteInfo::setResultIndex(int valueIndex)
{
    m_resultIndex= valueIndex;
}

int SubtituteInfo::position() const
{
    return m_position;
}

void SubtituteInfo::setPosition(int position)
{
    m_position= position;
}

int SubtituteInfo::digitNumber() const
{
    return m_digitNumber;
}

void SubtituteInfo::setDigitNumber(int digitNumber)
{
    m_digitNumber= digitNumber;
}

int SubtituteInfo::subIndex() const
{
    return m_subIndex;
}

void SubtituteInfo::setSubIndex(int subindex)
{
    m_subIndex= subindex;
}

