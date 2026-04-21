#include "GraphVisualizer/LayoutEngine.h"

#include <QtMath>

namespace {
double distanceToSegment(double px, double py, double ax, double ay, double bx, double by) {
    const double dx = bx - ax;
    const double dy = by - ay;
    const double lengthSquared = dx * dx + dy * dy;
    if (qFuzzyIsNull(lengthSquared)) {
        return qSqrt((px - ax) * (px - ax) + (py - ay) * (py - ay));
    }

    double t = ((px - ax) * dx + (py - ay) * dy) / lengthSquared;
    t = qBound(0.0, t, 1.0);
    const double projX = ax + t * dx;
    const double projY = ay + t * dy;
    return qSqrt((px - projX) * (px - projX) + (py - projY) * (py - projY));
}
}

void LayoutEngine::calculatePositions(Graph& graph, double width, double height) {
    const int count = static_cast<int>(graph.vertices.size());
    if (count == 0) {
        return;
    }

    const double centerX = width / 2.0;
    const double centerY = height / 2.0;
    const double radius = qMin(width, height) * 0.35;

    for (int i = 0; i < count; ++i) {
        const double angle = (2.0 * M_PI * i) / count - M_PI_2;
        graph.vertices[i].setPosition(
            centerX + radius * qCos(angle),
            centerY + radius * qSin(angle)
        );
    }

    const double minEdgeDistance = 48.0;
    for (int iteration = 0; iteration < 12; ++iteration) {
        bool moved = false;

        for (const Edge& edge : graph.edges) {
            if (edge.isLoop) {
                continue;
            }

            const Vertex& from = graph.vertices[edge.from];
            const Vertex& to = graph.vertices[edge.to];

            for (Vertex& vertex : graph.vertices) {
                if (vertex.id == edge.from || vertex.id == edge.to) {
                    continue;
                }

                const double distance = distanceToSegment(vertex.x, vertex.y, from.x, from.y, to.x, to.y);
                if (distance >= minEdgeDistance) {
                    continue;
                }

                const double pushAngle = qAtan2(vertex.y - centerY, vertex.x - centerX);
                vertex.x += qCos(pushAngle) * 12.0;
                vertex.y += qSin(pushAngle) * 12.0;
                moved = true;
            }
        }

        if (!moved) {
            break;
        }
    }
}
