#ifndef STYLESETTINGS_H
#define STYLESETTINGS_H

#include <QColor>
#include <QFont>
#include <QString>

class QApplication;
class QWidget;

namespace AppStyle {

struct Settings {
    QColor windowBackground;
    QColor panelBackground;
    QColor menuBarBackground;
    QColor menuBackground;
    QColor statusBarBackground;
    QColor titleBarBackground;
    QColor primaryText;
    QColor secondaryText;
    QColor titleBarText;
    QColor borderColor;
    QColor accentColor;
    QColor buttonBackground;
    QColor buttonHoverBackground;
    QColor buttonPressedBackground;
    QColor tooltipBackground;
    QColor tooltipText;
    QColor canvasBackground;
    QColor canvasFineGrid;
    QColor canvasCoarseGrid;
    QColor nodeBackground;
    QColor nodeBorder;
    QColor nodeSelectedBorder;
    QColor connectionConstructionColor;
    QColor connectionNormalColor;
    QColor connectionSelectedColor;
    QColor connectionSelectedHaloColor;
    QColor connectionHoveredColor;

    QFont applicationFont;
    QFont menuFont;
    QFont titleBarFont;
    QFont panelTitleFont;
    QFont statusBarFont;

    int titleBarHeight = 30;
    int titleBarButtonWidth = 32;
    int titleBarButtonHeight = 24;
    int titleBarIconSize = 12;
    int menuBarHeight = 24;
    int toolBarHeight = 28;
    int toolBarWidth = 34;
    int toolBarButtonPadding = 2;
    int toolBarIconSize = 12;
    int mainWindowContentMargin = 8;
    int mainWindowSplitterHandleWidth = 6;
    int mainWindowLeftPanelWidth = 268;
    int mainWindowRightPanelWidth = 900;
    int nodeCategoryListWidth = 124;
    int titleBarSearchWidth = 360;

    QString titleBarSearchPlaceholder = QStringLiteral("搜索节点 / 功能");
    QString titleBarSearchIconPath = QStringLiteral(":/images/find.png");

    QString topToolBarNewIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarLoadIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarSaveIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarUndoIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarRedoIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarFitAllIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarFitSelectedIconPath = QStringLiteral(":/images/exit.png");
    QString topToolBarCenterSceneIconPath = QStringLiteral(":/images/exit.png");

    QColor nodeCategoryBackground = QColor("#1f2329");
    QColor nodeEntryBackground = QColor("#252b33");
    QColor nodeCategoryText = QColor("#afb7c4");
    QColor nodeEntryText = QColor("#cbd2dc");
    QColor nodeCategorySelectedBackground = QColor("#32465f");
    QColor nodeEntrySelectedBackground = QColor("#3c597e");
    QColor nodeCategorySelectedText = QColor("#ffffff");
    QColor nodeEntrySelectedText = QColor("#ffffff");
};

Settings defaultSettings();
QString settingsFilePath();
Settings load();
bool save(const Settings& settings);
void apply(QApplication& app, const Settings& settings);
void applyWindowFrame(QWidget& widget);
void setCurrent(const Settings& settings);
const Settings& current();

} // namespace AppStyle

#endif // STYLESETTINGS_H
