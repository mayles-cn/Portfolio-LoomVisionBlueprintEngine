#include "MainWindow.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QColor>
#include <QDialog>
#include <QIcon>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QMouseEvent>
#include <QShowEvent>
#include <QSplitter>
#include <QStatusBar>
#include <QStringList>
#include <QSysInfo>
#include <QToolBar>
#include <QVBoxLayout>
#include <QWidget>

#include "StyleSettings.h"
#include "VersionInfo.h"
#include "CustomWidgets/DragableTreeOfNodes.h"
#include "CustomWidgets/DropGraphicsView.h"
#include "CustomWidgets/WindowTitleBar.h"
#include "Dialogs/CanvasSettingsDialog.h"
#include "Dialogs/FontSettingsDialog.h"
#include "Dialogs/ThemeSettingsDialog.h"
#include "Nodes/NodesInclude.h"

#include <QtNodes/internal/DataFlowGraphicsScene.h>
#include <QtNodes/internal/DataFlowGraphModel.hpp>
#include <QtNodes/internal/GroupGraphicsObject.hpp>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
#endif

#ifdef _WIN32
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_CAPTION_COLOR
#define DWMWA_CAPTION_COLOR 35
#endif
#ifndef DWMWA_TEXT_COLOR
#define DWMWA_TEXT_COLOR 36
#endif
#endif

namespace {

#ifdef _WIN32
COLORREF colorToColorRef(const QColor& color)
{
    return RGB(color.red(), color.green(), color.blue());
}
#endif

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setupUi();

    const auto registers = registerDataModels();
    m_nodesTree->fillTreeWidget(registers);

    m_model = new QtNodes::DataFlowGraphModel(registers);
    m_scene = new QtNodes::DataFlowGraphicsScene(*m_model);
    m_model->setParent(m_scene);

    m_graphicsView->setMapGroupNames(m_nodesTree->getMapGroupNames());
    m_graphicsView->setDataFlowScene(m_scene);
    m_graphicsView->setScene(m_scene);

    connect(m_scene, &QtNodes::DataFlowGraphicsScene::sceneLoaded, this, [this]() {
        m_scene->undoStack().clear();
        m_graphicsView->zoomFitAll();
        statusBar()->showMessage(tr("已加载工作流"), 3000);
    });
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi() {
    const auto& style = AppStyle::current();

    setObjectName("MainWindow");
    resize(1280, 800);
    setMinimumSize(1024, 680);
    setWindowTitle(AppVersion::mainWindowTitle());
    setWindowFlag(Qt::FramelessWindowHint, true);

    auto* centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralwidget");

    auto* rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setObjectName("rootLayout");
    rootLayout->setContentsMargins(style.mainWindowContentMargin,
                                   style.mainWindowContentMargin,
                                   style.mainWindowContentMargin,
                                   style.mainWindowContentMargin);

    auto* splitter = new QSplitter(Qt::Horizontal, centralWidget);
    splitter->setObjectName("splitter");

    m_nodesPanel = createNodesPanel(splitter);
    splitter->addWidget(m_nodesPanel);
    splitter->addWidget(createScenePanel(splitter));
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setHandleWidth(style.mainWindowSplitterHandleWidth);
    splitter->setSizes({style.mainWindowLeftPanelWidth, style.mainWindowRightPanelWidth});

    rootLayout->addWidget(splitter);
    setCentralWidget(centralWidget);

    auto* topChromeWidget = new QWidget(this);
    topChromeWidget->setObjectName("topChromeWidget");
    auto* topChromeLayout = new QVBoxLayout(topChromeWidget);
    topChromeLayout->setContentsMargins(0, 0, 0, 0);
    topChromeLayout->setSpacing(0);

    auto* titleBar = new WindowTitleBar(this, topChromeWidget);
    topChromeLayout->addWidget(titleBar);

    auto* mainMenuBar = new QMenuBar(topChromeWidget);
    mainMenuBar->setObjectName("menubar");
    topChromeLayout->addWidget(mainMenuBar);
    setMenuWidget(topChromeWidget);

    auto* fileMenu = mainMenuBar->addMenu(tr("文件"));
    auto* newAction = fileMenu->addAction(tr("新建工作流"));
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::onActionNewTriggered);

    auto* loadAction = fileMenu->addAction(tr("打开工作流..."));
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onActionLoadTriggered);

    auto* saveAction = fileMenu->addAction(tr("保存工作流..."));
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onActionSaveTriggered);

    fileMenu->addSeparator();

    auto* importGroupAction = fileMenu->addAction(tr("导入节点组..."));
    connect(importGroupAction, &QAction::triggered, this, &MainWindow::onActionImportGroupTriggered);

    auto* exportGroupAction = fileMenu->addAction(tr("导出选中分组..."));
    connect(exportGroupAction, &QAction::triggered, this, &MainWindow::onActionExportGroupTriggered);

    fileMenu->addSeparator();

    auto* exitAction = fileMenu->addAction(tr("退出"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    auto* settingsMenu = mainMenuBar->addMenu(tr("设置"));

    auto* showNodesPanelAction = settingsMenu->addAction(tr("显示节点面板"));
    showNodesPanelAction->setCheckable(true);
    showNodesPanelAction->setChecked(true);
    connect(showNodesPanelAction,
            &QAction::toggled,
            this,
            &MainWindow::onActionToggleNodesPanelTriggered);

    auto* showStatusBarAction = settingsMenu->addAction(tr("显示状态栏"));
    showStatusBarAction->setCheckable(true);
    showStatusBarAction->setChecked(true);
    connect(showStatusBarAction,
            &QAction::toggled,
            this,
            &MainWindow::onActionToggleStatusBarTriggered);

    settingsMenu->addSeparator();

    auto* layoutMenu = settingsMenu->addMenu(tr("布局方向"));
    auto* layoutActionGroup = new QActionGroup(layoutMenu);
    layoutActionGroup->setExclusive(true);

    auto* horizontalLayoutAction = layoutMenu->addAction(tr("水平布局"));
    horizontalLayoutAction->setCheckable(true);
    horizontalLayoutAction->setChecked(true);
    layoutActionGroup->addAction(horizontalLayoutAction);
    connect(horizontalLayoutAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionHorizontalLayoutTriggered);

    auto* verticalLayoutAction = layoutMenu->addAction(tr("垂直布局"));
    verticalLayoutAction->setCheckable(true);
    layoutActionGroup->addAction(verticalLayoutAction);
    connect(verticalLayoutAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionVerticalLayoutTriggered);

    settingsMenu->addSeparator();

    auto* fitAllAction = settingsMenu->addAction(tr("适配全部"));
    connect(fitAllAction, &QAction::triggered, this, &MainWindow::onActionZoomFitAllTriggered);

    auto* fitSelectedAction = settingsMenu->addAction(tr("适配选中"));
    connect(fitSelectedAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionZoomFitSelectedTriggered);

    auto* centerSceneAction = settingsMenu->addAction(tr("场景居中"));
    connect(centerSceneAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionCenterSceneTriggered);

    auto* toolsMenu = mainMenuBar->addMenu(tr("工具"));

    auto* undoAction = toolsMenu->addAction(tr("撤销"));
    undoAction->setShortcuts(QKeySequence::Undo);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onActionUndoTriggered);

    auto* redoAction = toolsMenu->addAction(tr("重做"));
    redoAction->setShortcuts(QKeySequence::Redo);
    connect(redoAction, &QAction::triggered, this, &MainWindow::onActionRedoTriggered);

    toolsMenu->addSeparator();

    auto* copyAction = toolsMenu->addAction(tr("复制"));
    copyAction->setShortcuts(QKeySequence::Copy);
    connect(copyAction, &QAction::triggered, this, &MainWindow::onActionCopyTriggered);

    auto* pasteAction = toolsMenu->addAction(tr("粘贴"));
    pasteAction->setShortcuts(QKeySequence::Paste);
    connect(pasteAction, &QAction::triggered, this, &MainWindow::onActionPasteTriggered);

    auto* duplicateAction = toolsMenu->addAction(tr("复制副本"));
    duplicateAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_D));
    connect(duplicateAction, &QAction::triggered, this, &MainWindow::onActionDuplicateTriggered);

    auto* deleteSelectionAction = toolsMenu->addAction(tr("删除选中"));
    deleteSelectionAction->setShortcut(QKeySequence::Delete);
    connect(deleteSelectionAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionDeleteSelectionTriggered);

    auto* clearSelectionAction = toolsMenu->addAction(tr("清除选择"));
    clearSelectionAction->setShortcut(Qt::Key_Escape);
    connect(clearSelectionAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionClearSelectionTriggered);

    toolsMenu->addSeparator();

    auto* zoomInAction = toolsMenu->addAction(tr("放大"));
    zoomInAction->setShortcut(QKeySequence::ZoomIn);
    connect(zoomInAction, &QAction::triggered, this, &MainWindow::onActionZoomInTriggered);

    auto* zoomOutAction = toolsMenu->addAction(tr("缩小"));
    zoomOutAction->setShortcut(QKeySequence::ZoomOut);
    connect(zoomOutAction, &QAction::triggered, this, &MainWindow::onActionZoomOutTriggered);

    toolsMenu->addSeparator();

    auto* createGroupAction = toolsMenu->addAction(tr("从选中创建分组"));
    connect(createGroupAction, &QAction::triggered, this, &MainWindow::onActionCreateGroupTriggered);

    auto* systemMenu = mainMenuBar->addMenu(tr("系统"));

    auto* systemInfoAction = systemMenu->addAction(tr("系统信息"));
    connect(systemInfoAction, &QAction::triggered, this, &MainWindow::onActionShowSystemInfoTriggered);

    auto* reloadRegistryAction = systemMenu->addAction(tr("重新加载节点库"));
    connect(reloadRegistryAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* runtimeCheckAction = systemMenu->addAction(tr("运行环境检查"));
    connect(runtimeCheckAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* openLogAction = systemMenu->addAction(tr("打开日志目录"));
    connect(openLogAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* resetSystemStateAction = systemMenu->addAction(tr("重置系统状态"));
    connect(resetSystemStateAction,
            &QAction::triggered,
            this,
            &MainWindow::onPlaceholderActionTriggered);

    auto* configMenu = mainMenuBar->addMenu(tr("配置"));

    auto* generalConfigAction = configMenu->addAction(tr("常规配置..."));
    connect(generalConfigAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* nodeLibraryConfigAction = configMenu->addAction(tr("节点库配置..."));
    connect(nodeLibraryConfigAction,
            &QAction::triggered,
            this,
            &MainWindow::onPlaceholderActionTriggered);

    auto* openCvConfigAction = configMenu->addAction(tr("图像/OpenCV 配置..."));
    connect(openCvConfigAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* startupConfigAction = configMenu->addAction(tr("启动配置..."));
    connect(startupConfigAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    configMenu->addSeparator();

    auto* appearanceMenu = configMenu->addMenu(QStringLiteral(u"\u5916\u89c2"));

    auto* configureThemeAction
        = appearanceMenu->addAction(QStringLiteral(u"\u8bbe\u7f6e\u4e3b\u9898..."));
    connect(configureThemeAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionConfigureThemeTriggered);

    auto* configureFontAction
        = appearanceMenu->addAction(QStringLiteral(u"\u8bbe\u7f6e\u5b57\u4f53..."));
    connect(configureFontAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionConfigureFontTriggered);

    auto* configureCanvasAction
        = appearanceMenu->addAction(QStringLiteral(u"\u8bbe\u7f6e\u753b\u5e03..."));
    connect(configureCanvasAction,
            &QAction::triggered,
            this,
            &MainWindow::onActionConfigureCanvasTriggered);

    configMenu->addSeparator();

    auto* resetConfigAction = configMenu->addAction(tr("恢复默认配置"));
    connect(resetConfigAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    auto* helpMenu = mainMenuBar->addMenu(tr("帮助"));

    auto* quickStartAction = helpMenu->addAction(tr("快速开始"));
    connect(quickStartAction, &QAction::triggered, this, &MainWindow::onActionShowQuickStartTriggered);

    auto* shortcutsAction = helpMenu->addAction(tr("快捷键说明"));
    connect(shortcutsAction, &QAction::triggered, this, &MainWindow::onActionShowShortcutsTriggered);

    auto* docsAction = helpMenu->addAction(tr("使用文档"));
    connect(docsAction, &QAction::triggered, this, &MainWindow::onPlaceholderActionTriggered);

    helpMenu->addSeparator();

    auto* aboutAction = helpMenu->addAction(tr("关于"));
    connect(aboutAction, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);

    const QSize toolBarIconSize(style.toolBarIconSize, style.toolBarIconSize);

    auto applyToolBarActionStyle = [](QAction* action, const QString& iconPath) {
        if (!action) {
            return;
        }

        QString toolTip = action->text();
        toolTip.remove('&');
        action->setIcon(QIcon(iconPath));
        action->setIconVisibleInMenu(false);
        action->setToolTip(toolTip);
        action->setStatusTip(toolTip);
    };

    applyToolBarActionStyle(newAction, style.topToolBarNewIconPath);
    applyToolBarActionStyle(loadAction, style.topToolBarLoadIconPath);
    applyToolBarActionStyle(saveAction, style.topToolBarSaveIconPath);
    applyToolBarActionStyle(undoAction, style.topToolBarUndoIconPath);
    applyToolBarActionStyle(redoAction, style.topToolBarRedoIconPath);
    applyToolBarActionStyle(fitAllAction, style.topToolBarFitAllIconPath);
    applyToolBarActionStyle(fitSelectedAction, style.topToolBarFitSelectedIconPath);
    applyToolBarActionStyle(centerSceneAction, style.topToolBarCenterSceneIconPath);
    auto* quickToolBar = new QToolBar(QStringLiteral(u"\u5feb\u6377\u5de5\u5177\u680f"), this);
    quickToolBar->setObjectName("mainToolBar");
    quickToolBar->setMovable(true);
    quickToolBar->setFloatable(true);
    quickToolBar->setAllowedAreas(Qt::AllToolBarAreas);
    quickToolBar->setIconSize(toolBarIconSize);
    quickToolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);

    quickToolBar->addAction(newAction);
    quickToolBar->addAction(loadAction);
    quickToolBar->addAction(saveAction);
    quickToolBar->addSeparator();
    quickToolBar->addAction(undoAction);
    quickToolBar->addAction(redoAction);
    quickToolBar->addSeparator();
    quickToolBar->addAction(fitAllAction);
    quickToolBar->addAction(fitSelectedAction);
    quickToolBar->addAction(centerSceneAction);

    addToolBar(Qt::TopToolBarArea, quickToolBar);
    connect(quickToolBar, &QToolBar::topLevelChanged, this, [quickToolBar](bool) {
        AppStyle::applyWindowFrame(*quickToolBar);
    });

    auto* mainStatusBar = new QStatusBar(this);
    mainStatusBar->setObjectName("statusbar");
    mainStatusBar->setSizeGripEnabled(false);
    setStatusBar(mainStatusBar);
    statusBar()->showMessage(tr("就绪"));
}

QWidget* MainWindow::createNodesPanel(QWidget* parent) {
    auto* panel = new QWidget(parent);
    panel->setObjectName("nodesPanelContainer");

    auto* layout = new QVBoxLayout(panel);
    layout->setObjectName("nodesPanelLayout");
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    m_nodesTree = new DragableTreeOfNodes(panel);
    m_nodesTree->setObjectName("tw_nodes");
    layout->addWidget(m_nodesTree, 1);

    return panel;
}

QWidget* MainWindow::createScenePanel(QWidget* parent) {
    auto* panel = new QWidget(parent);
    panel->setObjectName("scenePanelContainer");

    auto* layout = new QVBoxLayout(panel);
    layout->setObjectName("scenePanelLayout");
    layout->setContentsMargins(0, 0, 0, 0);

    m_graphicsView = new DropGraphicsView(panel);
    m_graphicsView->setObjectName("nodes_graphicsView");
    layout->addWidget(m_graphicsView);

    return panel;
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::showEvent(QShowEvent* event) {
    QMainWindow::showEvent(event);

    if (!m_darkTitleBarApplied) {
        applyDarkTitleBar();
        m_darkTitleBarApplied = true;
    }
}

void MainWindow::applyDarkTitleBar() {
    AppStyle::applyWindowFrame(*this);
}

void MainWindow::onActionNewTriggered() {
    if (!m_scene || !m_model) {
        return;
    }

    if (!m_model->allNodeIds().empty()) {
        const auto ret = QMessageBox::question(this,
                                               tr("新建工作流"),
                                               tr("当前工作流中的节点和连接将被清空，是否继续？"));
        if (ret != QMessageBox::Yes) {
            return;
        }
    }

    m_scene->clearScene();
    m_scene->undoStack().clear();
    statusBar()->showMessage(tr("已创建空白工作流"), 3000);
}

void MainWindow::onActionSaveTriggered() {
    if (!m_scene) {
        return;
    }

    if (m_scene->save()) {
        statusBar()->showMessage(tr("工作流已保存"), 3000);
    }
}

void MainWindow::onActionLoadTriggered() {
    if (!m_scene || !m_model) {
        return;
    }

    if (!m_model->allNodeIds().empty()) {
        const auto ret = QMessageBox::question(this,
                                               tr("打开工作流"),
                                               tr("加载新的工作流会替换当前画布内容，是否继续？"));
        if (ret != QMessageBox::Yes) {
            return;
        }
    }

    if (m_scene->load()) {
        m_scene->undoStack().clear();
    }
}

void MainWindow::onActionImportGroupTriggered() {
    if (!m_scene) {
        return;
    }

    if (!m_scene->loadGroupFile().expired()) {
        m_graphicsView->zoomFitAll();
        statusBar()->showMessage(tr("已导入节点组"), 3000);
    }
}

void MainWindow::onActionExportGroupTriggered() {
    if (!m_scene) {
        return;
    }

    const auto selectedGroups = m_scene->selectedGroups();
    if (selectedGroups.empty()) {
        QMessageBox::information(this,
                                 tr("导出选中分组"),
                                 tr("请先在画布中选中一个分组后再导出。"));
        return;
    }

    if (selectedGroups.size() > 1 || selectedGroups.front() == nullptr) {
        QMessageBox::information(this,
                                 tr("导出选中分组"),
                                 tr("当前仅支持一次导出一个分组，请保留单个分组选中状态。"));
        return;
    }

    const auto* selectedGroupGraphics = selectedGroups.front();
    if (selectedGroupGraphics == nullptr) {
        QMessageBox::information(this,
                                 tr("导出选中分组"),
                                 tr("无法识别当前选中的分组对象。"));
        return;
    }

    for (const auto& [groupId, groupPtr] : m_scene->groups()) {
        if (groupPtr && &groupPtr->groupGraphicsObject() == selectedGroupGraphics) {
            m_scene->saveGroupFile(groupId);
            statusBar()->showMessage(tr("已执行分组导出"), 3000);
            return;
        }
    }

    QMessageBox::information(this,
                             tr("导出选中分组"),
                             tr("当前选中分组未能映射到场景数据，请稍后重试。"));
}

void MainWindow::onActionUndoTriggered() {
    if (m_scene && m_scene->undoStack().canUndo()) {
        m_scene->undoStack().undo();
    }
}

void MainWindow::onActionRedoTriggered() {
    if (m_scene && m_scene->undoStack().canRedo()) {
        m_scene->undoStack().redo();
    }
}

void MainWindow::onActionCopyTriggered() {
    if (m_graphicsView) {
        m_graphicsView->onCopySelectedObjects();
    }
}

void MainWindow::onActionPasteTriggered() {
    if (m_graphicsView) {
        m_graphicsView->onPasteObjects();
    }
}

void MainWindow::onActionDuplicateTriggered() {
    if (m_graphicsView) {
        m_graphicsView->onDuplicateSelectedObjects();
    }
}

void MainWindow::onActionDeleteSelectionTriggered() {
    if (m_graphicsView) {
        m_graphicsView->onDeleteSelectedObjects();
    }
}

void MainWindow::onActionClearSelectionTriggered() {
    if (m_scene) {
        m_scene->clearSelection();
    }
}

void MainWindow::onActionZoomInTriggered() {
    if (m_graphicsView) {
        m_graphicsView->scaleUp();
    }
}

void MainWindow::onActionZoomOutTriggered() {
    if (m_graphicsView) {
        m_graphicsView->scaleDown();
    }
}

void MainWindow::onActionZoomFitAllTriggered() {
    if (!m_scene || !m_graphicsView) {
        return;
    }

    if (m_scene->items().isEmpty()) {
        statusBar()->showMessage(tr("当前场景为空"), 3000);
        return;
    }

    m_graphicsView->zoomFitAll();
}

void MainWindow::onActionZoomFitSelectedTriggered() {
    if (!m_scene || !m_graphicsView) {
        return;
    }

    if (m_scene->selectedItems().isEmpty()) {
        statusBar()->showMessage(tr("当前没有选中的对象"), 3000);
        return;
    }

    m_graphicsView->zoomFitSelected();
}

void MainWindow::onActionCenterSceneTriggered() {
    if (m_graphicsView) {
        m_graphicsView->centerScene();
    }
}

void MainWindow::onActionCreateGroupTriggered() {
    if (!m_scene) {
        return;
    }

    if (m_scene->selectedNodes().empty()) {
        QMessageBox::information(this,
                                 tr("从选中创建分组"),
                                 tr("请先选中至少一个节点，再执行分组操作。"));
        return;
    }

    if (!m_scene->createGroupFromSelection().expired()) {
        statusBar()->showMessage(tr("已根据当前选择创建分组"), 3000);
    }
}

void MainWindow::onActionToggleNodesPanelTriggered(bool checked) {
    if (m_nodesPanel) {
        m_nodesPanel->setVisible(checked);
    }
}

void MainWindow::onActionToggleStatusBarTriggered(bool checked) {
    if (statusBar()) {
        statusBar()->setVisible(checked);
    }
}

void MainWindow::onActionHorizontalLayoutTriggered() {
    if (!m_scene || !m_graphicsView) {
        return;
    }

    m_scene->setOrientation(Qt::Horizontal);
    m_graphicsView->centerScene();
    statusBar()->showMessage(tr("已切换为水平布局"), 3000);
}

void MainWindow::onActionVerticalLayoutTriggered() {
    if (!m_scene || !m_graphicsView) {
        return;
    }

    m_scene->setOrientation(Qt::Vertical);
    m_graphicsView->centerScene();
    statusBar()->showMessage(tr("已切换为垂直布局"), 3000);
}

void MainWindow::onActionShowQuickStartTriggered() {
    QMessageBox::information(
        this,
        tr("快速开始"),
        tr("1. 从左侧节点库拖拽节点到场景画布。\n"
           "2. 拖动端口连线，搭建处理流程。\n"
           "3. 右键空白区域可快速搜索并创建节点。\n"
           "4. 使用“文件”菜单保存或加载 .flow 工作流。\n"
           "5. 使用“工具”菜单进行复制、粘贴、分组与视图缩放。"));
}

void MainWindow::onActionShowShortcutsTriggered() {
    QMessageBox::information(
        this,
        tr("快捷键说明"),
        tr("Ctrl+N: 新建工作流\n"
           "Ctrl+O: 打开工作流\n"
           "Ctrl+S: 保存工作流\n"
           "Ctrl+Z: 撤销\n"
           "Ctrl+Y: 重做\n"
           "Ctrl+C: 复制\n"
           "Ctrl+V: 粘贴\n"
           "Ctrl+D: 复制副本\n"
           "Delete: 删除选中\n"
           "Esc: 清除选择\n"
           "Ctrl++: 放大\n"
           "Ctrl+-: 缩小\n"
           "Shift + 拖拽: 框选节点\n"
           "F2: 编辑可重命名节点标签"));
}

void MainWindow::onActionShowSystemInfoTriggered() {
    int categoryCount = 0;
    int registeredNodeCount = 0;
    const auto& versionInfo = AppVersion::current();
    if (m_nodesTree) {
        categoryCount = m_nodesTree->topLevelItemCount();

        const auto groupNames = m_nodesTree->getMapGroupNames();
        for (auto it = groupNames.begin(); it != groupNames.end(); ++it) {
            registeredNodeCount += it.value().size();
        }
    }

    const int sceneNodeCount = m_model ? static_cast<int>(m_model->allNodeIds().size()) : 0;
    const int selectedItemCount = m_scene ? static_cast<int>(m_scene->selectedItems().size()) : 0;
    const QString layoutTextOverride
        = (m_scene && m_scene->orientation() == Qt::Vertical)
            ? QStringLiteral(u"\u5782\u76f4")
            : QStringLiteral(u"\u6c34\u5e73");

    const QStringList overrideLines{
        QStringLiteral(u"\u5e94\u7528\uff1a%1").arg(versionInfo.displayName),
        QStringLiteral(u"\u7a97\u53e3\u6807\u9898\uff1a%1").arg(windowTitle()),
        QStringLiteral(u"\u7248\u672c\uff1a%1").arg(versionInfo.version),
        QStringLiteral(u"Qt \u7248\u672c\uff1a%1").arg(qVersion()),
        QStringLiteral(u"\u64cd\u4f5c\u7cfb\u7edf\uff1a%1").arg(QSysInfo::prettyProductName()),
        QStringLiteral(u"\u8282\u70b9\u5206\u7c7b\u6570\uff1a%1").arg(categoryCount),
        QStringLiteral(u"\u5df2\u6ce8\u518c\u8282\u70b9\u6570\uff1a%1").arg(registeredNodeCount),
        QStringLiteral(u"\u5f53\u524d\u573a\u666f\u8282\u70b9\u6570\uff1a%1").arg(sceneNodeCount),
        QStringLiteral(u"\u5f53\u524d\u9009\u4e2d\u5bf9\u8c61\u6570\uff1a%1").arg(selectedItemCount),
        QStringLiteral(u"\u5f53\u524d\u5e03\u5c40\u65b9\u5411\uff1a%1").arg(layoutTextOverride)};

    QMessageBox::information(
        this, QStringLiteral(u"\u7cfb\u7edf\u4fe1\u606f"), overrideLines.join('\n'));
    return;
    const QString layoutText
        = (m_scene && m_scene->orientation() == Qt::Vertical) ? tr("垂直") : tr("水平");

    const QStringList lines{
        tr("应用：%1").arg(windowTitle()),
        tr("Qt 版本：%1").arg(qVersion()),
        tr("操作系统：%1").arg(QSysInfo::prettyProductName()),
        tr("节点分类数：%1").arg(categoryCount),
        tr("已注册节点数：%1").arg(registeredNodeCount),
        tr("当前场景节点数：%1").arg(sceneNodeCount),
        tr("当前选中对象数：%1").arg(selectedItemCount),
        tr("当前布局方向：%1").arg(layoutText)};

    QMessageBox::information(this, tr("系统信息"), lines.join('\n'));
}

void MainWindow::onActionAboutTriggered() {
    const auto& versionInfo = AppVersion::current();
    QStringList sections{
        versionInfo.aboutDescription,
        versionInfo.slogan,
        QStringLiteral(u"\u7248\u672c\uff1a%1").arg(versionInfo.version)};

    if (!versionInfo.company.isEmpty()) {
        sections.append(QStringLiteral(u"\u51fa\u54c1\uff1a%1").arg(versionInfo.company));
    }

    QMessageBox::about(this, AppVersion::aboutTitle(), sections.join(QStringLiteral("\n\n")));
    return;
    QMessageBox::about(
        this,
        tr("关于 LoomVisionBlueprintEngine"),
        tr("LoomVisionBlueprintEngine 是一个基于 Qt 与 QtNodes 的可视化流程编辑器。\n"
           "当前主窗口已补齐基础菜单结构，覆盖文件、设置、工具、系统、配置与帮助六个入口，"
           "便于后续继续接入工作流管理、节点配置和系统级功能。"));
}

void MainWindow::onActionConfigureThemeTriggered() {
    ThemeSettingsDialog dialog(AppStyle::current(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const auto updatedSettings = dialog.settings();
    if (!AppStyle::save(updatedSettings)) {
        QMessageBox::warning(
            this,
            QStringLiteral(u"\u4fdd\u5b58\u5931\u8d25"),
            QStringLiteral(u"\u65e0\u6cd5\u5199\u5165\u6837\u5f0f\u914d\u7f6e\u6587\u4ef6\uff1a\n%1")
                .arg(AppStyle::settingsFilePath()));
        return;
    }

    AppStyle::apply(*qApp, updatedSettings);
    applyDarkTitleBar();
    statusBar()->showMessage(QStringLiteral(u"\u4e3b\u9898\u6837\u5f0f\u5df2\u66f4\u65b0"), 3000);
}

void MainWindow::onActionConfigureFontTriggered() {
    FontSettingsDialog dialog(AppStyle::current(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const auto updatedSettings = dialog.settings();
    if (!AppStyle::save(updatedSettings)) {
        QMessageBox::warning(
            this,
            QStringLiteral(u"\u4fdd\u5b58\u5931\u8d25"),
            QStringLiteral(u"\u65e0\u6cd5\u5199\u5165\u6837\u5f0f\u914d\u7f6e\u6587\u4ef6\uff1a\n%1")
                .arg(AppStyle::settingsFilePath()));
        return;
    }

    AppStyle::apply(*qApp, updatedSettings);
    applyDarkTitleBar();
    statusBar()->showMessage(QStringLiteral(u"\u5b57\u4f53\u6837\u5f0f\u5df2\u66f4\u65b0"), 3000);
}

void MainWindow::onActionConfigureCanvasTriggered() {
    CanvasSettingsDialog dialog(AppStyle::current(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const auto updatedSettings = dialog.settings();
    if (!AppStyle::save(updatedSettings)) {
        QMessageBox::warning(
            this,
            QStringLiteral(u"\u4fdd\u5b58\u5931\u8d25"),
            QStringLiteral(u"\u65e0\u6cd5\u5199\u5165\u6837\u5f0f\u914d\u7f6e\u6587\u4ef6\uff1a\n%1")
                .arg(AppStyle::settingsFilePath()));
        return;
    }

    AppStyle::apply(*qApp, updatedSettings);
    applyDarkTitleBar();
    statusBar()->showMessage(QStringLiteral(u"\u753b\u5e03\u6837\u5f0f\u5df2\u66f4\u65b0"), 3000);
}

void MainWindow::onPlaceholderActionTriggered() {
    auto* action = qobject_cast<QAction*>(sender());
    QString featureName = action ? action->text() : tr("该功能");
    featureName.remove('&');
    showPlaceholderMessage(featureName);
}

void MainWindow::showPlaceholderMessage(const QString& featureName) const {
    QMessageBox::information(const_cast<MainWindow*>(this),
                             tr("功能预留"),
                             tr("%1 已在菜单中预留，后续可继续接入实际逻辑。").arg(featureName));
}

std::shared_ptr<QtNodes::NodeDelegateModelRegistry> MainWindow::registerDataModels() {
    auto ret = std::make_shared<QtNodes::NodeDelegateModelRegistry>();
    // 4.1 输入源
    ret->registerModel<CameraModel>(QStringLiteral(u"输入源"));
    ret->registerModel<FileVarModel>(QStringLiteral(u"输入源"));
    ret->registerModel<NumberSourceDataModel>(QStringLiteral(u"输入源"));
    ret->registerModel<FileFromUrlModel>(QStringLiteral(u"输入源"));
    ret->registerModel<VideoSourceInputPlaceholderModel>(QStringLiteral(u"输入源"));
    ret->registerModel<ImageLoaderModel>(QStringLiteral(u"输入源"));
    ret->registerModel<ScreenSourceCapturePlaceholderModel>(QStringLiteral(u"输入源"));

    // 4.2 输出源
    ret->registerModel<ImageInfoModel>(QStringLiteral(u"输出源"));
    ret->registerModel<ResultExportPlaceholderModel>(QStringLiteral(u"输出源"));
    ret->registerModel<NumberDisplayDataModel>(QStringLiteral(u"输出源"));
    ret->registerModel<ImageShowModel>(QStringLiteral(u"输出源"));

    // 4.3 变量输入
    ret->registerModel<RectModel>(QStringLiteral(u"变量输入"));
    ret->registerModel<RectVarModel>(QStringLiteral(u"变量输入"));
    ret->registerModel<SizeVarModel>(QStringLiteral(u"变量输入"));
    ret->registerModel<ScalarVariablePlaceholderModel>(QStringLiteral(u"变量输入"));
    ret->registerModel<StringVariablePlaceholderModel>(QStringLiteral(u"变量输入"));

    // 4.4 函数体
    ret->registerModel<LoopNodePlaceholderModel>(QStringLiteral(u"函数体"));
    ret->registerModel<SubflowEntryPlaceholderModel>(QStringLiteral(u"函数体"));
    ret->registerModel<SubflowExitPlaceholderModel>(QStringLiteral(u"函数体"));
    ret->registerModel<CallSubflowPlaceholderModel>(QStringLiteral(u"函数体"));
    ret->registerModel<ConditionalBranchPlaceholderModel>(QStringLiteral(u"函数体"));

    // 4.5 图像转换
    ret->registerModel<CutImageModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<PyrDown>(QStringLiteral(u"图像转换"));
    ret->registerModel<PyrUp>(QStringLiteral(u"图像转换"));
    ret->registerModel<BlurModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<ScaleImageModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<RotateTransformPlaceholderModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<ConvertImageToModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<GaussianBlurModel>(QStringLiteral(u"图像转换"));
    ret->registerModel<PerspectiveTransformPlaceholderModel>(QStringLiteral(u"图像转换"));

    // 4.6 颜色操作
    ret->registerModel<EqualizeHistModel>(QStringLiteral(u"颜色操作"));
    ret->registerModel<GammaCorrectionPlaceholderModel>(QStringLiteral(u"颜色操作"));
    ret->registerModel<ColorCVModel>(QStringLiteral(u"颜色操作"));
    ret->registerModel<ColorThresholdSegmentationPlaceholderModel>(QStringLiteral(u"颜色操作"));

    // 4.7 形态学操作
    ret->registerModel<ErodePlaceholderModel>(QStringLiteral(u"形态学操作"));
    ret->registerModel<DilatePlaceholderModel>(QStringLiteral(u"形态学操作"));
    ret->registerModel<MorphOpenPlaceholderModel>(QStringLiteral(u"形态学操作"));
    ret->registerModel<MorphClosePlaceholderModel>(QStringLiteral(u"形态学操作"));
    ret->registerModel<MorphGradientPlaceholderModel>(QStringLiteral(u"形态学操作"));

    // 4.8 特征检测
    ret->registerModel<CannyModel>(QStringLiteral(u"特征检测"));
    ret->registerModel<HoughLinesPModel>(QStringLiteral(u"特征检测"));
    ret->registerModel<DetectMultiScaleModel>(QStringLiteral(u"特征检测"));
    ret->registerModel<CascadeClassifier>(QStringLiteral(u"特征检测"));
    ret->registerModel<CornerDetectionPlaceholderModel>(QStringLiteral(u"特征检测"));
    ret->registerModel<ContourExtractionPlaceholderModel>(QStringLiteral(u"特征检测"));
    ret->registerModel<KeypointDescriptorPlaceholderModel>(QStringLiteral(u"特征检测"));

    // 4.9 神经网络
    ret->registerModel<ModelLoadPlaceholderModel>(QStringLiteral(u"神经网络"));
    ret->registerModel<ImagePreprocessPlaceholderModel>(QStringLiteral(u"神经网络"));
    ret->registerModel<InferenceExecutePlaceholderModel>(QStringLiteral(u"神经网络"));
    ret->registerModel<PostprocessPlaceholderModel>(QStringLiteral(u"神经网络"));
    ret->registerModel<SegmentationInferencePlaceholderModel>(QStringLiteral(u"神经网络"));

    // 4.10 图像绘制与几何
    ret->registerModel<DrawLinesModel>(QStringLiteral(u"图像绘制与几何"));
    ret->registerModel<DrawRectsModel>(QStringLiteral(u"图像绘制与几何"));
    ret->registerModel<ScaleRects>(QStringLiteral(u"图像绘制与几何"));
    ret->registerModel<DrawRectArrayPlaceholderModel>(QStringLiteral(u"图像绘制与几何"));

    // 4.11 视频处理
    ret->registerModel<CaptureModel>(QStringLiteral(u"视频处理"));
    ret->registerModel<VideoDecodePlaceholderModel>(QStringLiteral(u"视频处理"));
    ret->registerModel<VideoEncodeOutputPlaceholderModel>(QStringLiteral(u"视频处理"));
    ret->registerModel<CameraCapturePlaceholderModel>(QStringLiteral(u"视频处理"));

    // 4.12 常量与基础运算
    ret->registerModel<PiModel>(QStringLiteral(u"常量与基础运算"));
    ret->registerModel<AdditionModel>(QStringLiteral(u"常量与基础运算"));
    ret->registerModel<SubtractionModel>(QStringLiteral(u"常量与基础运算"));
    ret->registerModel<MultiplicationModel>(QStringLiteral(u"常量与基础运算"));
    ret->registerModel<DivisionModel>(QStringLiteral(u"常量与基础运算"));
    ret->registerModel<LogicComparePlaceholderModel>(QStringLiteral(u"常量与基础运算"));

    return ret;
}
