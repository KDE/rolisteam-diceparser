// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "scalarresult.h"

ScalarResult::ScalarResult()
{
    m_resultTypes= static_cast<int>(Dice::RESULT_TYPE::SCALAR);
}

void ScalarResult::setValue(qreal i)
{
    m_value= i;
}
QVariant ScalarResult::getResult(Dice::RESULT_TYPE type)
{
    if(Dice::RESULT_TYPE::SCALAR == type)
    {
        return m_value;
    }
    else
        return {};
}
Result* ScalarResult::getCopy() const
{
    auto copy= new ScalarResult();
    copy->setValue(m_value);
    return copy;
}
QString ScalarResult::toString(bool wl)
{
    if(wl)
    {
        return QString("%2 [label=\"ScalarResult %1\",shape=\"box\"]").arg(m_value).arg(m_id);
    }
    else
    {
        return m_id;
    }
}
