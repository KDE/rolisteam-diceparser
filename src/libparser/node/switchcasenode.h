// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef SWITCHCASENODE_H
#define SWITCHCASENODE_H

#include <memory>
#include <vector>

#include "executionnode.h"
#include "validatorlist.h"

class StringResult;
class SwitchCaseNode : public ExecutionNode
{
public:
    SwitchCaseNode();
    void setStopAtFirt(bool b);

    void run(ExecutionNode* previous= nullptr) override;

    qint64 getPriority() const override;
    ExecutionNode* getCopy() const override;

    void insertCase(ExecutionNode* node, ValidatorList* validator);

private:
    std::vector<std::unique_ptr<Dice::CaseInfo>> m_branchList;
    StringResult* m_stringResult;
    bool m_stopAtFirst= false;
};

#endif // SWITCHCASENODE_H
