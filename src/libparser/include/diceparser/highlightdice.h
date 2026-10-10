// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef HighLightDice_H
#define HighLightDice_H

#include <QList>
#include <QMap>
#include <QString>

#include <diceparser/diceparser_global.h>

class DICEPARSER_EXPORT HighLightDice
{
public:
    HighLightDice(QList<qint64> result, bool isHighlighted, QString color, bool displayed, quint64 faces,
                  const QString& uuid);
    virtual ~HighLightDice();

    QList<qint64> result() const;
    void setResult(const QList<qint64>& result);

    bool isHighlighted() const;
    void setHighlight(bool hasHighlight);

    QString color() const;
    void setColor(const QString& color);

    bool displayed() const;
    void setDisplayed(bool displayed);

    quint64 faces() const;
    void setFaces(const quint64& faces);

    QString getResultString() const;

    QString uuid() const;
    void setUuid(const QString& uuid);

private:
    QList<qint64> m_result;
    bool m_hasHighlight= true;
    QString m_color;
    bool m_displayed= false;
    quint64 m_faces;
    QString m_uuid;
};

typedef QList<HighLightDice> ListDiceResult;
typedef QMap<quint64, QList<ListDiceResult>> ExportedDiceResult;

#endif // HighLightDice_H
