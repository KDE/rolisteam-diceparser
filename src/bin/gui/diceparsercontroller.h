// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEPARSERCONTROLLER_H
#define DICEPARSERCONTROLLER_H

#include <QObject>
#include <QQmlEngine>
#include <memory>

#include "aliasmodel.h"
#include "diceparser/diceparser.h"
#include "resultmodel.h"

class DiceParserController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(ResultModel* resultModel READ resultModel CONSTANT)
    Q_PROPERTY(DiceAliasModel* aliases READ aliases CONSTANT)
    Q_PROPERTY(QString result READ result NOTIFY resultChanged FINAL)
    Q_PROPERTY(QString objectTree READ objectTree NOTIFY resultChanged FINAL)
    Q_PROPERTY(QByteArray imageData READ imageData NOTIFY resultChanged FINAL)
    Q_PROPERTY(QString deckData READ deckData WRITE setDeckData NOTIFY deckDataChanged FINAL)
public:
    explicit DiceParserController(QObject* parent= nullptr);

    ResultModel* resultModel() const;
    DiceAliasModel* aliases() const;

    QString result() const;
    QString objectTree() const;
    QByteArray imageData() const;

    QString deckData() const;
    void setDeckData(const QString& newDeckData);

public slots:
    void roll(const QString& cmd);

signals:
    void resultChanged();

    void deckDataChanged();

private:
    std::unique_ptr<DiceParser> m_diceParser;
    std::unique_ptr<ResultModel> m_model;
    std::unique_ptr<DiceAliasModel> m_aliases;

    QString m_objectTree;
    QString m_deckData;
};

#endif // DICEPARSERCONTROLLER_H
