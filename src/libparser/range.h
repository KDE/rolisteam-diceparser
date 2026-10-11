// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef RANGE_H
#define RANGE_H

#include "validator.h"
#include <Qt>

/**
 * @brief The Range class is validator class to check validity between two values.
 */
class Range : public Validator
{
public:
    Range();
    void setValue(qint64, qint64);
    void setStart(qint64);
    void setEnd(qint64);
    virtual qint64 hasValid(Die* b, bool recursive, bool unlight= false) const override;

    virtual QString toString() override;
    virtual Dice::CONDITION_STATE isValidRangeSize(const std::pair<qint64, qint64>& range) const override;

    bool isFullyDefined() const;
    qint64 getStart() const;
    qint64 getEnd() const;

    void setEmptyRange(bool);
    bool isEmptyRange();

    virtual Validator* getCopy() const override;

private:
    qint64 m_start= 0;
    qint64 m_end= 0;
    bool m_hasEnd;
    bool m_hasStart;
    bool m_emptyRange;

};

#endif // RANGE_H
