// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef ABSTRACTCARDNODE_H
#define ABSTRACTCARDNODE_H

#include "executionnode.h"
#include "result/cardresult.h"

class AbstractCardNode : public ExecutionNode
{
public:
    AbstractCardNode(const QString& label= QString());

    void setSelectCardDeckNode(ExecutionNode* node);

    void runCardSelection();

    CardResult* getPreviousCardResult(ExecutionNode* previous);

protected:
    CardResult* m_cardResult{nullptr};
    ExecutionNode* m_selectDeckNode{nullptr};
};

#endif // ABSTRACTCARDNODE_H
