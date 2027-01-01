// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "switchcasenode.h"

#include "stringresult.h"
#include <diceparser/parsingtoolbox.h>
#include <memory>

SwitchCaseNode::SwitchCaseNode() : ExecutionNode("%1 [label=\"SwitchCaseNode\"]"), m_stringResult(new StringResult)
{
    m_result= m_stringResult;
}

void SwitchCaseNode::setStopAtFirt(bool b)
{
    m_stopAtFirst= b;
}

void SwitchCaseNode::run(ExecutionNode* previous)
{
    // The same node may be run several times (execute() chains it again
    // through m_nextNode, and branch copies re-execute it). The string
    // result must reflect the current execution only, so clear any text
    // accumulated by a previous run.
    m_stringResult->clear();

    if(isValid(!previous, Dice::ERROR_CODE::NO_PREVIOUS_ERROR, tr("No previous node before Switch/Case operator")))
        return;

    m_previousNode= previous;

    auto previousResult= previous->getResult();
    m_result->setPrevious(previousResult);

    QStringList finalResultList;
    int index= 0;

    std::function<void(ValidatorResult, Result*)> func= [&finalResultList, &index, this](ValidatorResult d, Result* r)
    {
        // string result
        for(const auto& p : d.validString())
        {
            if(p.second > 0)
            {
                auto const& info= m_branchList[index];
                auto lastNode= ParsingToolBox::getLeafNode(info->node);
                if(lastNode && lastNode->getResult())
                {
                    finalResultList << lastNode->getResult()->getStringResult();
                }
            }
        }
        // dice result
        for(const auto& d : d.validDice())
        {
            if(d.second > 0)
            {
                auto const& info= m_branchList[index];
                auto lastNode= ParsingToolBox::getLeafNode(info->node);
                if(lastNode && lastNode->getResult())
                {
                    finalResultList << lastNode->getResult()->getStringResult();
                }
            }
        }
    };
    for(auto const& info : std::as_const(m_branchList))
    {
        if(m_stopAtFirst && !finalResultList.isEmpty())
            break;
        if(info->validatorList)
            info->validatorList->validResult(previousResult, false, true, func);

        else if(finalResultList.isEmpty())
        {
            info->node->execute(m_previousNode);
            auto lastNode= ParsingToolBox::getLeafNode(info->node);
            if(lastNode && lastNode->getResult())
            {
                finalResultList << lastNode->getResult()->getStringResult();
            }
            else
                finalResultList << QString();
        }

        ++index;
    }

    /*if(!isValid(!previousResult
                   || (!previousResult->hasResultOfType(Dice::RESULT_TYPE::SCALAR)
                       && !previousResult->hasResultOfType(Dice::RESULT_TYPE::DICE_LIST)),
               Dice::ERROR_CODE::NO_VALID_RESULT, tr("No scalar or dice result before Switch/Case operator")))
    {

        auto diceResult= dynamic_cast<DiceResult*>(previousResult);

        QStringList finalResultList;
        if(diceResult)
        {
            for(auto die : diceResult->getResultList())
            {
                QStringList resultList;
                for(auto const& info : std::as_const(m_branchList))
                {
                    if(m_stopAtFirst && !resultList.isEmpty())
                        break;
                    if(info->validatorList)
                    {
                        if(info->validatorList->hasValid(die, true))
                        {
                            auto lastNode= ParsingToolBox::getLeafNode(info->node);
                            if(lastNode && lastNode->getResult())
                            {
                                resultList << lastNode->getResult()->getStringResult();
                            }
                        }
                    }
                    else if(resultList.isEmpty())
                    {
                        info->node->execute(m_previousNode);
                        auto lastNode= ParsingToolBox::getLeafNode(info->node);
                        if(lastNode && lastNode->getResult())
                        {
                            resultList << lastNode->getResult()->getStringResult();
                        }
                        else
                            resultList << QString();
                    }
                }
                finalResultList << resultList;
            }
        }
        else
        {
            auto scalar= previousResult->getResult(Dice::RESULT_TYPE::SCALAR).toReal();
            for(auto const& info : std::as_const(m_branchList))
            {
                if(m_stopAtFirst && !finalResultList.isEmpty())
                    break;

                if(info->validatorList)
                {
                    auto die= std::make_unique<Die>();
                    die->insertRollValue(scalar);
                    if(info->validatorList->hasValid(die.get(), true))
                    {
                        auto lastNode= ParsingToolBox::getLeafNode(info->node);
                        if(lastNode && lastNode->getResult())
                        {
                            finalResultList << lastNode->getResult()->getStringResult();
                        }
                    }
                }
                else if(finalResultList.isEmpty())
                {
                    info->node->execute(m_previousNode);
                    auto lastNode= ParsingToolBox::getLeafNode(info->node);
                    if(lastNode && lastNode->getResult())
                    {
                        finalResultList << lastNode->getResult()->getStringResult();
                    }
                    else
                        finalResultList << QString();
                }
            }
        }
    }*/

    for(auto const& str : std::as_const(finalResultList))
        m_stringResult->addText(str);

    if(isValid(m_stringResult->getText().isEmpty(), Dice::ERROR_CODE::NO_VALID_RESULT,
               tr("No value fits the Switch/Case operator")))
        return;
}

qint64 SwitchCaseNode::getPriority() const
{
    qint64 priority= 0;
    if(nullptr != m_previousNode)
    {
        priority= m_previousNode->getPriority();
    }
    return priority;
}

ExecutionNode* SwitchCaseNode::getCopy() const
{
    SwitchCaseNode* node= new SwitchCaseNode();
    // Keep the stop-at-first ('^') flag, otherwise a nested switch-case
    // (copied by IfNode::run) would silently degrade to the concatenating form.
    node->setStopAtFirt(m_stopAtFirst);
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

void SwitchCaseNode::insertCase(ExecutionNode* node, ValidatorList* validator)
{
    std::unique_ptr<Dice::CaseInfo> info(new Dice::CaseInfo{validator, node});
    m_branchList.push_back(std::move(info));
}
