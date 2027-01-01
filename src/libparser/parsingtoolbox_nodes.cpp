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

#include "node/allsamenode.h"
#include "node/bind.h"
#include "node/cards/cutnode.h"
#include "node/cards/deckselector.h"
#include "node/cards/drawnode.h"
#include "node/cards/insertnode.h"
#include "node/cards/resetnode.h"
#include "node/cards/shufflenode.h"
#include "node/countexecutenode.h"
#include "node/dicerollernode.h"
#include "node/executionnode.h"
#include "node/explodedicenode.h"
#include "node/filternode.h"
#include "node/groupnode.h"
#include "node/helpnode.h"
#include "node/ifnode.h"
#include "node/jumpbackwardnode.h"
#include "node/keepdiceexecnode.h"
#include "node/listaliasnode.h"
#include "node/listsetrollnode.h"
#include "node/mergenode.h"
#include "node/numbernode.h"
#include "node/occurencecountnode.h"
#include "node/paintnode.h"
#include "node/parenthesesnode.h"
#include "node/repeaternode.h"
#include "node/replacevaluenode.h"
#include "node/rerolldicenode.h"
#include "node/scalaroperatornode.h"
#include "node/sortresult.h"
#include "node/splitnode.h"
#include "node/startingnode.h"
#include "node/stringnode.h"
#include "node/switchcasenode.h"
#include "node/uniquenode.h"
#include "node/valueslistnode.h"
#include "node/variablenode.h"
#include "roundnode.h"
#include "validatorlist.h"
bool ParsingToolBox::readRepeaterArguments(RepeaterNode* node, QString& source)
{
    if(!readOpenParentheses(source))
        return false;

    auto instructions= readInstructionList(source, false);
    if(instructions.empty())
        return false;

    readComma(source);
    ExecutionNode* tmp;
    if(readOperand(source, tmp))
    {
        if(source.startsWith("+"))
        {
            node->setSumAll(true);
            source= source.remove(0, 1);
        }
        if(readCloseParentheses(source))
        {
            node->setCommand(instructions);
            node->setTimeNode(tmp);
            return true;
        }
    }

    return false;
}

bool ParsingToolBox::readRoundArguments(RoundNode* node, QString& source)
{
    if(!readOpenParentheses(source))
        return false;

    ExecutionNode* startNode= nullptr;
    auto instruction= readListExpression(source, startNode);

    /*while(readExpression(source, next))
    {
        instruction= true;
        if(!startNode && next)
            startNode= next; // first node

        if(last)
            last->setNextNode(next);

        last= getLeafNode(next);
        next= nullptr;
    }*/

    if(startNode == nullptr || !instruction)
    {
        m_errorMap.insert(Dice::ERROR_CODE::BAD_SYNTAXE, QObject::tr("Can read the parameter for Round Function."));
        return false;
    }

    if(!readCloseParentheses(source))
        return false;

    node->setCommand(startNode);
    return true;
}

bool ParsingToolBox::readExpression(QString& str, ExecutionNode*& node, bool& card)
{
    ExecutionNode* operandNode= nullptr;
    if(readOpenParentheses(str))
    {
        ExecutionNode* internalNode= nullptr;
        bool hasExpression= readListExpression(str, internalNode);
        if(hasExpression)
        {
            ParenthesesNode* parentheseNode= new ParenthesesNode();
            parentheseNode->setInternelNode(internalNode);
            node= parentheseNode;
            if(readCloseParentheses(str))
            {
                ExecutionNode* diceNode= nullptr;
                ExecutionNode* operatorNode= nullptr;

                if(readDice(str, diceNode))
                {
                    parentheseNode->setNextNode(diceNode);
                }
                else if(readCard(str, diceNode))
                {
                    card= true;
                    parentheseNode->setNextNode(diceNode);
                }
                else if(readExpression(str, operatorNode, card))
                {
                    parentheseNode->setNextNode(operatorNode);
                }
                return true;
            }
            else
            {
                m_warningMap.insert(Dice::ERROR_CODE::BAD_SYNTAXE,
                                    QObject::tr("Expected closing parenthesis - can't validate the inside."));
            }
        }
    }
    else if(readFunction(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else if(readOptionFromNull(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else if(readOperatorFromNull(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else if(readOperand(str, operandNode))
    {
        ExecutionNode* diceNode= nullptr;
        if(readDice(str, diceNode))
        {
            operandNode->setNextNode(diceNode);
        }
        else if(readCard(str, diceNode))
        {
            card= true;
            operandNode->setNextNode(diceNode);
        }
        node= operandNode;

        /*operandNode= ParsingToolBox::getLeafNode(operandNode);
        while(readOperator(str, operandNode))
        {
            operandNode= ParsingToolBox::getLeafNode(operandNode);
        }*/
        return true;
    }
    else if(readCommand(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else if(readNode(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else if(readValuesList(str, operandNode))
    {
        node= operandNode;
        return true;
    }
    else
    {
        ExecutionNode* diceNode= nullptr;
        if(readDice(str, diceNode))
        {
            NumberNode* numberNode= new NumberNode();
            numberNode->setNumber(1);
            numberNode->setNextNode(diceNode);
            node= numberNode;
            return true;
        }
        else if(readCard(str, diceNode))
        {
            card= true;
            node= diceNode;
            return true;
        }
        else
        {
            return false;
        }
    }
    return false;
}

bool ParsingToolBox::readValuesList(QString& str, ExecutionNode*& node)
{
    if(!str.startsWith("["))
        return false;

    str= str.remove(0, 1);
    int pos= ParsingToolBox::findClosingCharacterIndexOf('[', ']', str, 1); // str.indexOf("]");
    if(-1 == pos)
        return false;

    QString liststr= str.left(pos);
    auto list= liststr.split(",");
    str= str.remove(0, pos + 1);
    auto values= new ValuesListNode();
    for(auto var : std::as_const(list))
    {
        qint64 number= 1;
        var= var.trimmed();
        if(ParsingToolBox::readDynamicVariable(var, number))
        {
            VariableNode* variableNode= new VariableNode();
            variableNode->setIndex(static_cast<quint64>(number - 1));
            variableNode->setData(&m_startNodes);
            values->insertValue(variableNode);
        }
        else if(ParsingToolBox::readNumber(var, number))
        {
            NumberNode* numberNode= new NumberNode();
            numberNode->setNumber(number);
            values->insertValue(numberNode);
        }
    }
    node= values;
    return true;
}
bool ParsingToolBox::readOptionFromNull(QString& str, ExecutionNode*& node)
{
    StartingNode nodePrevious;
    if(readOption(str, &nodePrevious))
    {
        auto nodeNext= nodePrevious.getNextNode();
        nodePrevious.setNextNode(nullptr);
        node= nodeNext;
        return true;
    }
    return false;
}

bool ParsingToolBox::readOperatorFromNull(QString& str, ExecutionNode*& node)
{
    StartingNode nodePrevious;
    if(readOperator(str, &nodePrevious))
    {
        auto nodeNext= nodePrevious.getNextNode();
        nodePrevious.setNextNode(nullptr);
        node= nodeNext;
        return true;
    }
    return false;
}

bool ParsingToolBox::readOption(QString& str, ExecutionNode* previous) //,
{
    if(str.isEmpty())
    {
        return false;
    }

    bool found= false;
    auto keys= m_OptionOp.keys();
    for(int i= 0; ((i < keys.size()) && (!found)); ++i)
    {
        QString key= keys.at(i);

        if(str.startsWith(key))
        {
            str= str.remove(0, key.size());
            auto operatorName= m_OptionOp.value(key);
            switch(operatorName)
            {
            case Keep:
            {
                ExecutionNode* value= nullptr;
                bool ascending= readAscending(str);

                if(readOperand(str, value))
                {
                    auto node= addSort(previous, ascending);
                    KeepDiceExecNode* nodeK= new KeepDiceExecNode();
                    nodeK->setDiceKeepNumber(value);
                    node->setNextNode(nodeK);
                    found= true;
                }
            }
            break;
            case KeepAndExplode:
            {
                bool ascending= readAscending(str);
                ExecutionNode* value= nullptr;
                if(readOperand(str, value))
                {
                    DiceRollerNode* nodeTmp= dynamic_cast<DiceRollerNode*>(previous);
                    if(nullptr != nodeTmp)
                    {
                        previous= addExplodeDiceNode(static_cast<qint64>(nodeTmp->getFaces()), previous);
                    }

                    auto node= addSort(previous, ascending);

                    KeepDiceExecNode* nodeK= new KeepDiceExecNode();
                    nodeK->setDiceKeepNumber(value);

                    node->setNextNode(nodeK);
                    found= true;
                }
            }
            break;
            case Filter:
            {
                auto validatorList= readValidatorList(str);
                if(nullptr != validatorList)
                {
                    auto validity= isValidValidator(previous, validatorList);

                    if(validity != Dice::CONDITION_STATE::ERROR_STATE)
                    {
                        FilterNode* filterNode= new FilterNode();
                        filterNode->setValidatorList(validatorList);

                        previous->setNextNode(filterNode);
                        found= true;
                    }
                }
            }
            break;
            case Sort:
            {
                bool ascending= readAscending(str);
                addSort(previous, ascending);
                /*if(!hasDice)
                    {
                        m_errorMap.insert(ExecutionNode::BAD_SYNTAXE,QObject::tr("Sort Operator does not support default
                   dice. You should add dice command before the s"));
                    }*/
                found= true;
            }
            break;
            case Count:
            {
                auto validatorList= readValidatorList(str);
                if(nullptr != validatorList)
                {
                    /*auto validity= isValidValidator(previous, validatorList);
                    if(validity != Dice::CONDITION_STATE::ERROR_STATE)
                    {*/
                    CountExecuteNode* countNode= new CountExecuteNode();
                    countNode->setValidatorList(validatorList);

                    previous->setNextNode(countNode);
                    found= true;
                    //}
                }
                else
                {
                    m_errorMap.insert(Dice::ERROR_CODE::BAD_SYNTAXE,
                                      QObject::tr("Validator is missing after the c operator. Please, change it"));
                }
            }
            break;
            case Reroll:
            case RerollUntil:
            case RerollAndAdd:
                // Todo: I think that Exploding and Rerolling could share the same code
                {
                    auto validatorList= readValidatorList(str);
                    QString symbol= m_OptionOp.key(operatorName);
                    if(nullptr != validatorList)
                    {
                        switch(isValidValidator(previous, validatorList))
                        {
                        case Dice::CONDITION_STATE::ALWAYSTRUE:
                            if(operatorName == RerollAndAdd)
                            {
                                m_errorMap.insert(
                                    Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                                    QObject::tr("Validator is always true for the %1 operator. Please, change it")
                                        .arg(symbol));
                            }
                            break;
                        case Dice::CONDITION_STATE::UNREACHABLE:
                            if(operatorName == RerollUntil)
                            {
                                m_errorMap.insert(
                                    Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                                    QObject::tr("Condition can't be reached, causing endless loop. Please, "
                                                "change the %1 option condition")
                                        .arg(symbol));
                            }
                            break;
                        case Dice::CONDITION_STATE::ERROR_STATE:
                        default:
                            break;
                        }

                        auto reroll= (operatorName == RerollAndAdd || operatorName == Reroll);
                        auto addingMode= (operatorName == RerollAndAdd);
                        RerollDiceNode* rerollNode= new RerollDiceNode(reroll, addingMode);
                        ExecutionNode* nodeParam= nullptr;
                        if(readParameterNode(str, nodeParam))
                        {
                            rerollNode->setInstruction(nodeParam);
                        }
                        rerollNode->setValidatorList(validatorList);
                        previous->setNextNode(rerollNode);
                        found= true;
                    }
                    else
                    {
                        m_errorMap.insert(
                            Dice::ERROR_CODE::BAD_SYNTAXE,
                            QObject::tr("Validator is missing after the %1 operator. Please, change it").arg(symbol));
                    }
                }
                break;
            case Explode:
            {
                ExecutionNode* limit= nullptr;
                auto hasLimit= readParameterNode(str, limit);

                auto validatorList= readValidatorList(str);
                if(nullptr != validatorList)
                {
                    if(Dice::CONDITION_STATE::ALWAYSTRUE == isValidValidator(previous, validatorList) && !hasLimit)
                    {
                        m_errorMap.insert(Dice::ERROR_CODE::ENDLESS_LOOP_ERROR,
                                          QObject::tr("This condition %1 introduces an endless loop. Please, change it")
                                              .arg(validatorList->toString()));
                    }
                    ExplodeDiceNode* explodedNode= new ExplodeDiceNode();

                    if(hasLimit)
                    {
                        explodedNode->setLimitNode(limit);
                    }
                    explodedNode->setValidatorList(validatorList);
                    previous->setNextNode(explodedNode);
                    found= true;
                }
                else
                {
                    m_errorMap.insert(Dice::ERROR_CODE::BAD_SYNTAXE,
                                      QObject::tr("Validator is missing after the e operator. Please, change it"));
                }
            }
            break;
            case Merge:
            {
                MergeNode* mergeNode= new MergeNode(m_startNodes);
                // mergeNode->setStartList(m_startNodes);
                previous->setNextNode(mergeNode);
                found= true;
            }
            break;
            case AllSameExplode:
            {
                AllSameNode* allSame= new AllSameNode();
                previous->setNextNode(allSame);
                found= true;
            }
            break;
            case SwitchCaseOption:
            {
                auto scNode= new SwitchCaseNode();
                found= readSwitchCaseNode(str, scNode);
                previous->setNextNode(scNode);
            }
            break;
            case TransformOption:
            {
                auto scNode= new ReplaceValueNode();
                found= readReplaceValueNode(str, scNode);
                if(found)
                    previous->setNextNode(scNode);
                else
                    delete scNode;
            }
            break;
            case Bind:
            {
                BindNode* bindNode= new BindNode();
                bindNode->setStartList(&m_startNodes);
                previous->setNextNode(bindNode);
                found= true;
            }
            break;
            case Occurences:
            {
                qint64 number= 0;
                auto occNode= new OccurenceCountNode();
                if(readNumber(str, number))
                {
                    occNode->setWidth(number);
                    auto validatorList= readValidatorList(str);
                    if(validatorList)
                    {
                        occNode->setValidatorList(validatorList);
                    }
                    else if(readComma(str))
                    {
                        if(readNumber(str, number))
                        {
                            occNode->setHeight(number);
                        }
                    }
                }
                previous->setNextNode(occNode);
                found= true;
            }
            break;
            case Unique:
            {
                auto node= new UniqueNode();
                previous->setNextNode(node);
                found= true;
            }
            break;
            case Painter:
            {
                PainterNode* painter= new PainterNode();
                if(!readPainterParameter(painter, str))
                {
                    m_errorMap.insert(Dice::ERROR_CODE::BAD_SYNTAXE,
                                      QObject::tr("Missing parameter for Painter node (p)"));
                    delete painter;
                }
                else
                {
                    previous->setNextNode(painter);
                    found= true;
                }
            }
            break;
            case ifOperator:
            {
                IfNode* nodeif= new IfNode();
                nodeif->setConditionType(readConditionType(str));
                auto validatorList= readValidatorList(str);
                if(nullptr != validatorList)
                {
                    ExecutionNode* trueNode= nullptr;
                    ExecutionNode* falseNode= nullptr;
                    if(readIfInstruction(str, trueNode, falseNode))
                    {
                        nodeif->setInstructionTrue(trueNode);
                        nodeif->setInstructionFalse(falseNode);
                        nodeif->setValidatorList(validatorList);
                        previous->setNextNode(nodeif);
                        found= true;
                    }
                    else
                    {
                        delete nodeif;
                    }
                }
                else
                {
                    delete nodeif;
                }
                break;
            }
            case Split:
            {
                SplitNode* splitnode= new SplitNode();
                previous->setNextNode(splitnode);
                found= true;
            }
            break;
            case Group:
            {
                bool stringResult= readStringResultParameter(str);
                qint64 groupNumber= 0;
                if(readNumber(str, groupNumber))
                {
                    GroupNode* groupNode= new GroupNode(stringResult);
                    groupNode->setGroupValue(groupNumber);
                    previous->setNextNode(groupNode);
                    found= true;
                }
            }
            break;
            }
        }
    }
    return found;
}
bool ParsingToolBox::readIfInstruction(QString& str, ExecutionNode*& trueNode, ExecutionNode*& falseNode)
{
    if(readBlocInstruction(str, trueNode))
    {
        if(readBlocInstruction(str, falseNode))
        {
            return true;
        }
        return true;
    }
    return false;
}

bool ParsingToolBox::readParameterNode(QString& str, ExecutionNode*& node)
{
    if(!str.startsWith("("))
        return false;

    str= str.remove(0, 1);
    bool card{false};
    if(readExpression(str, node, card))
    {
        if(str.startsWith(")"))
        {
            str= str.remove(0, 1);
            return true;
        }
    }

    return false;
}

bool ParsingToolBox::readSwitchCaseNode(QString& str, SwitchCaseNode* node)
{
    bool res= false;
    node->setStopAtFirt(ParsingToolBox::readStopAtFirst(str));
    bool hasInstructionBloc= false;
    do
    {
        auto validator= readValidatorList(str);
        ExecutionNode* exeNode= nullptr;
        hasInstructionBloc= readBlocInstruction(str, exeNode);
        if(hasInstructionBloc)
        {
            node->insertCase(exeNode, validator);
            res= true;
        }

    } while(hasInstructionBloc);

    return res;
}

bool ParsingToolBox::readReplaceValueNode(QString& str, ReplaceValueNode* node)
{
    bool res= false;
    bool hasInstructionBloc= false;
    do
    {
        auto validator= readValidatorList(str);
        ExecutionNode* exeNode= nullptr;
        hasInstructionBloc= readBlocInstruction(str, exeNode);
        if(hasInstructionBloc)
        {
            node->insertCase(exeNode, validator);
            res= true;
        }

    } while(hasInstructionBloc);

    return res;
}

bool ParsingToolBox::readListExpression(QString& str, ExecutionNode*& node)
{
    ExecutionNode* next= nullptr;
    ExecutionNode* last= nullptr;
    bool hasExpression= false;
    bool firstLoop= true;
    bool card{false};
    while(readExpression(str, next, card))
    {
        hasExpression= true;
        if(firstLoop)
        {
            node= next;
            firstLoop= false;
        }

        if(last)
            last->setNextNode(next);

        last= getLeafNode(next);
        next= nullptr;
    }

    return hasExpression;
}

bool ParsingToolBox::readBlocInstruction(QString& str, ExecutionNode*& resultnode)
{
    if(str.startsWith('{'))
    {
        str= str.remove(0, 1);
        ExecutionNode* node= nullptr;
        Dice::ArithmeticOperator op;
        ScalarOperatorNode* scalarNode= nullptr;
        if(readArithmeticOperator(str, op))
        {
            scalarNode= new ScalarOperatorNode();
            scalarNode->setArithmeticOperator(op);
        }

        if(readListExpression(str, node))
        {
            // node= getLeafNode(node);
            if(str.startsWith('}'))
            {
                if(nullptr == scalarNode)
                {
                    resultnode= node;
                }
                else
                {
                    resultnode= scalarNode;
                    scalarNode->setInternalNode(node);
                }
                str= str.remove(0, 1);
                return true;
            }
        }
    }
    return false;
}

bool ParsingToolBox::buildDiceOperator(QString& str, ExecutionNode*& node)
{
    qint64 max;
    qint64 min;
    bool unique= (ParsingToolBox::UNIQUE == readListOperator(str)) ? true : false;
    Dice::ArithmeticOperator op;

    bool hasOp= readArithmeticOperator(str, op);
    if(readNumber(str, max))
    {
        if(max < 1)
        {
            m_errorMap.insert(
                Dice::ERROR_CODE::BAD_SYNTAXE,
                QObject::tr("Dice with %1 face(s) does not exist. Please, put a value higher than 0").arg(max));
            return false;
        }
        DiceRollerNode* drNode= new DiceRollerNode(max);
        drNode->setUnique(unique);
        if(hasOp)
        {
            drNode->setOperator(op);
        }
        node= drNode;
        ExecutionNode* current= drNode;
        while(readOption(str, current))
        {
            current= ParsingToolBox::getLeafNode(current);
        }
        return true;
    }
    else if(readDiceRange(str, min, max))
    {
        DiceRollerNode* drNode= new DiceRollerNode(max, min);
        drNode->setUnique(unique);
        if(hasOp)
        {
            drNode->setOperator(op);
        }
        node= drNode;
        ExecutionNode* current= drNode;
        while(readOption(str, current))
        {
            current= ParsingToolBox::getLeafNode(current);
        }
        return true;
    }

    return false;
}

bool ParsingToolBox::buildListOperator(QString& str, ExecutionNode*& node)
{
    QStringList list;
    QList<Range> listRange;
    ParsingToolBox::LIST_OPERATOR op= readListOperator(str);
    if(readList(str, list, listRange))
    {
        ListSetRollNode* lsrNode= new ListSetRollNode();
        lsrNode->setRangeList(listRange);
        if(op == ParsingToolBox::UNIQUE || op == ParsingToolBox::UniqueAndNoComma)
        {
            lsrNode->setUnique(true);
        }
        if(op == ParsingToolBox::NOCOMMA || op == ParsingToolBox::UniqueAndNoComma)
        {
            lsrNode->setNoComma(true);
        }
        lsrNode->setListValue(list);
        node= lsrNode;
        return true;
    }
    else
    {
        m_errorMap.insert(
            Dice::ERROR_CODE::BAD_SYNTAXE,
            QObject::tr("List is missing after the L operator. Please, add it (e.g : 1L[sword,spear,gun,arrow])"));
    }
    return false;
}

bool ParsingToolBox::buildCardSelectOperator(QString& str, ExecutionNode*& node)
{
    QString deckName;
    if(!readString(str, deckName))
        return false;

    auto deckNode= new DeckSelector();
    deckNode->setDictDeck(m_deckDict);
    deckNode->setDeckName(deckName);
    node= deckNode;
    return true;
}

bool ParsingToolBox::buildCardDrawOperator(QString& str, ExecutionNode*& node)
{
    ExecutionNode* node2{nullptr};
    if(!buildCardSelectOperator(str, node2))
        return false;

    Dice::DeckPosition p= Dice::DeckPosition::TopDeck;
    Dice::DeckReplacement r= Dice::DeckReplacement::None;
    qint64 index= -1;

    readParamaterForCardDraw(str, p, r, index);
    auto drawNode= new DrawCardNode();
    drawNode->setSelectCardDeckNode(node2);
    drawNode->setParameters(p, r, index);

    node= drawNode;

    ExecutionNode* current= drawNode;
    while(readOption(str, current))
    {
        current= ParsingToolBox::getLeafNode(current);
    }

    return true;
}

bool ParsingToolBox::buildShuffleCard(QString& str, ExecutionNode*& node)
{
    ExecutionNode* node2= nullptr;
    if(!buildCardSelectOperator(str, node2))
        return false;

    auto shuffleNode= new ShuffleNode();
    shuffleNode->setSelectCardDeckNode(node2);
    node= shuffleNode;
    return true;
}

bool ParsingToolBox::buildResetCard(QString& str, ExecutionNode*& node)
{
    ExecutionNode* node2= nullptr;
    if(!buildCardSelectOperator(str, node2))
        return false;

    auto reset= new ResetDeck();
    reset->setSelectCardDeckNode(node2);
    node= reset;
    return true;
}

bool ParsingToolBox::buildCutCardDeck(QString& str, ExecutionNode*& node)
{
    ExecutionNode* node2= nullptr;
    if(!buildCardSelectOperator(str, node2))
        return false;

    auto cutNode= new CutNode();
    cutNode->setSelectCardDeckNode(node2);

    // Optional position parameter, e.g. q"deck"[_] to cut from the bottom.
    Dice::DeckPosition p= Dice::DeckPosition::MiddleDeck;
    qint64 index= -1;
    if(readDeckPositionParameter(str, p, index))
        cutNode->setPosition(p, index);

    node= cutNode;

    ExecutionNode* current= cutNode;
    while(readOption(str, current))
    {
        current= ParsingToolBox::getLeafNode(current);
    }

    return true;
}

bool ParsingToolBox::buildInsertCard(QString& str, ExecutionNode*& node)
{
    ExecutionNode* node2= nullptr;
    if(!buildCardSelectOperator(str, node2))
        return false;

    auto insertNode= new InsertNode();
    insertNode->setSelectCardDeckNode(node2);
    node= insertNode;
    return true;
}

void ParsingToolBox::setDeckDict(const OrderedKeyValue<QString, QStringList>& newDeckDict)
{
    m_deckDict= newDeckDict;
}

bool ParsingToolBox::readCard(QString& str, ExecutionNode*& node)
{
    CardOperator currentOperator;

    // The card operator keys are matched case insensitively and can collide
    // with other operators (e.g. the card key 'C' vs the count option 'c' as
    // in $1c[>6]). If the card node can't be built, the consumed characters
    // must be given back so that the sequence can be parsed as another
    // operator instead of being silently dropped.
    const QString saved= str;

    if(!readCardOperator(str, currentOperator))
        return false;

    bool hasNode= false;
    switch(currentOperator)
    {
    case CardDraw:
        hasNode= buildCardDrawOperator(str, node);
        break;
    case CardShuffle:
        hasNode= buildShuffleCard(str, node);
        break;
    case CardInsert:
        hasNode= buildInsertCard(str, node);
        break;
    case CardReset:
        hasNode= buildResetCard(str, node);
        break;
    case CardCut:
        hasNode= buildCutCardDeck(str, node);
        break;
    }

    if(!hasNode)
    {
        node= nullptr;
        str= saved;
    }
    return hasNode;
}

bool ParsingToolBox::readDice(QString& str, ExecutionNode*& node)
{
    DiceOperator currentOperator;

    if(!readDiceOperator(str, currentOperator))
        return false;

    switch(currentOperator)
    {
    case DiceRoll:
        return buildDiceOperator(str, node);
    case ListRoll:
        return buildListOperator(str, node);
    }
    return false;
}

bool ParsingToolBox::readCardOperator(QString& str, CardOperator& op)
{
    QStringList listKey= m_mapCardOp.keys();
    for(const QString& key : std::as_const(listKey))
    {
        if(str.startsWith(key, Qt::CaseInsensitive))
        {
            str= str.remove(0, key.size());
            op= m_mapCardOp.value(key);
            return true;
        }
    }
    return false;
}

bool ParsingToolBox::readDeckName(QString& str, QString& name)
{
    if(readOpenParentheses(str))
    {
        int pos= str.indexOf(')');
        if(pos != -1)
        {
            name= str.left(pos);
            str= str.remove(0, pos + 1);
            return true;
        }
    }

    return false;
}

// Reads the position part of a card draw parameter, i.e. the characters up to
// the ',' or ']' separator (or the end of the string). The '|' (AtPosition)
// character may be followed by the position index.
bool ParsingToolBox::readDeckPosition(QString& str, Dice::DeckPosition& p, qint64& index)
{
    int stop= str.indexOf(',');
    int end= str.indexOf(']');
    int cut= -1;
    if(end >= 0)
        cut= (stop >= 0 && stop < end) ? stop : end;
    else
        cut= stop;
    if(cut < 0)
        cut= str.size();

    QString param= str.left(cut);
    str.remove(0, cut);

    if(param.isEmpty())
    {
        p= Dice::DeckPosition::TopDeck;
        return true;
    }

    p= m_deckPositionOperators.value(param.left(1), Dice::DeckPosition::TopDeck);

    if(p == Dice::DeckPosition::AtPosition)
    {
        param.remove(0, 1);
        qint64 posIndex= -1;
        if(readNumber(param, posIndex) && posIndex >= 0)
            index= posIndex;
    }

    return true;
}

// Reads an optional standalone position parameter, e.g. the [pos] part of a
// cut command. Returns false when the string does not start with '['.
bool ParsingToolBox::readDeckPositionParameter(QString& str, Dice::DeckPosition& p, qint64& index)
{
    if(!str.startsWith("["))
        return false;

    str.remove(0, 1);
    readDeckPosition(str, p, index);
    if(str.startsWith("]"))
        str.remove(0, 1);

    return true;
}

// Reads the replacement part of a card draw parameter, i.e. the characters up
// to the ']' separator (or the end of the string). The '|' (AtPosition)
// character may be followed by the replacement index.
bool ParsingToolBox::readDeckReplacement(QString& str, Dice::DeckReplacement& r, qint64& index)
{
    int end= str.indexOf(']');
    int cut= (end >= 0) ? end : str.size();

    QString param= str.left(cut);
    str.remove(0, cut);

    if(param.isEmpty())
    {
        r= Dice::DeckReplacement::None;
        return true;
    }

    r= m_deckReplacementOperators.value(param.left(1), Dice::DeckReplacement::None);

    if(r == Dice::DeckReplacement::AtPosition)
    {
        param.remove(0, 1);
        qint64 replIndex= -1;
        if(readNumber(param, replIndex) && replIndex >= 0)
            index= replIndex;
    }

    return true;
}

// Reads the full parameter block of a card draw: [position[,replacement]].
// Both parts are optional, the block itself is optional too.
bool ParsingToolBox::readParamaterForCardDraw(QString& str, Dice::DeckPosition& p, Dice::DeckReplacement& r,
                                              qint64& index)
{
    if(!str.startsWith("["))
        return false;
    str.remove(0, 1);

    readDeckPosition(str, p, index);
    if(str.startsWith(","))
        str.remove(0, 1);
    readDeckReplacement(str, r, index);

    if(str.startsWith("]"))
        str.remove(0, 1);

    return true;
}

bool ParsingToolBox::readCommand(QString& str, ExecutionNode*& node)
{
    if(m_commandList.contains(str))
    {
        if(str == QLatin1String("help"))
        {
            str= str.remove(0, QLatin1String("help").size());
            HelpNode* help= new HelpNode();
            if(!m_helpPath.isEmpty())
            {
                help->setHelpPath(m_helpPath);
            }
            node= help;
        }
        else if(str == QLatin1String("la"))
        {
            str= str.remove(0, QLatin1String("la").size());
            node= new ListAliasNode(m_aliasList);
        }
        return true;
    }
    return false;
}

/*bool ParsingToolBox::readDiceExpression(QString& str, ExecutionNode*& node)
{
    bool returnVal= false;

    ExecutionNode* next= nullptr;
    if(readDice(str, next))
    {
        ExecutionNode* latest= next;
        while(readOption(str, latest))
        {
            // guard against a cyclic "next" chain (corrupted tree)
            QSet<const ExecutionNode*> visited;
            visited.insert(latest);
            while(nullptr != latest->getNextNode() && !visited.contains(latest->getNextNode()))
            {
                latest= latest->getNextNode();
                visited.insert(latest);
            }
        }

        node= next;
        returnVal= true;
    }
    else
    {
        returnVal= false;
    }
    return returnVal;
}*/

bool ParsingToolBox::readOperator(QString& str, ExecutionNode* previous)
{
    bool result= false;
    if(str.isEmpty() || nullptr == previous)
    {
        return result;
    }

    Dice::ArithmeticOperator op;
    if(readArithmeticOperator(str, op))
    {
        ScalarOperatorNode* node= new ScalarOperatorNode();
        node->setArithmeticOperator(op);
        ExecutionNode* nodeExec= nullptr;
        bool card{false};
        if(readExpression(str, nodeExec, card))
        {
            node->setInternalNode(nodeExec);
            if(nullptr == nodeExec)
            {
                delete node;
                return result;
            }
            ExecutionNode* nodeExecOrChild= nodeExec;
            ExecutionNode* parent= nullptr;

            while((nullptr != nodeExecOrChild) && (node->getPriority() < nodeExecOrChild->getPriority()))
            {
                parent= nodeExecOrChild;
                nodeExecOrChild= nodeExecOrChild->getNextNode();
            }
            // management of operator priority
            if((nullptr != nodeExecOrChild) && (nodeExec != nodeExecOrChild))
            {
                // good 1 1 2 ; bad 1 0 4
                if(nodeExecOrChild->getPriority() >= node->getPriority())
                {
                    node->setNextNode(nodeExecOrChild);
                    parent->setNextNode(nullptr);
                }
            }
            else if(node->getPriority() >= nodeExec->getPriority())
            {
                node->setNextNode(nodeExec->getNextNode());
                nodeExec->setNextNode(nullptr);
            }

            // if(node->getPriority() > previous->getPriority() && previous->)

            previous->setNextNode(node);

            result= true;
        }
        else
        {
            delete node;
        }
    }
    else
    {
        while(readOption(str, previous))
        {
            previous= ParsingToolBox::getLeafNode(previous);
            result= true;
        }
    }
    return result;
}
bool ParsingToolBox::readFunction(QString& str, ExecutionNode*& node)
{
    for(const auto& kv : m_functionMap)
    {
        if(str.startsWith(kv.first))
        {
            str= str.remove(0, kv.first.size());
            switch(kv.second)
            {
            case REPEAT:
            {
                auto repeaterNode= new RepeaterNode();
                if(ParsingToolBox::readRepeaterArguments(repeaterNode, str))
                {
                    node= repeaterNode;
                }
            }
            break;
            case FLOOR:
            {
                auto roundNode= new RoundNode(RoundNode::FLOOR);
                if(ParsingToolBox::readRoundArguments(roundNode, str))
                {
                    node= roundNode;
                }
            }
            break;
            case CEIL:
            {
                auto roundNode= new RoundNode(RoundNode::CEIL);
                if(ParsingToolBox::readRoundArguments(roundNode, str))
                {
                    node= roundNode;
                }
            }
            break;
            case ROUND:
            {
                auto roundNode= new RoundNode(RoundNode::ROUND);
                if(ParsingToolBox::readRoundArguments(roundNode, str))
                {
                    node= roundNode;
                }
            }
            break;
            }
        }
    }

    if(node == nullptr)
        return false;
    return true;
}

bool ParsingToolBox::readNode(QString& str, ExecutionNode*& node)
{
    if(str.isEmpty())
        return false;

    QString key= str.at(0);
    if(m_nodeActionMap.contains(key))
    {
        JumpBackwardNode* jumpNode= new JumpBackwardNode();
        node= jumpNode;
        str= str.remove(0, 1);
        readOption(str, jumpNode);
        return true;
    }
    return false;
}

std::vector<ExecutionNode*> ParsingToolBox::readInstructionList(QString& str, bool global)
{
    if(str.isEmpty())
        return {};

    std::vector<ExecutionNode*> startNodes;

    bool readInstruction= true;
    while(readInstruction)
    {
        ExecutionNode* startNode= nullptr;
        bool card{false};
        bool keepParsing= readExpression(str, startNode, card);
        if(nullptr == startNode)
        {
            readInstruction= false;
            continue;
        }
        startNodes.push_back(startNode);
        auto latest= startNode;
        if(keepParsing)
        {
            latest= ParsingToolBox::getLeafNode(latest);
            keepParsing= !str.isEmpty();
            while(keepParsing)
            {
                auto before= str;
                ExecutionNode* node;
                if(readOperator(str, latest))
                {
                    latest= ParsingToolBox::getLeafNode(latest);
                }
                else if(card && readExpression(str, node, card)) // card node management
                {
                    latest->setNextNode(node);
                    latest= ParsingToolBox::getLeafNode(node);
                }
                keepParsing= (!str.isEmpty() && (before != str));
            }
        }
        if(!str.isEmpty() && readInstructionOperator(str[0]))
        {
            str= str.remove(0, 1);
        }
        else
        {
            QString result;
            QString comment;
            if(readComment(str, result, comment))
            {
                m_comment= result;
            }
            readInstruction= false;
        }
    }
    if(global)
        m_startNodes= startNodes;
    return startNodes;
}

