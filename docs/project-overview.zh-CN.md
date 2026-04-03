# 项目导读

## 1. 这个项目是做什么的

`ComputerVisionBlueprint` 是一个基于 Qt 图形界面的可视化节点编辑器，用来把 OpenCV 图像处理流程“拼图化”。

- 你可以把节点拖到画布上并连线，形成处理管线。
- 每个节点对应一个处理单元（如读图、滤波、检测、绘制等）。
- 节点之间传递的是强类型数据对象（`ImageData`、`RectsData`、`VariantData` 等）。

## 2. 技术栈与依赖

- GUI：Qt 6（`Widgets / Concurrent / Multimedia / Network`）
- 视觉算法：OpenCV（通过 Conan 拉取）
- 节点编辑框架：`paceholder/nodeeditor`（作为 `3rdparty/nodeeditor` 子目录）
- 构建系统：CMake + Ninja
- 依赖管理：Conan 2.x

## 3. 目录结构（重点）

- `src/main.cpp`：应用入口，初始化 Qt、节点连线样式并打开主窗口。
- `src/Widgets/`：主窗口与布局（左侧节点树 + 右侧画布）。
- `src/CustomWidget/`：拖拽树组件与支持拖放创建节点的视图组件。
- `src/Nodes/`：所有节点与数据类型的实现。
- `resources/`：图标、截图、GIF 演示资源。
- `scripts/`：Ubuntu 一键依赖安装、编译、AppImage 打包脚本。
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

- `scripts/setup.sh` 生成 Conan 目录为 `.conan/Debug` 和 `.conan/Release`，但 `scripts/compile.sh` 使用的是 `.conan_debug/.conan_rel`，默认会对不上。
- `CMakePresets.json` 已提供可直接使用的本地 preset（`local-debug`/`local-release`）和 Conan preset（`conan-debug`/`conan-release`）。
- 代码里已有 `Pyr Up`、`RectangleModel`、`FacialDetectorModel` 等实现，但当前未在主窗口注册，因此 UI 里看不到这些节点。
- `README` 示例中把 `Scale` 说成“比例因子”，但当前 `Scale Image` 节点输入类型是 `QSize`（目标尺寸），语义和旧描述有差异。

## 8. 建议的阅读顺序

1. 先读 [构建与运行指南](build-and-run.zh-CN.md) 把程序跑起来。
2. 再读 [示例工作流：人脸检测](face-detection-workflow.zh-CN.md) 熟悉节点连线方式。
3. 最后读 [节点系统与扩展开发](node-system-and-extension.zh-CN.md) 开始加自己的节点。

