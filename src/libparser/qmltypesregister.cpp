// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include <diceparser_qobject/qmltypesregister.h>

#include <QQmlEngine>

#include <diceparser_qobject/diceroller.h>
#if !defined(UNIT_TEST) && defined(RCSE)
#include "field.h"
#endif

void registerQmlTypes()
{
    auto p= new DiceRoller;
    // Q_UNUSED(p)
    qmlRegisterType<DiceRoller>("Rolisteam", 1, 0, "DiceRoller");
#if !defined(UNIT_TEST) && defined(RCSE)
    qmlRegisterType<FieldController>("Rolisteam", 1, 0, "Field");
#endif
    delete p;
}
