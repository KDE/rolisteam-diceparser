cmake_minimum_required(VERSION 3.16)
project(diceGui)


find_package(Qt6 ${QT_REQUIRED_VERSION} CONFIG REQUIRED COMPONENTS Core Widgets Svg LinguistTools)


qt_standard_project_setup()


qt_add_executable(diceGui
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    main.cpp
)
set(diceparser_shared_INCLUDE_DIRS "../diceparser")

target_link_libraries(diceGui PRIVATE Qt6::Core Qt6::Widgets Qt6::Svg diceparser_shared)