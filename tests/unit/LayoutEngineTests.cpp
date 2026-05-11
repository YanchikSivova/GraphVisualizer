#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/LayoutEngine.h"

TEST_CASE("LayoutEngine::calculatePositions leaves empty graph unchanged") {
    Graph graph;
    LayoutEngine::calculatePositions(graph, 100.0, 100.0);
    REQUIRE(graph.vertices.empty());
}

TEST_CASE("LayoutEngine::calculatePositions places one vertex on top of circle") {
    Graph graph;
    graph.vertices.push_back({0, "A", 0.0, 0.0});
    LayoutEngine::calculatePositions(graph, 1000.0, 800.0);
    REQUIRE(graph.vertices[0].x == Catch::Approx(500.0));
    REQUIRE(graph.vertices[0].y == Catch::Approx(120.0));
}

TEST_CASE("LayoutEngine::calculatePositions keeps vertex count") {
    Graph graph;
    graph.vertices = {{0, "A"}, {1, "B"}, {2, "C"}};
    LayoutEngine::calculatePositions(graph);
    REQUIRE(graph.vertices.size() == 3);
}

TEST_CASE("LayoutEngine::calculatePositions assigns distinct positions") {
    Graph graph;
    graph.vertices = {{0, "A"}, {1, "B"}, {2, "C"}, {3, "D"}};
    LayoutEngine::calculatePositions(graph);
    REQUIRE_FALSE(graph.vertices[0].x == graph.vertices[1].x && graph.vertices[0].y == graph.vertices[1].y);
}

TEST_CASE("LayoutEngine::calculatePositions respects custom dimensions") {
    Graph graph;
    graph.vertices = {{0, "A"}, {1, "B"}};
    LayoutEngine::calculatePositions(graph, 400.0, 200.0);
    REQUIRE(graph.vertices[0].x == Catch::Approx(200.0));
    REQUIRE(graph.vertices[0].y == Catch::Approx(30.0));
}

TEST_CASE("LayoutEngine::calculatePositions skips loops during edge avoidance") {
    Graph graph;
    graph.vertices = {{0, "A"}};
    graph.edges = {{0, 0, true}};
    LayoutEngine::calculatePositions(graph, 100.0, 100.0);
    REQUIRE(graph.vertices[0].x == Catch::Approx(50.0));
    REQUIRE(graph.vertices[0].y == Catch::Approx(15.0));
}
