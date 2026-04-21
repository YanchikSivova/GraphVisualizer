#pragma once

#include "GraphTypes.h"

#include <QString>

class SvgRenderer {
public:
    static QString render(const Graph& graph, int width = 1000, int height = 800);
};
