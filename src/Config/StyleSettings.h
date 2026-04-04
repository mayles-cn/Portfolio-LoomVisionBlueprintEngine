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
    QFont panelTitleFont;
    QFont statusBarFont;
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
