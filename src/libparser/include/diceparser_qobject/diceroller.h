// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEROLLER_H
#define DICEROLLER_H

#include <QObject>
#include <diceparser/diceparser.h>

#include <diceparser_qobject/diceparser_qobject_global.h>

class DICEPARSER_QOBJECT_EXPORT DiceRoller : public QObject
{
    Q_OBJECT
    Q_PROPERTY(qreal result READ result NOTIFY resultChanged)
    Q_PROPERTY(QString dicelist READ diceList NOTIFY diceListChanged)
    Q_PROPERTY(QString resultStr READ resultStr NOTIFY resultStrChanged)
    Q_PROPERTY(QString command READ command WRITE setCommand NOTIFY commandChanged)
    Q_PROPERTY(QString error READ error WRITE setError NOTIFY errorOccurs)

public:
    DiceRoller(QObject* parent= nullptr);
    virtual ~DiceRoller();

    QString diceList() const;
    QString resultStr() const;
    QString command() const;
    qreal result() const;
    QString error() const;
    QList<DiceAlias*>* aliases() const;

    DiceParser* parser();

signals:
    void resultChanged();
    void diceListChanged();
    void resultStrChanged();
    void commandChanged();
    void errorOccurs();

public slots:
    void start();
    void readErrorAndWarning();
    void setCommand(const QString& cmd);
    void setError(const QString& error);

    /*protected:
        QString diceToText(QList<ExportedDiceResult>& diceList);*/

private:
    DiceParser m_diceparser;
    qreal m_result;
    QString m_diceList;
    QString m_resultStr;
    QString m_command;
    QString m_error;
};

#endif // DICEROLLER_H
