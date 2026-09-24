#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow), m_diceParser{new DiceParser}
{
    ui->setupUi(this);

    connect(ui->m_rollButton, &QPushButton::pressed, this, &MainWindow::rollDiceCommand);
}

MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::rollDiceCommand()
{
    QString cmd= ui->m_cmdEdit->text();

    if(m_diceParser->parseLine(cmd))
    {
        m_diceParser->start();
        auto result= m_diceParser->resultAsJSon([](const QString& result, const QString&, bool) { return result; });

        ui->m_resultPanel->setPlainText(result);

        ui->m_treeedit->setPlainText(m_diceParser->dumpObjectTree());
    }
}
