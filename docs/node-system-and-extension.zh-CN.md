# 节点系统与扩展开发

## 1. 总体模型

这个项目基于 `QtNodes::NodeDelegateModel`，每个节点都实现统一接口：

- `caption()` / `name()`：节点显示名。
- `nPorts()`：输入输出端口数量。
- `dataType()`：每个端口的数据类型。
- `setInData()`：接收输入并触发处理。
- `outData()`：返回输出数据。
- `embeddedWidget()`：节点内部参数 UI（可选）。

## 2. 数据类型（NodeData）

节点间连线传输的数据都继承 `QtNodes::NodeData`。常见类型：

- `ImageData`：图像（`QImage`）
- `VariantData`：通用参数（`QVariant`）
- `RectData` / `RectsData` / `PointData`：几何对象
- `FileData`：文件（内部用 `QTemporaryFile`）
- `CascadeClassifierData`：OpenCV 级联分类器对象

如果现有类型不够，就新增一个 `src/Nodes/Data/<YourData>.h`。

## 3. 节点实现的常见写法

### 3.1 生命周期与数据流

- 输入通常用 `std::weak_ptr<T>` 保存（避免循环持有）。
- 输出通常用 `std::shared_ptr<T>` 保存（下游读取）。
- 输入变化后，更新内部状态并 `emit dataUpdated(outPortIndex)`。
- 输入失效时可 `emit dataInvalidated(outPortIndex)`。

### 3.2 参数 UI

- 若节点有参数，`embeddedWidget()` 里创建控件并连接信号。
- 输入端口连接到外部参数后，常见做法是禁用本地控件，避免双来源冲突。

### 3.3 异步处理

耗时 OpenCV 运算常用 `QtConcurrent::run + QFutureWatcher`：

- 避免阻塞 UI。
- 在 `finished` 槽函数里更新输出并发射 `dataUpdated()`。

## 4. 新增一个节点的完整步骤

1. 新建节点类文件（示例：`src/Nodes/OpenCV/MyOpModel.h/.cpp`；若需要参数面板，则在 `embeddedWidget()` 里直接用代码创建控件）。
2. （可选）新增数据类型文件（放在 `src/Nodes/Data/`）。
3. 把新文件加入 `CMakeLists.txt` 的 `add_executable(...)` 源文件列表。
4. 在 `src/Nodes/NodesInclude.h` 增加 `#include`，保证主窗口可见。
5. 在 `MainWindow::registerDataModels()` 注册到对应分类。
6. 重新构建并在左侧节点树验证是否出现。

## 5. 最小节点骨架示例

```cpp
class MyNodeModel final : public QtNodes::NodeDelegateModel {
    Q_OBJECT
public:
    QString caption() const override { return "My Node"; }
    QString name() const override { return "My Node"; }

    unsigned nPorts(QtNodes::PortType t) const override {
        return t == QtNodes::PortType::In ? 1 : 1;
    }

    QtNodes::NodeDataType dataType(QtNodes::PortType t, QtNodes::PortIndex i) const override {
        return ImageData().type();
    }

    void setInData(std::shared_ptr<QtNodes::NodeData> d, QtNodes::PortIndex i) override {
        m_in = std::dynamic_pointer_cast<ImageData>(d);
        if (auto in = m_in.lock()) {
            m_out = std::make_shared<ImageData>(in->image());
            emit dataUpdated(0);
        } else {
            m_out.reset();
            emit dataUpdated(0);
        }
    }

    std::shared_ptr<QtNodes::NodeData> outData(QtNodes::PortIndex i) override { return m_out; }
    QWidget* embeddedWidget() override { return nullptr; }

private:
    std::weak_ptr<ImageData> m_in;
    std::shared_ptr<ImageData> m_out;
};
```

## 6. 持久化（保存/加载）

需要节点参数可保存时，重写：

- `QJsonObject save() const`
- `void load(QJsonObject const&)`

可以参考这些现有实现：

- `NumberSourceDataModel`
- `ImageLoaderModel`
- `FileVarModel`
- `SizeVarModel`

## 7. 注册与分组建议

分组名直接影响左侧树的分类。建议按功能归类：

- 视觉算子：`OpenCV`
- 输入输出：`Sources` / `Displays`
- 参数与变量：`Variables`
- 专用流程：`CascadeClassifier` / `Data Operations`

## 8. 扩展时容易踩坑的点

- 只写了节点类但没加到 `CMakeLists.txt`：编译通过不了或节点不可见。
- 加了源码但没在 `registerDataModels()` 注册：UI 不会出现。
- 端口数据类型和实际 `dynamic_pointer_cast` 不一致：连线会异常或输出为空。
- 异步节点忘记做“重复请求保护”（如 `m_processing` / `watcher.isRunning()`）：会出现并发处理风暴。
