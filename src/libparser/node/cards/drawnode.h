// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DRAWCARDNODE_H
#define DRAWCARDNODE_H

#include "diceparser/diceparserhelper.h"
#include "executionnode.h"
#include "result/cardresult.h"

#include "abstractcardnode.h"

class DrawCardNode : public AbstractCardNode
{
public:
    DrawCardNode();

    virtual void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;
    void setParameters(Dice::DeckPosition pos, Dice::DeckReplacement replacement= Dice::DeckReplacement::None,
                       int index= -1);

private:
    Dice::DeckPosition m_position{Dice::DeckPosition::TopDeck};
    Dice::DeckReplacement m_replacement{Dice::DeckReplacement::None};
    int m_index{-1};
};

#endif // DRAWCARDNODE_H