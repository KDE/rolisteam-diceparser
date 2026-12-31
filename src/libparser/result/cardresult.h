// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef CARDRESULT_H
#define CARDRESULT_H

#include "result.h"
#include <diceparser/diceparserhelper.h>

class CardResult : public Result
{
public:
    CardResult();

    void setDeck(const QStringList& list);
    QStringList deck() const;
    qint64 deckCount() const;

    void setCards(const QStringList& list);
    QStringList cards() const;

    // Result interface
    QVariant getResult(Dice::RESULT_TYPE) override;
    QString toString(bool wl) override;
    Result* getCopy() const override;
    void clear() override;

    QStringList originDeck() const;
    void setOriginDeck(const QStringList& cards);

private:
    QStringList m_deck;       // state of the deck
    QStringList m_cards;      // pickup (drawn cards)
    QStringList m_originCards; // initial state of the deck, used by reset/insert checks
};

#endif // CARDRESULT_H
