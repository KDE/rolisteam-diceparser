// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "diceparsercontroller.h"

#include "diceparser/directaccessdatastructure.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

DiceParserController::DiceParserController(QObject* parent)
    : QObject{parent}, m_diceParser{new DiceParser}, m_model{new ResultModel}
{
    QFile file("/home/renaud/applications/mine/rolisteam/rolisteam_qml/src/libraries/diceparser/resources/card.json");

    if(file.open(QIODevice::ReadOnly))
    {
        QJsonDocument doc= QJsonDocument::fromJson(file.readAll());
        auto cardJsonData= doc.object();

        OrderedKeyValue<QString, QStringList> deckData;
        for(auto it= cardJsonData.begin(); it != cardJsonData.end(); ++it)
        {
            auto key= it.key();

            auto array= cardJsonData[key].toArray();
            QStringList list;
            for(auto const& arrayVal : std::as_const(array))
            {
                list.append(arrayVal.toString());
            }

            deckData.append(key, list);
        }
        deckData.forEachOrdered([](const QString& key, const QStringList& value)
                                { qDebug() << "key:" << key << "value: " << value; });
        m_diceParser->setDeckDict(deckData);
    }
}

ResultModel* DiceParserController::resultModel() const
{
    return m_model.get();
}

QString DiceParserController::result() const
{
    return m_model->latestResult().json;
}

void DiceParserController::roll(const QString& cmd)
{
    if(!m_diceParser->parseLine(cmd))
        return;

    m_diceParser->start();
    auto result= m_diceParser->resultAsJSon([](const QString& result, const QString&, bool) { return result; });
    auto dot= m_diceParser->dumpObjectTree();

    m_model->addResult(result, dot);

    emit resultChanged();
}

QString DiceParserController::objectTree() const
{
    return m_model->latestResult().objectTree;
}

QByteArray DiceParserController::imageData() const
{
    return m_model->latestResult().imageData;
}
