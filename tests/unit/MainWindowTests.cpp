#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/MainWindow.h"

#include <QApplication>
#include <QCheckBox>
#include <QPushButton>
#include <QSpinBox>

TEST_CASE("MainWindow constructs with default state") {
    int argc = 0;
    QApplication app(argc, nullptr);
    MainWindow window;
    REQUIRE(window.windowTitle() == "Graph Visualizer");
}

TEST_CASE("MainWindow creates vertex count spin box") {
    int argc = 0;
    QApplication app(argc, nullptr);
    MainWindow window;
    REQUIRE(window.findChild<QSpinBox*>() != nullptr);
}

TEST_CASE("MainWindow default vertex count is five") {
    int argc = 0;
    QApplication app(argc, nullptr);
    MainWindow window;
    REQUIRE(window.findChild<QSpinBox*>()->value() == 5);
}

TEST_CASE("MainWindow has directed graph checkbox") {
    int argc = 0;
    QApplication app(argc, nullptr);
    MainWindow window;
    REQUIRE(window.findChild<QCheckBox*>() != nullptr);
}

TEST_CASE("MainWindow creates command buttons") {
    int argc = 0;
    QApplication app(argc, nullptr);
    MainWindow window;
    REQUIRE(window.findChildren<QPushButton*>().size() >= 3);
}
