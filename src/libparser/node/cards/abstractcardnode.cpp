// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "abstractcardnode.h"

AbstractCardNode::AbstractCardNode(const QString& label) : ExecutionNode(), m_cardResult(new CardResult)
{
    m_result= m_cardResult;
}

void AbstractCardNode::setSelectCardDeckNode(ExecutionNode* node)
{
    m_selectDeckNode= node;
}

void AbstractCardNode::runCardSelection()
{
    if(m_selectDeckNode)
        m_selectDeckNode->run(nullptr);
}

QMap<Dice::ERROR_CODE, QString> AbstractCardNode::getExecutionErrorMap()
{
    // The base implementation merges the errors of the next-node chain only.
    // The deck selector lives outside of that chain, so its errors (e.g. an
    // unknown deck name) are merged in here to stay visible.
    auto map= ExecutionNode::getExecutionErrorMap();
    if(m_selectDeckNode)
    {
        auto selectorErrors= m_selectDeckNode->getExecutionErrorMap();
        for(auto it= selectorErrors.constBegin(); it != selectorErrors.constEnd(); ++it)
            map.insert(it.key(), it.value());
    }
    return map;
}

CardResult* AbstractCardNode::getPreviousCardResult(ExecutionNode* previous)
{
    // The state produced by the previous nodes wins over the deck selector: it
    // allows chained operations (draw, shuffle, cut, insert, ...) to act on the
    // same deck state instead of restarting from a fresh deck.
    if(previous)
    {
        auto walk= previous;
        while(walk)
        {
            auto previousCardResult= dynamic_cast<CardResult*>(walk->getResult());

            if(previousCardResult)
                return previousCardResult;

            walk= walk->getPreviousNode();
        }
    }

    if(m_selectDeckNode)
    {
        return dynamic_cast<CardResult*>(m_selectDeckNode->getResult());
    }

    return nullptr;
}
