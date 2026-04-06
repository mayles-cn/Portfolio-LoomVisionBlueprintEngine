#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <memory>

class QAction;
class QMouseEvent;
class QKeyEvent;
class QShowEvent;
class QString;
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
    void keyPressEvent(QKeyEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void showEvent(QShowEvent* event) override;

private slots:
    void onActionNewTriggered();
    void onActionSaveTriggered();
    void onActionLoadTriggered();
    void onActionImportGroupTriggered();
    void onActionExportGroupTriggered();
    void onActionUndoTriggered();
    void onActionRedoTriggered();
    void onActionCopyTriggered();
    void onActionPasteTriggered();
    void onActionDuplicateTriggered();
    void onActionDeleteSelectionTriggered();
    void onActionClearSelectionTriggered();
    void onActionZoomInTriggered();
    void onActionZoomOutTriggered();
    void onActionZoomFitAllTriggered();
    void onActionZoomFitSelectedTriggered();
    void onActionCenterSceneTriggered();
    void onActionCreateGroupTriggered();
    void onActionToggleNodesPanelTriggered(bool checked);
    void onActionToggleStatusBarTriggered(bool checked);
    void onActionHorizontalLayoutTriggered();
    void onActionVerticalLayoutTriggered();
    void onActionShowQuickStartTriggered();
    void onActionShowShortcutsTriggered();
    void onActionShowSystemInfoTriggered();
    void onActionAboutTriggered();
    void onActionConfigureThemeTriggered();
    void onActionConfigureFontTriggered();
    void onActionConfigureCanvasTriggered();
    void onActionReloadNodeLibraryTriggered();
    void onActionRuntimeCheckTriggered();
    void onActionOpenLogDirectoryTriggered();
    void onActionResetSystemStateTriggered();
    void onActionConfigureGeneralTriggered();
    void onActionConfigureNodeLibraryTriggered();
    void onActionConfigureOpenCvTriggered();
    void onActionConfigureStartupTriggered();
    void onActionResetDefaultConfigTriggered();
    void onActionOpenUserDocsTriggered();

private:
    void applyDarkTitleBar();
    void setupUi();
    QWidget* createNodesPanel(QWidget* parent);
    QWidget* createScenePanel(QWidget* parent);
    void initializeGraphModelAndScene(
        const std::shared_ptr<QtNodes::NodeDelegateModelRegistry>& registers);
    std::shared_ptr<QtNodes::NodeDelegateModelRegistry> registerDataModels();

private:
    QWidget* m_nodesPanel = nullptr;
    DragableTreeOfNodes* m_nodesTree = nullptr;
    DropGraphicsView* m_graphicsView = nullptr;
    QtNodes::DataFlowGraphModel* m_model = nullptr;
    QtNodes::DataFlowGraphicsScene* m_scene = nullptr;
    bool m_darkTitleBarApplied = false;
};


#endif //MAINWINDOW_H
