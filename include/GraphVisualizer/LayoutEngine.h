#pragma once

#include "GraphTypes.h"

class LayoutEngine {
public:
    static void calculatePositions(Graph& graph, double width = 900.0, double height = 700.0);
};
