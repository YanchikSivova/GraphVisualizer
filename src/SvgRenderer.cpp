#include "GraphVisualizer/SvgRenderer.h"

#include <QPointF>
#include <QStringBuilder>
#include <QtMath>

namespace {
constexpr double kVertexRadius = 24.0;
constexpr double kArrowLength = 16.0;
constexpr double kArrowWidth = 8.0;

QString arrowHead(const QPointF& from, const QPointF& to) {
    const double dx = to.x() - from.x();
    const double dy = to.y() - from.y();
    const double length = qSqrt(dx * dx + dy * dy);
    if (qFuzzyIsNull(length)) {
        return {};
    }

    const QPointF unit(dx / length, dy / length);
    const QPointF normal(-unit.y(), unit.x());
    const QPointF base = to - unit * kArrowLength;
    const QPointF left = base + normal * kArrowWidth;
    const QPointF right = base - normal * kArrowWidth;

    return QString("<polygon points=\"%1,%2 %3,%4 %5,%6\" fill=\"#1f2937\" />")
        .arg(to.x()).arg(to.y())
        .arg(left.x()).arg(left.y())
        .arg(right.x()).arg(right.y());
}
}

QString SvgRenderer::render(const Graph& graph, int width, int height) {
    QString svg;
    svg += QString("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    svg += QString("<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%1\" height=\"%2\" viewBox=\"0 0 %1 %2\">\n")
        .arg(width)
        .arg(height);
    svg += "<rect width=\"100%\" height=\"100%\" fill=\"#f8fafc\" />\n";

    for (const Edge& edge : graph.edges) {
        const Vertex& from = graph.vertices[edge.from];
        const Vertex& to = graph.vertices[edge.to];

        if (edge.isLoop) {
            svg += QString("<path d=\"M %1 %2 C %3 %4, %5 %4, %6 %2\" fill=\"none\" stroke=\"#1f2937\" stroke-width=\"2.5\" />\n")
                .arg(from.x)
                .arg(from.y - kVertexRadius)
                .arg(from.x - 40.0)
                .arg(from.y - 70.0)
                .arg(from.x + 40.0)
                .arg(from.x);
            if (graph.isDirected) {
                svg += arrowHead(QPointF(from.x + 18.0, from.y - 56.0), QPointF(from.x + 2.0, from.y - kVertexRadius - 2.0));
                svg += "\n";
            }
            continue;
        }

        const double dx = to.x - from.x;
        const double dy = to.y - from.y;
        const double length = qSqrt(dx * dx + dy * dy);
        if (qFuzzyIsNull(length)) {
            continue;
        }

        const QPointF unit(dx / length, dy / length);
        const QPointF startPoint(from.x + unit.x() * kVertexRadius, from.y + unit.y() * kVertexRadius);
        const double endOffset = graph.isDirected ? (kVertexRadius + kArrowLength * 0.9) : kVertexRadius;
        const QPointF endPoint(to.x - unit.x() * endOffset, to.y - unit.y() * endOffset);
        const QPointF arrowTip(to.x - unit.x() * (kVertexRadius - 1.0), to.y - unit.y() * (kVertexRadius - 1.0));

        svg += QString("<line x1=\"%1\" y1=\"%2\" x2=\"%3\" y2=\"%4\" stroke=\"#1f2937\" stroke-width=\"2.5\" />\n")
            .arg(startPoint.x()).arg(startPoint.y())
            .arg(endPoint.x()).arg(endPoint.y());

        if (graph.isDirected) {
            svg += arrowHead(endPoint, arrowTip);
            svg += "\n";
        }
    }

    for (const Vertex& vertex : graph.vertices) {
        svg += QString("<circle cx=\"%1\" cy=\"%2\" r=\"%3\" fill=\"#ffffff\" stroke=\"#2563eb\" stroke-width=\"3\" />\n")
            .arg(vertex.x)
            .arg(vertex.y)
            .arg(kVertexRadius);
        svg += QString("<text x=\"%1\" y=\"%2\" text-anchor=\"middle\" dominant-baseline=\"middle\" font-family=\"Segoe UI, Arial, sans-serif\" font-size=\"16\" fill=\"#0f172a\">%3</text>\n")
            .arg(vertex.x)
            .arg(vertex.y)
            .arg(vertex.label.toHtmlEscaped());
    }

    svg += "</svg>\n";
    return svg;
}
