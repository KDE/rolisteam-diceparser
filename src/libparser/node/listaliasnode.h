// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef LISTALIASNODE_H
#define LISTALIASNODE_H

#include <diceparser/dicealias.h>

#include "executionnode.h"
#include "result/stringresult.h"

/**
 * @brief The ListAliasNode class is dedicated to display the list of the current aliases.
 */
class ListAliasNode : public ExecutionNode
{
public:
    ListAliasNode(const QList<DiceAlias*>& mapAlias);
    /**
     * @brief run
     * @param previous
     */
    virtual void run(ExecutionNode* previous= nullptr);

    /**
     * @brief toString
     * @return
     */
    virtual QString toString(bool) const;
    /**
     * @brief buildList
     * @return
     */
    virtual QString buildList() const;
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const;

    virtual ExecutionNode* getCopy() const;

private:
    const QList<DiceAlias*>& m_aliasList;
};

#endif // LISTALIASNODE_H
