// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEPARSERCONTROLLER_H
#define DICEPARSERCONTROLLER_H

#include <QObject>
#include <QQmlEngine>
#include <memory>

#include "diceparser/diceparser.h"
#include "resultmodel.h"

class DiceParserController : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(ResultModel* resultModel READ resultModel CONSTANT)
    Q_PROPERTY(QString result READ result NOTIFY resultChanged FINAL)
    Q_PROPERTY(QString objectTree READ objectTree NOTIFY resultChanged FINAL)
    Q_PROPERTY(QByteArray imageData READ imageData NOTIFY resultChanged FINAL)
public:
    explicit DiceParserController(QObject* parent= nullptr);

    ResultModel* resultModel() const;

    QString result() const;
    QString objectTree() const;
    QByteArray imageData() const;

public slots:
    void roll(const QString& cmd);

signals:
    void resultChanged();

private:
    std::unique_ptr<DiceParser> m_diceParser;
    std::unique_ptr<ResultModel> m_model;
    QString m_objectTree;
};

#endif // DICEPARSERCONTROLLER_H
