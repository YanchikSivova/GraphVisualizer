#include "GraphVisualizer/GraphPreviewWidget.h"

#include <QLineF>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {
constexpr double kVertexRadius = 24.0;
constexpr double kArrowLength = 16.0;
constexpr double kArrowWidth = 8.0;

void drawArrow(QPainter& painter, const QPointF& from, const QPointF& to) {
    const QLineF line(from, to);
    if (qFuzzyIsNull(line.length())) {
        return;
    }

    const double dx = to.x() - from.x();
    const double dy = to.y() - from.y();
    const double length = qSqrt(dx * dx + dy * dy);
    const QPointF unit(dx / length, dy / length);
    const QPointF normal(-unit.y(), unit.x());

    const QPointF base = to - unit * kArrowLength;
    const QPointF left = base + normal * kArrowWidth;
    const QPointF right = base - normal * kArrowWidth;
    painter.drawPolygon(QPolygonF() << to << left << right);
}
}

GraphPreviewWidget::GraphPreviewWidget(QWidget* parent)
    : QWidget(parent) {
    setAutoFillBackground(true);
}

void GraphPreviewWidget::setGraph(const Graph& graph) {
    m_graph = graph;
    m_hasGraph = true;
    update();
}

void GraphPreviewWidget::clearGraph() {
    m_graph = Graph{};
    m_hasGraph = false;
    update();
}

QSize GraphPreviewWidget::minimumSizeHint() const {
    return {640, 480};
}

void GraphPreviewWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.fillRect(rect(), QColor("#f8fafc"));

    if (!m_hasGraph) {
        painter.setPen(QColor("#475569"));
        painter.drawText(rect(), Qt::AlignCenter, "Visualization preview will appear here.");
        return;
    }

    painter.setPen(QPen(QColor("#1f2937"), 2.5));
    painter.setBrush(QColor("#1f2937"));

    for (const Edge& edge : m_graph.edges) {
        const Vertex& from = m_graph.vertices[edge.from];
        const Vertex& to = m_graph.vertices[edge.to];

        if (edge.isLoop) {
            QPainterPath path;
            path.moveTo(from.x, from.y - kVertexRadius);
            path.cubicTo(from.x - 40.0, from.y - 70.0, from.x + 40.0, from.y - 70.0, from.x, from.y - kVertexRadius);
            painter.setBrush(Qt::NoBrush);
            painter.drawPath(path);
            painter.setBrush(QColor("#1f2937"));
            if (m_graph.isDirected) {
                drawArrow(painter, QPointF(from.x + 18.0, from.y - 56.0), QPointF(from.x + 2.0, from.y - kVertexRadius - 2.0));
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
        const double endOffset = m_graph.isDirected ? (kVertexRadius + kArrowLength * 0.9) : kVertexRadius;
        const QPointF endPoint(to.x - unit.x() * endOffset, to.y - unit.y() * endOffset);
        const QPointF arrowTip(to.x - unit.x() * (kVertexRadius - 1.0), to.y - unit.y() * (kVertexRadius - 1.0));

        painter.drawLine(startPoint, endPoint);
        if (m_graph.isDirected) {
            drawArrow(painter, endPoint, arrowTip);
        }
    }

    painter.setBrush(Qt::white);
    painter.setPen(QPen(QColor("#2563eb"), 3));
    for (const Vertex& vertex : m_graph.vertices) {
        painter.drawEllipse(QPointF(vertex.x, vertex.y), kVertexRadius, kVertexRadius);
        painter.setPen(QColor("#0f172a"));
        painter.drawText(QRectF(vertex.x - 25.0, vertex.y - 12.0, 50.0, 24.0), Qt::AlignCenter, vertex.label);
        painter.setPen(QPen(QColor("#2563eb"), 3));
    }
}
