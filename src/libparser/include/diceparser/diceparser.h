// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef DICEPARSER_H
#define DICEPARSER_H

#include <QJsonObject>
#include <QMap>
#include <QString>
#include <QVariant>
#include <memory>
#include <vector>

#include <diceparser/diceparser_global.h>

#include <diceparser/diceparserhelper.h>
#include <diceparser/highlightdice.h>

#include "directaccessdatastructure.h"

class ExplodeDiceNode;
class ParsingToolBox;
class DiceRollerNode;
class DiceAlias;
class ExecutionNode;
/**
 * @page DiceParser Dice Parser
 *
 * @section Intro Introduction
 * Diceparser is the software component dedicated to compute dice command in rolisteam.<br/>
 *
 * @section grammar The Grammar
 *
 * The grammar is described in Readme.md
 */

/**
 * @brief The DiceParser class facade class, it receives a command and return a DiceResult class (not yet implemented).
 */
class DICEPARSER_EXPORT DiceParser
{
public:
    /**
     * @brief DiceParser default constructor
     */
    DiceParser();
    /**
     * @brief ~DiceParser
     */
    virtual ~DiceParser();

    // Command process methods
    /**
     * @brief parseLine, method to call for starting the dice roll. It will parse the command and run the execution
     * tree.
     * @param str dice command
     * @return bool every thing is fine or not
     */
    bool parseLine(QString str, bool allowAlias= true);
    void start();
    void cleanAll();

    // debug
    void writeDownDotTree(const QString& filepath);
    QString dumpObjectTree();

    // control methods
    bool hasIntegerResultNotInFirst() const;
    bool hasDiceResult() const;
    bool hasStringResult() const;
    bool hasSeparator() const;

    // alias management
    const QList<DiceAlias*>& constAliases() const;
    QList<DiceAlias*>* aliases() const;
    void cleanAliases();
    void insertAlias(DiceAlias*, int);
    QString convertAlias(const QString& cmd) const;

    QStringList allFirstResultAsString(bool& hasAlias);
    QStringList getAllDiceResult(bool& hasAlias);
    // Accessors
    int startNodeCount() const;
    QList<qreal> scalarResultsFromEachInstruction() const;
    QStringList stringResultFromEachInstruction(bool& hasAlias) const;
    void diceResultFromEachInstruction(QList<ExportedDiceResult>& resultList) const;
    QString finalStringResult(std::function<QString(const QString&, const QString&, bool)> colorize) const;

    QString diceCommand() const;
    QMap<Dice::ERROR_CODE, QString> errorMap() const;
    QString comment() const;
    QString humanReadableWarning() const;
    QString humanReadableError() const;
    QString resultAsJSon(std::function<QString(const QString&, const QString&, bool)> colorize,
                         bool removeUnhighligthed= false) const;

    //    QStringList stringResult() const;
    //    QStringList allDiceResult(bool& hasAlias) const;
    //    void lastDiceResult(QList<ExportedDiceResult>& diceValues, bool& homogeneous) const;

    // setters
    void setPathToHelp(QString l);
    void setVariableDictionary(const QHash<QString, QString>& variables);
    void setComment(const QString& comment);
    void setDeckDict(const OrderedKeyValue<QString, QStringList>& deckDict);

private:
    bool readBlocInstruction(QString& str, ExecutionNode*& resultnode);

private:
    std::unique_ptr<ParsingToolBox> m_parsingToolbox;
    QString m_command;
};

#endif // DICEPARSER_H
