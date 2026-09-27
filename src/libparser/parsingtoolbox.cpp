/***************************************************************************
 * Copyright (C) 2014 by Renaud Guezennec                                   *
 * https://rolisteam.org/contact                      *
 *                                                                          *
 *  This file is part of DiceParser                                         *
 *                                                                          *
 * DiceParser is free software; you can redistribute it and/or modify       *
 * it under the terms of the GNU General Public License as published by     *
 * the Free Software Foundation; either version 2 of the License, or        *
 * (at your option) any later version.                                      *
 *                                                                          *
 * This program is distributed in the hope that it will be useful,          *
 * but WITHOUT ANY WARRANTY; without even the implied warranty of           *
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the             *
 * GNU General Public License for more details.                             *
 *                                                                          *
 * You should have received a copy of the GNU General Public License        *
 * along with this program; if not, write to the                            *
 * Free Software Foundation, Inc.,                                          *
 * 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.                 *
 ***************************************************************************/
#include "diceparser/parsingtoolbox.h"

#include "booleancondition.h"
#include "node/dicerollernode.h"
#include "node/explodedicenode.h"
#include "node/numbernode.h"
#include "node/sortresult.h"
#include "validatorlist.h"

#include <diceparser/dicealias.h>
QHash<QString, QString> ParsingToolBox::m_variableHash;

ParsingToolBox::ParsingToolBox()
{
    // m_logicOp = ;
    m_logicOp.insert(">=", Dice::CompareOperator::GreaterOrEqual);
    m_logicOp.insert("<=", Dice::CompareOperator::LesserOrEqual);
    m_logicOp.insert("<", Dice::CompareOperator::LesserThan);
    m_logicOp.insert("=", Dice::CompareOperator::Equal);
    m_logicOp.insert(">", Dice::CompareOperator::GreaterThan);
    m_logicOp.insert("!=", Dice::CompareOperator::Different);

    // m_logicOperation = ;
    m_logicOperation.insert("|", Dice::LogicOperation::OR);
    m_logicOperation.insert("^", Dice::LogicOperation::EXCLUSIVE_OR);
    m_logicOperation.insert("&", Dice::LogicOperation::AND);

    // m_conditionOperation = ;
    m_conditionOperation.insert("%", Dice::ConditionOperator::Modulo);

    // m_arithmeticOperation = new QHash<QString,ScalarOperatorNode::ArithmeticOperator>();
    m_arithmeticOperation.push_back({QStringLiteral("**"), Dice::ArithmeticOperator::POW});
    m_arithmeticOperation.push_back({QStringLiteral("+"), Dice::ArithmeticOperator::PLUS});
    m_arithmeticOperation.push_back({QStringLiteral("-"), Dice::ArithmeticOperator::MINUS});
    m_arithmeticOperation.push_back({QStringLiteral("*"), Dice::ArithmeticOperator::MULTIPLICATION});
    m_arithmeticOperation.push_back({QStringLiteral("x"), Dice::ArithmeticOperator::MULTIPLICATION});
    m_arithmeticOperation.push_back({QStringLiteral("|"), Dice::ArithmeticOperator::INTEGER_DIVIDE});
    m_arithmeticOperation.push_back({QStringLiteral("/"), Dice::ArithmeticOperator::DIVIDE});
    m_arithmeticOperation.push_back({QStringLiteral("÷"), Dice::ArithmeticOperator::DIVIDE});

    m_mapDiceOp.insert(QStringLiteral("D"), DiceRoll);
    m_mapDiceOp.insert(QStringLiteral("L"), ListRoll);
    // m_mapDiceOp.insert(QStringLiteral("C"), CardSelect);

    m_OptionOp.insert(QStringLiteral("k"), Keep);
    m_OptionOp.insert(QStringLiteral("K"), KeepAndExplode);
    m_OptionOp.insert(QStringLiteral("s"), Sort);
    m_OptionOp.insert(QStringLiteral("c"), Count);
    m_OptionOp.insert(QStringLiteral("r"), Reroll);
    m_OptionOp.insert(QStringLiteral("e"), Explode);
    m_OptionOp.insert(QStringLiteral("R"), RerollUntil);
    m_OptionOp.insert(QStringLiteral("a"), RerollAndAdd);
    m_OptionOp.insert(QStringLiteral("m"), Merge);
    m_OptionOp.insert(QStringLiteral("i"), ifOperator);
    m_OptionOp.insert(QStringLiteral("p"), Painter);
    m_OptionOp.insert(QStringLiteral("f"), Filter);
    m_OptionOp.insert(QStringLiteral("y"), Split);
    m_OptionOp.insert(QStringLiteral("u"), Unique);
    m_OptionOp.insert(QStringLiteral("t"), AllSameExplode);
    m_OptionOp.insert(QStringLiteral("g"), Group);
    m_OptionOp.insert(QStringLiteral("b"), Bind);
    m_OptionOp.insert(QStringLiteral("o"), Occurences);
    m_OptionOp.insert(QStringLiteral("S"), SwitchCaseOption);
    m_OptionOp.insert(QStringLiteral("T"), TransformOption);

    m_functionMap.insert({QStringLiteral("repeat"), REPEAT});
    m_functionMap.insert({QStringLiteral("floor"), FLOOR});
    m_functionMap.insert({QStringLiteral("ceil"), CEIL});
    m_functionMap.insert({QStringLiteral("round"), ROUND});

    m_nodeActionMap.insert(QStringLiteral("@"), JumpBackward);

    // cards
    m_mapCardOp.insert(QStringLiteral("C"), CardDraw);
    m_mapCardOp.insert(QStringLiteral("z"), CardInsert);
    m_mapCardOp.insert(QStringLiteral("w"), CardShuffle);
    m_mapCardOp.insert(QStringLiteral("q"), CardCut);
    m_mapCardOp.insert(QStringLiteral("v"), CardReset);

    m_deckPositionOperators.insert(QString(), Dice::DeckPosition::TopDeck);
    m_deckPositionOperators.insert(QStringLiteral("-"), Dice::DeckPosition::MiddleDeck);
    m_deckPositionOperators.insert(QStringLiteral("_"), Dice::DeckPosition::BottomDeck);
    m_deckPositionOperators.insert(QStringLiteral("*"), Dice::DeckPosition::Random);
    m_deckPositionOperators.insert(QStringLiteral("|"), Dice::DeckPosition::AtPosition);

    m_deckReplacementOperators.insert(QString(), Dice::DeckReplacement::None);
    m_deckReplacementOperators.insert(QStringLiteral("°"), Dice::DeckReplacement::OnTop);
    m_deckReplacementOperators.insert(QStringLiteral("|"), Dice::DeckReplacement::AtPosition);
    m_deckReplacementOperators.insert(QStringLiteral("_"), Dice::DeckReplacement::OnBottom);
    m_deckReplacementOperators.insert(QStringLiteral("p"), Dice::DeckReplacement::OnPreviousPos);
    m_deckReplacementOperators.insert(QStringLiteral("*"), Dice::DeckReplacement::OnRandomPos);

    // cards

    m_commandList.append(QStringLiteral("help"));
    m_commandList.append(QStringLiteral("la"));
}

ParsingToolBox::ParsingToolBox(const ParsingToolBox&) {}
ParsingToolBox::~ParsingToolBox() {}

void ParsingToolBox::clearUp()
{
    m_errorMap.clear();
    m_comment= QString("");
}

void ParsingToolBox::cleanUpAliases()
{
    m_aliasList.clear();
}

ExecutionNode* ParsingToolBox::addSort(ExecutionNode* e, bool b)
{
    SortResultNode* nodeSort= new SortResultNode();
    nodeSort->setSortAscending(b);
    if(nullptr != e)
        e->setNextNode(nodeSort);
    return nodeSort;
}

void ParsingToolBox::addError(Dice::ERROR_CODE code, const QString& msg)
{
    m_errorMap.insert(code, msg);
}
void ParsingToolBox::addWarning(Dice::ERROR_CODE code, const QString& msg)
{
    m_warningMap.insert(code, msg);
}

QString ParsingToolBox::getComment() const
{
    return m_comment;
}

void ParsingToolBox::setComment(const QString& comment)
{
    m_comment= comment;
}
const QMap<Dice::ERROR_CODE, QString>& ParsingToolBox::getErrorList() const
{
    return m_errorMap;
}
const QMap<Dice::ERROR_CODE, QString>& ParsingToolBox::getWarningList() const
{
    return m_warningMap;
}

bool ParsingToolBox::hasError() const
{
    return !m_errorMap.isEmpty();
}

const std::vector<ExecutionNode*>& ParsingToolBox::getStartNodes()
{
    return m_startNodes;
}

Dice::CONDITION_STATE ParsingToolBox::isValidValidator(ExecutionNode* previous, ValidatorList* val)
{
    auto res= Dice::CONDITION_STATE::ERROR_STATE;
    DiceResult* result= dynamic_cast<DiceResult*>(previous->getResult());
    if(result)
        res= Dice::CONDITION_STATE::REACHABLE;

    auto node= getNode<DiceRollerNode>(previous);
    if(node)
        res= val->isValidRangeSize(node->getRange());

    return res;
}
template <typename T>
T* ParsingToolBox::getNode(ExecutionNode* previous)
{
    // guard against a cyclic "previous" chain (corrupted tree): without it
    // the walk would never terminate
    QSet<const ExecutionNode*> visited;
    while(nullptr != previous && !visited.contains(previous))
    {
        visited.insert(previous);
        auto node= dynamic_cast<T*>(previous);
        if(nullptr != node)
        {
            return node;
        }
        previous= previous->getPreviousNode();
    }
    return nullptr;
}

QHash<QString, QString> ParsingToolBox::getVariableHash()
{
    return m_variableHash;
}

void ParsingToolBox::setVariableHash(const QHash<QString, QString>& variableHash)
{
    m_variableHash= variableHash;
}

void ParsingToolBox::setStartNodes(std::vector<ExecutionNode*> nodes)
{
    m_startNodes= nodes;
}

void ParsingToolBox::setHelpPath(const QString& path)
{
    m_helpPath= path;
}

DiceRollerNode* ParsingToolBox::addRollDiceNode(qint64 faces, ExecutionNode* previous)
{
    DiceRollerNode* mydiceRoller= new DiceRollerNode(faces);
    previous->setNextNode(mydiceRoller);
    return mydiceRoller;
}
ExplodeDiceNode* ParsingToolBox::addExplodeDiceNode(qint64 value, ExecutionNode* previous)
{
    ExplodeDiceNode* explodeDiceNode= new ExplodeDiceNode();
    NumberNode* node= new NumberNode();
    node->setNumber(value);
    BooleanCondition* condition= new BooleanCondition();
    condition->setConditionType(Dice::OnEach);
    condition->setValueNode(node);
    condition->setOperator(Dice::CompareOperator::Equal);
    auto valList= new ValidatorList();
    valList->setValidators(QList<Validator*>() << condition);
    auto validity= isValidValidator(previous, valList);
    Q_ASSERT(validity != Dice::CONDITION_STATE::ERROR_STATE);

    explodeDiceNode->setValidatorList(valList);
    previous->setNextNode(explodeDiceNode);
    return explodeDiceNode;
}

QString ParsingToolBox::convertAlias(QString str)
{
    for(auto& cmd : m_aliasList)
    {
        if(cmd->isDisable())
            continue;

        cmd->resolved(str);
    }
    return str;
}

void ParsingToolBox::insertAlias(DiceAlias* dice, int i)
{
    if(i >= m_aliasList.size())
    {
        m_aliasList.insert(i, dice);
    }
}
const QList<DiceAlias*>& ParsingToolBox::getAliases() const
{
    return m_aliasList;
}

QList<DiceAlias*>* ParsingToolBox::aliases()
{
    return &m_aliasList;
}

void ParsingToolBox::setAliases(const QList<DiceAlias*> list)
{
    qDeleteAll(m_aliasList);
    m_aliasList.clear();
    m_aliasList= list;
}

