// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NUMBERNODE_H
#define NUMBERNODE_H

#include "node/executionnode.h"
#include "result/scalarresult.h"

/**
 * @brief The NumberNode class is an ExecutionNode. It is dedicated to store number.
 */
class NumberNode : public ExecutionNode
{
public:
    NumberNode();
    virtual ~NumberNode();
    void run(ExecutionNode* previous);
    void setNumber(qint64);
    virtual QString toString(bool withLabel) const;
    virtual qint64 getPriority() const;
    virtual ExecutionNode* getCopy() const;

private:
    qint64 m_number;
    ScalarResult* m_scalarResult;
};

#endif // NUMBERNODE_H
