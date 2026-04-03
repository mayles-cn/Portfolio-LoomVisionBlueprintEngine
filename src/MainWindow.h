//
// Created by pablo on 2/24/24.
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

class QAction;
class QMouseEvent;
class QWidget;

class DragableTreeOfNodes;
class DropGraphicsView;

namespace QtNodes {
    class DataFlowGraphicsScene;
    class DataFlowGraphModel;
    class NodeDelegateModelRegistry;
}

class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    ~MainWindow() override;

protected:
    void mouseMoveEvent(QMouseEvent* event) override;

private slots:
    void onActionSaveTriggered();

    void onActionLoadTriggered();

private:
    void setupUi();
    QWidget* createNodesPanel(QWidget* parent);
    QWidget* createScenePanel(QWidget* parent);
    std::shared_ptr<QtNodes::NodeDelegateModelRegistry> registerDataModels();

private:
    DragableTreeOfNodes* m_nodesTree = nullptr;
    DropGraphicsView* m_graphicsView = nullptr;
    QAction* m_saveAction = nullptr;
    QAction* m_loadAction = nullptr;
    QtNodes::DataFlowGraphModel* m_model = nullptr;
    QtNodes::DataFlowGraphicsScene* m_scene = nullptr;
};


#endif //MAINWINDOW_H
