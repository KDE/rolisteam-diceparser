// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef PAINTERNODE_H
#define PAINTERNODE_H

#include "executionnode.h"
#include "result/diceresult.h"
#include <QString>

class ColorItem
{
public:
    ColorItem(QString str, int val);
    int colorNumber() const;
    void setColorNumber(int colorNumber);

    QString color() const;
    void setColor(const QString& color);

private:
    int m_colorNumber;
    QString m_color;
};
/**
 * @brief The PainterNode class means to manage color attribute of dice.
 */
class PainterNode : public ExecutionNode
{
public:
    PainterNode();
    virtual ~PainterNode();
    virtual void run(ExecutionNode* previous= nullptr) override;
    virtual qint64 getPriority() const override;
    void insertColorItem(QString color, int value);
    virtual ExecutionNode* getCopy() const override;

protected:
    QList<ColorItem> m_colors;
    DiceResult* m_diceResult= nullptr;
};

#endif
