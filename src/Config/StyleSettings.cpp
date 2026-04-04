#include "StyleSettings.h"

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
    settings.panelTitleFont = makeFont(QStringLiteral("Microsoft YaHei"), 10, QFont::Bold, false);
    settings.statusBarFont = makeFont(QStringLiteral("Microsoft YaHei"), 9, QFont::Normal, false);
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
    settings.panelTitleFont = fontFromJson(fonts, "panelTitle", defaults.panelTitleFont);
    settings.statusBarFont = fontFromJson(fonts, "statusBar", defaults.statusBarFont);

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
    fonts["panelTitle"] = fontToJson(settings.panelTitleFont);
    fonts["statusBar"] = fontToJson(settings.statusBarFont);

    QJsonObject root;
    root["theme"] = theme;
    root["canvas"] = canvas;
    root["fonts"] = fonts;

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
            font-family: "%10";
            font-size: %11pt;
            font-weight: %12;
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
        QMenuBar {
            background-color: %9;
            color: %2;
            font-family: "%10";
            font-size: %11pt;
            font-weight: %12;
            font-style: %13;
        }
        QMenuBar::item {
            background-color: transparent;
            padding: 6px 10px;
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
            padding: 4px 6px;
        }
        QToolBar#mainToolBar QToolButton {
            background-color: transparent;
            color: %2;
            border: 1px solid transparent;
            border-radius: 4px;
            padding: 4px;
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
                                   .arg(colorToHex(settings.titleBarText));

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
