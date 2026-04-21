#pragma once

#include "GraphTypes.h"

#include <QMainWindow>

#include <vector>

class QCheckBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QStackedWidget;
class QTableWidget;
class QTableWidgetItem;
class QWidget;

class GraphPreviewWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void handleVertexCountChanged(int value);
    void handleGraphTypeChanged(bool checked);
    void handleTableItemChanged(QTableWidgetItem* item);
    void chooseMatrixFile();
    void visualizeGraph();
    void clearMatrix();
    void exportSvg();

private:
    void setupUi();
    void rebuildTable(int size);
    std::vector<std::vector<int>> matrixFromTable() const;
    void loadMatrixIntoTable(const std::vector<std::vector<int>>& matrix);
    void setMatrixCell(int row, int column, int value);
    void syncUndirectedCell(int row, int column, int value);
    void updateModeUi();
    void showStatus(const QString& text, bool error = false);

    QSpinBox* m_vertexCountSpin = nullptr;
    QCheckBox* m_directedCheck = nullptr;
    QStackedWidget* m_modeStack = nullptr;
    QWidget* m_smallGraphPage = nullptr;
    QWidget* m_largeGraphPage = nullptr;
    QTableWidget* m_matrixTable = nullptr;
    QPushButton* m_loadFileButton = nullptr;
    QLabel* m_fileLabel = nullptr;
    QPushButton* m_visualizeButton = nullptr;
    QPushButton* m_clearButton = nullptr;
    QPushButton* m_exportButton = nullptr;
    QLabel* m_statusLabel = nullptr;
    GraphPreviewWidget* m_previewWidget = nullptr;

    QString m_loadedFilePath;
    Graph m_currentGraph;
    bool m_hasGraph = false;
    bool m_isUpdatingTable = false;
};
