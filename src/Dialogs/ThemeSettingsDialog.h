#ifndef THEMESETTINGSDIALOG_H
#define THEMESETTINGSDIALOG_H

#include <QDialog>
#include <functional>
#include <vector>

#include "Config/StyleSettings.h"

class QFormLayout;
class QPushButton;

class ThemeSettingsDialog final : public QDialog {
public:
    explicit ThemeSettingsDialog(AppStyle::Settings settings, QWidget* parent = nullptr);

    AppStyle::Settings settings() const { return m_settings; }

private:
    void addColorEditor(QFormLayout* formLayout, const QString& title, QColor* colorTarget);
    void updateColorButton(QPushButton* button, const QColor& color) const;
    void resetToDefaults();

private:
    AppStyle::Settings m_settings;
    std::vector<std::function<void()>> m_refreshers;
};

#endif // THEMESETTINGSDIALOG_H
