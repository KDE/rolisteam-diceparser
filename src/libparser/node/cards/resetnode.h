// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RESETDECKNODE_H
#define RESETDECKNODE_H

#include "abstractcardnode.h"
#include "diceparser/diceparserhelper.h"

class ResetDeck : public AbstractCardNode
{
public:
    ResetDeck();

    virtual void run(ExecutionNode* previous);

    virtual qint64 getPriority() const;

    virtual ExecutionNode* getCopy() const;
};

#endif // RESETDECKNODE_H