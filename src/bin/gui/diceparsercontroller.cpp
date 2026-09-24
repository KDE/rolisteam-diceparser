#include "diceparsercontroller.h"

DiceParserController::DiceParserController(QObject* parent)
    : QObject{parent}, m_diceParser{new DiceParser}, m_model{new ResultModel}
{
}

ResultModel* DiceParserController::resultModel() const
{
    return m_model.get();
}

QString DiceParserController::result() const
{
    return m_model->latestResult().json;
}

void DiceParserController::roll(const QString& cmd)
{
    if(!m_diceParser->parseLine(cmd))
        return;

    m_diceParser->start();
    auto result= m_diceParser->resultAsJSon([](const QString& result, const QString&, bool) { return result; });
    auto dot= m_diceParser->dumpObjectTree();

    m_model->addResult(result, dot);

    emit resultChanged();
}

QString DiceParserController::objectTree() const
{
    return m_model->latestResult().objectTree;
}

QByteArray DiceParserController::imageData() const
{
    return m_model->latestResult().imageData;
}
