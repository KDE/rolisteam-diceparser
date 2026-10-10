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

CardResult* AbstractCardNode::getPreviousCardResult(ExecutionNode* previous)
{
    if(m_selectDeckNode)
    {
        return dynamic_cast<CardResult*>(m_selectDeckNode->getResult());
    }
    else if(previous)
    {
        while(previous)
        {
            auto previousResult= previous->getResult();
            auto previousCardResult= dynamic_cast<CardResult*>(previousResult);

            if(previousCardResult)
                return previousCardResult;

            previous= previous->getPreviousNode();
        }
    }

    return nullptr;
}
