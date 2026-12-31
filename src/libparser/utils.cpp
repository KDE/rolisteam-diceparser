// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "utils.h"
#include <QLoggingCategory>

namespace Dice::Utils
{
Q_LOGGING_CATEGORY(DiceCat, "DiceParser")
DiceResult* getDiceResult(Result* result)
{
    if(!result)
        return nullptr;

    auto dice= dynamic_cast<DiceResult*>(result);
    if(nullptr == dice)
    {
        auto value= result->getResult(Dice::RESULT_TYPE::SCALAR).toInt();
        dice= new DiceResult();
        auto die= new Die();
        die->setValue(value);
        die->insertRollValue(value); // validators read getLastRolledValue()/getListValue()
        dice->insertResult(die);
        qCWarning(DiceCat) << "Error, no dice result";
    }
    return dice;
}

void validDiceList(QList<Die*> list, ValidatorResult& res)
{
    for(auto die : std::as_const(list))
    {
        res.appendValidDice(die, die->getValue());
    }
}

} // namespace Dice::Utils