#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "diceparser/diceparser.h"
#include <QMainWindow>
#include <memory>

class DiceParser;
namespace Ui
{
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent= 0);
    ~MainWindow();

protected slots:
    void rollDiceCommand();

private:
    Ui::MainWindow* ui;
    std::unique_ptr<DiceParser> m_diceParser;
};

#endif // MAINWINDOW_H
