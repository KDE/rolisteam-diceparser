// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Renaud Guezennec
// SPDX - License - Identifier : GPL-3.0-or-later

#ifndef DECKSELECTOR_H
#define DECKSELECTOR_H

#include "diceparser/diceparserhelper.h"
#include "diceparser/directaccessdatastructure.h"
#include "node/executionnode.h"
#include "result/cardresult.h"

class DeckSelector : public ExecutionNode
{
public:
    DeckSelector();

    void run(ExecutionNode* previous) override;
    virtual qint64 getPriority() const override;
    virtual ExecutionNode* getCopy() const override;

    void setDictDeck(const OrderedKeyValue<QString, QStringList>& deck);
    void setDeckName(const QString& name);

public:
    OrderedKeyValue<QString, QStringList> m_dictDeck;
    CardResult* m_cardResult;
    QString m_deckName;
};

#endif // DECKSELECTOR_H