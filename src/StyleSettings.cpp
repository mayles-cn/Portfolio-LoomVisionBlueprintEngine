#include "StyleSettings.h"

#include <algorithm>
#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFontInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPalette>
#include <QSaveFile>
#include <QStringList>
#include <QWidget>

#include <QtNodes/internal/ConnectionStyle.h>
#include <QtNodes/internal/GraphicsView.h>
#include <QtNodes/internal/GraphicsViewStyle.h>
#include <QtNodes/internal/NodeStyle.h>
#include <QtNodes/internal/StyleCollection.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <dwmapi.h>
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

namespace AppStyle {

namespace {

QFont makeFont(const QString& family, int pointSize, int weight, bool italic)
{
    QFont font(family, pointSize, weight);
    font.setItalic(italic);
    return font;
}

QString colorToHex(const QColor& color)
{
    return color.name(QColor::HexRgb);
}

QString stringFromJson(const QJsonObject& json, const QString& key, const QString& fallback)
{
    const QString value = json.value(key).toString();
    return value.isEmpty() ? fallback : value;
}

QString fontStyleValue(const QFont& font)
{
    return font.italic() ? QStringLiteral("italic") : QStringLiteral("normal");
}

int fontPointSize(const QFont& font)
{
    return font.pointSize() > 0 ? font.pointSize() : QFontInfo(font).pointSize();
}

QJsonObject fontToJson(const QFont& font)
{
    QJsonObject json;
    json["family"] = font.family();
    json["pointSize"] = fontPointSize(font);
    json["weight"] = font.weight();
    json["italic"] = font.italic();
    return json;
}

QColor colorFromJson(const QJsonObject& json, const QString& key, const QColor& fallback)
{
    const QString text = json.value(key).toString();
    const QColor parsed(text);
    return parsed.isValid() ? parsed : fallback;
}

QFont fontFromJson(const QJsonObject& json, const QString& key, const QFont& fallback)
{
    const auto fontObject = json.value(key).toObject();
    if (fontObject.isEmpty()) {
        return fallback;
    }

    QFont font = fallback;
    const QString family = fontObject.value("family").toString(font.family());
    const int pointSize = fontObject.value("pointSize").toInt(font.pointSize());
    const int weight = fontObject.value("weight").toInt(font.weight());
    const bool italic = fontObject.value("italic").toBool(font.italic());

    font.setFamily(family);
    font.setPointSize(pointSize);
    font.setWeight(static_cast<QFont::Weight>(weight));
    font.setItalic(italic);
    return font;
}

int intFromJson(const QJsonObject& json, const QString& key, int fallback, int minValue, int maxValue)
{
    if (!json.contains(key)) {
        return fallback;
    }

    return std::clamp(json.value(key).toInt(fallback), minValue, maxValue);
}

QString writableFallbackPath()
{
    const QDir currentDir = QDir::current();
    if (QFileInfo::exists(currentDir.filePath("CMakeLists.txt"))) {
        return currentDir.filePath("config/StyleSetting.json");
    }

    const QDir appDir(QCoreApplication::applicationDirPath());
    const QDir sourceRoot(appDir.filePath("../../"));
    if (QFileInfo::exists(sourceRoot.filePath("CMakeLists.txt"))) {
        return sourceRoot.filePath("config/StyleSetting.json");
    }

    return appDir.filePath("config/StyleSetting.json");
}

Settings& currentStorage()
{
    static Settings settings = defaultSettings();
    return settings;
}

QString jsonToString(const QJsonObject& root)
{
    return QString::fromUtf8(QJsonDocument(root).toJson(QJsonDocument::Compact));
}

void applyNodeEditorStyles(const Settings& settings)
{
    QJsonObject graphicsViewStyle;
    graphicsViewStyle["BackgroundColor"] = colorToHex(settings.canvasBackground);
    graphicsViewStyle["FineGridColor"] = colorToHex(settings.canvasFineGrid);
    graphicsViewStyle["CoarseGridColor"] = colorToHex(settings.canvasCoarseGrid);

    QJsonObject graphicsViewRoot;
    graphicsViewRoot["GraphicsViewStyle"] = graphicsViewStyle;
    QtNodes::GraphicsViewStyle::setStyle(jsonToString(graphicsViewRoot));

    QJsonObject connectionStyle;
    connectionStyle["ConstructionColor"] = colorToHex(settings.connectionConstructionColor);
    connectionStyle["NormalColor"] = colorToHex(settings.connectionNormalColor);
    connectionStyle["SelectedColor"] = colorToHex(settings.connectionSelectedColor);
    connectionStyle["SelectedHaloColor"] = colorToHex(settings.connectionSelectedHaloColor);
    connectionStyle["HoveredColor"] = colorToHex(settings.connectionHoveredColor);
    connectionStyle["LineWidth"] = 3.0;
    connectionStyle["ConstructionLineWidth"] = 2.0;
    connectionStyle["PointDiameter"] = 10.0;
    connectionStyle["UseDataDefinedColors"] = true;

    QJsonObject connectionRoot;
    connectionRoot["ConnectionStyle"] = connectionStyle;
    QtNodes::ConnectionStyle::setConnectionStyle(jsonToString(connectionRoot));

    QJsonObject nodeStyle;
    nodeStyle["NormalBoundaryColor"] = colorToHex(settings.nodeBorder);
    nodeStyle["SelectedBoundaryColor"] = colorToHex(settings.nodeSelectedBorder);
    nodeStyle["GradientColor0"] = colorToHex(settings.nodeBackground);
    nodeStyle["GradientColor1"] = colorToHex(settings.nodeBackground);
    nodeStyle["GradientColor2"] = colorToHex(settings.nodeBackground);
    nodeStyle["GradientColor3"] = colorToHex(settings.nodeBackground);
    nodeStyle["ShadowColor"] = colorToHex(settings.borderColor.darker(180));
    nodeStyle["ShadowEnabled"] = true;
    nodeStyle["FontColor"] = colorToHex(settings.primaryText);
    nodeStyle["FontColorFaded"] = colorToHex(settings.secondaryText);
    nodeStyle["ConnectionPointColor"] = colorToHex(settings.accentColor);
    nodeStyle["FilledConnectionPointColor"] = colorToHex(settings.accentColor.lighter(120));
    nodeStyle["WarningColor"] = QStringLiteral("#e5c07b");
    nodeStyle["ErrorColor"] = QStringLiteral("#e06c75");
    nodeStyle["PenWidth"] = 1.5;
    nodeStyle["HoveredPenWidth"] = 2.0;
    nodeStyle["ConnectionPointDiameter"] = 10.0;
    nodeStyle["Opacity"] = 1.0;

    QJsonObject nodeRoot;
    nodeRoot["NodeStyle"] = nodeStyle;
    QtNodes::NodeStyle::setNodeStyle(jsonToString(nodeRoot));
}

void refreshNodeEditorWidgets(QApplication& app)
{
    const auto& flowViewStyle = QtNodes::StyleCollection::flowViewStyle();

    for (QWidget* widget : app.allWidgets()) {
        auto* graphicsView = qobject_cast<QtNodes::GraphicsView*>(widget);
        if (!graphicsView) {
            continue;
        }

        graphicsView->setBackgroundBrush(flowViewStyle.BackgroundColor);
        if (graphicsView->viewport()) {
            graphicsView->viewport()->update();
        }
        if (graphicsView->scene()) {
            graphicsView->scene()->update();
        }
        graphicsView->update();
    }
}

#ifdef _WIN32
COLORREF colorToColorRef(const QColor& color)
{
    return RGB(color.red(), color.green(), color.blue());
}
#endif

} // namespace

Settings defaultSettings()
{
    Settings settings;
    settings.windowBackground = QColor("#282c34");
    settings.panelBackground = QColor("#2f343f");
    settings.menuBarBackground = QColor("#21252b");
    settings.menuBackground = QColor("#21252b");
    settings.statusBarBackground = QColor("#21252b");
    settings.titleBarBackground = QColor("#21252b");
    settings.primaryText = QColor("#abb2bf");
    settings.secondaryText = QColor("#c8ccd4");
    settings.titleBarText = QColor("#f3f4f6");
    settings.borderColor = QColor("#3e4451");
    settings.accentColor = QColor("#3d8bfd");
    settings.buttonBackground = QColor("#3e4451");
    settings.buttonHoverBackground = QColor("#4b5263");
    settings.buttonPressedBackground = QColor("#2c313c");
    settings.tooltipBackground = QColor("#21252b");
    settings.tooltipText = QColor("#abb2bf");
    settings.canvasBackground = QColor("#1f2329");
    settings.canvasFineGrid = QColor("#2b3139");
    settings.canvasCoarseGrid = QColor("#3a414b");
    settings.nodeBackground = QColor("#2f343f");
    settings.nodeBorder = QColor("#4b5263");
    settings.nodeSelectedBorder = QColor("#3d8bfd");
    settings.connectionConstructionColor = QColor("#7f8793");
    settings.connectionNormalColor = QColor("#8b949e");
    settings.connectionSelectedColor = QColor("#d7dae0");
    settings.connectionSelectedHaloColor = QColor("#3d8bfd");
    settings.connectionHoveredColor = QColor("#56b6c2");

    settings.applicationFont = makeFont(QStringLiteral("Microsoft YaHei"), 10, QFont::Normal, false);
    settings.menuFont = makeFont(QStringLiteral("Microsoft YaHei"), 10, QFont::Medium, false);
    settings.titleBarFont = makeFont(QStringLiteral("Microsoft YaHei"), 11, QFont::DemiBold, false);
    settings.panelTitleFont = makeFont(QStringLiteral("Microsoft YaHei"), 10, QFont::Bold, false);
    settings.statusBarFont = makeFont(QStringLiteral("Microsoft YaHei"), 9, QFont::Normal, false);
    settings.titleBarHeight = 30;
    settings.titleBarButtonWidth = 32;
    settings.titleBarButtonHeight = 24;
    settings.titleBarIconSize = 12;
    settings.menuBarHeight = 24;
    settings.toolBarHeight = 28;
    settings.toolBarWidth = 34;
    settings.toolBarButtonPadding = 2;
    settings.toolBarIconSize = 12;
    settings.mainWindowContentMargin = 8;
    settings.mainWindowSplitterHandleWidth = 6;
    settings.mainWindowLeftPanelWidth = 268;
    settings.mainWindowRightPanelWidth = 900;
    settings.nodeCategoryListWidth = 124;
    settings.titleBarSearchWidth = 360;
    settings.titleBarSearchPlaceholder = QStringLiteral("搜索节点 / 功能");
    settings.titleBarSearchIconPath = QStringLiteral(":/images/find.png");
    settings.topToolBarNewIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarLoadIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarSaveIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarUndoIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarRedoIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarFitAllIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarFitSelectedIconPath = QStringLiteral(":/images/exit.png");
    settings.topToolBarCenterSceneIconPath = QStringLiteral(":/images/exit.png");
    settings.nodeCategoryBackground = QColor("#1f2329");
    settings.nodeEntryBackground = QColor("#252b33");
    settings.nodeCategoryText = QColor("#afb7c4");
    settings.nodeEntryText = QColor("#cbd2dc");
    settings.nodeCategorySelectedBackground = QColor("#32465f");
    settings.nodeEntrySelectedBackground = QColor("#3c597e");
    settings.nodeCategorySelectedText = QColor("#ffffff");
    settings.nodeEntrySelectedText = QColor("#ffffff");
    return settings;
}

QString settingsFilePath()
{
    const QDir appDir(QCoreApplication::applicationDirPath());
    const QStringList candidates{
        QDir::current().filePath("config/StyleSetting.json"),
        appDir.filePath("config/StyleSetting.json"),
        appDir.filePath("../config/StyleSetting.json"),
        appDir.filePath("../../config/StyleSetting.json")};

    for (const QString& candidate : candidates) {
        if (QFileInfo::exists(candidate)) {
            return QFileInfo(candidate).absoluteFilePath();
        }
    }

    return QFileInfo(writableFallbackPath()).absoluteFilePath();
}

Settings load()
{
    const Settings defaults = defaultSettings();
    const QString path = settingsFilePath();

    if (!QFileInfo::exists(path)) {
        save(defaults);
        setCurrent(defaults);
        return defaults;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        setCurrent(defaults);
        return defaults;
    }

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    if (!document.isObject()) {
        save(defaults);
        setCurrent(defaults);
        return defaults;
    }

    const QJsonObject root = document.object();
    const QJsonObject theme = root.value("theme").toObject();
    const QJsonObject fonts = root.value("fonts").toObject();
    const QJsonObject canvas = root.value("canvas").toObject();
    const QJsonObject metrics = root.value("metrics").toObject();
    const QJsonObject toolbarIcons = root.value("toolbarIcons").toObject();
    const QJsonObject mainWindow = root.value("mainWindow").toObject();

    Settings settings = defaults;
    settings.windowBackground = colorFromJson(theme, "windowBackground", defaults.windowBackground);
    settings.panelBackground = colorFromJson(theme, "panelBackground", defaults.panelBackground);
    settings.menuBarBackground = colorFromJson(theme, "menuBarBackground", defaults.menuBarBackground);
    settings.menuBackground = colorFromJson(theme, "menuBackground", defaults.menuBackground);
    settings.statusBarBackground
        = colorFromJson(theme, "statusBarBackground", defaults.statusBarBackground);
    settings.titleBarBackground
        = colorFromJson(theme, "titleBarBackground", defaults.titleBarBackground);
    settings.primaryText = colorFromJson(theme, "primaryText", defaults.primaryText);
    settings.secondaryText = colorFromJson(theme, "secondaryText", defaults.secondaryText);
    settings.titleBarText = colorFromJson(theme, "titleBarText", defaults.titleBarText);
    settings.borderColor = colorFromJson(theme, "borderColor", defaults.borderColor);
    settings.accentColor = colorFromJson(theme, "accentColor", defaults.accentColor);
    settings.buttonBackground = colorFromJson(theme, "buttonBackground", defaults.buttonBackground);
    settings.buttonHoverBackground
        = colorFromJson(theme, "buttonHoverBackground", defaults.buttonHoverBackground);
    settings.buttonPressedBackground
        = colorFromJson(theme, "buttonPressedBackground", defaults.buttonPressedBackground);
    settings.tooltipBackground
        = colorFromJson(theme, "tooltipBackground", defaults.tooltipBackground);
    settings.tooltipText = colorFromJson(theme, "tooltipText", defaults.tooltipText);
    settings.canvasBackground = colorFromJson(canvas, "background", defaults.canvasBackground);
    settings.canvasFineGrid = colorFromJson(canvas, "fineGrid", defaults.canvasFineGrid);
    settings.canvasCoarseGrid = colorFromJson(canvas, "coarseGrid", defaults.canvasCoarseGrid);
    settings.nodeBackground = colorFromJson(canvas, "nodeBackground", defaults.nodeBackground);
    settings.nodeBorder = colorFromJson(canvas, "nodeBorder", defaults.nodeBorder);
    settings.nodeSelectedBorder
        = colorFromJson(canvas, "nodeSelectedBorder", defaults.nodeSelectedBorder);
    settings.connectionConstructionColor
        = colorFromJson(canvas, "connectionConstructionColor", defaults.connectionConstructionColor);
    settings.connectionNormalColor
        = colorFromJson(canvas, "connectionNormalColor", defaults.connectionNormalColor);
    settings.connectionSelectedColor
        = colorFromJson(canvas, "connectionSelectedColor", defaults.connectionSelectedColor);
    settings.connectionSelectedHaloColor
        = colorFromJson(canvas, "connectionSelectedHaloColor", defaults.connectionSelectedHaloColor);
    settings.connectionHoveredColor
        = colorFromJson(canvas, "connectionHoveredColor", defaults.connectionHoveredColor);

    settings.applicationFont = fontFromJson(fonts, "application", defaults.applicationFont);
    settings.menuFont = fontFromJson(fonts, "menu", defaults.menuFont);
    settings.titleBarFont = fontFromJson(fonts, "titleBar", defaults.titleBarFont);
    settings.panelTitleFont = fontFromJson(fonts, "panelTitle", defaults.panelTitleFont);
    settings.statusBarFont = fontFromJson(fonts, "statusBar", defaults.statusBarFont);
    settings.titleBarHeight
        = intFromJson(metrics, "titleBarHeight", defaults.titleBarHeight, 24, 80);
    settings.titleBarButtonWidth = intFromJson(
        metrics, "titleBarButtonWidth", defaults.titleBarButtonWidth, 20, 80);
    settings.titleBarButtonHeight = intFromJson(
        metrics, "titleBarButtonHeight", defaults.titleBarButtonHeight, 16, 64);
    settings.titleBarIconSize
        = intFromJson(metrics, "titleBarIconSize", defaults.titleBarIconSize, 10, 32);
    settings.menuBarHeight = intFromJson(metrics, "menuBarHeight", defaults.menuBarHeight, 20, 56);
    settings.toolBarHeight = intFromJson(metrics, "toolBarHeight", defaults.toolBarHeight, 22, 64);
    settings.toolBarWidth = intFromJson(metrics, "toolBarWidth", defaults.toolBarWidth, 28, 120);
    settings.toolBarButtonPadding = intFromJson(
        metrics, "toolBarButtonPadding", defaults.toolBarButtonPadding, 0, 12);
    settings.toolBarIconSize
        = intFromJson(metrics, "toolBarIconSize", defaults.toolBarIconSize, 10, 40);
    settings.mainWindowContentMargin = intFromJson(
        mainWindow, "contentMargin", defaults.mainWindowContentMargin, 0, 32);
    settings.mainWindowSplitterHandleWidth = intFromJson(
        mainWindow, "splitterHandleWidth", defaults.mainWindowSplitterHandleWidth, 2, 16);
    settings.mainWindowLeftPanelWidth = intFromJson(
        mainWindow, "leftPanelWidth", defaults.mainWindowLeftPanelWidth, 160, 680);
    settings.mainWindowRightPanelWidth = intFromJson(
        mainWindow, "rightPanelWidth", defaults.mainWindowRightPanelWidth, 360, 2200);
    settings.nodeCategoryListWidth = intFromJson(
        mainWindow, "nodeCategoryListWidth", defaults.nodeCategoryListWidth, 96, 260);
    settings.titleBarSearchWidth = intFromJson(
        mainWindow, "titleBarSearchWidth", defaults.titleBarSearchWidth, 220, 680);
    settings.titleBarSearchPlaceholder = stringFromJson(
        mainWindow, "titleBarSearchPlaceholder", defaults.titleBarSearchPlaceholder);
    settings.titleBarSearchIconPath = stringFromJson(
        mainWindow, "titleBarSearchIconPath", defaults.titleBarSearchIconPath);
    settings.nodeCategoryBackground = colorFromJson(
        mainWindow, "nodeCategoryBackground", defaults.nodeCategoryBackground);
    settings.nodeEntryBackground
        = colorFromJson(mainWindow, "nodeEntryBackground", defaults.nodeEntryBackground);
    settings.nodeCategoryText
        = colorFromJson(mainWindow, "nodeCategoryText", defaults.nodeCategoryText);
    settings.nodeEntryText = colorFromJson(mainWindow, "nodeEntryText", defaults.nodeEntryText);
    settings.nodeCategorySelectedBackground = colorFromJson(
        mainWindow,
        "nodeCategorySelectedBackground",
        defaults.nodeCategorySelectedBackground);
    settings.nodeEntrySelectedBackground = colorFromJson(
        mainWindow, "nodeEntrySelectedBackground", defaults.nodeEntrySelectedBackground);
    settings.nodeCategorySelectedText = colorFromJson(
        mainWindow, "nodeCategorySelectedText", defaults.nodeCategorySelectedText);
    settings.nodeEntrySelectedText = colorFromJson(
        mainWindow, "nodeEntrySelectedText", defaults.nodeEntrySelectedText);
    settings.topToolBarNewIconPath = stringFromJson(
        toolbarIcons, "top.newWorkflow", defaults.topToolBarNewIconPath);
    settings.topToolBarLoadIconPath = stringFromJson(
        toolbarIcons, "top.loadWorkflow", defaults.topToolBarLoadIconPath);
    settings.topToolBarSaveIconPath = stringFromJson(
        toolbarIcons, "top.saveWorkflow", defaults.topToolBarSaveIconPath);
    settings.topToolBarUndoIconPath
        = stringFromJson(toolbarIcons, "top.undo", defaults.topToolBarUndoIconPath);
    settings.topToolBarRedoIconPath
        = stringFromJson(toolbarIcons, "top.redo", defaults.topToolBarRedoIconPath);
    settings.topToolBarFitAllIconPath
        = stringFromJson(toolbarIcons, "top.fitAll", defaults.topToolBarFitAllIconPath);
    settings.topToolBarFitSelectedIconPath = stringFromJson(
        toolbarIcons, "top.fitSelected", defaults.topToolBarFitSelectedIconPath);
    settings.topToolBarCenterSceneIconPath = stringFromJson(
        toolbarIcons, "top.centerScene", defaults.topToolBarCenterSceneIconPath);

    setCurrent(settings);
    return settings;
}

bool save(const Settings& settings)
{
    const QString path = settingsFilePath();
    const QFileInfo fileInfo(path);
    QDir().mkpath(fileInfo.absolutePath());

    QJsonObject theme;
    theme["windowBackground"] = colorToHex(settings.windowBackground);
    theme["panelBackground"] = colorToHex(settings.panelBackground);
    theme["menuBarBackground"] = colorToHex(settings.menuBarBackground);
    theme["menuBackground"] = colorToHex(settings.menuBackground);
    theme["statusBarBackground"] = colorToHex(settings.statusBarBackground);
    theme["titleBarBackground"] = colorToHex(settings.titleBarBackground);
    theme["primaryText"] = colorToHex(settings.primaryText);
    theme["secondaryText"] = colorToHex(settings.secondaryText);
    theme["titleBarText"] = colorToHex(settings.titleBarText);
    theme["borderColor"] = colorToHex(settings.borderColor);
    theme["accentColor"] = colorToHex(settings.accentColor);
    theme["buttonBackground"] = colorToHex(settings.buttonBackground);
    theme["buttonHoverBackground"] = colorToHex(settings.buttonHoverBackground);
    theme["buttonPressedBackground"] = colorToHex(settings.buttonPressedBackground);
    theme["tooltipBackground"] = colorToHex(settings.tooltipBackground);
    theme["tooltipText"] = colorToHex(settings.tooltipText);

    QJsonObject canvas;
    canvas["background"] = colorToHex(settings.canvasBackground);
    canvas["fineGrid"] = colorToHex(settings.canvasFineGrid);
    canvas["coarseGrid"] = colorToHex(settings.canvasCoarseGrid);
    canvas["nodeBackground"] = colorToHex(settings.nodeBackground);
    canvas["nodeBorder"] = colorToHex(settings.nodeBorder);
    canvas["nodeSelectedBorder"] = colorToHex(settings.nodeSelectedBorder);
    canvas["connectionConstructionColor"] = colorToHex(settings.connectionConstructionColor);
    canvas["connectionNormalColor"] = colorToHex(settings.connectionNormalColor);
    canvas["connectionSelectedColor"] = colorToHex(settings.connectionSelectedColor);
    canvas["connectionSelectedHaloColor"] = colorToHex(settings.connectionSelectedHaloColor);
    canvas["connectionHoveredColor"] = colorToHex(settings.connectionHoveredColor);

    QJsonObject fonts;
    fonts["application"] = fontToJson(settings.applicationFont);
    fonts["menu"] = fontToJson(settings.menuFont);
    fonts["titleBar"] = fontToJson(settings.titleBarFont);
    fonts["panelTitle"] = fontToJson(settings.panelTitleFont);
    fonts["statusBar"] = fontToJson(settings.statusBarFont);

    QJsonObject fontsComment;
    fontsComment["application"] = QStringLiteral("应用全局字体（family/pointSize/weight/italic）");
    fontsComment["menu"] = QStringLiteral("菜单字体（family/pointSize/weight/italic）");
    fontsComment["titleBar"] = QStringLiteral("标题栏标题字体（family/pointSize/weight/italic）");
    fontsComment["panelTitle"] = QStringLiteral("面板标题字体（family/pointSize/weight/italic）");
    fontsComment["statusBar"] = QStringLiteral("状态栏字体（family/pointSize/weight/italic）");

    QJsonObject metrics;
    metrics["titleBarHeight"] = settings.titleBarHeight;
    metrics["titleBarButtonWidth"] = settings.titleBarButtonWidth;
    metrics["titleBarButtonHeight"] = settings.titleBarButtonHeight;
    metrics["titleBarIconSize"] = settings.titleBarIconSize;
    metrics["menuBarHeight"] = settings.menuBarHeight;
    metrics["toolBarHeight"] = settings.toolBarHeight;
    metrics["toolBarWidth"] = settings.toolBarWidth;
    metrics["toolBarButtonPadding"] = settings.toolBarButtonPadding;
    metrics["toolBarIconSize"] = settings.toolBarIconSize;

    QJsonObject metricsComment;
    metricsComment["titleBarHeight"] = QStringLiteral("标题栏高度");
    metricsComment["titleBarButtonWidth"] = QStringLiteral("标题栏按钮宽度");
    metricsComment["titleBarButtonHeight"] = QStringLiteral("标题栏按钮高度");
    metricsComment["titleBarIconSize"] = QStringLiteral("标题栏按钮图标尺寸");
    metricsComment["menuBarHeight"] = QStringLiteral("菜单栏高度");
    metricsComment["toolBarHeight"] = QStringLiteral("工具栏按钮高度");
    metricsComment["toolBarWidth"] = QStringLiteral("左侧工具栏宽度");
    metricsComment["toolBarButtonPadding"] = QStringLiteral("工具栏按钮内边距");
    metricsComment["toolBarIconSize"] = QStringLiteral("工具栏图标尺寸");

    QJsonObject themeComment;
    themeComment["titleBarBackground"] = QStringLiteral("标题栏背景色");
    themeComment["titleBarText"] = QStringLiteral("标题栏标题文字颜色");

    QJsonObject toolbarIcons;
    toolbarIcons["top.newWorkflow"] = settings.topToolBarNewIconPath;
    toolbarIcons["top.loadWorkflow"] = settings.topToolBarLoadIconPath;
    toolbarIcons["top.saveWorkflow"] = settings.topToolBarSaveIconPath;
    toolbarIcons["top.undo"] = settings.topToolBarUndoIconPath;
    toolbarIcons["top.redo"] = settings.topToolBarRedoIconPath;
    toolbarIcons["top.fitAll"] = settings.topToolBarFitAllIconPath;
    toolbarIcons["top.fitSelected"] = settings.topToolBarFitSelectedIconPath;
    toolbarIcons["top.centerScene"] = settings.topToolBarCenterSceneIconPath;

    QJsonObject toolbarIconComment;
    toolbarIconComment["top.newWorkflow"] = QStringLiteral("顶部工具栏：新建工作流");
    toolbarIconComment["top.loadWorkflow"] = QStringLiteral("顶部工具栏：打开工作流");
    toolbarIconComment["top.saveWorkflow"] = QStringLiteral("顶部工具栏：保存工作流");
    toolbarIconComment["top.undo"] = QStringLiteral("顶部工具栏：撤销");
    toolbarIconComment["top.redo"] = QStringLiteral("顶部工具栏：重做");
    toolbarIconComment["top.fitAll"] = QStringLiteral("顶部工具栏：适配全部");
    toolbarIconComment["top.fitSelected"] = QStringLiteral("顶部工具栏：适配选中");
    toolbarIconComment["top.centerScene"] = QStringLiteral("顶部工具栏：场景居中");

    QJsonObject mainWindow;
    mainWindow["contentMargin"] = settings.mainWindowContentMargin;
    mainWindow["splitterHandleWidth"] = settings.mainWindowSplitterHandleWidth;
    mainWindow["leftPanelWidth"] = settings.mainWindowLeftPanelWidth;
    mainWindow["rightPanelWidth"] = settings.mainWindowRightPanelWidth;
    mainWindow["nodeCategoryListWidth"] = settings.nodeCategoryListWidth;
    mainWindow["titleBarSearchWidth"] = settings.titleBarSearchWidth;
    mainWindow["titleBarSearchPlaceholder"] = settings.titleBarSearchPlaceholder;
    mainWindow["titleBarSearchIconPath"] = settings.titleBarSearchIconPath;
    mainWindow["nodeCategoryBackground"] = colorToHex(settings.nodeCategoryBackground);
    mainWindow["nodeEntryBackground"] = colorToHex(settings.nodeEntryBackground);
    mainWindow["nodeCategoryText"] = colorToHex(settings.nodeCategoryText);
    mainWindow["nodeEntryText"] = colorToHex(settings.nodeEntryText);
    mainWindow["nodeCategorySelectedBackground"] = colorToHex(settings.nodeCategorySelectedBackground);
    mainWindow["nodeEntrySelectedBackground"] = colorToHex(settings.nodeEntrySelectedBackground);
    mainWindow["nodeCategorySelectedText"] = colorToHex(settings.nodeCategorySelectedText);
    mainWindow["nodeEntrySelectedText"] = colorToHex(settings.nodeEntrySelectedText);

    QJsonObject mainWindowComment;
    mainWindowComment["contentMargin"] = QStringLiteral("主窗口内容边距");
    mainWindowComment["splitterHandleWidth"] = QStringLiteral("左右分割条宽度");
    mainWindowComment["leftPanelWidth"] = QStringLiteral("左侧节点面板默认宽度");
    mainWindowComment["rightPanelWidth"] = QStringLiteral("右侧画布面板默认宽度");
    mainWindowComment["nodeCategoryListWidth"] = QStringLiteral("节点分类列宽度");
    mainWindowComment["titleBarSearchWidth"] = QStringLiteral("标题栏搜索框宽度");
    mainWindowComment["titleBarSearchPlaceholder"] = QStringLiteral("标题栏搜索框占位文案");
    mainWindowComment["titleBarSearchIconPath"] = QStringLiteral("标题栏搜索图标路径");
    mainWindowComment["nodeCategoryBackground"] = QStringLiteral("节点分类列背景色（左）");
    mainWindowComment["nodeEntryBackground"] = QStringLiteral("节点条目列背景色（右）");
    mainWindowComment["nodeCategoryText"] = QStringLiteral("节点分类文字颜色");
    mainWindowComment["nodeEntryText"] = QStringLiteral("节点条目文字颜色");
    mainWindowComment["nodeCategorySelectedBackground"] = QStringLiteral("节点分类选中背景（左轻）");
    mainWindowComment["nodeEntrySelectedBackground"] = QStringLiteral("节点条目选中背景（右重）");
    mainWindowComment["nodeCategorySelectedText"] = QStringLiteral("节点分类选中文字颜色");
    mainWindowComment["nodeEntrySelectedText"] = QStringLiteral("节点条目选中文字颜色");

    QJsonObject root;
    root["theme"] = theme;
    root["themeComment"] = themeComment;
    root["canvas"] = canvas;
    root["fonts"] = fonts;
    root["fontsComment"] = fontsComment;
    root["metrics"] = metrics;
    root["metricsComment"] = metricsComment;
    root["toolbarIcons"] = toolbarIcons;
    root["toolbarIconComment"] = toolbarIconComment;
    root["mainWindow"] = mainWindow;
    root["mainWindowComment"] = mainWindowComment;

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(QJsonDocument(root).toJson(QJsonDocument::Indented));
    if (!file.commit()) {
        return false;
    }

    setCurrent(settings);
    return true;
}

void apply(QApplication& app, const Settings& settings)
{
    app.setStyle("Fusion");
    app.setFont(settings.applicationFont);

    QPalette palette;
    palette.setColor(QPalette::Window, settings.windowBackground);
    palette.setColor(QPalette::WindowText, settings.primaryText);
    palette.setColor(QPalette::Base, settings.menuBackground);
    palette.setColor(QPalette::AlternateBase, settings.panelBackground);
    palette.setColor(QPalette::ToolTipBase, settings.tooltipBackground);
    palette.setColor(QPalette::ToolTipText, settings.tooltipText);
    palette.setColor(QPalette::Text, settings.primaryText);
    palette.setColor(QPalette::Button, settings.buttonBackground);
    palette.setColor(QPalette::ButtonText, settings.primaryText);
    palette.setColor(QPalette::BrightText, QColor("#ffffff"));
    palette.setColor(QPalette::Highlight, settings.accentColor);
    palette.setColor(QPalette::HighlightedText, QColor("#ffffff"));
    palette.setColor(QPalette::Link, settings.accentColor.lighter(120));
    palette.setColor(QPalette::PlaceholderText, settings.secondaryText);
    palette.setColor(QPalette::Disabled, QPalette::Text, settings.secondaryText.darker(135));
    palette.setColor(
        QPalette::Disabled, QPalette::ButtonText, settings.secondaryText.darker(135));
    palette.setColor(
        QPalette::Disabled, QPalette::WindowText, settings.secondaryText.darker(135));
    app.setPalette(palette);

    setCurrent(settings);
    applyNodeEditorStyles(settings);
    const int menuBarItemVPadding = std::clamp((settings.menuBarHeight - 16) / 2, 1, 8);
    const int toolBarPadding = std::clamp(settings.toolBarButtonPadding, 0, 12);
    const int toolBarWidth = std::clamp(settings.toolBarWidth, 28, 160);
    const int toolButtonExtent
        = std::max(settings.toolBarIconSize + toolBarPadding * 2 + 8, settings.toolBarHeight - 4);

    const QString styleSheet = QStringLiteral(R"(
        QMainWindow#MainWindow,
        QWidget#centralwidget,
        QDialog,
        QMessageBox,
        QFileDialog,
        QColorDialog,
        QFontDialog,
        QInputDialog,
        QDialog QWidget,
        QMessageBox QWidget,
        QFileDialog QWidget,
        QColorDialog QWidget,
        QFontDialog QWidget,
        QInputDialog QWidget {
            background-color: %1;
            color: %2;
        }
        QWidget#windowTitleBar {
            background-color: %28;
            border-bottom: 1px solid %4;
        }
        QLabel#windowTitleLabel {
            color: %29;
            font-family: "%42";
            font-size: %43pt;
            font-weight: %44;
            font-style: %45;
        }
        QWidget#windowTitleSearchWrap {
            background-color: %15;
            border: 1px solid %4;
            border-radius: 10px;
        }
        QLabel#windowTitleSearchIcon {
            background: transparent;
        }
        QLineEdit#windowTitleSearchEdit {
            background: transparent;
            border: none;
            color: %2;
            selection-background-color: %14;
            selection-color: #ffffff;
            padding: 0 2px;
        }
        QLineEdit#windowTitleSearchEdit::placeholder {
            color: %17;
        }
        QPushButton#titleBarButton,
        QPushButton#titleBarCloseButton {
            background-color: transparent;
            border: none;
            border-radius: 4px;
            padding: 0;
        }
        QPushButton#titleBarButton:hover {
            background-color: %23;
        }
        QPushButton#titleBarButton:pressed {
            background-color: %24;
        }
        QPushButton#titleBarCloseButton:hover {
            background-color: #c94f5d;
        }
        QPushButton#titleBarCloseButton:pressed {
            background-color: #a13b47;
        }
        QGroupBox {
            background-color: %3;
            color: %2;
            border: 1px solid %4;
            border-radius: 6px;
            margin-top: 12px;
            font-family: "%5";
            font-size: %6pt;
            font-weight: %7;
            font-style: %8;
            padding-top: 6px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            left: 10px;
            padding: 0 6px;
        }
        QWidget#nodesPanelContainer,
        QWidget#scenePanelContainer,
        QWidget#nodesLibraryWidget {
            background: transparent;
            border: none;
        }
        QListWidget#nodesCategoryList,
        QListWidget#nodesEntryList {
            border: none;
            outline: none;
        }
        QListWidget#nodesCategoryList {
            background-color: %34;
        }
        QListWidget#nodesEntryList {
            background-color: %35;
        }
        QListWidget#nodesCategoryList::item {
            color: %36;
            border: none;
            border-radius: 0px;
            padding: 8px 10px;
            margin: 2px 0;
        }
        QListWidget#nodesCategoryList::item:selected {
            background-color: %38;
            color: %40;
        }
        QListWidget#nodesEntryList::item {
            color: %37;
            border: none;
            border-radius: 8px;
            padding: 7px 10px;
            margin: 1px 0;
        }
        QListWidget#nodesEntryList::item:selected {
            background-color: %39;
            color: %41;
        }
        QMenuBar {
            background-color: %9;
            color: %2;
            font-family: "%10";
            font-size: %11pt;
            font-weight: %12;
            font-style: %13;
            min-height: %30px;
        }
        QMenuBar::item {
            background-color: transparent;
            padding: %31px 10px;
        }
        QMenuBar::item:selected,
        QMenu::item:selected,
        QAbstractItemView::item:selected {
            background-color: %14;
            color: #ffffff;
        }
        QMenu {
            background-color: %15;
            color: %2;
            border: 1px solid %4;
            font-family: "%10";
            font-size: %11pt;
            font-weight: %12;
            font-style: %13;
        }
        QToolBar#mainToolBar {
            background-color: %9;
            color: %2;
            border: 1px solid %4;
            spacing: 4px;
            min-height: %32px;
            min-width: %46px;
            padding: %33px 6px;
        }
        QToolBar#mainToolBar QToolButton {
            background-color: transparent;
            color: %2;
            border: 1px solid transparent;
            border-radius: 4px;
            min-width: %47px;
            min-height: %47px;
            padding: %33px;
        }
        QToolBar#mainToolBar QToolButton:hover {
            background-color: %23;
            border-color: %4;
        }
        QToolBar#mainToolBar QToolButton:pressed {
            background-color: %24;
            border-color: %4;
        }
        QToolBar#mainToolBar::separator {
            background-color: %4;
            width: 1px;
            height: 1px;
            margin: 4px 6px;
        }
        QStatusBar {
            background-color: %16;
            color: %17;
            font-family: "%18";
            font-size: %19pt;
            font-weight: %20;
            font-style: %21;
        }
        QPushButton {
            background-color: %22;
            color: %2;
            border: 1px solid %4;
            border-radius: 4px;
            padding: 6px 12px;
        }
        QPushButton:hover {
            background-color: %23;
        }
        QPushButton:pressed {
            background-color: %24;
        }
        QPushButton:disabled {
            background-color: %24;
            color: %25;
        }
        QComboBox,
        QAbstractSpinBox,
        QLineEdit,
        QTextEdit,
        QPlainTextEdit,
        QListView,
        QTreeView,
        QTableView,
        QListWidget,
        QTreeWidget,
        QTableWidget {
            background-color: %15;
            color: %2;
            border: 1px solid %4;
            selection-background-color: %14;
            selection-color: #ffffff;
        }
        QHeaderView::section {
            background-color: %9;
            color: %2;
            border: 1px solid %4;
            padding: 4px 6px;
        }
        QToolTip {
            color: %26;
            background-color: %27;
            border: 1px solid %4;
        }
        QTabBar::tab {
            background-color: %15;
            color: %2;
            border: 1px solid %4;
            padding: 6px 12px;
        }
        QTabBar::tab:selected {
            background-color: %3;
        }
        QTabWidget::pane {
            border: 1px solid %4;
            top: -1px;
        }
        QScrollBar:vertical,
        QScrollBar:horizontal {
            background-color: %3;
        }
        QScrollBar::handle:vertical,
        QScrollBar::handle:horizontal {
            background-color: %22;
            min-height: 24px;
            min-width: 24px;
            border-radius: 4px;
        }
    )")
                                   .arg(colorToHex(settings.windowBackground))
                                   .arg(colorToHex(settings.primaryText))
                                   .arg(colorToHex(settings.panelBackground))
                                   .arg(colorToHex(settings.borderColor))
                                   .arg(settings.panelTitleFont.family())
                                   .arg(fontPointSize(settings.panelTitleFont))
                                   .arg(settings.panelTitleFont.weight())
                                   .arg(fontStyleValue(settings.panelTitleFont))
                                   .arg(colorToHex(settings.menuBarBackground))
                                   .arg(settings.menuFont.family())
                                   .arg(fontPointSize(settings.menuFont))
                                   .arg(settings.menuFont.weight())
                                   .arg(fontStyleValue(settings.menuFont))
                                   .arg(colorToHex(settings.accentColor))
                                   .arg(colorToHex(settings.menuBackground))
                                   .arg(colorToHex(settings.statusBarBackground))
                                   .arg(colorToHex(settings.secondaryText))
                                   .arg(settings.statusBarFont.family())
                                   .arg(fontPointSize(settings.statusBarFont))
                                   .arg(settings.statusBarFont.weight())
                                   .arg(fontStyleValue(settings.statusBarFont))
                                   .arg(colorToHex(settings.buttonBackground))
                                   .arg(colorToHex(settings.buttonHoverBackground))
                                   .arg(colorToHex(settings.buttonPressedBackground))
                                   .arg(colorToHex(settings.secondaryText.darker(135)))
                                   .arg(colorToHex(settings.tooltipText))
                                   .arg(colorToHex(settings.tooltipBackground))
                                   .arg(colorToHex(settings.titleBarBackground))
                                   .arg(colorToHex(settings.titleBarText))
                                   .arg(settings.menuBarHeight)
                                   .arg(menuBarItemVPadding)
                                   .arg(settings.toolBarHeight)
                                   .arg(toolBarPadding)
                                   .arg(colorToHex(settings.nodeCategoryBackground))
                                   .arg(colorToHex(settings.nodeEntryBackground))
                                   .arg(colorToHex(settings.nodeCategoryText))
                                   .arg(colorToHex(settings.nodeEntryText))
                                   .arg(colorToHex(settings.nodeCategorySelectedBackground))
                                   .arg(colorToHex(settings.nodeEntrySelectedBackground))
                                   .arg(colorToHex(settings.nodeCategorySelectedText))
                                   .arg(colorToHex(settings.nodeEntrySelectedText))
                                   .arg(settings.titleBarFont.family())
                                   .arg(fontPointSize(settings.titleBarFont))
                                   .arg(settings.titleBarFont.weight())
                                   .arg(fontStyleValue(settings.titleBarFont))
                                   .arg(toolBarWidth)
                                   .arg(toolButtonExtent);

    app.setStyleSheet(styleSheet);
    refreshNodeEditorWidgets(app);

    for (QWidget* widget : app.topLevelWidgets()) {
        if (widget) {
            applyWindowFrame(*widget);
        }
    }
}

void applyWindowFrame(QWidget& widget)
{
#ifdef _WIN32
    if (!widget.isWindow()) {
        return;
    }

    if (widget.windowFlags().testFlag(Qt::FramelessWindowHint)) {
        return;
    }

    const auto hwnd = reinterpret_cast<HWND>(widget.winId());
    if (hwnd == nullptr) {
        return;
    }

    const auto& settings = current();
    const BOOL darkModeEnabled = TRUE;
    const COLORREF captionColor = colorToColorRef(settings.titleBarBackground);
    const COLORREF textColor = colorToColorRef(settings.titleBarText);

    DwmSetWindowAttribute(hwnd,
                          DWMWA_USE_IMMERSIVE_DARK_MODE,
                          &darkModeEnabled,
                          sizeof(darkModeEnabled));
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &captionColor, sizeof(captionColor));
    DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &textColor, sizeof(textColor));
#else
    Q_UNUSED(widget);
#endif
}

void setCurrent(const Settings& settings)
{
    currentStorage() = settings;
}

const Settings& current()
{
    return currentStorage();
}

} // namespace AppStyle
