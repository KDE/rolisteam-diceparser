cmake_minimum_required(VERSION 3.16)

project(gui VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Svg QuickControls2 WebEngineQuick)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GRAPHVIZ REQUIRED libgvc libcgraph)

qt_standard_project_setup()


qt_add_executable(diceUI
    main.cpp
    resultmodel.cpp
    resultmodel.h
    aliasmodel.h
    aliasmodel.cpp
)

qt_add_qml_module(diceUI
    URI views
    QML_FILES
        Main.qml
        AliasEdit.qml
    SOURCES diceparsercontroller.h diceparsercontroller.cpp
    SOURCES diceimageviewer.h diceimageviewer.cpp
)

target_include_directories(diceUI PRIVATE ${GRAPHVIZ_INCLUDE_DIRS})
target_link_directories(diceUI PRIVATE ${GRAPHVIZ_LIBRARY_DIRS})

set_target_properties(diceUI PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(diceUI
    PRIVATE Qt6::Quick Qt6::Svg Qt::WebEngineQuick diceparser_shared  ${GRAPHVIZ_LIBRARIES}
)

install(TARGETS diceUI
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
