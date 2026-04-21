#pragma once

#include "GraphTypes.h"

#include <vector>

class GraphBuilder {
public:
    static Graph build(const std::vector<std::vector<int>>& matrix, bool isDirected);
    static bool detectDirected(const std::vector<std::vector<int>>& matrix);
    static QString generateLabel(int index);
};
