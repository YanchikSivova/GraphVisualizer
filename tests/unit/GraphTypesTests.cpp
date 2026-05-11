#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/GraphTypes.h"

TEST_CASE("Vertex::setPosition stores zero coordinates") {
    Vertex vertex;
    vertex.setPosition(0.0, 0.0);
    REQUIRE(vertex.x == 0.0);
    REQUIRE(vertex.y == 0.0);
}

TEST_CASE("Vertex::setPosition stores positive coordinates") {
    Vertex vertex;
    vertex.setPosition(12.5, 40.0);
    REQUIRE(vertex.x == 12.5);
    REQUIRE(vertex.y == 40.0);
}

TEST_CASE("Vertex::setPosition stores negative coordinates") {
    Vertex vertex;
    vertex.setPosition(-7.0, -13.5);
    REQUIRE(vertex.x == -7.0);
    REQUIRE(vertex.y == -13.5);
}

TEST_CASE("Vertex::setPosition stores mixed-sign coordinates") {
    Vertex vertex;
    vertex.setPosition(-2.25, 99.75);
    REQUIRE(vertex.x == -2.25);
    REQUIRE(vertex.y == 99.75);
}

TEST_CASE("Vertex::setPosition overwrites previous coordinates") {
    Vertex vertex;
    vertex.setPosition(1.0, 2.0);
    vertex.setPosition(3.0, 4.0);
    REQUIRE(vertex.x == 3.0);
    REQUIRE(vertex.y == 4.0);
}
