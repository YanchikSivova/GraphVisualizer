#include "catch2/catch_test_macros.hpp"

#include "GraphVisualizer/MatrixFileParser.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTextStream>

namespace {
QString writeMatrixFile(QTemporaryDir& dir, const QString& name, const QString& content) {
    const QString path = dir.filePath(name);
    QFile file(path);
    REQUIRE(file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate));
    QTextStream stream(&file);
    stream << content;
    return path;
}
}

TEST_CASE("MatrixFileParser::parseFile parses valid square matrix") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", "0 1\n1 0\n");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE(result.ok);
    REQUIRE((result.matrix == std::vector<std::vector<int>>{{0, 1}, {1, 0}}));
}

TEST_CASE("MatrixFileParser::parseFile ignores empty lines and extra spaces") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", " 0   1 \n\n 1  0 \n");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE(result.ok);
    REQUIRE(result.matrix[0][1] == 1);
}

TEST_CASE("MatrixFileParser::parseFile rejects missing file") {
    const MatrixParseResult result = MatrixFileParser::parseFile("missing-file.txt", 2);
    REQUIRE_FALSE(result.ok);
    REQUIRE(result.error.contains("Unable to open"));
}

TEST_CASE("MatrixFileParser::parseFile rejects empty file") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", "");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE_FALSE(result.ok);
    REQUIRE(result.error.contains("does not contain"));
}

TEST_CASE("MatrixFileParser::parseFile rejects non-binary token") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", "0 2\n1 0\n");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE_FALSE(result.ok);
    REQUIRE(result.error.contains("only 0 and 1"));
}

TEST_CASE("MatrixFileParser::parseFile rejects wrong row count") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", "0 1\n");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE_FALSE(result.ok);
    REQUIRE(result.error.contains("rows"));
}

TEST_CASE("MatrixFileParser::parseFile rejects wrong column count") {
    QTemporaryDir dir;
    const QString path = writeMatrixFile(dir, "matrix.txt", "0 1\n1\n");
    const MatrixParseResult result = MatrixFileParser::parseFile(path, 2);
    REQUIRE_FALSE(result.ok);
    REQUIRE(result.error.contains("Each row"));
}
