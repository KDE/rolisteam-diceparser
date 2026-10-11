// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include "validator.h"
#include "result.h"

#include "utils.h"

Validator::Validator() {}
Validator::~Validator() {}

ValidatorResult Validator::hasValidResult(Result* result, bool recursive, bool unhighlight) const
{
    if(!result)
        return {};

    ValidatorResult res;

    switch(getConditionType())
    {
    case Dice::OnEach:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        for(auto const& die : std::as_const(diceResult->getResultList()))
        {
            auto score= hasValid(die, recursive, unhighlight);
            if(score)
            {
                res.appendValidDice(die, score);
            }
        }
    }
    break;
    case Dice::OnEachValue:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        for(auto const& die : std::as_const(diceResult->getResultList()))
        {
            auto score= hasValid(die, true, unhighlight);
            if(score)
            {
                res.appendValidDice(die, score);
            }
        }
    }
    break;
    case Dice::OneOfThem:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        auto diceList= diceResult->getResultList();
        auto any= std::any_of(diceList.begin(), diceList.end(), [this, recursive, unhighlight](Die* die)
                              { return hasValid(die, recursive, unhighlight); });
        if(any)
        {
            res.setAllTrue(true);
            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    case Dice::AllOfThem:
    {
        DiceResult* diceResult= Dice::Utils::getDiceResult(result);
        if(nullptr == diceResult)
            break;
        auto diceList= diceResult->getResultList();
        auto all= std::all_of(diceList.begin(), diceList.end(), [this, recursive, unhighlight](Die* die)
                              { return hasValid(die, recursive, unhighlight); });
        if(all)
        {
            res.setAllTrue(true);
            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    case Dice::OnScalar:
    {
        Die die;
        auto scalar= result->getResult(Dice::RESULT_TYPE::SCALAR).toInt();
        die.insertRollValue(scalar);
        if(hasValid(&die, recursive, unhighlight))
        {
            res.setAllTrue(true);
            DiceResult* diceResult= Dice::Utils::getDiceResult(result);
            if(nullptr == diceResult)
                break;

            Dice::Utils::validDiceList(diceResult->getResultList(), res);
        }
    }
    break;
    }

    return res;
}

template <typename Functor>
qint64 Validator::onEach(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    qint64 result= 0;
    std::for_each(b.begin(), b.end(),
                  [this, recursive, unlight, functor, &result](Die* die)
                  {
                      if(hasValid(die, recursive, unlight))
                      {
                          ++result;
                          functor(die, recursive, unlight);
                      }
                  });
    return result;
}

template <typename Functor>
qint64 Validator::onEachValue(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    qint64 result= 0;
    std::for_each(b.begin(), b.end(),
                  [this, recursive, unlight, functor, &result](Die* die)
                  {
                      if(hasValid(die, recursive, unlight))
                      {
                          ++result;
                          functor(die, recursive, unlight);
                      }
                  });
    return result;
}

template <typename Functor>
qint64 Validator::oneOfThem(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    auto oneOfThem= std::any_of(b.begin(), b.end(),
                                [this, recursive, unlight](Die* die) { return hasValid(die, recursive, unlight); });
    if(oneOfThem)
        functor(recursive, unlight);
    return oneOfThem ? 1 : 0;
}

template <typename Functor>
qint64 Validator::allOfThem(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    auto all= std::all_of(b.begin(), b.end(),
                          [this, recursive, unlight](Die* die) { return hasValid(die, recursive, unlight); });
    if(all)
        functor(recursive, unlight);
    return all ? 1 : 0;
}

template <typename Functor>
qint64 Validator::onScalar(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    qint64 result= 0;
    for(const auto& die : b)
    {
        result+= die->getValue();
    }
    Die die;
    die.setValue(result);
    if(hasValid(&die, recursive, unlight))
    {
        functor(recursive, unlight);
        return 1;
    }
    return 0;
}

const std::set<qint64>& Validator::getPossibleValues(const std::pair<qint64, qint64>&)
{
    return m_values;
}

template <typename Functor>
qint64 Validator::validResult(const std::vector<Die*>& b, bool recursive, bool unlight, Functor functor) const
{
    qint64 result;
    switch(m_conditionType)
    {
    case Dice::OnEach:
        result= onEach(b, recursive, unlight, functor);
        break;
    case Dice::OnEachValue:
        result= onEachValue(b, recursive, unlight, functor);
        break;
    case Dice::OneOfThem:
        result= oneOfThem(b, recursive, unlight, functor);
        break;
    case Dice::AllOfThem:
        result= allOfThem(b, recursive, unlight, functor);
        break;
    case Dice::OnScalar:
        result= onScalar(b, recursive, unlight, functor);
        break;
    }
    return result;
}

Dice::ConditionType Validator::getConditionType() const
{
    return m_conditionType;
}

void Validator::setConditionType(const Dice::ConditionType& conditionType)
{
    m_conditionType= conditionType;
}
