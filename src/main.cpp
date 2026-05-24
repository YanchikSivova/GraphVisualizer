#include "GraphVisualizer/MainWindow.h"

#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/LayoutEngine.h"
#include "GraphVisualizer/MatrixFileParser.h"
#include "GraphVisualizer/SvgRenderer.h"

#include <QApplication>
#include <QFile>
#include <QStringList>

#include <iostream>

namespace {
void printUsage() {
    std::cout
        << "GraphVisualizer\n"
        << "GUI mode:\n"
        << "  GraphVisualizer [Qt options]\n\n"
        << "CLI render mode:\n"
        << "  GraphVisualizer --render <matrix-file> --size <N> --output <graph.svg> [--directed|--undirected]\n";
}

QString optionValue(const QStringList& arguments, const QString& optionName) {
    const int index = arguments.indexOf(optionName);
    if (index < 0 || index + 1 >= arguments.size()) {
        return {};
    }

    return arguments[index + 1];
}

int runRenderMode(const QStringList& arguments) {
    const QString matrixPath = optionValue(arguments, "--render");
    const QString sizeText = optionValue(arguments, "--size");
    const QString outputPath = optionValue(arguments, "--output");

    bool sizeOk = false;
    const int size = sizeText.toInt(&sizeOk);

    if (matrixPath.isEmpty() || outputPath.isEmpty() || !sizeOk || size <= 0) {
        printUsage();
        return 2;
    }

    const MatrixParseResult parsed = MatrixFileParser::parseFile(matrixPath, size);
    if (!parsed.ok) {
        std::cerr << parsed.error.toStdString() << '\n';
        return 3;
    }

    bool isDirected = false;
    if (arguments.contains("--directed")) {
        isDirected = true;
    } else if (arguments.contains("--undirected")) {
        isDirected = false;
    } else {
        isDirected = GraphBuilder::detectDirected(parsed.matrix);
    }

    Graph graph = GraphBuilder::build(parsed.matrix, isDirected);
    LayoutEngine::calculatePositions(graph);

    QFile output(outputPath);
    if (!output.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        std::cerr << "Unable to write SVG file: " << outputPath.toStdString() << '\n';
        return 4;
    }

    output.write(SvgRenderer::render(graph).toUtf8());
    std::cout << "SVG exported to " << outputPath.toStdString() << '\n';
    return 0;
}
}

int main(int argc, char* argv[]) {
    QStringList arguments;
    for (int i = 0; i < argc; ++i) {
        arguments << QString::fromLocal8Bit(argv[i]);
    }

    if (arguments.contains("--help") || arguments.contains("-h")) {
        printUsage();
        return 0;
    }

    if (arguments.contains("--render")) {
        return runRenderMode(arguments);
    }

    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
