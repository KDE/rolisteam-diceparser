// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DECKS_H
#define DECKS_H

#include "result/cardresult.h"

namespace decks
{
bool insert(int index, const QStringList& card, CardResult& result);
void shuffle(CardResult& result);
void reset(CardResult& result);
void clear(CardResult& result, bool full = false);
void cut(int index, CardResult& result);
bool draw(int count, CardResult& result, int remplacementIndex = -1, int from = 0 );
}



#endif