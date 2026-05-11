#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/SvgRenderer.h"

namespace {
Graph sampleGraph(bool directed = false) {
    Graph graph;
    graph.isDirected = directed;
    graph.vertices = {{0, "A", 100.0, 100.0}, {1, "B", 200.0, 100.0}};
    graph.edges = {{0, 1, false}};
    return graph;
}
}

TEST_CASE("SvgRenderer::render writes XML and svg root") {
    const QString svg = SvgRenderer::render(sampleGraph(), 300, 200);
    REQUIRE(svg.startsWith("<?xml"));
    REQUIRE(svg.contains("<svg"));
}

TEST_CASE("SvgRenderer::render writes requested dimensions") {
    const QString svg = SvgRenderer::render(sampleGraph(), 320, 240);
    REQUIRE(svg.contains("width=\"320\""));
    REQUIRE(svg.contains("height=\"240\""));
}

TEST_CASE("SvgRenderer::render draws vertices") {
    const QString svg = SvgRenderer::render(sampleGraph());
    REQUIRE(svg.contains("<circle"));
    REQUIRE(svg.contains(">A</text>"));
}

TEST_CASE("SvgRenderer::render escapes vertex labels") {
    Graph graph = sampleGraph();
    graph.vertices[0].label = "<A&";
    const QString svg = SvgRenderer::render(graph);
    REQUIRE(svg.contains("&lt;A&amp;"));
}

TEST_CASE("SvgRenderer::render draws undirected edge without arrow polygon") {
    const QString svg = SvgRenderer::render(sampleGraph(false));
    REQUIRE(svg.contains("<line"));
    REQUIRE_FALSE(svg.contains("<polygon"));
}

TEST_CASE("SvgRenderer::render draws directed edge with arrow polygon") {
    const QString svg = SvgRenderer::render(sampleGraph(true));
    REQUIRE(svg.contains("<polygon"));
}

TEST_CASE("SvgRenderer::render draws loop edge as path") {
    Graph graph;
    graph.vertices = {{0, "A", 100.0, 100.0}};
    graph.edges = {{0, 0, true}};
    const QString svg = SvgRenderer::render(graph);
    REQUIRE(svg.contains("<path"));
}
