// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef OPERATIONCONDITION_H
#define OPERATIONCONDITION_H

#include "booleancondition.h"
#include "node/executionnode.h"
#include "validator.h"
#include <Qt>

class OperationCondition : public Validator
{
public:
    OperationCondition();
    virtual ~OperationCondition() override;

    virtual qint64 hasValid(Die* b, bool recursive, bool unhighlight= false) const override;
    //ValidatorResult hasValidResult(Result *r, bool recursive, bool unhighlight) const override;

    void setOperator(Dice::ConditionOperator m);
    void setValueNode(ExecutionNode* node);
    QString toString() override;

    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const override;

    BooleanCondition* getBoolean() const;
    void setBoolean(BooleanCondition* boolean);

    virtual Validator* getCopy() const override;

    const std::set<qint64>& getPossibleValues(const std::pair<qint64, qint64>& range) override;

private:
    qint64 valueToScalar() const;

private:
    Dice::ConditionOperator m_operator{Dice::ConditionOperator::Modulo};
    BooleanCondition* m_boolean= nullptr;
    // qint64 m_value;
    ExecutionNode* m_value= nullptr;

    // Validator interface
};

#endif // OPERATIONCONDITION_H
