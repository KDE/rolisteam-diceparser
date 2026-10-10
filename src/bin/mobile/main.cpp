// Copyright (C) 2026 Renaud Guezennec
// SPDX-License-Identifier: GPL-3.0-or-later
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "maincontroler.h"

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    MainControler* main= new MainControler();

    QQmlApplicationEngine engine;
    main->initEngine(&engine);
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    // main->setConnections(&engine);

    return app.exec();
}
