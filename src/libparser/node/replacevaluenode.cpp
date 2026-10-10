// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "replacevaluenode.h"

#include "diceresult.h"
#include <QDebug>
#include <diceparser/parsingtoolbox.h>

ReplaceValueNode::ReplaceValueNode() : ExecutionNode("%1 [label=\"ReplaceValueNode\"]"), m_diceResult(new DiceResult)
{
    m_result= m_diceResult;
}

void ReplaceValueNode::setStopAtFirt(bool b)
{
    m_stopAtFirst= b;
}

void ReplaceValueNode::run(ExecutionNode* previous)
{
    if(isValid(!previous, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No previous node before Switch/Case operator")))
        return;
    m_previousNode= previous;

    auto previousResult= previous->getResult();
    m_result->setPrevious(previousResult);

    if(isValid(!previousResult
                   || (!previousResult->hasResultOfType(Dice::RESULT_TYPE::SCALAR)
                       && !previousResult->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST)),
               Dice::ERROR_CODE::NO_VALID_RESULT, tr("No scalar or dice result before Switch/Case operator")))
        return;

    QList<Die*> dieList;
    if(previousResult->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST))
    {
        auto diceResult= dynamic_cast<DiceResult*>(previousResult);
        if(diceResult)
            dieList.append(diceResult->getResultList());
    }

    for(auto die : dieList)
    {
        QStringList resultList;
        for(auto const& info : std::as_const(m_branchList))
        {
            if(info->validatorList)
            {
                auto res= info->validatorList->hasValid(die, false);
                if(!res)
                    continue;
            }
            else if(!resultList.isEmpty())
                break;

            auto replaceValresult= info->node->getResult();
            if(replaceValresult)
                die->replaceLastValue(replaceValresult->getResult(Dice::RESULT_TYPE::SCALAR).toInt());
            break;
        }
        m_diceResult->insertResult(die);
    }
}

qint64 ReplaceValueNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_previousNode)
    {
        priority= m_previousNode->getPriority();
    }
    return priority;
}

ExecutionNode* ReplaceValueNode::getCopy() const
{
    ReplaceValueNode* node= new ReplaceValueNode();
    for(auto const& info : std::as_const(m_branchList))
    {
        node->insertCase(info->node, info->validatorList);
    }

    if(nullptr != m_nextNode)
    {
        node->setNextNode(m_nextNode->getCopy());
    }
    return node;
}

void ReplaceValueNode::insertCase(ExecutionNode* node, ValidatorList* validator)
{
    std::unique_ptr<Dice::CaseInfo> info(new Dice::CaseInfo{validator, node});
    m_branchList.push_back(std::move(info));
}
