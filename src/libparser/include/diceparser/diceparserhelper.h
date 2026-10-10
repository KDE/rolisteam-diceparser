// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEPARSERHELPER_H
#define DICEPARSERHELPER_H

class ValidatorList;
class ExecutionNode;

#include <diceparser/diceparser_global.h>

namespace Dice
{
enum class CONDITION_STATE : int
{
    ERROR_STATE,
    ALWAYSTRUE,
    UNREACHABLE,
    REACHABLE
};

enum class DeckPosition : short
{
    TopDeck,
    MiddleDeck,
    BottomDeck,
    AtPosition,
    Random
};

enum class DeckReplacement : short
{
    None,
    OnPreviousPos,
    OnTop,
    OnBottom,
    OnRandomPos,
    AtPosition
};

enum class ERROR_CODE : int
{
    NO_DICE_ERROR,
    DIE_RESULT_EXPECTED,
    BAD_SYNTAXE,
    ENDLESS_LOOP_ERROR,
    DIVIDE_BY_ZERO,
    NOTHING_UNDERSTOOD,
    NO_DICE_TO_ROLL,
    TOO_MANY_DICE,
    NO_VARIBALE,
    INVALID_INDEX,
    UNEXPECTED_CHARACTER,
    NO_PREVIOUS_ERROR,
    NO_VALID_RESULT,
    CARDS_INSERT_FAILDED,
    CARDS_DRAW_FAILDED,
    CARDS_OUT_OF_RANGE,
    CARDS_NO_DECK_LIST,
    CARD_DECK_UNFOUND,
    SCALAR_RESULT_EXPECTED,
    NO_VALIDATOR_LIST,
    NO_INTERNAL_INSTRUCTION
};

/**
 * @brief The RESULT_TYPE enum or combinaison
 */
enum class RESULT_TYPE : int
{
    NONE= 0,
    SCALAR= 1,
    STRING= 2,
    DICE_LIST= 4,
    CARDS= 8,
};
// Q_FLAG_NS(RESULT_TYPE)
/**
 * @brief The ConditionType enum defines compare method
 */
enum ConditionType
{
    OnEach,
    OnEachValue,
    OneOfThem,
    AllOfThem,
    OnScalar
};

enum class CompareOperator
{
    Equal,
    GreaterThan,
    LesserThan,
    GreaterOrEqual,
    LesserOrEqual,
    Different
};
enum class ArithmeticOperator
{
    PLUS,
    MINUS,
    DIVIDE,
    MULTIPLICATION,
    INTEGER_DIVIDE,
    POW
};
enum class LogicOperation
{
    OR,
    EXCLUSIVE_OR,
    AND,
    NONE
};

enum class ConditionOperator
{
    Modulo
};

struct DICEPARSER_EXPORT CaseInfo
{
    ValidatorList* validatorList;
    ExecutionNode* node;
};
} // namespace Dice
#endif // DICEPARSERHELPER_H
