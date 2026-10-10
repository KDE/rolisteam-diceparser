// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICERESULT_H
#define DICERESULT_H
#include <QList>
#include <functional>

#include "diceparser/diceparserhelper.h"
#include "die.h"
#include "result.h"
/**
 * @brief The DiceResult class
 */
class DiceResult : public Result
{
public:
    /**
     * @brief DiceResult
     */
    DiceResult();
    /**
     * @brief ~DiceResult
     */
    virtual ~DiceResult() override;

    /**
     * @brief getResultList
     * @return
     */
    virtual QList<Die*>& getResultList();
    /**
     * @brief insertResult
     */
    virtual void insertResult(Die*);

    /**
     * @brief setResultList
     * @param list
     */
    virtual void setResultList(QList<Die*> list);

    /**
     * @brief getScalar
     * @return
     */
    virtual QVariant getResult(Dice::RESULT_TYPE) override;
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool wl) override;
    /**
     * @brief isHomogeneous
     */
    virtual bool isHomogeneous() const;
    /**
     * @brief setHomogeneous
     */
    virtual void setHomogeneous(bool);

    Dice::ArithmeticOperator getOperator() const;
    void setOperator(const Dice::ArithmeticOperator& dieOperator);
    bool contains(Die* die, const std::function<bool(const Die*, const Die*)> equal);

    void clear() override;

    virtual Result* getCopy() const override;

protected:
    qreal getScalarResult();

protected:
    QList<Die*> m_diceValues;
    bool m_homogeneous;
    Dice::ArithmeticOperator m_operator{Dice::ArithmeticOperator::PLUS};
};
Q_DECLARE_METATYPE(QList<Die*>)
#endif // DICERESULT_H
