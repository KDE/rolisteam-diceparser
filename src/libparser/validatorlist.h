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

// TODO use template
class ValidatorResult
{

public:
    ValidatorResult();

    const std::vector<std::pair<Die*, qint64>>& validDice() const;
    std::vector<std::pair<Die*, qint64>>& validDiceRef();
    const std::vector<std::pair<QString, qint64>>& validString() const;
    std::vector<std::pair<QString, qint64>>& validStringRef();


    void setValidDice(const std::vector<std::pair<Die*, qint64>>& pairs);
    void appendValidDice(Die* die, qint64 sum);
    void appendValidString(const QString& text, qint64 sum);

    void setAllTrue(bool allTrue);
    bool allTrue() const;

    Dice::ConditionType conditionType(){return m_conditionType;};
    void setConditionType(Dice::ConditionType type){m_conditionType = type;};

    bool contains(Die* die);
    bool contains(const QString& text);

private:
    std::vector<std::pair<Die*, qint64>> m_validDice;
    std::vector<std::pair<QString, qint64>> m_validString;
    Dice::ConditionType m_conditionType= Dice::OnEach;
    bool m_allTrue= false;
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

    [[deprecated]]
    virtual qint64 hasValid(Die* b, bool recursive, bool unhighlight= false) const;

    void setOperationList(const QList<Dice::LogicOperation>& m);
    void setValidators(const QList<Validator*>& valids);

    QString toString();

    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const;

    virtual ValidatorList* getCopy() const;

    void validResult(Result* result, bool recursive, bool unlight, std::function<void (const ValidatorResult, Result *)> functor) const;

    const QList<Validator*>& validators() const;

private:
    QList<Dice::LogicOperation> m_operators;
    QList<Validator*> m_validatorList;
};

#endif // VALIDATORLIST_H
