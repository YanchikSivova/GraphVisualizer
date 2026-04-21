#pragma once

#include <QString>

#include <vector>

struct Vertex {
    int id = 0;
    QString label;
    double x = 0.0;
    double y = 0.0;

    void setPosition(double newX, double newY) {
        x = newX;
        y = newY;
    }
};

struct Edge {
    int from = 0;
    int to = 0;
    bool isLoop = false;
};

struct Graph {
    std::vector<Vertex> vertices;
    std::vector<Edge> edges;
    bool isDirected = false;
};
