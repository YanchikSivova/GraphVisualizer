#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/GraphPreviewWidget.h"

#include <QApplication>

TEST_CASE("GraphPreviewWidget constructs without parent") {
    int argc = 0;
    QApplication app(argc, nullptr);
    GraphPreviewWidget widget;
    REQUIRE(widget.parent() == nullptr);
}

TEST_CASE("GraphPreviewWidget reports expected minimum width") {
    int argc = 0;
    QApplication app(argc, nullptr);
    GraphPreviewWidget widget;
    REQUIRE(widget.minimumSizeHint().width() == 640);
}

TEST_CASE("GraphPreviewWidget reports expected minimum height") {
    int argc = 0;
    QApplication app(argc, nullptr);
    GraphPreviewWidget widget;
    REQUIRE(widget.minimumSizeHint().height() == 480);
}

TEST_CASE("GraphPreviewWidget accepts graph data") {
    int argc = 0;
    QApplication app(argc, nullptr);
    GraphPreviewWidget widget;
    Graph graph;
    graph.vertices = {{0, "A", 50.0, 50.0}};
    widget.setGraph(graph);
    REQUIRE(widget.minimumSizeHint().width() == 640);
}

TEST_CASE("GraphPreviewWidget clears graph data") {
    int argc = 0;
    QApplication app(argc, nullptr);
    GraphPreviewWidget widget;
    Graph graph;
    graph.vertices = {{0, "A", 50.0, 50.0}};
    widget.setGraph(graph);
    widget.clearGraph();
    REQUIRE(widget.minimumSizeHint().height() == 480);
}
