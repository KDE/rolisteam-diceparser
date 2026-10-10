// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SCALARRESULT_H
#define SCALARRESULT_H

#include "result.h"
#include <Qt>

/**
 * @brief The ScalarResult class is used to store scalar result by many ExecutionNode.
 */
class ScalarResult : public Result
{
public:
    /**
     * @brief ScalarResult
     */
    ScalarResult();
    /**
     * @brief getResult
     * @return
     */
    virtual QVariant getResult(Dice::RESULT_TYPE);
    /**
     * @brief setValue
     * @param i
     */
    void setValue(qreal i);
    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool);
    virtual Result* getCopy() const;

private:
    qreal m_value= 0;
};

#endif // SCALARRESULT_H
