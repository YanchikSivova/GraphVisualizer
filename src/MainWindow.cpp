#include "GraphVisualizer/MainWindow.h"

#include "GraphVisualizer/GraphBuilder.h"
#include "GraphVisualizer/GraphPreviewWidget.h"
#include "GraphVisualizer/LayoutEngine.h"
#include "GraphVisualizer/MatrixFileParser.h"
#include "GraphVisualizer/SvgRenderer.h"

#include <QCheckBox>
#include <QFile>
#include <QFileDialog>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

namespace {
constexpr int kSmallGraphLimit = 10;
constexpr int kMaxVertices = 100;
}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
    rebuildTable(m_vertexCountSpin->value());
    updateModeUi();
}

void MainWindow::setupUi() {
    setWindowTitle("Graph Visualizer");
    resize(1280, 820);

    auto* central = new QWidget(this);
    auto* rootLayout = new QHBoxLayout(central);
    auto* controlLayout = new QVBoxLayout();
    controlLayout->setSpacing(14);
    rootLayout->addLayout(controlLayout, 0);

    auto* sizeGroup = new QGroupBox("Graph setup", central);
    auto* sizeLayout = new QVBoxLayout(sizeGroup);
    auto* sizeRow = new QHBoxLayout();
    auto* sizeLabel = new QLabel("Vertices:", sizeGroup);
    m_vertexCountSpin = new QSpinBox(sizeGroup);
    m_vertexCountSpin->setRange(1, kMaxVertices);
    m_vertexCountSpin->setValue(5);
    sizeRow->addWidget(sizeLabel);
    sizeRow->addWidget(m_vertexCountSpin, 1);
    sizeLayout->addLayout(sizeRow);

    m_directedCheck = new QCheckBox("Directed graph", sizeGroup);
    sizeLayout->addWidget(m_directedCheck);
    controlLayout->addWidget(sizeGroup);

    m_modeStack = new QStackedWidget(central);

    m_smallGraphPage = new QWidget(m_modeStack);
    auto* smallLayout = new QVBoxLayout(m_smallGraphPage);
    auto* smallCaption = new QLabel("Adjacency matrix editor", m_smallGraphPage);
    m_matrixTable = new QTableWidget(m_smallGraphPage);
    m_matrixTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_matrixTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    smallLayout->addWidget(smallCaption);
    smallLayout->addWidget(m_matrixTable);
    m_modeStack->addWidget(m_smallGraphPage);

    m_largeGraphPage = new QWidget(m_modeStack);
    auto* largeLayout = new QVBoxLayout(m_largeGraphPage);
    auto* largeCaption = new QLabel("Load an adjacency matrix file", m_largeGraphPage);
    m_loadFileButton = new QPushButton("Choose file...", m_largeGraphPage);
    m_fileLabel = new QLabel("No file selected.", m_largeGraphPage);
    m_fileLabel->setWordWrap(true);
    largeLayout->addWidget(largeCaption);
    largeLayout->addWidget(m_loadFileButton);
    largeLayout->addWidget(m_fileLabel);
    largeLayout->addStretch();
    m_modeStack->addWidget(m_largeGraphPage);
    controlLayout->addWidget(m_modeStack, 1);

    auto* buttonRow = new QHBoxLayout();
    m_visualizeButton = new QPushButton("Visualize", central);
    m_clearButton = new QPushButton("Clear", central);
    m_exportButton = new QPushButton("Export SVG", central);
    m_exportButton->setEnabled(false);
    buttonRow->addWidget(m_visualizeButton);
    buttonRow->addWidget(m_clearButton);
    buttonRow->addWidget(m_exportButton);
    controlLayout->addLayout(buttonRow);

    m_statusLabel = new QLabel("Ready.", central);
    m_statusLabel->setWordWrap(true);
    controlLayout->addWidget(m_statusLabel);

    m_previewWidget = new GraphPreviewWidget(central);
    rootLayout->addWidget(m_previewWidget, 1);

    setCentralWidget(central);

    connect(m_vertexCountSpin, qOverload<int>(&QSpinBox::valueChanged), this, &MainWindow::handleVertexCountChanged);
    connect(m_directedCheck, &QCheckBox::toggled, this, &MainWindow::handleGraphTypeChanged);
    connect(m_matrixTable, &QTableWidget::itemChanged, this, &MainWindow::handleTableItemChanged);
    connect(m_loadFileButton, &QPushButton::clicked, this, &MainWindow::chooseMatrixFile);
    connect(m_visualizeButton, &QPushButton::clicked, this, &MainWindow::visualizeGraph);
    connect(m_clearButton, &QPushButton::clicked, this, &MainWindow::clearMatrix);
    connect(m_exportButton, &QPushButton::clicked, this, &MainWindow::exportSvg);
}

void MainWindow::handleVertexCountChanged(int value) {
    if (value <= kSmallGraphLimit) {
        rebuildTable(value);
    } else {
        m_loadedFilePath.clear();
        m_fileLabel->setText("No file selected.");
    }
    updateModeUi();
    m_previewWidget->clearGraph();
    m_exportButton->setEnabled(false);
    m_hasGraph = false;
}

void MainWindow::handleGraphTypeChanged(bool checked) {
    Q_UNUSED(checked);
    if (m_vertexCountSpin->value() > kSmallGraphLimit) {
        return;
    }

    if (m_directedCheck->isChecked()) {
        return;
    }

    const auto matrix = matrixFromTable();
    loadMatrixIntoTable(matrix);
}

void MainWindow::handleTableItemChanged(QTableWidgetItem* item) {
    if (m_isUpdatingTable || m_directedCheck->isChecked() || item == nullptr) {
        return;
    }

    const int row = item->row();
    const int column = item->column();
    const int value = item->checkState() == Qt::Checked ? 1 : 0;
    syncUndirectedCell(row, column, value);
}

void MainWindow::chooseMatrixFile() {
    const QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select adjacency matrix",
        QString(),
        "Text files (*.txt *.dat *.csv);;All files (*.*)"
    );

    if (filePath.isEmpty()) {
        return;
    }

    m_loadedFilePath = filePath;
    m_fileLabel->setText(filePath);
    showStatus("Matrix file selected.");
}

void MainWindow::visualizeGraph() {
    try {
        std::vector<std::vector<int>> matrix;
        bool isDirected = m_directedCheck->isChecked();

        if (m_vertexCountSpin->value() <= kSmallGraphLimit) {
            matrix = matrixFromTable();
        } else {
            if (m_loadedFilePath.isEmpty()) {
                showStatus("Please choose a matrix file first.", true);
                return;
            }

            const MatrixParseResult parseResult =
                MatrixFileParser::parseFile(m_loadedFilePath, m_vertexCountSpin->value());
            if (!parseResult.ok) {
                showStatus(parseResult.error, true);
                return;
            }

            matrix = parseResult.matrix;
            isDirected = GraphBuilder::detectDirected(matrix);
            m_directedCheck->setChecked(isDirected);
        }

        m_currentGraph = GraphBuilder::build(matrix, isDirected);
        LayoutEngine::calculatePositions(m_currentGraph, m_previewWidget->width(), m_previewWidget->height());
        m_previewWidget->setGraph(m_currentGraph);
        m_exportButton->setEnabled(true);
        m_hasGraph = true;

        showStatus(QString("Graph built successfully. Type: %1.")
            .arg(m_currentGraph.isDirected ? "directed" : "undirected"));
    } catch (const std::exception& exception) {
        showStatus(exception.what(), true);
    }
}

void MainWindow::clearMatrix() {
    if (m_vertexCountSpin->value() > kSmallGraphLimit) {
        m_loadedFilePath.clear();
        m_fileLabel->setText("No file selected.");
        showStatus("Selected file has been cleared.");
        return;
    }

    m_isUpdatingTable = true;
    for (int row = 0; row < m_matrixTable->rowCount(); ++row) {
        for (int column = 0; column < m_matrixTable->columnCount(); ++column) {
            if (auto* item = m_matrixTable->item(row, column)) {
                item->setCheckState(Qt::Unchecked);
            }
        }
    }
    m_isUpdatingTable = false;
    showStatus("Matrix has been cleared.");
}

void MainWindow::exportSvg() {
    if (!m_hasGraph) {
        showStatus("Build the graph before exporting.", true);
        return;
    }

    const QString filePath = QFileDialog::getSaveFileName(
        this,
        "Export graph to SVG",
        "graph.svg",
        "SVG files (*.svg)"
    );

    if (filePath.isEmpty()) {
        return;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        showStatus("Unable to write the SVG file.", true);
        return;
    }

    const QString svg = SvgRenderer::render(m_currentGraph);
    file.write(svg.toUtf8());
    file.close();

    showStatus("SVG exported successfully.");
}

void MainWindow::rebuildTable(int size) {
    m_isUpdatingTable = true;
    m_matrixTable->clear();
    m_matrixTable->setRowCount(size);
    m_matrixTable->setColumnCount(size);

    QStringList headers;
    for (int i = 0; i < size; ++i) {
        headers << GraphBuilder::generateLabel(i);
    }
    m_matrixTable->setHorizontalHeaderLabels(headers);
    m_matrixTable->setVerticalHeaderLabels(headers);

    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            auto* item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);
            item->setCheckState(Qt::Unchecked);
            m_matrixTable->setItem(row, column, item);
        }
    }
    m_isUpdatingTable = false;
}

std::vector<std::vector<int>> MainWindow::matrixFromTable() const {
    const int size = m_matrixTable->rowCount();
    std::vector<std::vector<int>> matrix(size, std::vector<int>(size, 0));

    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            if (const auto* item = m_matrixTable->item(row, column)) {
                matrix[row][column] = item->checkState() == Qt::Checked ? 1 : 0;
            }
        }
    }

    return matrix;
}

void MainWindow::loadMatrixIntoTable(const std::vector<std::vector<int>>& matrix) {
    m_isUpdatingTable = true;
    for (int row = 0; row < static_cast<int>(matrix.size()); ++row) {
        for (int column = 0; column < static_cast<int>(matrix[row].size()); ++column) {
            setMatrixCell(row, column, matrix[row][column]);
            if (!m_directedCheck->isChecked()) {
                setMatrixCell(column, row, matrix[row][column]);
            }
        }
    }
    m_isUpdatingTable = false;
}

void MainWindow::setMatrixCell(int row, int column, int value) {
    if (auto* item = m_matrixTable->item(row, column)) {
        item->setCheckState(value == 0 ? Qt::Unchecked : Qt::Checked);
    }
}

void MainWindow::syncUndirectedCell(int row, int column, int value) {
    if (row == column) {
        return;
    }

    m_isUpdatingTable = true;
    setMatrixCell(column, row, value);
    m_isUpdatingTable = false;
}

void MainWindow::updateModeUi() {
    const bool smallMode = m_vertexCountSpin->value() <= kSmallGraphLimit;
    m_modeStack->setCurrentWidget(smallMode ? m_smallGraphPage : m_largeGraphPage);
    m_directedCheck->setEnabled(smallMode);
    m_clearButton->setText(smallMode ? "Clear" : "Reset file");
}

void MainWindow::showStatus(const QString& text, bool error) {
    m_statusLabel->setText(text);
    m_statusLabel->setStyleSheet(error ? "color: #b91c1c;" : "color: #166534;");
}
