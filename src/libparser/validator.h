// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <diceparser/diceparserhelper.h>

#include "die.h"
#include "validatorlist.h"

#include <QString>
#include <Qt>
#include <set>
class Result;
/**
 * @brief The Validator class is an abstract class for checking the validity of dice for some
 * operator.
 */
// template <Dice::ConditionType C>
class Validator
{
public:
    /**
     * @brief Validator
     */
    Validator();
    /**
     * @brief ~Validator
     */
    virtual ~Validator();
    /**
     * @brief hasValid
     * @param b
     * @param recursive
     * @param unlight
     * @return
     */
    virtual qint64 hasValid(Die* b, bool recursive, bool unlight= false) const= 0;
    virtual ValidatorResult hasValidResult(Result* r, bool recursive, bool unhighlight) const;
    /**
     * @brief toString
     * @return
     */
    virtual QString toString()= 0;
    /**
     * @brief getValidRangeSize
     * @param faces
     * @return
     */
    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const= 0;
    /**
     * @brief getCopy
     * @return return  a copy of this validator
     */
    virtual Validator* getCopy() const= 0;
    /**
     * @brief getPossibleValues
     * @param range
     * @return
     */
    virtual const std::set<qint64>& getPossibleValues(const std::pair<qint64, qint64>& range);
    /**
     * @brief validResult
     * @param b
     * @param recursive
     * @param unlight
     * @return
     */
    template <typename Functor>
    qint64 validResult(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;

    Dice::ConditionType getConditionType() const;
    void setConditionType(const Dice::ConditionType& conditionType);

protected:
    template <typename Functor>
    qint64 onEach(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;
    template <typename Functor>
    qint64 onEachValue(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;
    template <typename Functor>
    qint64 oneOfThem(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;
    template <typename Functor>
    qint64 allOfThem(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;
    template <typename Functor>
    qint64 onScalar(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const;

protected:
    std::set<qint64> m_values;
    Dice::ConditionType m_conditionType= Dice::OnEach;
};

#endif // VALIDATOR_H
