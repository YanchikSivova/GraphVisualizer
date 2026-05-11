#include "GraphVisualizer/MatrixFileParser.h"

#include <QFile>

int main() {
    QFile input("scenario_invalid_matrix.txt");
    if (!input.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        return 1;
    }
    input.write("0 1\n1 x\n");
    input.close();

    const MatrixParseResult parsed = MatrixFileParser::parseFile("scenario_invalid_matrix.txt", 2);
    return (!parsed.ok && parsed.error.contains("only 0 and 1")) ? 0 : 2;
}
