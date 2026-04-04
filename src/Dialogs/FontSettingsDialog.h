#ifndef FONTSETTINGSDIALOG_H
#define FONTSETTINGSDIALOG_H

#include <QDialog>
#include <functional>
#include <vector>

#include "Config/StyleSettings.h"

class QLabel;
class QFormLayout;

class FontSettingsDialog final : public QDialog {
public:
    explicit FontSettingsDialog(AppStyle::Settings settings, QWidget* parent = nullptr);

    AppStyle::Settings settings() const { return m_settings; }

private:
    void addFontEditor(QFormLayout* formLayout, const QString& title, QFont* fontTarget);
    void updateFontPreview(QLabel* previewLabel, const QFont& font) const;
    void resetToDefaults();

private:
    AppStyle::Settings m_settings;
    std::vector<std::function<void()>> m_refreshers;
};

#endif // FONTSETTINGSDIALOG_H
