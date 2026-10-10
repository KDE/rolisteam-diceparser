// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef COMPOSITEVALIDATOR_H
#define COMPOSITEVALIDATOR_H

#include <QList>
#include <QString>
#include <QList>
#include <Qt>

#include "validator.h"
/**
 * @brief The BooleanCondition class is a Validator class checking validity from logic expression.
 * It manages many operators (see : @ref LogicOperator).
 */
class CompositeValidator : public Validator
{
public:
    enum LogicOperation
    {
        OR,
        EXCLUSIVE_OR,
        AND,
        NONE
    };
    CompositeValidator();
    virtual ~CompositeValidator() override;

    virtual qint64 hasValid(Die* b, bool recursive, bool unhighlight= false) const override;

    void setOperationList(const QList<LogicOperation>& m);
    void setValidatorList(const QList<Validator*>& valids);

    QString toString() override;

    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const override;

    virtual Validator* getCopy() const override;

private:
    QList<LogicOperation> m_operators;
    QList<Validator*> m_validatorList;
};

#endif // BOOLEANCONDITION_H
