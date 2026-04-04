#ifndef CANVASSETTINGSDIALOG_H
#define CANVASSETTINGSDIALOG_H

#include <QDialog>
#include <functional>
#include <vector>

#include "Config/StyleSettings.h"

class QFormLayout;
class QPushButton;

class CanvasSettingsDialog final : public QDialog {
public:
    explicit CanvasSettingsDialog(AppStyle::Settings settings, QWidget* parent = nullptr);

    AppStyle::Settings settings() const { return m_settings; }

private:
    void addColorEditor(QFormLayout* formLayout, const QString& title, QColor* colorTarget);
    void updateColorButton(QPushButton* button, const QColor& color) const;
    void resetToDefaults();

private:
    AppStyle::Settings m_settings;
    std::vector<std::function<void()>> m_refreshers;
};

#endif // CANVASSETTINGSDIALOG_H
