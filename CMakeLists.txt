cmake_minimum_required(VERSION 3.5)

project(MyQtApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MyQtApp
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        dropwidget.h
        ClassGenerator.cpp
        ClassGenerator.h
        ClassParser.cpp
        ClassParser.h
        EditGeneratedClassWindow.cpp
        EditGeneratedClassWindow.h
        EditGeneratedClassWindow.ui
)

target_include_directories(MyQtApp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(MyQtApp PRIVATE Qt6::Widgets)
