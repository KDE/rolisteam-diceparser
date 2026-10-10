// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DIE_H
#define DIE_H

#include <QList>
#include <QString>
#include <random>

#include "diceparser/diceparserhelper.h"
/**
 * @brief The Die class implements all methods required from a die. You must set the Faces first, then you can roll it
 * and roll it again, to add or replace the previous result.
 */
class Die
{
public:
    /**
     * @brief Die
     */
    Die();
    /**
     * @brief Die
     */
    Die(const Die&);
    ~Die();
    /**
     * @brief setValue
     * @param r
     */
    void setValue(qint64 r);
    /**
     * @brief insertRollValue
     * @param r
     */
    void insertRollValue(qint64 r);
    /**
     * @brief setSelected
     * @param b
     */
    void setSelected(bool b);
    /**
     * @brief isSelected
     * @return
     */
    bool isSelected() const;
    /**
     * @brief getValue
     * @return
     */
    qint64 getValue() const;
    /**
     * @brief getListValue
     * @return
     */
    QList<qint64> getListValue() const;
    /**
     * @brief hasChildrenValue
     * @return
     */
    bool hasChildrenValue();

    /**
     * @brief roll
     * @param adding
     */
    void roll(bool adding= false);
    /**
     * @brief replaceLastValue
     * @param value
     */
    void replaceLastValue(qint64 value);

    /**
     * @brief getLastRolledValue
     * @return
     */
    qint64 getLastRolledValue();
    /**
     * @brief getFaces
     * @return
     */
    quint64 getFaces() const;
    /**
     * @brief hasBeenDisplayed
     * @return
     */
    bool hasBeenDisplayed() const;
    /**
     * @brief displayed
     */
    void displayed();
    /**
     * @brief setHighlighted
     */
    void setHighlighted(bool);
    /**
     * @brief isHighlighted
     * @return
     */
    bool isHighlighted() const;

    /**
     * @brief setBase
     */
    void setBase(qint64);
    qint64 getBase() const;

    QString getColor() const;
    void setColor(const QString& color);

    qint64 getMaxValue() const;
    void setMaxValue(const qint64& maxValue);

    Dice::ArithmeticOperator getOp() const;
    void setOp(const Dice::ArithmeticOperator& op);
    void setDisplayed(bool b);

    QString getUuid() const;
    void setUuid(const QString& uuid);

    //static void buildSeed();

private:
    QString m_uuid;
    qint64 m_value{0};
    QList<qint64> m_rollResult;
    bool m_selected{false};
    bool m_hasValue{false};
    bool m_displayStatus{false};
    bool m_highlighted{true};
    qint64 m_maxValue{0};
    qint64 m_base{0};
    QString m_color;

    Dice::ArithmeticOperator m_op;

    static std::mt19937_64 s_rng;
};

#endif // DIE_H
