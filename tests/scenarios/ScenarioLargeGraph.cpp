#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/LayoutEngine.h"

int main() {
    std::vector<std::vector<int>> matrix(12, std::vector<int>(12, 0));
    for (int i = 0; i < 12; ++i) {
        matrix[i][(i + 1) % 12] = 1;
        matrix[(i + 1) % 12][i] = 1;
    }

    Graph graph = GraphBuilder::build(matrix, false);
    LayoutEngine::calculatePositions(graph, 1200.0, 800.0);
    return graph.vertices.size() == 12 && graph.edges.size() == 12 ? 0 : 1;
}
