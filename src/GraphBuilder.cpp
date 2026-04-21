#include "GraphVisualizer/GraphBuilder.h"

#include <stdexcept>

Graph GraphBuilder::build(const std::vector<std::vector<int>>& matrix, bool isDirected) {
    const int size = static_cast<int>(matrix.size());
    if (size == 0) {
        throw std::runtime_error("Adjacency matrix is empty.");
    }

    Graph graph;
    graph.isDirected = isDirected;
    graph.vertices.reserve(size);

    for (int i = 0; i < size; ++i) {
        if (static_cast<int>(matrix[i].size()) != size) {
            throw std::runtime_error("Adjacency matrix must be square.");
        }

        Vertex vertex;
        vertex.id = i;
        vertex.label = generateLabel(i);
        graph.vertices.push_back(vertex);
    }

    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            if (matrix[row][col] == 0) {
                continue;
            }

            if (!isDirected && col < row) {
                continue;
            }

            Edge edge;
            edge.from = row;
            edge.to = col;
            edge.isLoop = row == col;
            graph.edges.push_back(edge);
        }
    }

    return graph;
}

bool GraphBuilder::detectDirected(const std::vector<std::vector<int>>& matrix) {
    const int size = static_cast<int>(matrix.size());
    for (int row = 0; row < size; ++row) {
        if (static_cast<int>(matrix[row].size()) != size) {
            throw std::runtime_error("Adjacency matrix must be square.");
        }

        for (int col = 0; col < size; ++col) {
            if (matrix[row][col] != matrix[col][row]) {
                return true;
            }
        }
    }

    return false;
}

QString GraphBuilder::generateLabel(int index) {
    const int alphabetSize = 26;
    const QChar base = QChar(u'A' + (index % alphabetSize));
    const int suffixCount = index / alphabetSize;
    return QString(base) + QString(suffixCount, QChar(u'`'));
}
