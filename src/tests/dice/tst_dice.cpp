// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include <QtCore/QCoreApplication>
#include <QtCore/QJsonDocument>
#include <QtCore/QString>
#include <QtTest/QtTest>

#include <algorithm>
#include <numeric>

#include "diceparser/dicealias.h"
#include "diceparser/diceparser.h"
#include "diceparser/diceparserhelper.h"
#include "die.h"

// node
#include "booleancondition.h"
#include "diceparser/parsingtoolbox.h"
//#include "node/bind.h"
#include "node/countexecutenode.h"
#include "node/explodedicenode.h"
#include "node/filternode.h"
//#include "node/groupnode.h"
#include "node/ifnode.h"
//#include "node/jumpbackwardnode.h"
#include "node/keepdiceexecnode.h"
#include "node/numbernode.h"
#include "node/occurencecountnode.h"
#include "node/rerolldicenode.h"
#include "node/sortresult.h"
#include "node/splitnode.h"
#include "node/stringnode.h"
#include "node/switchcasenode.h"
#include "node/uniquenode.h"
#include "node/valueslistnode.h"
#include "operationcondition.h"
#include "result/stringresult.h"
#include "testnode.h"
#include "validatorlist.h"

void makeResult(DiceResult& result, const QList<int>& values, const QList<int>& subvalues= QList<int>(),
                int base= 1, int max= 10)
{
    int i= 0;
    for(int val : values)
    {
        auto die= new Die();
        die->setBase(base);
        die->setMaxValue(max);
        die->insertRollValue(val);
        if(i == 0 && !subvalues.empty())
        {
            for(int sval : subvalues)
            {
                die->insertRollValue(sval);
            }
        }
        result.insertResult(die);
        ++i;
    }
}

void makeResultExplode(DiceResult& result, const QList<int>& values)
{
    auto die= new Die();
    die->setBase(1);
    die->setMaxValue(10);
    for(int val : values)
    {
        die->insertRollValue(val);
    }
    result.insertResult(die);
}

ValidatorList* makeValidator(QList<int> number, Dice::CompareOperator op,
                             QList<Dice::LogicOperation> vector= QList<Dice::LogicOperation>())
{
    ValidatorList* list= new ValidatorList();
    QList<Validator*> validList;
    for(auto num : number)
    {
        BooleanCondition* validator= new BooleanCondition();
        NumberNode* node= new NumberNode();
        node->setNumber(num);
        validator->setValueNode(node);
        validator->setOperator(op);
        validList.append(validator);
    }
    list->setValidators(validList);
    if(!vector.isEmpty())
        list->setOperationList(vector);
    return list;
}

class TestDice : public QObject
{
    Q_OBJECT

public:
    TestDice();

private slots:
    void init();
    void getAndSetTest();

    void validatorListTest();
    void validatorListTest_data();

    void diceRollD10Test();
    void diceRollD20Test();
    void commandEndlessLoop();

    void mathPriority();
    void mathPriority_data();

    void commandsTest();
    void commandsTest_data();

    void rangedCommandsTest();
    void rangedCommandsTest_data();

    void dangerousCommandsTest();
    void dangerousCommandsTest_data();

    void wrongCommandsTest();
    void wrongCommandsTest_data();

    void wrongCommandsExecutionTimeTest();
    void scopeDF();
    void scopeDF_data();

    void severalInstruction();
    void testAlias();
    void testAlias_data();
    void cleanupTestCase();

    void keepTest();
    void keepTest_data();

    void sortTest();
    void sortTest_data();

    void countTest();
    void countTest_data();

    void rerollTest();
    void rerollTest_data();

    void explodeTest();
    void explodeTest_data();

    void rerollUntilTest();
    void rerollUntilTest_data();

    void rerollAddTest();
    void rerollAddTest_data();

    void mergeTest();
    void mergeTest_data();

    void ifTest();
    void ifTest_data();

    void ifCommandTest();
    void ifCommandTest_data();

    void paintTest();
    void paintTest_data();

    void filterTest();
    void filterTest_data();

    void uniqueTest();
    void uniqueTest_data();

    void spreadTest();
    void spreadTest_data();

    void groupTest();
    void groupTest_data();

    void bindTest();
    void bindTest_data();

    void occurenceTest();
    void occurenceTest_data();

    void operatoionConditionValidatorTest();

    void switchCaseTest();
    void switchCaseTest_data();

    void switchCaseCommandTest();
    void switchCaseCommandTest_data();

    void switchCaseVariableMacroTest();

    void nestedSwitchCaseTest();
    void nestedSwitchCaseTest_data();

    void nestedHuntCommandTest();

    void countAfterVariableTest();

    void deterministTest();
    void deterministTest_data();

    void listValueWithOption();
    void listValueWithOption_data();

    void stringNewlineTest();
    void stringNewlineTest_data();

    void backwardJumpTargetsNearestPoolTest();
    void backwardJumpWithParenthesesTest();

    void ifScalarBranchRunsOnceTest();
    void ifScalarBranchRunsOnceTest_data();

private:
    std::unique_ptr<Die> m_die;
    std::unique_ptr<DiceParser> m_diceParser;
    std::unique_ptr<ParsingToolBox> m_parsingToolBox;
};

TestDice::TestDice() {}

void TestDice::init()
{
    m_die.reset(new Die());
    m_diceParser.reset(new DiceParser());
    m_parsingToolBox.reset(new ParsingToolBox());
}

void TestDice::getAndSetTest()
{
    for(unsigned int i= 0; i < 2000; i++)
    {
        m_die->setMaxValue(i);
        QVERIFY(m_die->getMaxValue() == i);
    }

    m_die->setSelected(true);
    QVERIFY(m_die->isSelected() == true);

    m_die->setSelected(false);
    QVERIFY(m_die->isSelected() == false);
}

void TestDice::validatorListTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, result);

    auto parsing= m_diceParser->parseLine(cmd);
    QVERIFY2(parsing, "parsing");

    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");

    auto resultCmd= m_diceParser->scalarResultsFromEachInstruction();

    QCOMPARE(resultCmd.size(), 1);

    QCOMPARE(resultCmd.first(), result);
}

void TestDice::validatorListTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("result");

    QTest::addRow("cmd1") << "2d[6..6]c6" << 2;
    QTest::addRow("cmd2") << "[6,2]c[:>6&%2=0]" << 2;
    QTest::addRow("cmd3") << "[6,1,1]c[=6|=1]" << 3;
}

void TestDice::diceRollD10Test()
{
    m_die->setMaxValue(10);
    for(int i= 0; i < 2000; i++)
    {
        m_die->roll(false);
        QVERIFY(m_die->getValue() > 0);
        QVERIFY(m_die->getValue() < 11);
    }
}
void TestDice::diceRollD20Test()
{
    m_die->setMaxValue(20);
    for(int i= 0; i < 2000; i++)
    {
        m_die->roll(false);
        QVERIFY(m_die->getValue() > 0);
        QVERIFY(m_die->getValue() < 21);
    }
}

void TestDice::commandEndlessLoop()
{
    bool a= m_diceParser->parseLine("1D10e[>0]");
    QVERIFY(!a);
}

void TestDice::commandsTest()
{
    QFETCH(QString, cmd);

    bool a= m_diceParser->parseLine(cmd);
    QVERIFY2(a, "parsing");

    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
             QString("Error: %1 - %2").arg(m_diceParser->humanReadableError(), cmd).toStdString().c_str());
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");
}

void TestDice::commandsTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::addRow("cmd1") << "1L[cheminée,chocolat,épée,arc,chute de pierre]";
    QTest::addRow("cmd2") << "10d10c[>=6]-@c[=1]";
    QTest::addRow("cmd3") << "10d10c[>=6]-@c[=1]-@c[=1]";
    QTest::addRow("cmd4") << "10d10c[>6]+@c[=10]";
    QTest::addRow("cmd5") << "1+1D10";
    QTest::addRow("cmd6") << "3d10c[>=5]";
    QTest::addRow("cmd7") << "1+(4*3)D10";
    QTest::addRow("cmd8") << "2+4/4";
    QTest::addRow("cmd9") << "2D10*2D20*8";
    QTest::addRow("cmd10") << "1+(4*3)D10";
    QTest::addRow("cmd11") << "(4D6)D10";
    QTest::addRow("cmd12") << "1D100a[>=95]a[>=96]a[>=97]a[>=98]a[>=99]e[>=100]";
    QTest::addRow("cmd13") << "3D100";
    // QTest::addRow("cmd14") << "4K3";

    QTest::addRow("cmd15") << "10D10e[>=6]sc[>=6]";
    QTest::addRow("cmd16") << "10D10e10s";
    QTest::addRow("cmd17") << "10D10s";
    QTest::addRow("cmd18") << "15D10e10c[8..10]";
    QTest::addRow("cmd19") << "10d10e10";
    QTest::addRow("cmd30") << "(4+4)**4";
    QTest::addRow("cmd31") << "(1d20+20)*7/10";
    QTest::addRow("cmd32") << "20*7/10";
    QTest::addRow("cmd33") << "1D8+2D6+7";
    QTest::addRow("cmd34") << "D25";
    QTest::addRow("cmd35") << "1L[tete[10],ventre[50],jambe[40]]";
    QTest::addRow("cmd36") << "2d6c[%2=0]";
    QTest::addRow("cmd37") << "D25+D10";
    QTest::addRow("cmd38") << "D25;D10";
    QTest::addRow("cmd39") << "8+8+8";
    QTest::addRow("cmd40") << "1D20-88";
    QTest::addRow("cmd41") << "100*1D20*2D6";
    QTest::addRow("cmd42") << "2D6 # two 6sided dice";
    QTest::addRow("cmd43") << "100/28*3";
    QTest::addRow("cmd44") << "100/8";
    QTest::addRow("cmd45") << "100*3*8";
    QTest::addRow("cmd46") << "help";
    QTest::addRow("cmd47") << "la";
    QTest::addRow("cmd48") << "10D10c[<2|>7]";
    QTest::addRow("cmd49") << "10D6c[=2|=4|=6]";
    QTest::addRow("cmd50") << "10D10e[=1|=10]k4";
    QTest::addRow("cmd51") << "1L[tete,bras droit,bras gauche,jambe droite,jambe "
                              "gauche,ventre[6..7],buste[8..10]]";
    // QTest::addRow("cmd52") << "10+10s";
    QTest::addRow("cmd53") << "1d6e6;1d4e4mk1";
    QTest::addRow("cmd54") << "1d6e6;1d4e4mk1";
    QTest::addRow("cmd55") << "400D20/400000";
    QTest::addRow("cmd56") << "1d100e[>=95]i[<5]{-1d100e95}";
    QTest::addRow("cmd57") << "100*3*8";
    QTest::addRow("cmd58") << "1d100i[<70]{1d10i[=10]{1d100i[<70]{1d10e10}}}";
    QTest::addRow("cmd59") << "10d6c[<2|>5]";
    QTest::addRow("cmd60") << "5-5*5+5";
    QTest::addRow("cmd61") << "((3+4)*2)d6";
    QTest::addRow("cmd62") << "4d6i[=6]{+1d6}";
    QTest::addRow("cmd63") << "10d[-8..-1]";
    QTest::addRow("cmd64") << "4d6e6i[=4]{-4}+2";
    QTest::addRow("cmd65") << "4d6e6f[!=4]+2";
    QTest::addRow("cmd66") << "5d10g10";
    QTest::addRow("cmd67") << "4d6p[4:blue]c[>=4];1d6p[1:#FFFFFF]c6-@c1;1d6p[1:#"
                              "FF0000]c[>=4]+@c6-@c1";
    QTest::addRow("cmd68") << "10d[0..9]";
    QTest::addRow("cmd69") << "1d8e8;1d6e6mk1+2";
    QTest::addRow("cmd70") << "3d100g50";
    QTest::addRow("cmd71") << "3d100g33";
    QTest::addRow("cmd72") << "3d100g5";
    QTest::addRow("cmd73") << "3d100g40";
    QTest::addRow("cmd74") << "2d10k1+2d10k1+2d10k1";
    QTest::addRow("cmd75") << "2d10k1-2d10k1-2d10k1";
    QTest::addRow("cmd76") << "(2d10k1)-2d10k1-2d10k1";
    QTest::addRow("cmd77") << "2d10k1-(2d10k1)-2d10k1";
    QTest::addRow("cmd78") << "2d10k1-2d10k1-(2d10k1)";
    QTest::addRow("cmd79") << "1d6-2d6e6";
    QTest::addRow("cmd80") << "(1)-1d6e6";
    QTest::addRow("cmd81") << "(1)-(1d6e6)";
    QTest::addRow("cmd82") << "8d10o";
    QTest::addRow("cmd83") << "8d10o2,4";
    QTest::addRow("cmd84") << "8d10o2[>2]";
    QTest::addRow("cmd85") << "8d10ok2";
    QTest::addRow("cmd86") << "[100,200,300]k2";
    QTest::addRow("cmd87") << "100;200;300;[$1,$2,$3]k2";
    QTest::addRow("cmd88") << "1d20|3i:[>1]{\"Success\"}{\"Failure\"}";
    QTest::addRow("cmd89") << "1L[-3,-2,2,3]+10";
    QTest::addRow("cmd90") << "1L[-3,-2,2,3]+10;1L[-3,-2,2,3]";
    QTest::addRow("cmd91") << "1d20|3i:[>1]{\"Success\"}{\"Failure\"}";
    QTest::addRow("cmd92") << "4d10k3;4d10k3;4d10k3;[$1,$2,$3]s;\"Score @4\"";
    QTest::addRow("cmd93") << "4d10e(10)10";
    QTest::addRow("cmd94") << "15/7;floor($1);ceil($1);round($1)";
    QTest::addRow("cmd94") << "15/7;floor(15/7);ceil(15/7);round(15/7)";
    QTest::addRow("cmd95") << "10d5;3d6;\"@1\\n@2\"";
    // The count operator 'c' applied to a variable of a previous instruction
    // must not be swallowed by the card operator 'C' (case insensitive match).
    QTest::addRow("cmd96") << "8d10;$1c[>6]";
    QTest::addRow("cmd97") << "8d10;$1c[>6];$1c1;$2-$3";
    QTest::addRow("cmd98") << "4-12;$1i:[>0]{12d6s}{4d6s};$2c[>3];$2c6;$2c1;$3+$1;$3-$5;$6-$5;"
                              "$1i:[>0]{$8i:[<0]{\"Erfolge: $6\"}{\"kein Erfolg\"}}{\"nichts\"}";
}

void TestDice::rangedCommandsTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, min);
    QFETCH(int, max);

    bool a= m_diceParser->parseLine(cmd);
    QVERIFY2(a, "parsing");

    m_diceParser->start();
    auto results= m_diceParser->scalarResultsFromEachInstruction();

    QVERIFY(results.size() == 1);

    auto score= results.first();

    QVERIFY(score >= min);
    QVERIFY(score <= max);

    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");

    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");
}

void TestDice::rangedCommandsTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("min");
    QTest::addColumn<int>("max");

    QTest::addRow("cmd1") << "1L[5,6,7,8]+10" << 15 << 18;
    QTest::addRow("cmd2") << "2L[5,6,7,8]+10" << 20 << 26;
}

void TestDice::wrongCommandsTest()
{
    //            << "pajaejlbnmàw";
    QFETCH(QString, cmd);
    QFETCH(bool, valid);
    bool a= m_diceParser->parseLine(cmd);
    if(a)
    {
        m_diceParser->start();
        auto map= m_diceParser->errorMap();
        a= map.isEmpty();
    }
    QCOMPARE(a, valid);
}

void TestDice::wrongCommandsTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<bool>("valid");

    QTest::newRow("test1") << "1L[cheminée,chocolat,épée,arc,chute de pierre" << false;
    QTest::newRow("test2") << "10d10c" << false;
    QTest::newRow("test3") << "10d10a" << false;
    QTest::newRow("test4") << "10d0a[>7]" << false;
    QTest::newRow("test5") << "aiteanetauearuteurn" << false;
    QTest::newRow("test6") << "meregue" << false;
    QTest::newRow("test7") << "p i follow rivers" << false;
    QTest::newRow("test8") << "manga violet evergarden" << false;
    QTest::newRow("test9") << "((1d8e8+2);(1d6e6+2))" << true;
}

void TestDice::wrongCommandsExecutionTimeTest()
{
    QStringList commands;

    //<< "8D20+10*@c[=20]"
    commands << "1/0"
             << ""
             << "0d10"
             << "10d10k11"
             << "!!!!";

    for(QString cmd : std::as_const(commands))
    {
        bool test= m_diceParser->parseLine(cmd);
        m_diceParser->start();

        QVERIFY2(m_diceParser->errorMap().isEmpty() == false || !test, cmd.toStdString().c_str());
    }
}
void TestDice::scopeDF()
{
    QFETCH(QString, cmd);
    QFETCH(int, min);
    QFETCH(int, max);
    QFETCH(bool, valid);

    bool test= m_diceParser->parseLine(cmd);
    QVERIFY2(test == valid, cmd.toStdString().c_str());
    m_diceParser->start();
    auto results= m_diceParser->scalarResultsFromEachInstruction();

    for(auto const& result : std::as_const(results))
    {
        qDebug() << result;
        QVERIFY(result >= min && result <= max);
    }
}

void TestDice::scopeDF_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("min");
    QTest::addColumn<int>("max");
    QTest::addColumn<bool>("valid");

    QTest::newRow("test1") << "1D[-1..1]" << -1 << 1 << true;
    QTest::newRow("test2") << "1D[-10..-5]" << -10 << -5 << true;
    QTest::newRow("test3") << "1D[-100..100]" << -100 << 100 << true;
    QTest::newRow("test4") << "1D[-1..0]" << -1 << 0 << true;
    QTest::newRow("test5") << "1D[10..20]" << 10 << 20 << true;
    QTest::newRow("test6") << "1D[30..100]" << 30 << 100 << true;
    QTest::newRow("test7") << "1D[0..99]" << 0 << 99 << true;
    QTest::newRow("test8") << "5-5*5+5" << -15 << -15 << true;
    QTest::newRow("test9") << "2d20c[<=13]+@c[<=3]" << 0 << 4 << true;
    QTest::newRow("test10") << "6d10c[>=6]-@c1" << -6 << 6 << true;
    QTest::newRow("test11") << "2d6k1+2d8k1+2d10k1" << 3 << 30 << true;
    QTest::newRow("test12") << "1D[-2..50]" << -2 << 50 << true;
}
void TestDice::testAlias()
{
    m_parsingToolBox->insertAlias(new DiceAlias("!", "3d6c"), 0);
    m_parsingToolBox->insertAlias(new DiceAlias("g", "d10k"), 1);
    m_parsingToolBox->insertAlias(new DiceAlias("(.*)C(.*)", QStringLiteral("\\1d10e10c[>=\\2]"), QString(), false), 2);

    QFETCH(QString, cmd);
    QFETCH(QString, expected);

    auto result= m_parsingToolBox->convertAlias(cmd);
    QCOMPARE(result, expected);
}

void TestDice::testAlias_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<QString>("expected");

    QTest::newRow("test1") << "!2"
                           << "3d6c2";
    QTest::newRow("test2") << "${rang}g4"
                           << "${rang}d10k4";
    QTest::newRow("test3") << "${rang}g4 # gerald"
                           << "${rang}d10k4 # gerald";
    QTest::newRow("test4") << "5C3"
                           << "5d10e10c[>=3]";
    QTest::newRow("test5") << "1d100i:[<101]{\"great!\"}{\"try again\"}"
                           << "1d100i:[<101]{\"great!\"}{\"try again\"}";
}

void TestDice::severalInstruction()
{
    QStringList commands;

    commands << "1d10;2d20;$1+$2";

    QList<int> results;
    results << 3;

    int i= 0;
    for(auto const& cmd : std::as_const(commands))
    {
        auto test= m_diceParser->parseLine(cmd);
        QVERIFY2(test, cmd.toStdString().c_str());
        QVERIFY2(m_diceParser->startNodeCount() == results[i], "Wrong number of instruction");
    }
}
void TestDice::mathPriority()
{
    QFETCH(QString, cmd);
    QFETCH(int, expected);

    bool test= m_diceParser->parseLine(cmd);
    QVERIFY(test);
    m_diceParser->start();
    auto resultList= m_diceParser->scalarResultsFromEachInstruction();
    QCOMPARE(resultList.size(), 1);

    auto value= resultList.first();
    QCOMPARE(value, expected);
}

void TestDice::mathPriority_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("expected");

    QTest::addRow("cmd1") << "10+2" << 12;
    QTest::addRow("cmd2") << "2-10" << -8;
    QTest::addRow("cmd3") << "5+2*3" << 11;
    QTest::addRow("cmd4") << "5-5*5+5" << -15;
    QTest::addRow("cmd5") << "5-5/5+5" << 9;
    QTest::addRow("cmd6") << "10*(3*2)" << 60;
    QTest::addRow("cmd7") << "60/(3*2)" << 10;
    QTest::addRow("cmd8") << "5-(5*5+5)" << -25;
    QTest::addRow("cmd9") << "5-(5*5+5)" << -25;
    QTest::addRow("cmd10") << "2*(5)+1" << 11;
}

void TestDice::dangerousCommandsTest()
{
    QFETCH(QString, cmd);

    auto b= m_diceParser->parseLine(cmd);
    QVERIFY(b);
    m_diceParser->start();
}
void TestDice::dangerousCommandsTest_data()
{
    QTest::addColumn<QString>("cmd");

    QTest::addRow("cmd1") << "10d6g10";
    QTest::addRow("cmd2") << "10d2g10";
    QTest::addRow("cmd3") << "10d10g10";
    // QTest::addRow("cmd4") << "10d10g10";
    // QTest::addRow("cmd5") << "10d10g10";
}

void TestDice::keepTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, keep);
    QFETCH(int, score);
    QFETCH(bool, error);

    TestNode node;
    KeepDiceExecNode keepN;
    NumberNode* numberNode= new NumberNode();
    numberNode->setNumber(keep);
    keepN.setDiceKeepNumber(numberNode);

    DiceResult result;

    makeResult(result, values);

    node.setResult(&result);
    node.setNextNode(&keepN);

    node.run(nullptr);

    bool isErrorEmpty= !keepN.getExecutionErrorMap().isEmpty();

    QCOMPARE(isErrorEmpty, error);

    if(error)
        return;

    auto resultScore= keepN.getResult()->getResult(Dice::RESULT_TYPE::SCALAR).toInt();

    QCOMPARE(score, resultScore);
}

void TestDice::keepTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("keep");
    QTest::addColumn<int>("score");
    QTest::addColumn<bool>("error");

    QTest::addRow("cmd1") << QList<int>({10, 9, 2}) << 1 << 10 << false;
    QTest::addRow("cmd2") << QList<int>({10, 9, 2}) << 2 << 19 << false;
    QTest::addRow("cmd3") << QList<int>({10, 9, 2}) << 3 << 21 << false;
    QTest::addRow("cmd4") << QList<int>({10, 9, 2}) << 4 << 0 << true;
}

void TestDice::sortTest()
{
    QFETCH(QList<int>, values);
    QFETCH(bool, ascending);
    QFETCH(QList<int>, scores);

    TestNode node;
    SortResultNode sortN;
    sortN.setSortAscending(ascending);

    DiceResult result;

    makeResult(result, values);

    node.setResult(&result);
    node.setNextNode(&sortN);

    DiceResult expectedScore;
    makeResult(expectedScore, scores);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(sortN.getResult())->getResultList();

    int i= 0;
    auto expected= expectedScore.getResultList();
    for(auto sortedDie : list)
    {
        QCOMPARE(expected[i]->getValue(), sortedDie->getValue());
        ++i;
    }
}

void TestDice::sortTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<bool>("ascending");
    QTest::addColumn<QList<int>>("scores");

    QTest::addRow("cmd1") << QList<int>({10, 9, 2}) << true << QList<int>({2, 9, 10});
    QTest::addRow("cmd2") << QList<int>({1, 2, 3}) << false << QList<int>({3, 2, 1});
    QTest::addRow("cmd3") << QList<int>({10, 9, 2}) << false << QList<int>({10, 9, 2});
    QTest::addRow("cmd4") << QList<int>({2, 9, 10}) << true << QList<int>({2, 9, 10});
    QTest::addRow("cmd5") << QList<int>({1, 25, 10}) << false << QList<int>({25, 10, 1});
    QTest::addRow("cmd6") << QList<int>({10, 2, 100}) << false << QList<int>({100, 10, 2});
}

void TestDice::countTest()
{
    QFETCH(QList<int>, values);
    QFETCH(QList<int>, condition);
    QFETCH(int, score);
    QFETCH(QList<int>, subvalues);
    QFETCH(int, boolOp);

    TestNode node;
    CountExecuteNode countN;

    QList<Dice::LogicOperation> vector;

    bool first= true;
    for(const auto& i : condition)
    {
        Q_UNUSED(i)
        if(!first)
        {
            first= !first;
            continue;
        }

        vector.push_back(Dice::LogicOperation::OR);
    }

    auto validator= makeValidator(condition, static_cast<Dice::CompareOperator>(boolOp), vector);

    countN.setValidatorList(validator);
    DiceResult result;
    node.setResult(&result);
    node.setNextNode(&countN);

    makeResult(result, values, subvalues);

    node.run(nullptr);

    QCOMPARE(score, countN.getResult()->getResult(Dice::RESULT_TYPE::SCALAR).toInt());

    countN.setValidatorList(nullptr);
}

void TestDice::countTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<QList<int>>("condition");
    QTest::addColumn<int>("score");
    QTest::addColumn<QList<int>>("subvalues");
    QTest::addColumn<int>("boolOp");

    // clang-format off
    QTest::addRow("cmd1") << QList<int>({10, 9, 2}) << QList<int>({3}) << 2 << QList<int>() << static_cast<int>(Dice::CompareOperator::GreaterThan);
    QTest::addRow("cmd2") << QList<int>({1, 2, 3})  << QList<int>({3}) << 0 << QList<int>() << static_cast<int>(Dice::CompareOperator::GreaterThan);
    QTest::addRow("cmd3") << QList<int>({10, 7, 4}) << QList<int>({7}) << 3 << QList<int>({10, 10, 2}) << static_cast<int>(Dice::CompareOperator::GreaterThan);
    QTest::addRow("cmd4") << QList<int>({1, 1, 6}) << QList<int>({1,6}) << 3 << QList<int>() << static_cast<int>(Dice::CompareOperator::Equal);
    // clang-format on
}

void TestDice::rerollTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(bool, different);

    TestNode node;
    RerollDiceNode reroll(true, false);

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    auto validator= makeValidator(QList<int>() << condition, Dice::CompareOperator::GreaterThan);
    reroll.setValidatorList(validator);
    node.setNextNode(&reroll);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(reroll.getResult())->getResultList();

    int i= 0;
    auto expected= result.getResultList();
    bool resultDiff= false;
    for(auto rerolled : list)
    {
        if(!resultDiff && rerolled->getValue() != expected[i]->getValue())
            resultDiff= true;
        ++i;
    }

    QCOMPARE(different, resultDiff);
}

void TestDice::rerollTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<bool>("different");

    QTest::addRow("cmd1") << QList<int>({8, 9, 2}) << 10 << false;
    QTest::addRow("cmd2") << QList<int>({0, 0, 0}) << -1 << true;
}

void TestDice::explodeTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(bool, different);

    TestNode node;
    ExplodeDiceNode explode;

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    auto validator= makeValidator(QList<int>() << condition, Dice::CompareOperator::Equal);
    explode.setValidatorList(validator);
    node.setNextNode(&explode);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(explode.getResult())->getResultList();

    int i= 0;
    auto expected= result.getResultList();
    bool resultDiff= false;
    for(auto rerolled : list)
    {
        if(!resultDiff && rerolled->getValue() != expected[i]->getValue())
            resultDiff= true;
        ++i;
    }

    QCOMPARE(different, resultDiff);
}

void TestDice::explodeTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<bool>("different");

    QTest::addRow("cmd1") << QList<int>({8, 9, 2}) << 10 << false;
    QTest::addRow("cmd2") << QList<int>({0, 0, 0}) << 0 << true;
}

void TestDice::rerollUntilTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(bool, different);

    TestNode node;
    RerollDiceNode reroll(false, false);

    DiceResult result;
    makeResult(result, values, QList<int>(), 0);
    node.setResult(&result);

    auto validator= makeValidator(QList<int>() << condition, Dice::CompareOperator::Equal);
    reroll.setValidatorList(validator);
    node.setNextNode(&reroll);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(reroll.getResult())->getResultList();

    int i= 0;
    auto expected= result.getResultList();
    bool resultDiff= false;
    for(auto rerolled : list)
    {
        if(!resultDiff && rerolled->getValue() != expected[i]->getValue())
            resultDiff= true;
        ++i;
    }
    QCOMPARE(different, resultDiff);
}
void TestDice::rerollUntilTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<bool>("different");

    QTest::addRow("cmd1") << QList<int>({8, 9, 2}) << 10 << false;
    QTest::addRow("cmd2") << QList<int>({0, 0, 0}) << 0 << true;
}

void TestDice::rerollAddTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(bool, different);

    TestNode node;
    RerollDiceNode reroll(true, true);

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    auto validator= makeValidator(QList<int>() << condition, Dice::CompareOperator::Equal);
    reroll.setValidatorList(validator);
    node.setNextNode(&reroll);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(reroll.getResult())->getResultList();

    int i= 0;
    auto expected= result.getResultList();
    bool resultDiff= false;
    for(auto rerolled : list)
    {
        if(!resultDiff && rerolled->getValue() != expected[i]->getValue())
            resultDiff= true;
        ++i;
    }

    QCOMPARE(different, resultDiff);
}
void TestDice::rerollAddTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<bool>("different");

    QTest::addRow("cmd1") << QList<int>({8, 9, 2}) << 10 << false;
    QTest::addRow("cmd2") << QList<int>({0, 0, 0}) << 0 << true;
}

void TestDice::mergeTest() {}
void TestDice::mergeTest_data() {}

void TestDice::ifTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(int, valCondition);
    QFETCH(QString, expectedResult);

    Dice::ConditionType conditionType= static_cast<Dice::ConditionType>(condition);

    TestNode node;
    IfNode ifNode;
    ifNode.setConditionType(conditionType);

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    StringNode trueNode;
    trueNode.setString(QStringLiteral("True"));
    StringNode falseNode;
    falseNode.setString(QStringLiteral("False"));

    ifNode.setInstructionTrue(&trueNode);
    ifNode.setInstructionFalse(&falseNode);

    auto validator= makeValidator(QList<int>() << valCondition, Dice::CompareOperator::Equal);
    ifNode.setValidatorList(validator);
    node.setNextNode(&ifNode);

    node.run(nullptr);

    auto text= dynamic_cast<StringResult*>(ifNode.getNextNode()->getResult())->getText();

    QCOMPARE(expectedResult, text);

    ifNode.setNextNode(nullptr);
}
void TestDice::ifTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<int>("valCondition");
    QTest::addColumn<QString>("expectedResult");

    int onEach= 0;
    // int onEachValue= 1;
    int oneOfThem= 2;
    int allOfThem= 3;
    int onScalar= 4;

    QTest::addRow("cmd1") << QList<int>({8, 9, 2}) << onEach << 0 << "False";
    QTest::addRow("cmd2") << QList<int>({2, 2, 2}) << onEach << 2 << "True";

    QTest::addRow("cmd3") << QList<int>({0, 0, 0}) << oneOfThem << 10 << "False";
    QTest::addRow("cmd4") << QList<int>({10, 9, 5}) << oneOfThem << 10 << "True";
    QTest::addRow("cmd5") << QList<int>({9, 9, 9}) << oneOfThem << 9 << "True";

    QTest::addRow("cmd6") << QList<int>({8, 9, 2}) << allOfThem << 1 << "False";
    QTest::addRow("cmd7") << QList<int>({8, 9, 2}) << allOfThem << 9 << "False";
    QTest::addRow("cmd8") << QList<int>({8, 8, 8}) << allOfThem << 8 << "True";

    QTest::addRow("cmd9") << QList<int>({25, 8, 14}) << onScalar << 1 << "False";
    QTest::addRow("cmd10") << QList<int>({25, 8, 14}) << onScalar << 47 << "True";

    // QTest::addRow("cmd11") << QList<int>({25, 8, 14}) << onEachValue << 47 <<
    // "True";
}

void TestDice::paintTest() {}
void TestDice::paintTest_data() {}

void TestDice::filterTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, result);

    auto parsing= m_diceParser->parseLine(cmd);
    QVERIFY2(parsing, "parsing");

    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");

    auto resultCmd= m_diceParser->scalarResultsFromEachInstruction();

    QCOMPARE(resultCmd.size(), 1);

    QCOMPARE(resultCmd.first(), result);
}

void TestDice::filterTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("result");

    QTest::addRow("cmd1") << "[8, 4, 2]f4" << 4;
    QTest::addRow("cmd2") << "[0, 0, 0]f1" << 0;
    QTest::addRow("cmd3") << "[1, 2, 3]f[.>2&:>5]" << 6;
    QTest::addRow("cmd4") << "[1, 2, 6]f[.<2&>5]" << 6;
    QTest::addRow("cmd5") << "[2, 2, 6]f[.<2&>5]" << 0;
    QTest::addRow("cmd6") << "[1, 5, 1]f[.<2&>5]" << 0;
}

void TestDice::uniqueTest()
{
    QFETCH(QList<int>, values);
    QFETCH(QList<int>, expected);

    TestNode node;
    UniqueNode unique;

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    node.setNextNode(&unique);
    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(unique.getResult())->getResultList();
    QList<int> resultVal;

    std::transform(list.begin(), list.end(), std::back_inserter(resultVal), [](Die* die) { return die->getValue(); });

    QVERIFY(resultVal == expected);
}

void TestDice::uniqueTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<QList<int>>("expected");

    QTest::addRow("cmd1") << QList<int>({8, 4, 2, 8}) << QList<int>({8, 4, 2});
    QTest::addRow("cmd2") << QList<int>({8, 4, 2}) << QList<int>({8, 4, 2});
}

void TestDice::spreadTest()
{
    QFETCH(QList<int>, values);

    TestNode node;
    SplitNode split;

    DiceResult result;
    makeResultExplode(result, values);
    node.setResult(&result);

    node.setNextNode(&split);

    node.run(nullptr);

    auto list= dynamic_cast<DiceResult*>(split.getResult())->getResultList();

    auto expected= result.getResultList();
    QVERIFY(list.size() == values.size());
}

void TestDice::spreadTest_data()
{
    QTest::addColumn<QList<int>>("values");

    QTest::addRow("cmd1") << QList<int>({8, 4, 2});
}

void TestDice::groupTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, scalar);

    bool test= m_diceParser->parseLine(cmd);
    QVERIFY2(test, cmd.toStdString().c_str());

    m_diceParser->start();

    auto results= m_diceParser->scalarResultsFromEachInstruction();
    auto strResult= m_diceParser->finalStringResult([](const QString& result, const QString&, bool) { return result; });

    QCOMPARE(strResult, QString::number(scalar));
}
void TestDice::groupTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("scalar");

    QTest::addRow("group1") << "[12,7]g5" << 2;
    QTest::addRow("group2") << "[12,7,4,3,2,1]g5" << 4;
    QTest::addRow("group3") << "[1,1,1,1]g5" << 0;
    // QTest::addRow("group4") << "[-18,-2,-1,2]g-3" << 2;
}

void TestDice::bindTest()
{
    QFETCH(QString, cmd);
    QFETCH(int, scalar);

    bool test= m_diceParser->parseLine(cmd);
    QVERIFY2(test, cmd.toStdString().c_str());

    m_diceParser->start();

    auto results= m_diceParser->scalarResultsFromEachInstruction();
    auto strResult= m_diceParser->finalStringResult([](const QString& result, const QString&, bool) { return result; });

    QCOMPARE(strResult, QString::number(scalar));
}
void TestDice::bindTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("scalar");

    QTest::addRow("bind1") << "[12,7];[18,2]b;$2k2;\"$3\"" << 30;
    QTest::addRow("bind2") << "[12,7];[18,2]b;$2k2kl1;\"$3\"" << 12;
}

void TestDice::occurenceTest()
{
    QFETCH(QList<int>, values);
    QFETCH(int, condition);
    QFETCH(QString, expected);

    TestNode node;
    OccurenceCountNode count;

    DiceResult result;
    makeResult(result, values);
    node.setResult(&result);

    auto validator= makeValidator(QList<int>() << condition, Dice::CompareOperator::GreaterThan);
    count.setValidatorList(validator);
    node.setNextNode(&count);

    node.run(nullptr);

    auto text= dynamic_cast<StringResult*>(count.getResult())->getText();

    QVERIFY(text.startsWith(expected));
}
void TestDice::occurenceTest_data()
{
    QTest::addColumn<QList<int>>("values");
    QTest::addColumn<int>("condition");
    QTest::addColumn<QString>("expected");

    QTest::addRow("cmd1") << QList<int>({8, 8, 2}) << 7 << "2x8";
    QTest::addRow("cmd2") << QList<int>({0, 0, 0}) << 1 << "No matching result";
}

void TestDice::ifCommandTest()
{
    QFETCH(QString, cmd);
    QFETCH(Dice::CompareOperator, compare);
    QFETCH(QList<int>, level);
    QFETCH(QStringList, startExperted);

    bool test= m_diceParser->parseLine(cmd);
    QVERIFY2(test, cmd.toStdString().c_str());
    m_diceParser->start();
    auto results= m_diceParser->scalarResultsFromEachInstruction();
    auto strResult= m_diceParser->finalStringResult([](const QString& result, const QString&, bool) { return result; });

    QCOMPARE(results.size(), 1);

    auto result= results.first();
    auto it= std::find_if(level.begin(), level.end(),
                          [compare, result](int level)
                          {
                              if(compare == Dice::CompareOperator::GreaterOrEqual)
                                  return result >= level;
                              else if(compare == Dice::CompareOperator::GreaterThan)
                                  return result > level;
                              else if(compare == Dice::CompareOperator::LesserThan)
                                  return result < level;
                              else if(compare == Dice::CompareOperator::LesserOrEqual)
                                  return result <= level;
                              else if(compare == Dice::CompareOperator::Equal)
                                  return qFuzzyCompare(result, level);
                              else // if(compare == BooleanCondition::Different)
                                  return !qFuzzyCompare(result, level);
                          });

    auto index= std::distance(level.begin(), it);

    auto strResultExpected= startExperted[index];
    auto resultText= strResult;

    qDebug() << "debug: result" << resultText << strResultExpected << results;
    QVERIFY2(resultText.startsWith(strResultExpected),
             QString("string result does not fit the expectation %1").arg(cmd).toStdString().c_str());
}

void TestDice::ifCommandTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<Dice::CompareOperator>("compare");
    QTest::addColumn<QList<int>>("level");
    QTest::addColumn<QStringList>("startExperted");

    QTest::addRow("cmd1") << "2d10i:[>=15]{\"Complete Success: %1 "
                             "[%2]\"}{i:[>=10]{\"Success with Complications: %1 "
                             "[%2]\"}{\"Failure: %1 [%2]\"}}"
                          << Dice::CompareOperator::GreaterOrEqual << QList<int>({15, 10, 1})
                          << QStringList({"Complete Success:", "Success with Complications:", "Failure:"});

    QTest::addRow("cmd2") << "2d10;$1i:[>=15]{\"Complete Success: %1 [%2]\"}{$1i:[>=10]{\"Success "
                             "with Complications: %1 "
                             "[%2]\"}{\"Failure: %1 [%2]\"}}"
                          << Dice::CompareOperator::GreaterOrEqual << QList<int>({15, 10, 1})
                          << QStringList({"Complete Success:", "Success with Complications:", "Failure:"});
}

void TestDice::operatoionConditionValidatorTest()
{
    OperationCondition validator;
    NumberNode number;
    number.setNumber(2);
    validator.setValueNode(&number);

    BooleanCondition subValidator;
    subValidator.setOperator(Dice::CompareOperator::Equal);
    NumberNode subnumber;
    subnumber.setNumber(0);
    subValidator.setValueNode(&subnumber);

    validator.setBoolean(&subValidator);

    std::set<qint64> data= {2, 4, 6, 8, 10};
    auto value= validator.getPossibleValues(std::make_pair<qint64, qint64>(1, 10));

    subValidator.setValueNode(nullptr);
    validator.setValueNode(nullptr);
    validator.setBoolean(nullptr);

    QCOMPARE(value, data);
}

void TestDice::switchCaseTest()
{
    QFETCH(int, value);
    QFETCH(QList<Dice::CompareOperator>, operatorList);
    QFETCH(QList<int>, threshold);
    QFETCH(QStringList, values);
    QFETCH(QString, expected);
    QFETCH(bool, stopatfirt);

    NumberNode* valNode= new NumberNode();
    ValuesListNode* node1= new ValuesListNode();
    valNode->setNumber(value);
    node1->insertValue(valNode);

    SwitchCaseNode* node2= new SwitchCaseNode();
    node2->setStopAtFirt(stopatfirt);

    int i= 0;
    for(const auto& val : values)
    {
        ValidatorList* validatorList= nullptr;
        if(i < threshold.size())
        {
            validatorList= makeValidator(QList<int>{threshold[i]}, operatorList[i]);
        }
        auto stringNode= new StringNode();
        stringNode->setString(val);
        node2->insertCase(stringNode, validatorList);
        ++i;
    }

    node1->setNextNode(node2);

    node1->execute(nullptr);

    auto result= node2->getResult();
    auto stringResult= result->getStringResult();

    QCOMPARE(stringResult, expected);
}

void TestDice::switchCaseTest_data()
{
    using BC= Dice::CompareOperator;
    QTest::addColumn<int>("value");
    QTest::addColumn<QList<Dice::CompareOperator>>("operatorList");
    QTest::addColumn<QList<int>>("threshold");
    QTest::addColumn<QStringList>("values");
    QTest::addColumn<QString>("expected");
    QTest::addColumn<bool>("stopatfirt");

    QTest::addRow("cmd1") << 75 << QList<BC>{BC::Equal, BC::Equal} << QList<int>{75, 1} << QStringList{"a", "b"}
                          << QStringLiteral("a") << false;

    QTest::addRow("cmd2") << 1 << QList<BC>{BC::Equal, BC::Equal} << QList<int>{75, 1} << QStringList{"a", "b"}
                          << QStringLiteral("b") << true;

    QTest::addRow("cmd3") << 7
                          << QList<BC>{BC::GreaterThan, BC::GreaterThan, BC::GreaterThan, BC::GreaterThan,
                                       BC::GreaterThan}
                          << QList<int>{8, 29, 99, 54, 1} << QStringList{"a", "b", "c", "d", "e"} << QStringLiteral("e")
                          << false;

    QTest::addRow("cmd4") << 75 << QList<BC>{BC::LesserThan, BC::LesserThan, BC::LesserThan} << QList<int>{8, 7}
                          << QStringList{"a", "b", "c"} << QStringLiteral("c") << false;

    QTest::addRow("cmd5") << 2 << QList<BC>{BC::Different, BC::Different} << QList<int>{1, 2} << QStringList{"a", "b"}
                          << QStringLiteral("a") << false;

    QTest::addRow("cmd6") << 3
                          << QList<BC>{BC::GreaterOrEqual, BC::GreaterOrEqual, BC::GreaterOrEqual, BC::GreaterOrEqual}
                          << QList<int>{1, 2, 3, 4} << QStringList{"a", "b", "c", "d"} << QStringLiteral("a,b,c")
                          << false;

    QTest::addRow("cmd7") << 3 << QList<BC>{BC::LesserOrEqual, BC::LesserOrEqual, BC::LesserOrEqual, BC::LesserOrEqual}
                          << QList<int>{1, 2, 3, 4} << QStringList{"a", "b", "c", "d"} << QStringLiteral("c") << true;
}

void TestDice::deterministTest()
{
    QFETCH(QString, command);
    QFETCH(QList<qreal>, results);

    auto parsing= m_diceParser->parseLine(command);
    QVERIFY2(parsing, "parsing");
    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");

    auto resultCmd= m_diceParser->scalarResultsFromEachInstruction();
    QCOMPARE(results, resultCmd);
}

void TestDice::deterministTest_data()
{
    QTest::addColumn<QString>("command");
    QTest::addColumn<QList<qreal>>("results");

    QTest::addRow("cmd1") << "10;20;10+20;5-3;[$1,$2,$3]k$4" << QList<qreal>{10, 20, 30, 2, 50};
    QTest::addRow("cmd2") << "6;[10,7,8,4,4,3,2,2,1]k$1" << QList<qreal>{6, 36};

    // 1d6;10d10e10k\$1
}

void TestDice::listValueWithOption()
{
    QFETCH(QString, command);
    QFETCH(int, results);
    QFETCH(Dice::CompareOperator, theOperator);
    QFETCH(bool, error);

    auto parsing= m_diceParser->parseLine(command);
    if(!error)
        QVERIFY2(parsing, "parsing");

    if(parsing)
        m_diceParser->start();

    if(error)
    {
        QVERIFY2(!m_diceParser->humanReadableError().isEmpty() || !m_diceParser->humanReadableWarning().isEmpty(),
                 "no error");
        return;
    }
    else
    {
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(), "no error");
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(), "no warning");
    }

    auto resultCmd= m_diceParser->scalarResultsFromEachInstruction();

    auto resultCommand= resultCmd.at(0);

    switch(theOperator)
    {
    case Dice::CompareOperator::GreaterThan:
        QVERIFY(results < resultCommand);
        break;
    case Dice::CompareOperator::LesserThan:
        QVERIFY(results > resultCommand);
        break;
    case Dice::CompareOperator::LesserOrEqual:
        qDebug() << results << " " << resultCommand;
        QVERIFY(results >= resultCommand);
        break;
    default:
        break;
    }
}

void TestDice::listValueWithOption_data()
{
    QTest::addColumn<QString>("command");
    QTest::addColumn<int>("results");
    QTest::addColumn<Dice::CompareOperator>("theOperator");
    QTest::addColumn<bool>("error");

    // explode
    QTest::addRow("cmd1") << "[10]e10" << 10 << Dice::CompareOperator::GreaterThan << false;
    QTest::addRow("cmd2") << "[10]e10" << std::numeric_limits<int>::max() << Dice::CompareOperator::LesserThan << false;
    // add
    QTest::addRow("cmd3") << "[10]a10" << 10 << Dice::CompareOperator::GreaterThan << false;
    QTest::addRow("cmd4") << "[10]a10" << 20 << Dice::CompareOperator::LesserOrEqual << false;
    // reroll
    QTest::addRow("cmd3") << "[10]r10" << 0 << Dice::CompareOperator::GreaterThan << false;
    QTest::addRow("cmd4") << "[10]r10" << 11 << Dice::CompareOperator::LesserOrEqual << false;
    // reroll until
    QTest::addRow("cmd5") << "[10]R10" << 10 << Dice::CompareOperator::LesserOrEqual << false;
    QTest::addRow("cmd6") << "[10]R1" << 10 << Dice::CompareOperator::LesserOrEqual << false;
}

void TestDice::stringNewlineTest()
{
    QFETCH(QString, cmd);
    QFETCH(QString, mustNotContain);

    bool a= m_diceParser->parseLine(cmd);
    QVERIFY2(a, "parsing");

    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
             QString("Error: %1 - %2").arg(m_diceParser->humanReadableError(), cmd).toStdString().c_str());

    auto result= m_diceParser->finalStringResult([](const QString& value, const QString&, bool) { return value; });

    // The "\n" sequence of an output message must be transformed into a real
    // newline, whether the message carries @N/$N placeholders or not.
    QVERIFY2(result.contains(QChar('\n')),
             QString("no newline in [%1] for [%2]").arg(result, cmd).toStdString().c_str());
    QVERIFY2(!result.contains(QStringLiteral("\\n")),
             QString("literal \\n left in [%1] for [%2]").arg(result, cmd).toStdString().c_str());

    if(!mustNotContain.isEmpty())
    {
        QVERIFY2(!result.contains(mustNotContain),
                 QString("[%1] left in [%2] for [%3]").arg(mustNotContain, result, cmd).toStdString().c_str());
    }
}

void TestDice::stringNewlineTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<QString>("mustNotContain");

    // Plain string messages (transformed correctly even before the fix).
    QTest::addRow("string-only") << "\"hello\\nworld\"" << QString();
    QTest::addRow("multi-line") << "1d6;\"a\\nb\\nc\"" << QString();
    // Regression: a message mixing "\n" with @N placeholders used to keep the
    // literal "\n", because replacePlaceHolderToValue() rebuilt the output
    // from the raw instruction strings instead of the processed result.
    QTest::addRow("placeholder-after") << "3d6;\"@1\\n@2\"" << QString();
    QTest::addRow("placeholder-before") << "1d6;\"before\\nafter @1\"" << QString();
    QTest::addRow("cmd95") << "10d5;3d6;\"@1\\n@2\"" << QString();
    // The same rebuild also dropped the $N substitutions applied beforehand.
    QTest::addRow("variable-and-placeholder") << "1d6;1d6;\"sum=$1\\nsecond=@2\"" << "$1";
}

void TestDice::switchCaseCommandTest()
{
    QFETCH(QString, cmd);
    QFETCH(QString, expected);

    QVERIFY(m_diceParser->parseLine(cmd));
    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
             m_diceParser->humanReadableError().toStdString().c_str());

    bool hasAlias= false;
    auto strings= m_diceParser->stringResultFromEachInstruction(hasAlias);
    QVERIFY(!strings.isEmpty());
    QCOMPARE(strings.last(), expected);
}

void TestDice::switchCaseCommandTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<QString>("expected");

    // The switch-case operator (S) maps a value to a text branch; it is the
    // documented way to avoid chaining several if blocks.
    QTest::addRow("literal") << "3S[=1]{\"Test1\"}[=2]{\"Test2\"}[=3]{\"Test3\"}" << QStringLiteral("Test3");
    QTest::addRow("no-match-falls-to-default") << "3S[=1]{\"a\"}[=2]{\"b\"}{\"def\"}" << QStringLiteral("def");
    QTest::addRow("first-match-wins-over-default") << "1S[=1]{\"a\"}{\"def\"}" << QStringLiteral("a");
    QTest::addRow("exclusive-mode") << "2S^[=1]{\"a\"}[=2]{\"b\"}[=3]{\"c\"}" << QStringLiteral("b");
}

void TestDice::switchCaseVariableMacroTest()
{
    // Macro pattern: map the result of a previous instruction ($1) to a text
    // branch with the switch-case operator, then reuse it in a following
    // message ($2). Exactly one branch must be selected for any roll value.
    const QString cmd= QStringLiteral("d3;$1S[=1]{\"Test1\"}[=2]{\"Test2\"}[=3]{\"Test3\"};\"testing $2\"");

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());

        bool hasAlias= false;
        auto strings= m_diceParser->stringResultFromEachInstruction(hasAlias);
        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(strings.size(), 3);
        QVERIFY(!scalars.isEmpty());

        auto roll= static_cast<int>(scalars.at(0));
        QVERIFY2(roll >= 1 && roll <= 3, qPrintable(QStringLiteral("roll out of range: %1").arg(roll)));
        QCOMPARE(strings.at(1), QStringLiteral("Test%1").arg(roll));

        auto final= m_diceParser->finalStringResult([](const QString& value, const QString&, bool) { return value; });
        QCOMPARE(final, QStringLiteral("testing Test%1").arg(roll));
    }
}

void TestDice::nestedSwitchCaseTest()
{
    QFETCH(QString, cmd);
    QFETCH(QString, expected);
    QFETCH(int, lastInstructionIndex);

    QVERIFY(m_diceParser->parseLine(cmd));
    m_diceParser->start();
    QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
             m_diceParser->humanReadableError().toStdString().c_str());
    QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
             m_diceParser->humanReadableWarning().toStdString().c_str());

    bool hasAlias= false;
    auto strings= m_diceParser->stringResultFromEachInstruction(hasAlias);
    QCOMPARE(strings.size(), lastInstructionIndex + 1);
    QCOMPARE(strings.at(lastInstructionIndex), expected);

    // The final result must not duplicate the switch branch text: the switch
    // node used to run once per parent-if execution and StringResult::addText
    // used to append instead of replacing, so the branch was repeated.
    auto final= m_diceParser->finalStringResult([](const QString& value, const QString&, bool) { return value; });
    if(!expected.isEmpty())
    {
        QCOMPARE(final.count(expected), 1);
    }
}

void TestDice::nestedSwitchCaseTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<QString>("expected");
    QTest::addColumn<int>("lastInstructionIndex");

    // Regression: an exclusive switch (S^) nested inside an if block lost its
    // stopAtFirst flag through ExecutionNode::getCopy() and its StringResult
    // accumulated across repeated run() calls, so the first matching branch
    // was emitted once per execution and then repeated (x3/x4 depending on
    // the branch-copy semantics of the build).
    QTest::addRow("nested-exclusive-switch-in-single-if")
            << QStringLiteral("2;1;$1i:[>=2]{$2S^[=1]{\"Terrible\"}[=2]{\"Lousy\"}[=3]{\"Almost\"}}")
            << QStringLiteral("Terrible")
            << 2;
    QTest::addRow("nested-exclusive-switch-in-two-level-ifs")
            << QStringLiteral("66;2;$2-3;$1i:[>55]{$2i:[2..19]{$3S^[<=1]{\"Terrible\"}[<=3]{\"Lousy\"}[<=6]{\"Almost\"}}}")
            << QStringLiteral("Terrible")
            << 3;
    QTest::addRow("nested-exclusive-switch-second-branch")
            << QStringLiteral("66;5;$2-3;$1i:[>55]{$2i:[2..19]{$3S^[<=1]{\"Terrible\"}[<=3]{\"Lousy\"}[<=6]{\"Almost\"}}}")
            << QStringLiteral("Lousy")
            << 3;
    QTest::addRow("nested-switch-without-caret-still-concatenates")
            << QStringLiteral("66;2;$2-3;$1i:[>55]{$2i:[2..19]{$3S[<=1]{\"Terrible\"}[<=3]{\"Lousy\"}[<=6]{\"Almost\"}}}")
            << QStringLiteral("Terrible,Lousy,Almost")
            << 3;
    QTest::addRow("nested-switch-on-computed-scalar")
            << QStringLiteral("4;2;$1-$2;$1i:[>=3]{$3S^[=2]{\"Two\"}[=3]{\"Three\"}}")
            << QStringLiteral("Two")
            << 3;
}

void TestDice::nestedHuntCommandTest()
{
    // Regression: the user's "Beginner Hunting - Water Prey" command nests an
    // exclusive switch inside two if blocks; its branch text must appear
    // exactly once in the final result, whatever the roll.
    const QString cmd= QStringLiteral("1d100;1d20;$2-3;1L[ minnow[3], eel[1]];1L[,];"
                                      "$1i:[>55]{\" You caught sight of a $4!\"}{\"$5Unfortunately, you don't find any prey.\"};"
                                      "$1i:[>55]{$2i:[2..19]{$3S^[<=1]{\"[$3] Terrible Hunt\"}[<=3]{\"[$3] Lousy Hunt\"}"
                                      "[<=6]{\"[$3] Almost Got It\"}[<=14]{\"[$3] Mediocre Hunt\"}[<=19]{\"[$3] Good Hunt\"}"
                                      "[>=20]{\"[$3] Excellent Hunt\"}}{$2i:[=1]{\"Ouch\"}{$2i:[=20]{\"absolutely massive\"}}}}");

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QVERIFY(scalars.size() >= 3);
        const int d100= static_cast<int>(scalars.at(0));
        const int d20= static_cast<int>(scalars.at(1));
        const int mod= d20 - 3;

        auto final= m_diceParser->finalStringResult([](const QString& value, const QString&, bool) { return value; });

        // When both gates are open, the nested switch fires and its branch
        // text must appear exactly once (it used to be repeated x3/x4).
        if(d100 > 55 && d20 >= 2 && d20 <= 19)
        {
            QString expectedBranch;
            if(mod <= 1)
                expectedBranch= QStringLiteral("Terrible Hunt");
            else if(mod <= 3)
                expectedBranch= QStringLiteral("Lousy Hunt");
            else if(mod <= 6)
                expectedBranch= QStringLiteral("Almost Got It");
            else if(mod <= 14)
                expectedBranch= QStringLiteral("Mediocre Hunt");
            else if(mod <= 19)
                expectedBranch= QStringLiteral("Good Hunt");
            else
                expectedBranch= QStringLiteral("Excellent Hunt");
            QVERIFY2(final.count(expectedBranch) == 1,
                     qPrintable(QStringLiteral("expected exactly one '%1' in: %2").arg(expectedBranch, final)));
        }
        // No branch text may ever be duplicated, gate open or closed.
        QVERIFY2(final.count(QStringLiteral("Terrible Hunt")) <= 1
                     && final.count(QStringLiteral("Lousy Hunt")) <= 1
                     && final.count(QStringLiteral("Almost Got It")) <= 1
                     && final.count(QStringLiteral("Mediocre Hunt")) <= 1
                     && final.count(QStringLiteral("Good Hunt")) <= 1
                     && final.count(QStringLiteral("Excellent Hunt")) <= 1,
                 qPrintable(QStringLiteral("duplicated hunt text: %1").arg(final)));
    }
}

void TestDice::countAfterVariableTest()
{
    // Regression: the card operator keys are matched case insensitively, so
    // the card key 'C' used to consume the count operator 'c' of $1c[>6] and
    // leave the validator "[>6]" unparsed ("Unexpected character" warning,
    // value passed through instead of being counted).
    const QString cmd= QStringLiteral("8d10;$1c[>6]");

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 2);
        // The second result is the number of dice greater than 6 (0..8), not
        // the sum of the dice nor the value passed through.
        QVERIFY2(scalars.at(1) <= 8,
                 qPrintable(QStringLiteral("expected a count (<= 8), got %1").arg(scalars.at(1))));
    }
}

// Extracts the rolled dice values (in command order) from the JSON result of
// the last parsed command, the same way the CLI builds its details string.
static QList<int> diceValuesFromResultAsJson(const QString& jsonResult)
{
    QList<int> values;
    auto doc= QJsonDocument::fromJson(jsonResult.toUtf8());
    auto instructions= doc.object()["instructions"].toArray();
    for(const auto& instruction : std::as_const(instructions))
    {
        auto diceVals= instruction.toObject()["diceval"].toArray();
        for(const auto& diceval : std::as_const(diceVals))
            values << diceval.toObject()["value"].toInt();
    }
    return values;
}

static int countValue(const QList<int>& values, int value)
{
    return static_cast<int>(std::count_if(values.begin(), values.end(),
                                          [value](int v) { return v == value; }));
}

static QString valuesToString(const QList<int>& values)
{
    QStringList strings;
    for(int value : values)
        strings << QString::number(value);
    return strings.join(',');
}

void TestDice::backwardJumpTargetsNearestPoolTest()
{
    // The backward jump operator @ applies its count to the nearest preceding
    // dice pool (v1.9.0 semantics). For "17d6c[=7]+1d6c[=1]+@c[=1]" the @c[=1]
    // counts the 1s inside the 1d6 pool, which is the nearest pool to @, not
    // inside the 17d6 pool. The JSON details list the most recently rolled pool
    // first: the single 1d6 value comes first, then the 17 values of the 17d6
    // pool (the order only depends on the command structure, not on the rolls).
    // The expected result is an invariant over the rolled values:
    //   result = count7(17d6 pool)          [= 0, a d6 never shows 7]
    //            + (1d6 value == 1)         [1d6c[=1]]
    //            + (1d6 value == 1)         [@c[=1] on 1d6]
    // The command is rolled repeatedly; the invariant breaks as soon as @ jumps
    // to the wrong pool.
    const QString cmd= QStringLiteral("17d6c[=7]+1d6c[=1]+@c[=1]");
    auto identity= [](const QString& value, const QString&, bool) { return value; };

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto values= diceValuesFromResultAsJson(m_diceParser->resultAsJSon(identity));
        QCOMPARE(values.size(), 18);

        const auto lastPool= values.mid(1, 17);   // the 17d6 pool
        const auto nearestPool= values.mid(0, 1); // the 1d6 pool: nearest to @, listed first
        const auto expected= countValue(lastPool, 7) + 2 * countValue(nearestPool, 1);

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 1);
        QVERIFY2(qRound(scalars.first()) == expected,
                 qPrintable(QStringLiteral("run %1: expected %2, got %3 (values %4)")
                                .arg(i)
                                .arg(expected)
                                .arg(qRound(scalars.first()))
                                .arg(valuesToString(values))));
    }

    // Same semantics with the pools swapped: @ counts inside the 17d6 pool,
    // which is the nearest pool to @, so
    //   result = (1d6 value == 1) + count7(17d6 pool) + count1(17d6 pool)
    // The formula below does not depend on which pool the detail list puts
    // first: whether the 1d6 value sits at the first or at the last position,
    // "(first value == 1)" plus "count of 1s among the 17 remaining values"
    // always equals "(1d6 == 1) + count1(17d6)".
    const QString swapped= QStringLiteral("1d6c[=1]+17d6c[=7]+@c[=1]");

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(swapped));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto values= diceValuesFromResultAsJson(m_diceParser->resultAsJSon(identity));
        QCOMPARE(values.size(), 18);

        const auto secondPool= values.mid(1, 17); // the 17d6 pool: nearest to @
        const auto expected= (values.first() == 1 ? 1 : 0) + countValue(secondPool, 7) +
                             countValue(secondPool, 1);

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 1);
        QVERIFY2(qRound(scalars.first()) == expected,
                 qPrintable(QStringLiteral("run %1: expected %2, got %3 (values %4)")
                                .arg(i)
                                .arg(expected)
                                .arg(qRound(scalars.first()))
                                .arg(valuesToString(values))));
    }
}

void TestDice::backwardJumpWithParenthesesTest()
{
    // The backward jump must also reach a dice pool nested inside parentheses:
    // "(17d6c[=7]+1d6c[=1])+@c[=1]" used to contribute 0 silently because the
    // pool is not on the previous node spine of the @ operator. @ counts inside
    // the nearest pool of the parenthesized expression, the 1d6 one. For this
    // command the JSON details list the 1d6 value first and the 17d6 values
    // last, so the expected result is:
    //   result = count7(last 17 values) + (1st value == 1)   [1d6c[=1]]
    //            + (1st value == 1)                          [@c[=1] on 1d6]
    const QString cmd= QStringLiteral("(17d6c[=7]+1d6c[=1])+@c[=1]");
    auto identity= [](const QString& value, const QString&, bool) { return value; };

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto values= diceValuesFromResultAsJson(m_diceParser->resultAsJSon(identity));
        QCOMPARE(values.size(), 18);

        const auto lastPool= values.mid(1, 17);  // the 17d6 pool
        const auto nearestPool= values.mid(0, 1); // the 1d6 pool: nearest to @
        const auto expected= countValue(lastPool, 7) + 2 * countValue(nearestPool, 1);

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 1);
        QVERIFY2(qRound(scalars.first()) == expected,
                 qPrintable(QStringLiteral("run %1: expected %2, got %3 (values %4)")
                                .arg(i)
                                .arg(expected)
                                .arg(qRound(scalars.first()))
                                .arg(valuesToString(values))));
    }

    // Simpler form: the @ counts the 1s of the parenthesized pool a second time.
    const QString single= QStringLiteral("(17d6c[=1])+@c[=1]");

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(single));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto values= diceValuesFromResultAsJson(m_diceParser->resultAsJSon(identity));
        QCOMPARE(values.size(), 17);

        const auto expected= 2 * countValue(values, 1);

        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 1);
        QVERIFY2(qRound(scalars.first()) == expected,
                 qPrintable(QStringLiteral("run %1: expected %2, got %3 (values %4)")
                                .arg(i)
                                .arg(expected)
                                .arg(qRound(scalars.first()))
                                .arg(valuesToString(values))));
    }
}

void TestDice::ifScalarBranchRunsOnceTest()
{
    // Regression test: the branch taken by the "i:" if operator must be
    // executed exactly once. The condition of "Ni:" is evaluated on the scalar
    // N (the number preceding the operator), not on a dice pool. For
    // "4i:[>10]{12d6}{4d6}", 4 is never greater than 10, so the false branch
    // {4d6} runs: the result holds exactly 4 dice and the scalar result is
    // their sum. Before the fix, the branch copy was executed immediately in
    // IfNode::run() and also stored in m_nextNode, so the generic execute()
    // ran it a second time: the result held 8 dice instead of 4 (and 24
    // instead of 12 for the true branch below).
    QFETCH(QString, cmd);
    QFETCH(int, expectedDiceCount);

    auto identity= [](const QString& value, const QString&, bool) { return value; };

    for(int i= 0; i < 50; ++i)
    {
        QVERIFY(m_diceParser->parseLine(cmd));
        m_diceParser->start();
        QVERIFY2(m_diceParser->humanReadableError().isEmpty(),
                 m_diceParser->humanReadableError().toStdString().c_str());
        QVERIFY2(m_diceParser->humanReadableWarning().isEmpty(),
                 m_diceParser->humanReadableWarning().toStdString().c_str());

        auto values= diceValuesFromResultAsJson(m_diceParser->resultAsJSon(identity));
        QVERIFY2(values.size() == expectedDiceCount,
                 qPrintable(QStringLiteral("run %1: expected %2 dice, got %3 (values %4)")
                                .arg(i)
                                .arg(expectedDiceCount)
                                .arg(values.size())
                                .arg(valuesToString(values))));

        const int expectedSum= std::accumulate(values.begin(), values.end(), 0);
        auto scalars= m_diceParser->scalarResultsFromEachInstruction();
        QCOMPARE(scalars.size(), 1);
        QVERIFY2(qRound(scalars.first()) == expectedSum,
                 qPrintable(QStringLiteral("run %1: expected scalar %2, got %3 (values %4)")
                                .arg(i)
                                .arg(expectedSum)
                                .arg(qRound(scalars.first()))
                                .arg(valuesToString(values))));
    }
}

void TestDice::ifScalarBranchRunsOnceTest_data()
{
    QTest::addColumn<QString>("cmd");
    QTest::addColumn<int>("expectedDiceCount");

    // The scalar 4 is never greater than 10: the false branch {4d6} runs once.
    QTest::addRow("false-branch") << "4i:[>10]{12d6}{4d6}" << 4;
    // The scalar 20 is greater than 10: the true branch {12d6} runs once.
    QTest::addRow("true-branch") << "20i:[>10]{12d6}{4d6}" << 12;
}

void TestDice::cleanupTestCase() {}

QTEST_MAIN(TestDice)

#include "tst_dice.moc"
