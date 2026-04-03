# 项目导读

## 1. 这个项目是做什么的

`ComputerVisionBlueprint` 是一个基于 Qt 图形界面的可视化节点编辑器，用来把 OpenCV 图像处理流程“拼图化”。

- 你可以把节点拖到画布上并连线，形成处理管线。
- 每个节点对应一个处理单元（如读图、滤波、检测、绘制等）。
- 节点之间传递的是强类型数据对象（`ImageData`、`RectsData`、`VariantData` 等）。

## 2. 技术栈与依赖

- GUI：Qt 6（`Widgets / Concurrent / Multimedia / Network`）
- 视觉算法：OpenCV（通过 CMake `find_package(OpenCV CONFIG REQUIRED)` 接入）
- 节点编辑框架：`paceholder/nodeeditor`（作为 `3rdparty/nodeeditor` 子目录）
- 构建系统：CMake + Ninja
- 依赖发现：本机安装的 Qt 6 与 OpenCV CMake 包

## 3. 目录结构（重点）

- `src/main.cpp`：应用入口，初始化 Qt、节点连线样式并打开主窗口。
- `src/MainWindow.*`：主窗口与布局（左侧节点树 + 右侧画布）。
- `src/CustomWidgets/`：拖拽树组件与支持拖放创建节点的视图组件。
- `src/Nodes/`：所有节点与数据类型的实现。
- `resources/`：图标、截图、GIF 演示资源。
- `CMakeLists.txt`：目标、源文件清单、依赖链接配置。

## 4. 运行时主流程

1. `main.cpp` 创建 `QApplication`，设置连接线样式，创建 `MainWindow`。
2. `MainWindow::registerDataModels()` 注册所有可用节点及其分类。
3. 左侧 `DragableTreeOfNodes` 从注册表生成分类树并支持拖拽。
4. 右侧 `DropGraphicsView` 接收拖放文本，调用 `CreateCommand` 在场景中创建节点。
5. 节点通过 `setInData()` 接收输入，处理后通过 `dataUpdated(port)` 推送输出。
6. 菜单 `Save/Load` 直接调用 `DataFlowGraphicsScene::save/load` 保存或恢复流程图。

## 5. 当前已注册节点（按分类）

- `Constants`：`Pi`
- `Sources`：`NumberSource`
- `Displays`：`Result`
- `Operators`：`Addition`、`Subtraction`、`Multiplication`、`Division`
- `Images`：`Image source`、`Image display`、`Image Info`、`Draw Lines`、`Draw Rects`、`Convert Image`、`Scale Image`、`Cut Image`
- `OpenCV`：`Color OpenCV`、`Blur`、`Canny`、`Gaussian Blur`、`Hough Lines Probabilistic`、`Equalize Hist`、`Pyr Down`
- `CascadeClassifier`：`Cascade Classifier`、`Detect Multi Scale`
- `Variables`：`Size`、`File`、`Rects`、`Rect`、`File From URL`
- `Video`：`Camera`、`Capture`
- `Data Operations`：`Scale Rects`

## 6. 数据模型设计

项目的连线数据都继承 `QtNodes::NodeData`，常见类型如下：

- `ImageData`：封装 `QImage`。
- `VariantData`：封装 `QVariant`（用于 `int/double/QSize/QColor` 等通用参数）。
- `RectsData / RectData / PointData`：几何数据。
- `FileData`：临时文件封装（支持本地路径或 URL 下载内容）。
- `CascadeClassifierData`：`cv::CascadeClassifier` 封装。

一个典型节点实现会：

- 用 `std::weak_ptr<...>` 保存输入，避免无谓持有。
- 用 `std::shared_ptr<...>` 保存输出并返回给下游。
- 在输入变化后执行处理，结束后 `emit dataUpdated(...)`。

## 7. 你需要优先知道的几个“当前状态”

- 主窗口已改为纯代码构建，不再依赖 Qt Designer 生成的 `MainWindow.ui`。
- vendored `QtNodes` 头文件已经统一改为显式 `internal/*.hpp` 引用，顶层单行转发头已移除。
- 代码里已有 `Pyr Up`、`RectangleModel`、`FacialDetectorModel` 等实现，但当前未在主窗口注册，因此 UI 里看不到这些节点。
- `README` 示例中把 `Scale` 说成“比例因子”，但当前 `Scale Image` 节点输入类型是 `QSize`（目标尺寸），语义和旧描述有差异。

## 8. 建议的阅读顺序

1. 先通读当前文档，建立目录结构和运行流程的全局认识。
2. 再读 [节点系统与扩展开发](node-system-and-extension.zh-CN.md) 开始增加或改造节点。

