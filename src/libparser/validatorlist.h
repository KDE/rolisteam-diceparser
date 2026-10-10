// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef VALIDATORLIST_H
#define VALIDATORLIST_H

#include <QList>
#include <QString>
#include <QList>
#include <Qt>

#include <diceparser/diceparserhelper.h>
#include <functional>

class Validator;
class Die;
class Result;

class ValidatorResult
{

public:
    ValidatorResult();

    const std::vector<std::pair<Die*, qint64>>& validDice() const;
    std::vector<std::pair<Die*, qint64>>& validDiceRef();
    void setValidDice(const std::vector<std::pair<Die*, qint64>>& pairs);
    void appendValidDice(Die* die, qint64 sum);

    void setAllTrue(bool allTrue);
    bool allTrue() const;

    bool contains(Die* die);

private:
    std::vector<std::pair<Die*, qint64>> m_validDice;
    bool m_allTrue= false;

    /*friend bool operator>(const ValidatorResult& a, const ValidatorResult& b)
    {
        if(a.m_validDice.size() > b.m_validDice.size())
            return true;
        if(a.m_validDice.size() == b.m_validDice.size())
        {
            if(!a.m_allTrue && b.m_allTrue)
                return true;
            else
                return false;
        }
        return false;
    }*/
};
/**
 * @brief The BooleanCondition class is a Validator class checking validity from logic expression.
 * It manages many operators (see : @ref LogicOperator).
 */
class ValidatorList
{
public:
    ValidatorList();
    virtual ~ValidatorList();

    virtual qint64 hasValid(Die* b, bool recursive, bool unhighlight= false) const;

    void setOperationList(const QList<Dice::LogicOperation>& m);
    void setValidators(const QList<Validator*>& valids);

    QString toString();

    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const;

    virtual ValidatorList* getCopy() const;

    void validResult(Result* result, bool recursive, bool unlight, std::function<void(Die*, qint64)> functor) const;

    const QList<Validator*>& validators() const;

private:
    QList<Dice::LogicOperation> m_operators;
    QList<Validator*> m_validatorList;
};

#endif // VALIDATORLIST_H
