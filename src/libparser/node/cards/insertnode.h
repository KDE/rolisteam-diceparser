// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef INSERTDECKNODE_H
#define INSERTDECKNODE_H

#include "diceparser/diceparserhelper.h"
#include "executionnode.h"

#include "abstractcardnode.h"
#include "result/cardresult.h"

class InsertNode : public AbstractCardNode
{
public:
    InsertNode();

    virtual void run(ExecutionNode* previous);
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;
    void setParameters(Dice::DeckPosition pos, const QStringList& card, int index= -1);

private:
    Dice::DeckPosition m_position{Dice::DeckPosition::TopDeck};
    int m_index{-1};
    QStringList m_cards;
};

#endif // INSERTDECKNODE_H