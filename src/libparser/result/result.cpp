// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "result.h"
#include <QUuid>

Result::Result()
    : m_resultTypes(static_cast<int>(Dice::RESULT_TYPE::NONE))
    , m_id(QString("\"%1\"").arg(QUuid::createUuid().toString()))
    , m_previous(nullptr)
{
}
Result::~Result() {}

Result* Result::getPrevious() const
{
    return m_previous;
}

void Result::setPrevious(Result* p)
{
    Q_ASSERT(p != this);
    m_previous= p;
}

bool Result::isStringResult() const
{
    return false;
}
void Result::clear() {}
bool Result::hasResultOfType(Dice::RESULT_TYPE type) const
{
    return (m_resultTypes & static_cast<int>(type));
}
void Result::generateDotTree(QString& s)
{
    auto str= toString(true);
    if(s.contains(str))
        return;
    s.append(str);
    s.append(";\n");

    if(nullptr != m_previous)
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append(m_previous->toString(false));
        s.append("[label=\"previousResult\"]\n");
        m_previous->generateDotTree(s);
    }
    else
    {
        s.append(toString(false));
        s.append(" -> ");
        s.append("nullptr");
        s.append(" [label=\"previousResult\"];\n");
    }
}

QString Result::getId() const
{
    return m_id;
}

QString Result::getStringResult() const
{
    return {};
}
