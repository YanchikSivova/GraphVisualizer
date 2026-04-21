#include "GraphVisualizer/MatrixFileParser.h"

#include <QFile>
#include <QRegularExpression>
#include <QTextStream>

namespace {
bool isBinaryToken(const QString& token) {
    return token == "0" || token == "1";
}
}

MatrixParseResult MatrixFileParser::parseFile(const QString& filePath, int expectedSize) {
    MatrixParseResult result;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        result.error = "Unable to open the selected file.";
        return result;
    }

    QTextStream stream(&file);
    std::vector<std::vector<int>> matrix;

    while (!stream.atEnd()) {
        const QString line = stream.readLine().trimmed();
        if (line.isEmpty()) {
            continue;
        }

        const QStringList tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
        std::vector<int> row;
        row.reserve(tokens.size());

        for (const QString& token : tokens) {
            if (!isBinaryToken(token)) {
                result.error = "The file may contain only 0 and 1 values.";
                return result;
            }
            row.push_back(token.toInt());
        }

        matrix.push_back(row);
    }

    if (matrix.empty()) {
        result.error = "The selected file does not contain matrix data.";
        return result;
    }

    if (static_cast<int>(matrix.size()) != expectedSize) {
        result.error = QString("The file contains %1 rows, but %2 were expected.")
            .arg(matrix.size())
            .arg(expectedSize);
        return result;
    }

    for (const auto& row : matrix) {
        if (static_cast<int>(row.size()) != expectedSize) {
            result.error = QString("Each row must contain exactly %1 values.").arg(expectedSize);
            return result;
        }
    }

    result.ok = true;
    result.matrix = std::move(matrix);
    return result;
}
