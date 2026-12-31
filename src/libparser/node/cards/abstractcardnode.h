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

public:
    // The deck selector lives outside of the next-node chain, so its errors
    // (e.g. an unknown deck name) are merged in here to stay visible.
    QMap<Dice::ERROR_CODE, QString> getExecutionErrorMap() override;
};

#endif // ABSTRACTCARDNODE_H
