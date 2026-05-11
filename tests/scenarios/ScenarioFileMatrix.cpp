#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/LayoutEngine.h"
#include "GraphVisualizer/MatrixFileParser.h"
#include "GraphVisualizer/SvgRenderer.h"

#include <QFile>

int main() {
    QFile input("scenario_matrix.txt");
    if (!input.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return 1;
    }
    input.write("0 1 0\n1 0 1\n0 1 0\n");
    input.close();

    const MatrixParseResult parsed = MatrixFileParser::parseFile("scenario_matrix.txt", 3);
    if (!parsed.ok) {
        return 2;
    }

    Graph graph = GraphBuilder::build(parsed.matrix, GraphBuilder::detectDirected(parsed.matrix));
    LayoutEngine::calculatePositions(graph);
    const QString svg = SvgRenderer::render(graph);
    return svg.contains("<circle") ? 0 : 3;
}
