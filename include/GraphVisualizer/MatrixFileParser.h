#pragma once

#include <QString>

#include <vector>

struct MatrixParseResult {
    bool ok = false;
    QString error;
    std::vector<std::vector<int>> matrix;
};

class MatrixFileParser {
public:
    static MatrixParseResult parseFile(const QString& filePath, int expectedSize);
};
