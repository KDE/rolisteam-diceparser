// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef CUTDECKNODE_H
#define CUTDECKNODE_H

#include "diceparser/diceparserhelper.h"
#include "executionnode.h"

#include "abstractcardnode.h"

#include "result/cardresult.h"

class CutNode : public AbstractCardNode
{
public:
    CutNode();

    virtual void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;
    void setPosition(Dice::DeckPosition pos, qint64 index);

private:
    Dice::DeckPosition m_position{Dice::DeckPosition::MiddleDeck};
    qint64 m_index{-1};
};

#endif // CUTDECKNODE_H