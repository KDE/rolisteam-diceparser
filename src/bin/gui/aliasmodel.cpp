// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "aliasmodel.h"

#include <QColor>
#include <QJsonArray>
#include <QJsonObject>
#include <QObject>
#include <QSettings>

#include "diceparser/dicealias.h"

bool operator==(const DiceAlias& a, const DiceAlias& b)
{
    return a.pattern() == b.pattern() && a.command() == b.command() && a.isReplace() == b.isReplace()
           && a.comment() == b.comment();
}

DiceAliasModel::DiceAliasModel(QObject* parent) : QAbstractListModel(parent)
{
    m_header << tr("Pattern") << tr("Value") << tr("Regular Expression") << tr("Disable") << tr("Comments");

    connect(this, &QAbstractListModel::modelReset, this, &DiceAliasModel::writeSettings);
    connect(this, &DiceAliasModel::aliasRemoved, this, &DiceAliasModel::writeSettings);
    connect(this, &DiceAliasModel::aliasMoved, this, &DiceAliasModel::writeSettings);
    connect(this, &DiceAliasModel::aliasChanged, this, &DiceAliasModel::writeSettings);
    connect(this, &DiceAliasModel::aliasAdded, this, &DiceAliasModel::writeSettings);

    readSettings();
}

DiceAliasModel::~DiceAliasModel()
{
    /* if(m_diceAliasList!=nullptr)
     {
         qDeleteAll(*m_diceAliasList);
         delete m_diceAliasList;
         m_diceAliasList = nullptr;
     }*/
}

QVariant DiceAliasModel::data(const QModelIndex& index, int role) const
{

    if(!index.isValid())
        return {};

    auto const& diceAlias= m_diceAliasList.at(index.row());

    if(!diceAlias)
        return {};

    int realRole= role;
    if((Qt::DisplayRole == role) || (Qt::EditRole == role))
    {
        static std::array<COLUMN_TYPE, 5> p{PATTERN, COMMAND, METHOD, DISABLED, COMMENT};
        realRole= p[index.column()];
    }

    if(realRole > Qt::UserRole)
    {
        QVariant res;
        switch(realRole)
        {
        case PATTERN:
            res= diceAlias->pattern();
            break;
        case COMMAND:
            res= diceAlias->command();
            break;
        case METHOD:
            res= diceAlias->isReplace();
            break;
        case DISABLED:
            res= diceAlias->isDisable();
            break;
        case COMMENT:
            res= diceAlias->comment();
            break;
        }

        return res;
    }
    else if(Qt::BackgroundRole == role)
    {
        if(diceAlias->isDisable())
        {
            return QColor(Qt::red).lighter();
        }
    }
    else if(Qt::TextAlignmentRole == role)
    {
        if(index.column() == METHOD)
        {
            return Qt::AlignCenter;
        }
    }

    return QVariant();
}
int DiceAliasModel::rowCount(const QModelIndex& parent) const
{
    if(!parent.isValid())
        return static_cast<int>(m_diceAliasList.size());
    return 0;
}
int DiceAliasModel::columnCount(const QModelIndex&) const
{
    return m_header.size();
}
QVariant DiceAliasModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if(Qt::DisplayRole == role)
    {
        if(orientation == Qt::Horizontal)
        {
            return tr(m_header.at(section).toStdString().c_str());
        }
    }
    return QVariant();
}

/*void DiceAliasModel::setAliases(QList<DiceAlias*>* lst)
{
    m_diceAliasList= lst;
}
void DiceAliasModel::appendAlias()
{
    addAlias(new DiceAlias(tr("New Alias%1").arg(m_diceAliasList->size()), ""));
}*/

/*void DiceAliasModel::preferencesHasChanged(const QString& pref)
{
    if(pref == "isPlayer")
    {
        m_isGM=
    }
}*/

QString DiceAliasModel::convert(const QString& str)
{
    auto res= str;
    for(auto const& alias : m_diceAliasList)
    {
        alias->resolved(res);
    }
    return res;
}

QHash<int, QByteArray> DiceAliasModel::roleNames() const
{
    return {
        {PATTERN, "pattern"}, {COMMAND, "command"}, {METHOD, "method"}, {DISABLED, "disabled"}, {COMMENT, "comment"}};
}

void DiceAliasModel::appendAlias(QString pattern, QString command, QString comment, bool isReplace, bool isDisable)
{
    DiceAlias alias(pattern, command, comment, isReplace, isDisable);
    auto iter= std::find_if(std::begin(m_diceAliasList), std::end(m_diceAliasList),
                            [alias](const std::unique_ptr<DiceAlias>& pAlias) { return alias == *pAlias.get(); });

    if(iter != std::end(m_diceAliasList))
        return;
    beginInsertRows(QModelIndex(), m_diceAliasList.size(), m_diceAliasList.size());
    m_diceAliasList.push_back(std::make_unique<DiceAlias>(alias));
    endInsertRows();

    auto const& it= m_diceAliasList.end() - 1;
    emit aliasAdded((*it).get(), std::distance(m_diceAliasList.begin(), it));
}
Qt::ItemFlags DiceAliasModel::flags(const QModelIndex& index) const
{
    if(!index.isValid())
        return Qt::NoItemFlags;

    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable | Qt::ItemIsDragEnabled;
}
bool DiceAliasModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    qDebug() << "setData" << index << value << role;
    bool result= false;
    if(!index.isValid())
        return result;

    auto const& diceAlias= m_diceAliasList[index.row()];
    int realRole= role;
    if(role == Qt::EditRole)
    {
        realRole= PATTERN + index.column();
    }
    switch(realRole)
    {
    case PATTERN:
        diceAlias->setPattern(value.toString());
        result= true;
        break;
    case COMMAND:
        diceAlias->setCommand(value.toString());
        result= true;
        break;
    case METHOD:
        if(value.toBool())
        {
            diceAlias->setType(DiceAlias::REGEXP);
        }
        else
        {
            diceAlias->setType(DiceAlias::REPLACE);
        }
        result= true;
        break;
    case DISABLED:
        diceAlias->setDisable(value.toBool());
        result= true;
        break;
    case COMMENT:
        diceAlias->setComment(value.toString());
        result= true;
        break;
    }

    if(result)
    {
        emit dataChanged(index, index, QList<int>() << role);
        emit aliasChanged(diceAlias.get(), index.row());
    }

    return result;
}

const std::vector<std::unique_ptr<DiceAlias>>& DiceAliasModel::aliases() const
{
    return m_diceAliasList;
}

void DiceAliasModel::deleteAt(int index)
{
    if(index < 0 || static_cast<quint64>(index) >= m_diceAliasList.size())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    auto const& it= m_diceAliasList.begin() + index;
    m_diceAliasList.erase(it);
    endRemoveRows();

    emit aliasRemoved(index);
}

void DiceAliasModel::readSettings()
{
    QSettings settings("rolisteam", "diceUI");

    int count= settings.beginReadArray("DiceAliases");
    m_diceAliasList.clear();

    m_diceAliasList.reserve(count);

    for(int i= 0; i < count; ++i)
    {
        settings.setArrayIndex(i);

        QString pattern= settings.value("pattern").toString();
        QString command= settings.value("command").toString();
        QString comment= settings.value("comment").toString();
        bool isReplace= settings.value("isReplace", true).toBool();
        bool isDisable= settings.value("isDisable", false).toBool();

        // Utilisation du constructeur de DiceAlias
        appendAlias(pattern, command, comment, isReplace, isDisable);
    }
    settings.endArray();

    settings.endGroup();
}

void DiceAliasModel::writeSettings()
{
    QSettings settings("rolisteam", "diceUI");

    settings.beginWriteArray("DiceAliases", m_diceAliasList.size());
    for(int i= 0; i < m_diceAliasList.size(); ++i)
    {
        settings.setArrayIndex(i);
        const auto& alias= m_diceAliasList.at(i);

        settings.setValue("pattern", alias->pattern());
        settings.setValue("command", alias->command());
        settings.setValue("comment", alias->comment());
        settings.setValue("isReplace", alias->isReplace());
        settings.setValue("isDisable", alias->isDisable());
    }
    settings.endArray();
}

void DiceAliasModel::upAlias(int index)
{
    if(index < 0 || static_cast<quint64>(index) >= m_diceAliasList.size())
        return;

    if(beginMoveRows(QModelIndex(), index, index, QModelIndex(), index - 1))
    {
        std::iter_swap(m_diceAliasList.begin() + index, m_diceAliasList.begin() + index - 1);
        // m_diceAliasList->swapItemsAt(index.row(), index.row() - 1);
        endMoveRows();
        emit aliasMoved(index, index - 1);
    }
}

void DiceAliasModel::downAlias(int index)
{
    if(index < 0 || static_cast<quint64>(index) >= m_diceAliasList.size())
        return;

    if(beginMoveRows(QModelIndex(), index, index, QModelIndex(), index + 2))
    {
        std::iter_swap(m_diceAliasList.begin() + index, m_diceAliasList.begin() + index + 1);
        endMoveRows();
        emit aliasMoved(index, index + 1);
    }
}

void DiceAliasModel::topAlias(int index)
{
    if(index < 0 || static_cast<quint64>(index) >= m_diceAliasList.size())
        return;

    if(beginMoveRows(QModelIndex(), index, index, QModelIndex(), 0))
    {
        std::iter_swap(m_diceAliasList.begin(), m_diceAliasList.begin() + index);
        endMoveRows();
        emit aliasMoved(index, 0);
    }
}

void DiceAliasModel::bottomAlias(int index)
{
    if(index < 0 || static_cast<quint64>(index) >= m_diceAliasList.size())
        return;
    auto size= static_cast<int>(m_diceAliasList.size());
    if(index == size - 1)
        return;
    if(beginMoveRows(QModelIndex(), index, index, QModelIndex(), size))
    {
        std::iter_swap(m_diceAliasList.end() - 1, m_diceAliasList.begin() + index);
        endMoveRows();
        emit aliasMoved(index, size);
    }
}

/*void DiceAliasModel::setGM(bool b)
{
    m_isGM= b;
}*/

void DiceAliasModel::clear()
{
    beginResetModel();
    m_diceAliasList.clear();
    endResetModel();
}

/*void DiceAliasModel::load(const QJsonObject& obj)
{
    QJsonArray aliases= obj["aliases"].toArray();

    for(auto aliasRef : aliases)
    {
        auto alias= aliasRef.toObject();
        auto da= new DiceAlias(alias["command"].toString(), alias["value"].toString(), alias["replace"].toBool(),
                               alias["enable"].toBool());
        da->setComment(alias["comment"].toString());
        addAlias(da);
    }
}

void DiceAliasModel::save(QJsonObject& obj)
{
    QJsonArray dices;
    for(auto& dice : *m_diceAliasList)
    {
        QJsonObject diceObj;
        diceObj["command"]= dice->getCommand();
        diceObj["value"]= dice->getValue();
        diceObj["replace"]= dice->isReplace();
        diceObj["enable"]= dice->isEnable();
        diceObj["comment"]= dice->getComment();
        dices.append(diceObj);
    }
    obj["aliases"]= dices;
}
void DiceAliasModel::moveAlias(int from, int to)
{
    if(!m_isGM)
        return;

    NetworkMessageWriter msg(NetMsg::SharePreferencesCategory, NetMsg::moveDiceAlias);
    msg.int64(from);
    msg.int64(to);
    msg.sendToServer();
}*/
