// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef IFNODE_H
#define IFNODE_H

#include "executionnode.h"
#include "result/diceresult.h"
#include <diceparser/diceparserhelper.h>

class ValidatorList;
class PartialDiceRollNode : public ExecutionNode
{
public:
    PartialDiceRollNode();

    void insertDie(Die* die);
    virtual void run(ExecutionNode* previous= nullptr) override;
    virtual qint64 getPriority() const override;
    virtual ExecutionNode* getCopy() const override;

private:
    DiceResult* m_diceResult;
};

/**
 * @brief The ifNode class explode dice while is valid by the validator.
 */
class IfNode : public ExecutionNode
{
public:
    /**
     * @brief IfNode
     */
    IfNode();
    /**
     * @brief ~IfNode
     */
    virtual ~IfNode();
    /**
     * @brief run
     * @param previous
     */
    virtual void run(ExecutionNode* previous= nullptr);
    /**
     * @brief setValidator
     */
    virtual void setValidatorList(ValidatorList*);
    /**
     * @brief setInstructionTrue
     */
    virtual void setInstructionTrue(ExecutionNode*);
    /**
     * @brief setInstructionFalse
     */
    virtual void setInstructionFalse(ExecutionNode*);
    /**
     * @brief getPriority
     * @return
     */
    virtual qint64 getPriority() const;

    /**
     * @brief generateDotTree
     */
    virtual void generateDotTree(QString&);

    /**
     * @brief getCopy
     * @return
     */
    virtual ExecutionNode* getCopy() const;
    /**
     * @brief getConditionType
     * @return
     */
    Dice::ConditionType getConditionType() const;

    /**
     * @brief setConditionType
     * @param conditionType
     */
    void setConditionType(const Dice::ConditionType& conditionType);

protected:
    ExecutionNode* getLeafNode(ExecutionNode* node);

protected:
    ValidatorList* m_validatorList= nullptr;
    Dice::ConditionType m_conditionType;

    ExecutionNode* m_true;
    ExecutionNode* m_false;
};
#endif
