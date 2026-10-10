// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DECKMANAGER_H
#define DECKMANAGER_H

#include <QList>
#include <QRandomGenerator>

class DeckManager
{
public:
    DeckManager();
    explicit DeckManager(const QList<QString>& cards);

    int size() const;
    bool isEmpty() const;
    void clear();

    const QList<QString>& cards() const;

    // Draw the card from the top of the deck.
    QString drawTop();
    QString drawRandom();

    // Shuffle the deck in-place.
    void shuffle();

    // Insert a card on top.
    void insertOnTop(const QString& card);
    void insertAtBottom(const QString& card);
    void insertRandom(const QString& card);

    void insert(int index, const QString& card);

    // show card
    QString top() const;
    QString peekRandom() const;

private:
    int randomIndex() const { return QRandomGenerator::global()->bounded(m_cards.size()); }

    QStringList m_cards;
};
#endif // DECKMANAGER_H
