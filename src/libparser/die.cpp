// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "die.h"

#include <QDebug>
#include <QRandomGenerator>
#include <QUuid>
#include <algorithm>
#include <array>
#include <thread>

namespace
{
std::mt19937_64 buildSeed()
{
    std::random_device rd;

    // Gather several independent-ish sources of entropy.
    std::array<std::uint64_t, 8> seedData{};

    for(auto& value : seedData)
    {
        value= (static_cast<std::uint64_t>(rd()) << 32) ^ static_cast<std::uint64_t>(rd());
    }

    // Mix in time and thread information.
    const auto now= static_cast<std::uint64_t>(std::chrono::high_resolution_clock::now().time_since_epoch().count());

    const auto threadId= std::hash<std::thread::id>{}(std::this_thread::get_id());

    seedData[0]^= now;
    seedData[1]^= static_cast<std::uint64_t>(threadId);

    std::seed_seq seq(seedData.begin(), seedData.end());

    std::array<std::uint32_t, std::mt19937_64::state_size> seeds{};
    seq.generate(seeds.begin(), seeds.end());

    std::seed_seq finalSeq(seeds.begin(), seeds.end());

    return std::mt19937_64(finalSeq);
}
} // namespace

std::mt19937_64 Die::s_rng= buildSeed();

Die::Die()
    : m_uuid(QUuid::createUuid().toString(QUuid::WithoutBraces))
    , m_hasValue(false)
    , m_displayStatus(false)
    , m_highlighted(true)
    , m_base(1)
    , m_color("")
    , m_op(Dice::ArithmeticOperator::PLUS) //,m_mt(m_randomDevice)
{
    // s_rng is seeded once at library load (static initialization);
    // seeding per Die was re-creating the whole mt19937_64 state on
    // every roll and discarding it (see ddff229).
}

Die::Die(const Die& die)
{
    // qDebug() << "dice copy" << m_rollResult.size() << die.m_rollResult.size();
    m_value= die.m_value;
    m_rollResult= die.m_rollResult;
    m_selected= die.m_selected;
    m_hasValue= die.m_hasValue;
    m_uuid= die.m_uuid;
    m_displayStatus= die.m_displayStatus;
    m_maxValue= die.m_maxValue;
    m_highlighted= die.m_highlighted;
    m_base= die.m_base;
    m_color= die.getColor();
    m_op= die.getOp();
}

Die::~Die()
{
    // qDebug() << "die destruction" << m_uuid << this;
}

void Die::setValue(qint64 r)
{
    m_value= r;
    m_hasValue= true;
}

void Die::insertRollValue(qint64 r)
{
    m_rollResult.append(r);
}

void Die::setSelected(bool b)
{
    m_selected= b;
}

bool Die::isSelected() const
{
    return m_selected;
}
qint64 Die::getValue() const
{
    if(m_hasValue)
    {
        return m_value;
    }
    else
    {
        qint64 value= 0;
        int i= 0;
        for(qint64 tmp : m_rollResult)
        {
            if(i > 0)
            {
                switch(m_op)
                {
                case Dice::ArithmeticOperator::PLUS:
                    value+= tmp;
                    break;
                case Dice::ArithmeticOperator::MULTIPLICATION:
                    value*= tmp;
                    break;
                case Dice::ArithmeticOperator::MINUS:
                    value-= tmp;
                    break;
                case Dice::ArithmeticOperator::INTEGER_DIVIDE:
                case Dice::ArithmeticOperator::DIVIDE:
                    if(tmp != 0)
                    {
                        value/= tmp;
                    }
                    else
                    {
                        // error();
                    }
                    break;
                case Dice::ArithmeticOperator::POW:
                    value= static_cast<qint64>(std::pow(value, tmp));
                    break;
                }
            }
            else
            {
                value= tmp;
            }
            ++i;
        }
        return value;
    }
}
QList<qint64> Die::getListValue() const
{
    return m_rollResult;
}
bool Die::hasChildrenValue()
{
    return m_rollResult.size() > 1 ? true : false;
}
void Die::replaceLastValue(qint64 value)
{
    // qDebug() << "replace value" << value;
    if(!m_rollResult.isEmpty())
        m_rollResult.removeLast();
    insertRollValue(value);
}

void Die::roll(bool adding)
{
    if(m_base > m_maxValue)
        return;
    std::uniform_int_distribution<qint64> dist(m_base, m_maxValue);
    qint64 value= dist(s_rng);
    if((adding) || (m_rollResult.isEmpty()))
    {
        insertRollValue(value);
    }
    else
    {
        replaceLastValue(value);
    }
}

quint64 Die::getFaces() const
{
    return std::abs(m_maxValue - m_base) + 1;
}
qint64 Die::getLastRolledValue()
{
    if(!m_rollResult.isEmpty())
        return m_rollResult.last();

    return 0;
}
bool Die::hasBeenDisplayed() const
{
    return m_displayStatus;
}
void Die::displayed()
{
    setDisplayed(true);
}
void Die::setDisplayed(bool b)
{
    m_displayStatus= b;
}
void Die::setHighlighted(bool a)
{
    m_highlighted= a;
}

bool Die::isHighlighted() const
{
    return m_highlighted;
}
void Die::setBase(qint64 base)
{
    m_base= base;
}
qint64 Die::getBase() const
{
    return m_base;
}
QString Die::getColor() const
{
    return m_color;
}

void Die::setColor(const QString& color)
{
    m_color= color;
}

qint64 Die::getMaxValue() const
{
    return m_maxValue;
}

void Die::setMaxValue(const qint64& maxValue)
{
    m_maxValue= maxValue;
}

Dice::ArithmeticOperator Die::getOp() const
{
    return m_op;
}

void Die::setOp(const Dice::ArithmeticOperator& op)
{
    m_op= op;
}
QString Die::getUuid() const
{
    return m_uuid;
}

void Die::setUuid(const QString& uuid)
{
    m_uuid= uuid;
}
