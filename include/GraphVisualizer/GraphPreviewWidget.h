#pragma once

#include "GraphTypes.h"

#include <QWidget>

class GraphPreviewWidget : public QWidget {
    Q_OBJECT

public:
    explicit GraphPreviewWidget(QWidget* parent = nullptr);

    void setGraph(const Graph& graph);
    void clearGraph();
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Graph m_graph;
    bool m_hasGraph = false;
};
