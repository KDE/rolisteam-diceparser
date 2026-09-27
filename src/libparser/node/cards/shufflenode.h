// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef SHUFFLENODE_H
#define SHUFFLENODE_H

#include "abstractcardnode.h"
#include "diceparser/diceparserhelper.h"

#include "result/cardresult.h"

class ShuffleNode : public AbstractCardNode
{
public:
    ShuffleNode();

    virtual void run(ExecutionNode* previous);

    virtual qint64 getPriority() const;

    virtual ExecutionNode* getCopy() const;
};

#endif // SHUFFLENODE_H