//
// Created by pablo on 2/24/24.
//

#include "MainWindow.h"

#include <QAction>
#include <QGroupBox>
#include <QMenu>
#include <QMenuBar>
#include <QMouseEvent>
#include <QSplitter>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QWidget>

#include "CustomWidgets/DragableTreeOfNodes.h"
#include "CustomWidgets/DropGraphicsView.h"
#include "Nodes/NodesInclude.h"

#include <QtNodes/internal/DataFlowGraphicsScene.h>
#include <QtNodes/internal/DataFlowGraphModel.hpp>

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

    connect(m_saveAction, &QAction::triggered, this, &MainWindow::onActionSaveTriggered);
    connect(m_loadAction, &QAction::triggered, this, &MainWindow::onActionLoadTriggered);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi() {
    setObjectName("MainWindow");
    resize(1119, 746);
    setWindowTitle(tr("Computer Vision Blueprint"));

    auto* centralWidget = new QWidget(this);
    centralWidget->setObjectName("centralwidget");

    auto* rootLayout = new QVBoxLayout(centralWidget);
    rootLayout->setObjectName("verticalLayout_3");

    auto* splitter = new QSplitter(Qt::Horizontal, centralWidget);
    splitter->setObjectName("splitter");
    splitter->addWidget(createNodesPanel(splitter));
    splitter->addWidget(createScenePanel(splitter));
    splitter->setStretchFactor(0, 0);
    splitter->setStretchFactor(1, 1);
    splitter->setSizes({280, 839});

    rootLayout->addWidget(splitter);
    setCentralWidget(centralWidget);

    auto* mainMenuBar = new QMenuBar(this);
    mainMenuBar->setObjectName("menubar");
    setMenuBar(mainMenuBar);

    auto* fileMenu = new QMenu(tr("File"), mainMenuBar);
    fileMenu->setObjectName("menuFile");
    mainMenuBar->addMenu(fileMenu);

    m_saveAction = fileMenu->addAction(tr("Save"));
    m_saveAction->setObjectName("actionSave");

    m_loadAction = fileMenu->addAction(tr("Load"));
    m_loadAction->setObjectName("actionLoad");

    auto* mainStatusBar = new QStatusBar(this);
    mainStatusBar->setObjectName("statusbar");
    setStatusBar(mainStatusBar);
}

QWidget* MainWindow::createNodesPanel(QWidget* parent) {
    auto* groupBox = new QGroupBox(tr("Nodes"), parent);
    groupBox->setObjectName("groupBox");

    auto* layout = new QVBoxLayout(groupBox);
    layout->setObjectName("verticalLayout_2");

    m_nodesTree = new DragableTreeOfNodes(groupBox);
    m_nodesTree->setObjectName("tw_nodes");
    m_nodesTree->setColumnCount(2);
    m_nodesTree->setHeaderLabels({tr("Category"), tr("Name")});

    layout->addWidget(m_nodesTree);
    return groupBox;
}

QWidget* MainWindow::createScenePanel(QWidget* parent) {
    auto* groupBox = new QGroupBox(tr("Scene"), parent);
    groupBox->setObjectName("gb_scene");

    auto* layout = new QVBoxLayout(groupBox);
    layout->setObjectName("verticalLayout");

    m_graphicsView = new DropGraphicsView(groupBox);
    m_graphicsView->setObjectName("nodes_graphicsView");
    layout->addWidget(m_graphicsView);

    return groupBox;
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    QMainWindow::mouseMoveEvent(event);
    // qDebug() << event->pos();
}

void MainWindow::onActionSaveTriggered() {
    m_scene->save();
}

void MainWindow::onActionLoadTriggered() {
    m_scene->load();
}

std::shared_ptr<QtNodes::NodeDelegateModelRegistry> MainWindow::registerDataModels() {
    auto ret = std::make_shared<QtNodes::NodeDelegateModelRegistry>();
    ret->registerModel<PiModel>("Constants");

    ret->registerModel<NumberSourceDataModel>("Sources");

    ret->registerModel<NumberDisplayDataModel>("Displays");

    ret->registerModel<AdditionModel>("Operators");
    ret->registerModel<SubtractionModel>("Operators");
    ret->registerModel<MultiplicationModel>("Operators");
    ret->registerModel<DivisionModel>("Operators");

    ret->registerModel<ImageLoaderModel>("Images");
    ret->registerModel<ImageShowModel>("Images");
    ret->registerModel<ImageInfoModel>("Images");
    ret->registerModel<DrawLinesModel>("Images");
    ret->registerModel<DrawRectsModel>("Images");
    ret->registerModel<ConvertImageToModel>("Images");
    ret->registerModel<ScaleImageModel>("Images");
    ret->registerModel<CutImageModel>("Images");

    ret->registerModel<ColorCVModel>("OpenCV");
    ret->registerModel<BlurModel>("OpenCV");
    ret->registerModel<CannyModel>("OpenCV");
    ret->registerModel<GaussianBlurModel>("OpenCV");
    ret->registerModel<HoughLinesPModel>("OpenCV");
    ret->registerModel<EqualizeHistModel>("OpenCV");
    ret->registerModel<PyrDown>("OpenCV");

    ret->registerModel<CascadeClassifier>("CascadeClassifier");
    ret->registerModel<DetectMultiScaleModel>("CascadeClassifier");

    ret->registerModel<SizeVarModel>("Variables");
    ret->registerModel<FileVarModel>("Variables");
    ret->registerModel<RectVarModel>("Variables");
    ret->registerModel<RectModel>("Variables");
    ret->registerModel<FileFromUrlModel>("Variables");

    ret->registerModel<CameraModel>("Video");
    ret->registerModel<CaptureModel>("Video");

    ret->registerModel<ScaleRects>("Data Operations");

    return ret;
}
