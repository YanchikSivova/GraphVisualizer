#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/LayoutEngine.h"
#include "GraphVisualizer/SvgRenderer.h"

#include <QFile>
#include <QTextStream>

int main() {
    const std::vector<std::vector<int>> matrix = {
        {0, 1, 0, 1},
        {1, 0, 1, 0},
        {0, 1, 0, 1},
        {1, 0, 1, 0},
    };

    Graph graph = GraphBuilder::build(matrix, false);
    LayoutEngine::calculatePositions(graph);

    QFile file("scenario_small_undirected.svg");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return 1;
    }

    QTextStream stream(&file);
    stream << SvgRenderer::render(graph);
    return 0;
}
