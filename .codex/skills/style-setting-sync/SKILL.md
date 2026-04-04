# StyleSetting 同步技能（项目内）

## 目标
当修改主窗口或自定义控件的样式、尺寸、位置、字体、图标等 UI 属性时，必须同步更新 `config/StyleSetting.json`，尽量做到“编译外可配置”。

## 适用范围
- `src/MainWindow.*`
- `src/CustomWidgets/*`
- `src/Dialogs/*`
- `src/StyleSettings.*`

## 强制执行规则
1. 只要新增/调整了 UI 外观属性（大小、间距、颜色、圆角、图标、字体、文案、停靠位置等），必须评估是否应加入 `StyleSetting.json`。
2. 若属性适合运行时配置：
   - 在 `src/StyleSettings.h` 的 `AppStyle::Settings` 增加字段。
   - 在 `src/StyleSettings.cpp` 的 `defaultSettings/load/save/apply` 全链路接入。
   - 在 `config/StyleSetting.json` 增加对应键值。
3. JSON 中新增配置必须附带中文说明：
   - 优先写在同级 `xxxComment` 对象中。
   - 键名与配置键一一对应，便于维护。
4. 不允许只改代码常量而不改配置（除非该属性明确为内部逻辑参数，不属于 UI 外观）。
5. 每次改动完成后至少执行一次构建验证：`cmake --build build`。

## 推荐结构
- 颜色类：放到 `theme` 或专用区块（例如 `mainWindow`）。
- 尺寸类：放到 `metrics` 或专用区块。
- 业务组件专属配置：放专用区块（例如 `mainWindow`、`toolbarIcons`）。

## 维护检查清单
- 是否新增了硬编码样式常量？
- 是否给出 JSON 默认值？
- 是否包含中文注释说明？
- 是否保证旧配置缺省时有回退默认值？
- 是否构建通过？
