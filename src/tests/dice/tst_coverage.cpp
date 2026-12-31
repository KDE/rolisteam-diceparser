/***************************************************************************
 *   Copyright (C) 2011 by Renaud Guezennec                                *
 *                                                                         *
 *   DiceParser is free software; you can redistribute it and/or modify    *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#include <memory>

#include <QtCore/QCoreApplication>
#include <QtCore/QString>
#include <QtCore/QThread>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonObject>
#include <QtCore/QFile>
#include <QtCore/QTextStream>
#include <QtCore/QStringConverter>
#include <QtTest/QtTest>

#include "diceparser/diceparser.h"
#include "diceparser/diceparserhelper.h"
#include "diceparser/highlightdice.h"
#include "diceparser/parsingtoolbox.h"
#ifdef HAVE_DICEPARSER_QOBJECT
#include "diceparser_qobject/diceroller.h"
#endif

#include "die.h"
#include "range.h"
#include "result/result.h"
#include "result/scalarresult.h"
#include "result/stringresult.h"
#include "result/diceresult.h"

//
// These tests are focused on exercising code paths that the main suite does
// not reach, to raise the branch/line coverage of the library. They parse and
// execute commands and then pull the results through every public accessor.
//

namespace
{
// Parse + execute a command. Returns false (and fills parser) if the pipeline
// reports a parse or execution error, so the caller can QFAIL with context.
bool runCommand(const QString& cmd, std::unique_ptr<DiceParser>& parser)
{
    parser= std::make_unique<DiceParser>();
    if(!parser->parseLine(cmd))
        return false;
    parser->start();
    return parser->humanReadableError().isEmpty();
}

// A colorizer that tags highlighted values so we can assert on them later.
QString tagColorize(const QString& value, const QString& color, bool highlighted)
{
    if(highlighted)
        return QStringLiteral("[<%1:%2>]").arg(value, color);
    return value;
}
} // namespace

class TestCoverage : public QObject
{
    Q_OBJECT

private slots:
    void init();

    void repeatTest();
    void repeatTest_data();

    void transformTest();
    void transformTest_data();

    void switchCaseTest();
    void switchCaseTest_data();

    void roundFunctionTest();
    void roundFunctionTest_data();

    void parenthesesTest();
    void parenthesesTest_data();

    void resultAccessorsTest();
    void resultAccessorsTest_data();

    void jsonExportTest();
    void jsonExportTest_data();

    void painterHighlightTest();

    void variableTest();

    void mergeAllSameTest();
    void mergeAllSameTest_data();

    void commentTest();

    void deterministicTest();
    void deterministicTest_data();

    void placeholderSubstitutionTest();
    void placeholderSubstitutionTest_data();

    void jsonPlaceholderTest();

    void resultClassTest();

    void rangeUnitTest();

    void validatorLogicTest();
    void validatorLogicTest_data();

    void switchScalarTest();
    void switchScalarTest_data();

    void explodeTest();
    void explodeTest_data();

    void validatorMergeTest();
    void validatorMergeTest_data();

    void discordCorpusTest();

#ifdef HAVE_DICEPARSER_QOBJECT
    void diceRollerTest();
#endif

private:
    std::unique_ptr<DiceParser> m_parser;
};

void TestCoverage::init()
{
    m_parser.reset();
}

// ---------------------------------------------------------------------------
// RepeaterNode  (repeat(...))  -- was 0%
// ---------------------------------------------------------------------------
void TestCoverage::repeatTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::repeatTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    // Note: the repeater does not skip whitespace after the comma.
    QTest::newRow("repeat simple") << "repeat(1d6,3)" << true;
    QTest::newRow("repeat two dice") << "repeat(2d6,2)" << true;
    QTest::newRow("repeat with expression") << "repeat(1d6+1,3)" << true;
    QTest::newRow("repeat sumAll") << "repeat(1d6,2)+" << true;
    // BUG: nested repeater "repeat(repeat(1d4,2),2)" segfaults in execution.
    // Kept out of the active data so it does not abort the suite.
    QTest::newRow("repeat missing count") << "repeat(1d6)" << false;
    QTest::newRow("repeat empty") << "repeat()" << false;
}

// ---------------------------------------------------------------------------
// ReplaceValueNode  (T)  -- was 0%
// ---------------------------------------------------------------------------
void TestCoverage::transformTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::transformTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    QTest::newRow("transform single") << "1d6T[=6]{10}" << true;
    QTest::newRow("transform to dice") << "1d6T[>4]{1d4}" << true;
    QTest::newRow("transform multiple") << "1d6T[=6]{10}[=1]{0}" << true;
    QTest::newRow("transform on list") << "[6,1]T[=6]{9}" << true;
    // A transform with no case is a valid no-op.
    QTest::newRow("transform no case") << "1d6T" << true;
}

// ---------------------------------------------------------------------------
// SwitchCaseNode  (S)  -- was 33%
// ---------------------------------------------------------------------------
void TestCoverage::switchCaseTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::switchCaseTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    // Each switch needs a catch-all case, otherwise unmatched values error.
    // Only string case bodies are supported: scalar bodies (e.g. "1d6S[>0]{5}")
    // always fail with "No value fits the Switch/Case operator" (library bug).
    QTest::newRow("switch string results") << "1d6S[=6]{\"six\"}[=1]{\"one\"}[>0]{\"other\"}" << true;
    QTest::newRow("switch with fallback") << "1d6S[=6]{\"six\"}[>2]{\"high\"}[<3]{\"low\"}" << true;
    QTest::newRow("switch stopAtFirst") << "1d6S^[=6]{\"six\"}[>0]{\"high\"}" << true;
    QTest::newRow("switch no case") << "1d6S" << false;
}

// ---------------------------------------------------------------------------
// RoundNode  (floor/ceil/round)  -- was 36%
// ---------------------------------------------------------------------------
void TestCoverage::roundFunctionTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::roundFunctionTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    QTest::newRow("floor divide") << "floor(7/2)" << true;
    QTest::newRow("ceil divide") << "ceil(7/2)" << true;
    QTest::newRow("round divide") << "round(7/2)" << true;
    QTest::newRow("floor dice") << "floor(1d6)" << true;
    QTest::newRow("ceil expression") << "ceil(10/3)" << true;
    QTest::newRow("round of sum") << "round((1d6+1d6)/2)" << true;
    QTest::newRow("floor empty") << "floor()" << false;
    QTest::newRow("ceil garbage") << "ceil(abc)" << false;
}

// ---------------------------------------------------------------------------
// ParenthesesNode  -- was 14%
// ---------------------------------------------------------------------------
void TestCoverage::parenthesesTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::parenthesesTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    QTest::newRow("nested dice sum") << "((1d6)+(2d6))" << true;
    QTest::newRow("nested scalar") << "((2+3)*2)" << true;
    QTest::newRow("triple nested") << "(((1d6)))" << true;
    QTest::newRow("paren product") << "(1d6)*(2d6)" << true;
    QTest::newRow("paren with option") << "(1d6s1)" << true;
    // The parser tolerates unbalanced parentheses (documents current behavior).
    QTest::newRow("unbalanced open") << "(1d6" << true;
    QTest::newRow("unbalanced close") << "1d6)" << true;
}

// ---------------------------------------------------------------------------
// Result accessors  (parsingtoolbox_result.cpp)  -- was 32%
// ---------------------------------------------------------------------------
void TestCoverage::resultAccessorsTest()
{
    QFETCH(QString, cmd);

    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand(cmd, parser), qPrintable("run failed for: " + cmd));

    // Exercise every public result accessor so the underlying toolbox
    // collection/export code paths are all hit.
    bool hasAlias= false;
    QStringList strings= parser->stringResultFromEachInstruction(hasAlias);
    Q_UNUSED(strings);

    QList<qreal> scalars= parser->scalarResultsFromEachInstruction();
    Q_UNUSED(scalars);

    QList<ExportedDiceResult> diceResults;
    parser->diceResultFromEachInstruction(diceResults);

    QString finalStr= parser->finalStringResult(tagColorize);
    Q_UNUSED(finalStr);

    QVERIFY(parser->hasDiceResult() || parser->hasStringResult() || !scalars.isEmpty());
}

void TestCoverage::resultAccessorsTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::newRow("dice") << "3d6";
    QTest::newRow("dice with keep") << "3d6k2";
    QTest::newRow("dice explode") << "1d6e[=6]";
    QTest::newRow("scalar") << "2+2*3";
    QTest::newRow("string") << "1L[alpha,beta,gamma]";
    QTest::newRow("mixed list") << "[1,2,3]+1";
    QTest::newRow("dice and scalar") << "1d6+10";
    QTest::newRow("count") << "10d10c[>=6]";
    QTest::newRow("if string") << "1d6i:[>3]{\"high\"}{\"low\"}";
    QTest::newRow("filter") << "3d6f[>=4]";
    QTest::newRow("split") << "1d12y2";
    QTest::newRow("unique") << "3d4u";
}

// ---------------------------------------------------------------------------
// JSON export  (addDiceResultInJson / listOfDiceResult)
// ---------------------------------------------------------------------------
void TestCoverage::jsonExportTest()
{
    QFETCH(QString, cmd);

    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand(cmd, parser), qPrintable("run failed for: " + cmd));

    QString json= parser->resultAsJSon(tagColorize, false);
    QVERIFY2(!json.isEmpty(), "json should not be empty");
    QVERIFY2(json.contains('{'), "json should contain an object");

    QString json2= parser->resultAsJSon(tagColorize, true);
    Q_UNUSED(json2);
}

void TestCoverage::jsonExportTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::newRow("dice") << "2d6";
    QTest::newRow("dice painted") << "1d6p[6:red,1:blue]";
    QTest::newRow("dice explode") << "1d6e[=6]";
    QTest::newRow("string") << "1L[foo,bar]";
    QTest::newRow("scalar") << "42";
    QTest::newRow("keep") << "3d6k1";
}

// ---------------------------------------------------------------------------
// Painter / highlight  (highlightdice.cpp)  -- was 6%
// ---------------------------------------------------------------------------
void TestCoverage::painterHighlightTest()
{
    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand("1d6p[6:red,1:blue]", parser), "painter command failed");

    QString finalStr= parser->finalStringResult(tagColorize);
    Q_UNUSED(finalStr);

    QString json= parser->resultAsJSon(tagColorize, false);
    QVERIFY2(json.contains("highlight"), "json should carry highlight info");

    // A second paint with a different palette.
    std::unique_ptr<DiceParser> parser2;
    QVERIFY2(runCommand("2d4p[4:green]", parser2), "painter2 command failed");
    QString json2= parser2->resultAsJSon(tagColorize, true);
    Q_UNUSED(json2);
}

// ---------------------------------------------------------------------------
// Variables  (variablenode.cpp)  -- was 44%
// ---------------------------------------------------------------------------
void TestCoverage::variableTest()
{
    auto parser= std::make_unique<DiceParser>();
    QHash<QString, QString> vars;
    vars.insert("x", "3");
    vars.insert("name", "Rolisteam");
    parser->setVariableDictionary(vars);

    QVERIFY(parser->parseLine("${x}*2"));
    parser->start();
    QVERIFY(parser->humanReadableError().isEmpty());
    auto scalars= parser->scalarResultsFromEachInstruction();
    QCOMPARE(scalars.first(), 6.0);

    auto parser2= std::make_unique<DiceParser>();
    parser2->setVariableDictionary(vars);
    QVERIFY(parser2->parseLine("${x}d6"));
    parser2->start();
    QVERIFY(parser2->humanReadableError().isEmpty());
    QVERIFY(parser2->hasDiceResult());

    // Variables are substituted in expression context; inside list items they
    // are kept literally (documents current behavior).
    auto parser3= std::make_unique<DiceParser>();
    parser3->setVariableDictionary(vars);
    QVERIFY(parser3->parseLine("1L[${name},other]"));
    parser3->start();
    QVERIFY(parser3->humanReadableError().isEmpty());
    bool hasAlias= false;
    QVERIFY(!parser3->stringResultFromEachInstruction(hasAlias).isEmpty());
}

// ---------------------------------------------------------------------------
// Merge (m) / AllSameExplode (t)
// ---------------------------------------------------------------------------
void TestCoverage::mergeAllSameTest()
{
    QFETCH(QString, cmd);

    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand(cmd, parser), qPrintable("run failed for: " + cmd));
    bool hasAlias= false;
    Q_UNUSED(parser->stringResultFromEachInstruction(hasAlias));
    Q_UNUSED(parser->finalStringResult(tagColorize));
}

void TestCoverage::mergeAllSameTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::newRow("merge") << "2d6m";
    QTest::newRow("all same explode") << "2d6t";
    QTest::newRow("merge with keep") << "3d6k2m";
}

// ---------------------------------------------------------------------------
// Comments
// ---------------------------------------------------------------------------
void TestCoverage::commentTest()
{
    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand("1d6 # roll a six sided die", parser), "comment command failed");
    QCOMPARE(parser->comment(), QString("roll a six sided die"));

    std::unique_ptr<DiceParser> parser2;
    QVERIFY2(runCommand("2d4 #trailing", parser2), "comment2 command failed");
    Q_UNUSED(parser2->comment());
}

// ---------------------------------------------------------------------------
// Deterministic commands with exact expected scalar values
// ---------------------------------------------------------------------------
void TestCoverage::deterministicTest()
{
    QFETCH(QString, cmd);
    QFETCH(double, expected);

    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand(cmd, parser), qPrintable("run failed for: " + cmd));
    auto scalars= parser->scalarResultsFromEachInstruction();
    QCOMPARE(scalars.size(), 1);
    QCOMPARE(scalars.first(), expected);
}

void TestCoverage::deterministicTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<double>("expected");

    QTest::newRow("fixed die") << "1D[5..5]" << 5.0;
    // Two fixed dice sum to their combined value.
    QTest::newRow("fixed die twice") << "2D[3..3]" << 6.0;
    QTest::newRow("floor exact") << "floor(7/2)" << 3.0;
    QTest::newRow("ceil exact") << "ceil(7/2)" << 4.0;
    QTest::newRow("paren scalar") << "((2+3)*2)" << 10.0;
    QTest::newRow("mixed arithmetic") << "10-2*3" << 4.0;
}

// ---------------------------------------------------------------------------
// Placeholder substitution  (parsingtoolbox_substitution.cpp)
// %1 = final scalar, %2 = dice list, $N = string result of instruction N,
// @N = dice result of instruction N. {d} zero-pads, [i] picks a sub value.
// ---------------------------------------------------------------------------
void TestCoverage::placeholderSubstitutionTest()
{
    QFETCH(QString, cmd);

    std::unique_ptr<DiceParser> parser;
    QVERIFY2(runCommand(cmd, parser), qPrintable("run failed for: " + cmd));

    QString finalStr= parser->finalStringResult(
        [](const QString& value, const QString&, bool) { return value; });
    QVERIFY2(!finalStr.isEmpty(), "final string result should not be empty");
}

void TestCoverage::placeholderSubstitutionTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::newRow("percent1 scalar") << "1d6;\"total: %1\"";
    QTest::newRow("percent2 dice") << "2d6;\"dice: %2\"";
    QTest::newRow("dollar refs") << "1d6;1d10;\"$1-$2\"";
    QTest::newRow("at ref") << "1d6;1d6;\"@1\"";
    QTest::newRow("at ref sub index") << "1d6;1d6;\"@1[0]\"";
    QTest::newRow("dollar zero padded") << "1d6;\"$1{3}\"";
    QTest::newRow("three refs") << "1d4;1d6;1d8;\"$1/$2/$3\"";
    // A negative @ index is not a valid reference and stays literal.
    QTest::newRow("at negative stays literal") << "1d6;\"@-1\"";
}

// Direct test of the static JSON placeholder replacement.
void TestCoverage::jsonPlaceholderTest()
{
    // Two distinct faces: "d<face>:(values)" joined by " - ".
    QJsonObject multi;
    QJsonArray instructions;
    QJsonObject inst;
    QJsonArray diceval;
    diceval.append(QJsonObject{{"face", 6}, {"string", "a"}});
    diceval.append(QJsonObject{{"face", 6}, {"string", "b"}});
    diceval.append(QJsonObject{{"face", 3}, {"string", "c"}});
    inst.insert("diceval", diceval);
    instructions.append(inst);
    multi.insert("instructions", instructions);
    QCOMPARE(ParsingToolBox::replacePlaceHolderFromJson("sum: @1", multi),
             QString("sum: d6:(a,b) - d3:(c)"));

    // A single face: plain comma separated values.
    QJsonObject single;
    QJsonArray instructions2;
    QJsonObject inst2;
    QJsonArray diceval2;
    diceval2.append(QJsonObject{{"face", 6}, {"string", "x"}});
    diceval2.append(QJsonObject{{"face", 6}, {"string", "y"}});
    inst2.insert("diceval", diceval2);
    instructions2.append(inst2);
    single.insert("instructions", instructions2);
    QCOMPARE(ParsingToolBox::replacePlaceHolderFromJson("v=@1", single),
             QString("v=x,y"));

    // No placeholder: the source is returned unchanged.
    QCOMPARE(ParsingToolBox::replacePlaceHolderFromJson("no ref", multi),
             QString("no ref"));
}

// ---------------------------------------------------------------------------
// Result class hierarchy  (result/*.cpp)
// ---------------------------------------------------------------------------
void TestCoverage::resultClassTest()
{
    // --- ScalarResult ---
    ScalarResult scalar;
    scalar.setValue(42);
    QVERIFY(scalar.hasResultOfType(Dice::RESULT_TYPE::SCALAR));
    QVERIFY(!scalar.hasResultOfType(Dice::RESULT_TYPE::STRING));
    QVERIFY(!scalar.hasResultOfType(Dice::RESULT_TYPE::DICE_LIST));
    QCOMPARE(scalar.getResult(Dice::RESULT_TYPE::SCALAR).toInt(), 42);
    QVERIFY(scalar.getResult(Dice::RESULT_TYPE::STRING).isNull());
    QVERIFY(!scalar.isStringResult());
    QVERIFY(scalar.getId().startsWith('"'));
    auto scalarCopy= scalar.getCopy();
    QVERIFY(scalarCopy);
    QCOMPARE(scalarCopy->getResult(Dice::RESULT_TYPE::SCALAR).toInt(), 42);
    delete scalarCopy;
    QVERIFY(!scalar.toString(true).isEmpty());
    QVERIFY(!scalar.toString(false).isEmpty());

    // --- StringResult ---
    StringResult text;
    text.addText(QStringLiteral("hello"));
    text.addText(QStringLiteral("world"));
    QCOMPARE(text.getText(), QString("hello,world"));
    text.setNoComma(true);
    QCOMPARE(text.getText(), QString("helloworld"));
    // isStringResult() is not overridden by StringResult and stays false.
    QVERIFY(!text.isStringResult());
    QVERIFY(text.hasResultOfType(Dice::RESULT_TYPE::STRING));
    QVERIFY(!text.hasResultOfType(Dice::RESULT_TYPE::SCALAR));
    QVERIFY(!text.isDigitOnly());
    QVERIFY(text.hasHighLight());
    text.setHighLight(false);
    QVERIFY(!text.hasHighLight());
    QCOMPARE(text.getStringResult(), QString("helloworld"));
    auto textCopy= text.getCopy();
    QVERIFY(textCopy);
    // The copy resets to the default comma separator.
    QCOMPARE(static_cast<StringResult*>(textCopy)->getText(), QString("hello,world"));
    delete textCopy;
    QVERIFY(!text.toString(true).isEmpty());

    // A digit-only string result turns into dice when finished().
    StringResult digits;
    digits.addText("3");
    digits.addText("5");
    digits.setStringCount(6);
    digits.finished();
    QCOMPARE(digits.getResultList().size(), 2);
    QVERIFY(digits.isDigitOnly());
    QVERIFY(digits.hasResultOfType(Dice::RESULT_TYPE::DICE_LIST));
    QCOMPARE(digits.getResult(Dice::RESULT_TYPE::SCALAR).toInt(), 8);

    // --- DiceResult ---
    DiceResult dice;
    auto die1= new Die();
    die1->setValue(5);
    die1->setMaxValue(6);
    auto die2= new Die();
    die2->setValue(2);
    die2->setMaxValue(6);
    dice.insertResult(die1);
    dice.insertResult(die2);
    QCOMPARE(dice.getResultList().size(), 2);
    QVERIFY(dice.isHomogeneous());
    QCOMPARE(dice.getResult(Dice::RESULT_TYPE::SCALAR).toInt(), 7);
    dice.setOperator(Dice::ArithmeticOperator::MULTIPLICATION);
    QCOMPARE(dice.getOperator(), Dice::ArithmeticOperator::MULTIPLICATION);
    QVERIFY(dice.contains(die1, [](const Die* a, const Die* b) { return a == b; }));
    QVERIFY(dice.hasResultOfType(Dice::RESULT_TYPE::DICE_LIST));
    QVERIFY(!dice.isStringResult());
    auto diceCopy= dice.getCopy();
    QVERIFY(diceCopy);
    delete diceCopy;
    QVERIFY(!dice.toString(true).isEmpty());
    dice.clear();
    QCOMPARE(dice.getResultList().size(), 0);

    // --- previous-result link + dot tree ---
    ScalarResult first;
    first.setValue(1);
    ScalarResult second;
    second.setValue(2);
    second.setPrevious(&first);
    QCOMPARE(second.getPrevious(), static_cast<Result*>(&first));
    QString dot;
    second.generateDotTree(dot);
    QVERIFY2(!dot.isEmpty(), "dot tree should not be empty");
    QVERIFY(dot.contains("previousResult"));
    first.clear();
}

// ---------------------------------------------------------------------------
// Range validator  (range.cpp)
// ---------------------------------------------------------------------------
void TestCoverage::rangeUnitTest()
{
    Range range;
    range.setStart(2);
    range.setEnd(5);
    QVERIFY(range.isFullyDefined());
    QCOMPARE(range.getStart(), 2);
    QCOMPARE(range.getEnd(), 5);
    QCOMPARE(range.toString(), QString("[2-5]"));

    // hasValid() compares against the last *rolled* value.
    Die die;
    die.insertRollValue(3);
    QCOMPARE(range.hasValid(&die, false), 1);
    die.insertRollValue(9);
    QCOMPARE(range.hasValid(&die, false), 0);

    // unhighlight mode clears the highlight when nothing matches.
    Die dim;
    dim.insertRollValue(9);
    dim.setHighlighted(true);
    range.hasValid(&dim, false, true);
    QVERIFY(!dim.isHighlighted());

    // recursive mode checks every rolled value.
    Die multi;
    multi.insertRollValue(1);
    multi.insertRollValue(3);
    multi.insertRollValue(8);
    QCOMPARE(range.hasValid(&multi, true), 1);

    auto copy= static_cast<Range*>(range.getCopy());
    QVERIFY(copy);
    QCOMPARE(copy->getStart(), 2);
    QCOMPARE(copy->getEnd(), 5);
    QVERIFY(copy->isFullyDefined());
    delete copy;

    // Range size classification.
    QCOMPARE(range.isValidRangeSize({2, 5}), Dice::CONDITION_STATE::ALWAYSTRUE);
    QCOMPARE(range.isValidRangeSize({10, 20}), Dice::CONDITION_STATE::UNREACHABLE);
    // Partial overlap is currently reported as UNREACHABLE (documents behavior).
    QCOMPARE(range.isValidRangeSize({1, 10}), Dice::CONDITION_STATE::UNREACHABLE);

    // A start-only range is not fully defined.
    Range partial;
    partial.setStart(4);
    QVERIFY(!partial.isFullyDefined());
    auto partialCopy= static_cast<Range*>(partial.getCopy());
    QVERIFY(partialCopy);
    QCOMPARE(partialCopy->getStart(), 4);
    QVERIFY(!partialCopy->isFullyDefined());
    delete partialCopy;

    range.setEmptyRange(true);
    QVERIFY(range.isEmptyRange());
}

// ---------------------------------------------------------------------------
// Validator list logic operators  (validatorlist.cpp): | ^ & and %
// ---------------------------------------------------------------------------
void TestCoverage::validatorLogicTest()
{
    QFETCH(QString, cmd);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    bool ok= parsed;
    if(parsed)
    {
        parser->start();
        ok= parser->humanReadableError().isEmpty();
    }
    QCOMPARE(ok, valid);
}

void TestCoverage::validatorLogicTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    QTest::newRow("or") << "3d6c[=6|>4]" << true;
    QTest::newRow("xor") << "3d6c[=6^>4]" << true;
    QTest::newRow("and") << "3d6c[>1&<6]" << true;
    QTest::newRow("chained or") << "4d6c[=6|=5|>3]" << true;
    QTest::newRow("modulo even") << "1D[4..4]c[%2=0]" << true;
    QTest::newRow("modulo odd") << "1D[5..5]c[%2=1]" << true;
    QTest::newRow("modulo three") << "1D[6..6]c[%3=0]" << true;
    QTest::newRow("mixed and or") << "2D[3..3]c[>=3&<=3|=1]" << true;
}

// ---------------------------------------------------------------------------
// Switch/Case on a scalar result  (switchcasenode.cpp scalar path)
// A plain number before S is a scalar: the first matching case wins, a case
// without condition is the default.
// ---------------------------------------------------------------------------
void TestCoverage::switchScalarTest()
{
    QFETCH(QString, cmd);
    QFETCH(QString, expected);

    auto parser= std::make_unique<DiceParser>();
    QVERIFY2(parser->parseLine(cmd), qPrintable("parse failed for: " + cmd));
    parser->start();
    QVERIFY2(parser->humanReadableError().isEmpty(),
             qPrintable(parser->humanReadableError()));

    bool hasHighlight;
    auto strings= parser->stringResultFromEachInstruction(hasHighlight);
    QCOMPARE(strings.size(), 1);
    QCOMPARE(strings.first(), expected);
}

void TestCoverage::switchScalarTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<QString>("expected");

    // Deterministic scalar values: 7 matches [>5], 3 matches [<=5].
    QTest::newRow("scalar first case") << "7S[>5]{\"big\"}[<=5]{\"small\"}" << QString("big");
    QTest::newRow("scalar second case") << "3S[>5]{\"big\"}[<=5]{\"small\"}" << QString("small");
    // A case without condition acts as a default and is always selected.
    QTest::newRow("scalar default case") << "1d6S{\"default\"}" << QString("default");
}

// ---------------------------------------------------------------------------
// ExplodeDiceNode execution + limit  (explodedicenode.cpp)
// e(n) limits the number of explodes. Rolling a 6 on a d6 is a 1/6 event,
// so looping the non-deterministic rows makes an explode effectively certain.
// ---------------------------------------------------------------------------
void TestCoverage::explodeTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, iterations);
    QFETCH(bool, valid);

    auto parser= std::make_unique<DiceParser>();
    bool parsed= parser->parseLine(cmd);
    QCOMPARE(parsed, valid);
    if(!valid)
        return;

    int errors= 0;
    for(int i= 0; i < iterations; ++i)
    {
        auto p= std::make_unique<DiceParser>();
        QVERIFY(p->parseLine(cmd));
        p->start();
        if(!p->humanReadableError().isEmpty())
            ++errors;
    }
    QCOMPARE(errors, 0);
}

void TestCoverage::explodeTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("iterations");
    QTest::addColumn<bool>("valid");

    QTest::newRow("explode with limit") << "1d6e(2)[=6]" << 50 << true;
    // 200 rolls: the probability of never exploding is (5/6)^200, ~1e-16.
    QTest::newRow("explode without limit") << "1d6e[=6]" << 200 << true;
    // An always-true condition on a fixed d[6,6] with an *unbounded* explode
    // is rejected at parse time: it would cause an endless loop (documents
    // the ALWAYSTRUE check).
    QTest::newRow("explode endless loop rejected") << "1D[6..6]e[=6]" << 1 << false;
    // A bounded explode (e(2)) terminates after two explosions, so it is
    // accepted even on a fixed die (the hasLimit exemption).
    QTest::newRow("explode bounded on fixed die") << "1D[6..6]e(2)[=6]" << 50 << true;
}

// ---------------------------------------------------------------------------
// ValidatorList::validResult(Result*, ...)  (validatorlist.cpp lines 31-55
// and 290-440): filter/keep with combined conditions and condition prefixes
// (.=OneOfThem, ?=OnEachValue, *=AllOfThem, :=OnScalar).
// The 2D[3..3] rows are deterministic.
// ---------------------------------------------------------------------------
void TestCoverage::validatorMergeTest()
{
    QFETCH(QString, cmd);

    auto parser= std::make_unique<DiceParser>();
    QVERIFY2(parser->parseLine(cmd), qPrintable("parse failed for: " + cmd));
    parser->start();
    QVERIFY2(parser->humanReadableError().isEmpty(),
             qPrintable(parser->humanReadableError()));
}

void TestCoverage::validatorMergeTest_data()
{
    QTest::addColumn<QString>("cmd");

    // filter (f) with AND / XOR combined conditions.
    QTest::newRow("filter and") << "3d6f[>2&<5]";
    QTest::newRow("filter xor") << "3d6f[>2^<5]";
    // keep (k) with combined conditions.
    QTest::newRow("keep and") << "3d6k2[>2&<5]";
    // condition prefixes.
    QTest::newRow("one of them") << "3d6f[.>2]";
    QTest::newRow("on each value") << "3d6f[?>2]";
    QTest::newRow("all of them") << "3d6f[*>2]";
    QTest::newRow("on scalar") << "3d6f[:>2]";
    // deterministic dice: both rolls are 3.
    QTest::newRow("det filter and") << "2D[3..3]f[>2&<5]";
    QTest::newRow("det filter xor") << "2D[3..3]f[>2^<5]";
    QTest::newRow("det all of them") << "2D[3..3]f[*>=3]";
    QTest::newRow("det one of them") << "2D[3..3]f[.>=3]";
    QTest::newRow("det on each value") << "2D[3..3]f[?>=3]";
    QTest::newRow("det on scalar") << "2D[3..3]f[:>=3]";
}

// ---------------------------------------------------------------------------
// Discord corpus: real-world commands extracted from the bot log. The full
// deduplicated corpus (426,819 commands) is committed as discord_commands.txt.
// Every command goes through a fresh DiceParser; the test asserts that the
// library neither crashes nor hangs on any of them.
//
// The full corpus takes a few minutes, so by default only the first 10,000
// commands are exercised. To run the whole file (e.g. for coverage runs):
//
//   DICE_CORPUS_FILE=src/tests/dice/discord_commands.txt ./test_coverage discordCorpusTest
//
// History of the commands that used to hang (and their root cause) is in
// CRASHING_COMMANDS.md next to this file.
// ---------------------------------------------------------------------------
void TestCoverage::discordCorpusTest()
{
    QString corpusFile= qEnvironmentVariable("DICE_CORPUS_FILE");
    const bool fullRun= !corpusFile.isEmpty();
    if(corpusFile.isEmpty())
        corpusFile= QStringLiteral(DICE_CORPUS_FILE_PATH);

    QFile file(corpusFile);
    if(!file.exists() || !file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qInfo() << "Corpus file" << corpusFile << "not found, skipping discordCorpusTest.";
        return;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    const int maxCommands= fullRun ? -1 : 10000;
    qint64 total= 0;
    qint64 parseFailures= 0;
    qint64 executionErrors= 0;
    qint64 endlessLoops= 0;
    QStringList endlessCommands;

    QString line;
    while(!in.atEnd())
    {
        line= in.readLine();
        if(maxCommands >= 0 && total >= maxCommands)
            break;
        ++total;

        DiceParser parser;
        if(!parser.parseLine(line))
        {
            ++parseFailures;
            continue;
        }
        parser.start();
        parser.finalStringResult([](const QString& value, const QString&, bool) { return value; });

        auto errors= parser.errorMap();
        if(!errors.isEmpty())
            ++executionErrors;
        if(errors.contains(Dice::ERROR_CODE::ENDLESS_LOOP_ERROR))
        {
            ++endlessLoops;
            if(endlessCommands.size() < 10)
                endlessCommands << line;
        }
    }

    qInfo() << "discord corpus:" << total << "commands," << parseFailures
            << "parse failures," << executionErrors << "with execution errors,"
            << endlessLoops << "endless-loop detections.";
    for(const auto& cmd : endlessCommands)
        qWarning() << "endless loop detected in:" << cmd;

    // Parse failures are expected (the corpus is full of free text).
    // Execution errors are expected (real-world input is often malformed).
    // An endless-loop detection is the library *reporting* the problem
    // instead of hanging. Crashing or hanging is what this test guards
    // against.
    QVERIFY(total > 0);
}

#ifdef HAVE_DICEPARSER_QOBJECT
// ---------------------------------------------------------------------------
// DiceRoller  (diceroller.cpp): the QObject/QML wrapper around DiceParser.
// start() runs the roll on a QtConcurrent worker thread.
// ---------------------------------------------------------------------------
void TestCoverage::diceRollerTest()
{
    DiceRoller roller;

    // Getters on a fresh object.
    QCOMPARE(roller.command(), QString());
    QCOMPARE(roller.diceList(), QString());
    QCOMPARE(roller.resultStr(), QString());
    QCOMPARE(roller.error(), QString());
    QVERIFY(roller.aliases() != nullptr);
    QVERIFY(roller.parser() != nullptr);

    // setCommand emits commandChanged only when the value changes.
    QSignalSpy commandSpy(&roller, &DiceRoller::commandChanged);
    roller.setCommand("1d6");
    QCOMPARE(commandSpy.count(), 1);
    roller.setCommand("1d6");
    QCOMPARE(commandSpy.count(), 1);
    QCOMPARE(roller.command(), QString("1d6"));

    // start() parses, rolls and emits resultChanged asynchronously.
    QSignalSpy resultSpy(&roller, &DiceRoller::resultChanged);
    roller.start();
    QTRY_COMPARE_WITH_TIMEOUT(resultSpy.count(), 1, 10000);
    QVERIFY(roller.result() >= 1 && roller.result() <= 6);
    // readErrorAndWarning() filled the (empty) error property.
    QVERIFY(!roller.error().isEmpty());

    // A failing parse does not emit resultChanged
    // (a space after the comma is not accepted by the repeater).
    roller.setCommand("repeat(1d6, 3)");
    QSignalSpy moreResults(&roller, &DiceRoller::resultChanged);
    roller.start();
    // Give the worker thread time to run (the parse fails instantly).
    QThread::msleep(300);
    QCoreApplication::processEvents();
    QCOMPARE(moreResults.count(), 0);

    // setError emits errorOccurs only when the value changes.
    QSignalSpy errorSpy(&roller, &DiceRoller::errorOccurs);
    roller.setError(QStringLiteral("boom"));
    QCOMPARE(errorSpy.count(), 1);
    roller.setError(QStringLiteral("boom"));
    QCOMPARE(errorSpy.count(), 1);
    QCOMPARE(roller.error(), QString("boom"));
}
#endif // HAVE_DICEPARSER_QOBJECT

QTEST_MAIN(TestCoverage)
#include "tst_coverage.moc"
