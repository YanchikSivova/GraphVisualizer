#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/GraphBuilder.h"

#include <stdexcept>

TEST_CASE("GraphBuilder::generateLabel returns first alphabet label") {
    REQUIRE(GraphBuilder::generateLabel(0) == "A");
}

TEST_CASE("GraphBuilder::generateLabel returns last plain alphabet label") {
    REQUIRE(GraphBuilder::generateLabel(25) == "Z");
}

TEST_CASE("GraphBuilder::generateLabel adds one suffix after alphabet") {
    REQUIRE(GraphBuilder::generateLabel(26) == "A`");
}

TEST_CASE("GraphBuilder::generateLabel keeps suffix group for second alphabet") {
    REQUIRE(GraphBuilder::generateLabel(51) == "Z`");
}

TEST_CASE("GraphBuilder::generateLabel adds multiple suffixes for later groups") {
    REQUIRE(GraphBuilder::generateLabel(52) == "A``");
}

TEST_CASE("GraphBuilder::detectDirected returns false for symmetric matrix") {
    REQUIRE_FALSE(GraphBuilder::detectDirected({{0, 1}, {1, 0}}));
}

TEST_CASE("GraphBuilder::detectDirected returns true for asymmetric matrix") {
    REQUIRE(GraphBuilder::detectDirected({{0, 1}, {0, 0}}));
}

TEST_CASE("GraphBuilder::detectDirected accepts loops as undirected") {
    REQUIRE_FALSE(GraphBuilder::detectDirected({{1, 0}, {0, 1}}));
}

TEST_CASE("GraphBuilder::detectDirected returns false for one vertex") {
    REQUIRE_FALSE(GraphBuilder::detectDirected({{0}}));
}

TEST_CASE("GraphBuilder::detectDirected rejects non-square matrix") {
    REQUIRE_THROWS_AS(GraphBuilder::detectDirected({{0, 1}, {1}}), std::runtime_error);
}

TEST_CASE("GraphBuilder::build creates vertices with generated labels") {
    const Graph graph = GraphBuilder::build({{0, 0}, {0, 0}}, false);
    REQUIRE(graph.vertices.size() == 2);
    REQUIRE(graph.vertices[0].id == 0);
    REQUIRE(graph.vertices[0].label == "A");
    REQUIRE(graph.vertices[1].label == "B");
}

TEST_CASE("GraphBuilder::build creates one undirected edge for symmetric pair") {
    const Graph graph = GraphBuilder::build({{0, 1}, {1, 0}}, false);
    REQUIRE(graph.edges.size() == 1);
    REQUIRE(graph.edges[0].from == 0);
    REQUIRE(graph.edges[0].to == 1);
}

TEST_CASE("GraphBuilder::build preserves both directed directions") {
    const Graph graph = GraphBuilder::build({{0, 1}, {1, 0}}, true);
    REQUIRE(graph.isDirected);
    REQUIRE(graph.edges.size() == 2);
}

TEST_CASE("GraphBuilder::build marks loop edges") {
    const Graph graph = GraphBuilder::build({{1}}, false);
    REQUIRE(graph.edges.size() == 1);
    REQUIRE(graph.edges[0].isLoop);
}

TEST_CASE("GraphBuilder::build rejects empty matrix") {
    REQUIRE_THROWS_AS(GraphBuilder::build({}, false), std::runtime_error);
}

TEST_CASE("GraphBuilder::build rejects non-square matrix") {
    REQUIRE_THROWS_AS(GraphBuilder::build({{0, 1}, {1}}, false), std::runtime_error);
}
