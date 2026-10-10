// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef REPLACEVALUENODE_H
#define REPLACEVALUENODE_H

#include <memory>
#include <vector>

#include "executionnode.h"
#include "validatorlist.h"

class DiceResult;
class ReplaceValueNode : public ExecutionNode
{
public:
    ReplaceValueNode();
    void setStopAtFirt(bool b);

    void run(ExecutionNode* previous= nullptr) override;

    qint64 getPriority() const override;
    ExecutionNode* getCopy() const override;

    void insertCase(ExecutionNode* node, ValidatorList* validator);

private:
    std::vector<std::unique_ptr<Dice::CaseInfo>> m_branchList;
    DiceResult* m_diceResult= nullptr;
    bool m_stopAtFirst= false;
};

#endif // REPLACEVALUENODE_H
