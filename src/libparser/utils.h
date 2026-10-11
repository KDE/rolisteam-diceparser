// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEUTILS_H
#define DICEUTILS_H

#include "diceresult.h"
#include "validatorlist.h"

namespace Dice::Utils
{

DiceResult* getDiceResult(Result* result);
void validDiceList(QList<Die*> list, ValidatorResult& res);

}; // namespace Dice::Utils

#endif // DICEUTILS_H
