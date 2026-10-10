// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include <QRegularExpression>
#include <diceparser/dicealias.h>

#include <QDebug>

QString makeReplament(const QString& pattern, const QString& command, QString cmd)
{
    auto hasPattern= cmd.contains(pattern);
    if(hasPattern)
    {
        auto idxPattern= cmd.indexOf(pattern);
        std::vector<std::pair<int, int>> quotes;

        int pos= 0;
        bool open= true;
        while(pos != -1 && pos < cmd.size())
        {
            auto oldPos= pos;
            pos= cmd.indexOf("\"", pos);
            if(open && pos != -1)
                open= false;
            else if(pos != -1)
            {
                quotes.push_back({oldPos, pos});
            }

            if(pos != -1)
                pos+= 1;
        }
        auto hasQuote= false;
        for(auto range : quotes)
        {
            if(idxPattern < range.second && idxPattern >= range.first)
                hasQuote= true;
        }

        auto hasVariable= cmd.contains("${");
        auto commentPos= cmd.lastIndexOf("#");

        if(!hasQuote && !hasVariable)
        {
            cmd.replace(pattern, command);
        }
        else
        {
            std::vector<int> patternPosList;
            std::vector<std::pair<int, int>> variablePos;

            int pos= 0;
            QRegularExpressionMatch match;
            while(pos != -1)
            {
                auto start= cmd.indexOf(QRegularExpression("\\${\\N+}"), pos, &match);
                if(start >= 0)
                {
                    auto end= start + match.captured().length();
                    variablePos.push_back(std::make_pair(start, end));
                    pos= end + 1;
                }
                else
                {
                    pos= start;
                }
            }

            pos= 0;
            while(pos != -1)
            {
                auto start= cmd.indexOf("\"", pos);
                if(start >= 0)
                {
                    auto end= cmd.indexOf("\"", start + 1);
                    variablePos.push_back(std::make_pair(start, end));
                    pos= end + 1;
                }
                else
                {
                    pos= start;
                }
            }
            pos= 0;
            while((pos= cmd.indexOf(pattern, pos)) && pos != -1)
            {
                bool isInsidePair= false;
                for(auto pair : variablePos)
                {
                    if(!isInsidePair)
                        isInsidePair= (pos > pair.first && pos < pair.second);

                    if(commentPos >= 0 && pos > commentPos)
                        isInsidePair= true;
                }
                if(!isInsidePair)
                    patternPosList.push_back(pos);

                pos+= 1;
            }

            for(auto i= patternPosList.rbegin(); i != patternPosList.rend(); ++i)
            {
                cmd.replace(*i, 1, command);
            }
        }
    }
    return cmd;
}

DiceAlias::DiceAlias(QString pattern, QString command, QString comment, bool isReplace, bool isDisable)
    : m_pattern(pattern)
    , m_command(command)
    , m_comment(comment)
    , m_type(isReplace ? REPLACE : REGEXP)
    , m_disable(isDisable)
{
}

DiceAlias::~DiceAlias()
{
    // qDebug() << "destructeur of alias!" << this;
}

DiceAlias::DiceAlias(const DiceAlias& alias)
{
    m_command= alias.command();
    m_comment= alias.comment();
    m_pattern= alias.pattern();
    m_disable= alias.isDisable();
    m_type= alias.isReplace() ? REPLACE : REGEXP;
}

bool DiceAlias::resolved(QString& str)
{
    if(m_disable)
        return false;

    if((m_type == REPLACE) && (str.contains(m_pattern)))
    {
        str= makeReplament(m_pattern, m_command, str);
        return true;
    }
    else if(m_type == REGEXP)
    {
        QRegularExpression exp(m_pattern);
        str.replace(exp, m_command);
        return true;
    }
    return false;
}

void DiceAlias::setCommand(QString command)
{
    m_command= command;
}

void DiceAlias::setPattern(const QString& pattern)
{
    m_pattern= pattern;
}

void DiceAlias::setType(RESOLUTION_TYPE type)
{
    m_type= type;
}
QString DiceAlias::command() const
{
    return m_command;
}

QString DiceAlias::pattern() const
{
    return m_pattern;
}

bool DiceAlias::isReplace() const
{
    return (m_type == REPLACE) ? true : false;
}

void DiceAlias::setReplace(bool b)
{
    if(b)
    {
        m_type= REPLACE;
    }
    else
    {
        m_type= REGEXP;
    }
}

bool DiceAlias::isDisable() const
{
    return m_disable;
}

void DiceAlias::setDisable(bool b)
{
    m_disable= b;
}

QString DiceAlias::comment() const
{
    return m_comment;
}

void DiceAlias::setComment(const QString& comment)
{
    m_comment= comment;
}
