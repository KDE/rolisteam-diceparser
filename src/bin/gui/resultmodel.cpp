// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "resultmodel.h"

#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <graphviz/cgraph.h>
#include <graphviz/gvc.h>

QByteArray dotToSvg(const QString& dotCode)
{
    GVC_t* gvc= gvContext();
    if(!gvc)
        return {};

    Agraph_t* graph= agmemread(dotCode.toUtf8().constData());
    if(!graph)
    {
        gvFreeContext(gvc);
        return {};
    }

    // Compute the graph layout.
    if(gvLayout(gvc, graph, "dot") != 0)
    {
        agclose(graph);
        gvFreeContext(gvc);
        return {};
    }

    char* svgData= nullptr;
    unsigned int svgLength= 0;

    // Render directly to an in-memory SVG buffer.
    if(gvRenderData(gvc, graph, "png", &svgData, &svgLength) != 0)
    {
        gvFreeLayout(gvc, graph);
        agclose(graph);
        gvFreeContext(gvc);
        return {};
    }

    QByteArray data(svgData, svgLength);

    // Graphviz allocated this buffer.
    gvFreeRenderData(svgData);

    gvFreeLayout(gvc, graph);
    agclose(graph);
    gvFreeContext(gvc);

    return data;
}

QString displayCommandResult(QString json)
{
    QString res;
    using namespace Qt::Literals::StringLiterals;
    QJsonDocument doc= QJsonDocument::fromJson(json.toUtf8());
    auto obj= doc.object();
    auto error= obj["error"].toString();
    auto warning= obj["warning"].toString();
    auto comment= obj["comment"].toString();
    auto arrayInst= obj["instructions"].toArray();
    QStringList diceResults;
    for(const auto& inst : std::as_const(arrayInst))
    {
        auto obj= inst.toObject();
        auto diceVals= obj["diceval"].toArray();
        for(const auto& diceval : std::as_const(diceVals))
        {
            auto objval= diceval.toObject();
            auto resultStr= objval["string"].toString();
            diceResults << resultStr;
        }
    }
    auto diceList= diceResults.join(",");
    auto scalarText= obj["scalar"].toString();
    auto cmd= obj["command"].toString();
    auto resultStr= obj["string"].toString();

    if(!error.isEmpty())
    {
        qDebug() << "Error" << error << "\n";
        return error;
    }

    if(!warning.isEmpty())
        qDebug() << "Warning: " << warning << "\n";

    QString str= QObject::tr("Result: <strong>%1</strong> - details:[%3 (%2)]").arg(scalarText, diceList, cmd);

    if(!resultStr.isEmpty() && resultStr != scalarText)
    {
        resultStr.replace("%2", diceList.trimmed());
        str= resultStr;
    }

    if(!comment.isEmpty())
    {
        res.append(comment);
        res.append(" ");
    }
    res.append(str);
    res.append("\n");

    return res;
}

ResultModel::ResultModel(QObject* parent) : QAbstractListModel(parent) {}

int ResultModel::rowCount(const QModelIndex& parent) const
{
    if(parent.isValid())
        return 0;

    return m_data.size();
}

QVariant ResultModel::data(const QModelIndex& index, int role) const
{
    static QSet<int> a{JSonDataRole, ObjectTreeRole, ResultRole, ImageRole};
    if(!index.isValid() || !a.contains(role))
        return QVariant();

    auto data= m_data.at(index.row());
    qDebug() << "result:" << data.result;

    switch(role)
    {
    case JSonDataRole:
        return data.json;
    case ResultRole:
        return data.result;
    case ObjectTreeRole:
        return data.objectTree;
    case ImageRole:
        return data.imageData;
    }

    return {};
}

void ResultModel::addResult(const QString& rawResult, const QString& tree)
{
    beginInsertRows(QModelIndex(), 0, 0);
    m_data.prepend({displayCommandResult(rawResult), rawResult, tree, dotToSvg(tree)});
    endInsertRows();
}

QHash<int, QByteArray> ResultModel::roleNames() const
{
    return {{JSonDataRole, "json"}, {ResultRole, "result"}, {ObjectTreeRole, "objecttree"}, {ImageRole, "imageData"}};
}

const ResultInfo ResultModel::latestResult() const
{
    if(m_data.isEmpty())
        return {};
    return m_data.first();
}
