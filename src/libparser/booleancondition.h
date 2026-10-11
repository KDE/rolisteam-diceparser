// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef BOOLEANCONDITION_H
#define BOOLEANCONDITION_H

#include "diceparser/diceparserhelper.h"
#include "node/executionnode.h"
#include "validator.h"
#include <Qt>
/**
 * @brief The BooleanCondition class is a Validator class checking validity from logic expression.
 * It manages many operators (see : @ref LogicOperator).
 */
class BooleanCondition : public Validator
{
public:
    BooleanCondition();
    virtual ~BooleanCondition() override;

    virtual qint64 hasValid(Die* b, bool recursive, bool unhighlight= false) const override;
    virtual ValidatorResult hasValidResult(Result* r, bool recursive, bool unhighlight) const override;

    void setOperator(Dice::CompareOperator m);
    void setValueNode(ExecutionNode*);
    QString toString() override;

    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const override;
    /**
     * @brief getCopy
     * @return
     */
    virtual Validator* getCopy() const override;

    qint64 valueToScalar() const;
    QVariant getValueResult(Dice::RESULT_TYPE& type) const;

private:
    Dice::CompareOperator m_operator;
    ExecutionNode* m_value= nullptr;
};

// Q_DECLARE_METATYPE(BooleanCondition::LogicOperator)
#endif // BOOLEANCONDITION_H
