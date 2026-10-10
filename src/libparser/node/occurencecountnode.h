// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef OCCURENCECOUNTNODE_H
#define OCCURENCECOUNTNODE_H

#include "executionnode.h"

class ValidatorList;
class StringResult;
class DiceResult;
class OccurenceCountNode : public ExecutionNode
{
public:
    OccurenceCountNode();

    void run(ExecutionNode* previous= nullptr);

    ExecutionNode* getCopy() const;
    qint64 getPriority() const;

    qint64 getWidth() const;
    void setWidth(const qint64& width);

    qint64 getHeight() const;
    void setHeight(const qint64& height);

    ValidatorList* getValidatorList() const;
    void setValidatorList(ValidatorList* validator);

private:
    void runForStringResult(const std::map<qint64, qint64>& mapOccurence, QList<qint64>& vec);
    void runForDiceResult(const std::map<qint64, qint64>& mapOccurence);

private:
    qint64 m_width= 1;
    qint64 m_height= 0;
    ValidatorList* m_validatorList= nullptr;
    StringResult* m_stringResult= nullptr;
    DiceResult* m_diceResult= nullptr;
};

#endif // OCCURENCECOUNTNODE_H
