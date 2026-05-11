#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/LayoutEngine.h"
#include "GraphVisualizer/SvgRenderer.h"

#include <QFile>

int main() {
    const std::vector<std::vector<int>> matrix = {
        {0, 1, 0},
        {0, 0, 1},
        {1, 0, 0},
    };

    Graph graph = GraphBuilder::build(matrix, GraphBuilder::detectDirected(matrix));
    LayoutEngine::calculatePositions(graph, 900.0, 700.0);

    QFile file("scenario_directed.svg");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return 1;
    }
    file.write(SvgRenderer::render(graph).toUtf8());
    return 0;
}
