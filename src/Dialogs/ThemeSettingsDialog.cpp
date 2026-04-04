#include "ThemeSettingsDialog.h"

#include <QColorDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>

ThemeSettingsDialog::ThemeSettingsDialog(AppStyle::Settings settings, QWidget* parent)
    : QDialog(parent)
    , m_settings(settings)
{
    setWindowTitle(QStringLiteral(u"\u8bbe\u7f6e\u4e3b\u9898"));
    setWindowFlag(Qt::FramelessWindowHint, true);
    resize(560, 620);
    AppStyle::applyWindowFrame(*this);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(12, 12, 12, 12);
    rootLayout->setSpacing(10);

    auto* description = new QLabel(
        QStringLiteral(u"\u4e3a\u4e3b\u7a97\u53e3\u3001\u83dc\u5355\u3001\u5bf9\u8bdd\u6846\u3001"
                        u"\u6309\u94ae\u4e0e\u6807\u9898\u680f\u7edf\u4e00\u8bbe\u7f6e\u4e3b\u9898\u914d\u8272\u3002"),
        this);
    description->setWordWrap(true);
    rootLayout->addWidget(description);

    auto* scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    auto* contentWidget = new QWidget(scrollArea);
    auto* formLayout = new QFormLayout(contentWidget);
    formLayout->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    formLayout->setFormAlignment(Qt::AlignTop);
    formLayout->setContentsMargins(8, 8, 8, 8);
    formLayout->setSpacing(10);

    addColorEditor(formLayout, QStringLiteral(u"\u7a97\u53e3\u80cc\u666f"), &m_settings.windowBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u9762\u677f\u80cc\u666f"), &m_settings.panelBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u83dc\u5355\u680f\u80cc\u666f"), &m_settings.menuBarBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u83dc\u5355\u80cc\u666f"), &m_settings.menuBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u72b6\u6001\u680f\u80cc\u666f"), &m_settings.statusBarBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u6807\u9898\u680f\u80cc\u666f"), &m_settings.titleBarBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u4e3b\u8981\u6587\u5b57"), &m_settings.primaryText);
    addColorEditor(formLayout, QStringLiteral(u"\u6b21\u8981\u6587\u5b57"), &m_settings.secondaryText);
    addColorEditor(formLayout, QStringLiteral(u"\u6807\u9898\u680f\u6587\u5b57"), &m_settings.titleBarText);
    addColorEditor(formLayout, QStringLiteral(u"\u8fb9\u6846\u989c\u8272"), &m_settings.borderColor);
    addColorEditor(formLayout, QStringLiteral(u"\u5f3a\u8c03\u8272"), &m_settings.accentColor);
    addColorEditor(formLayout, QStringLiteral(u"\u6309\u94ae\u80cc\u666f"), &m_settings.buttonBackground);
    addColorEditor(
        formLayout, QStringLiteral(u"\u6309\u94ae\u60ac\u505c\u80cc\u666f"), &m_settings.buttonHoverBackground);
    addColorEditor(
        formLayout, QStringLiteral(u"\u6309\u94ae\u6309\u4e0b\u80cc\u666f"), &m_settings.buttonPressedBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u63d0\u793a\u80cc\u666f"), &m_settings.tooltipBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u63d0\u793a\u6587\u5b57"), &m_settings.tooltipText);

    contentWidget->setLayout(formLayout);
    scrollArea->setWidget(contentWidget);
    rootLayout->addWidget(scrollArea, 1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    auto* restoreButton = buttons->addButton(
        QStringLiteral(u"\u6062\u590d\u9ed8\u8ba4"), QDialogButtonBox::ResetRole);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(restoreButton, &QPushButton::clicked, this, [this]() { resetToDefaults(); });
    rootLayout->addWidget(buttons);
}

void ThemeSettingsDialog::addColorEditor(QFormLayout* formLayout,
                                         const QString& title,
                                         QColor* colorTarget)
{
    auto* rowWidget = new QWidget(this);
    auto* rowLayout = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(0, 0, 0, 0);
    rowLayout->setSpacing(8);

    auto* colorButton = new QPushButton(rowWidget);
    colorButton->setMinimumWidth(140);
    rowLayout->addWidget(colorButton);
    rowLayout->addStretch(1);

    auto refresh = [this, colorButton, colorTarget]() { updateColorButton(colorButton, *colorTarget); };
    refresh();
    m_refreshers.push_back(refresh);

    connect(colorButton, &QPushButton::clicked, this, [this, colorTarget, refresh]() {
        QColorDialog dialog(*colorTarget, this);
        dialog.setOption(QColorDialog::DontUseNativeDialog, true);
        dialog.setWindowFlag(Qt::FramelessWindowHint, true);
        dialog.setWindowTitle(QStringLiteral(u"\u9009\u62e9\u989c\u8272"));
        AppStyle::applyWindowFrame(dialog);
        if (dialog.exec() == QDialog::Accepted) {
            *colorTarget = dialog.selectedColor();
            refresh();
        }
    });

    formLayout->addRow(title, rowWidget);
}

void ThemeSettingsDialog::updateColorButton(QPushButton* button, const QColor& color) const
{
    const QString hexText = color.name(QColor::HexRgb).toUpper();
    button->setText(hexText);
    button->setStyleSheet(QStringLiteral(
                              "QPushButton { background-color: %1; color: %2; border: 1px solid #5c6370; }")
                              .arg(hexText)
                              .arg(color.lightness() < 140 ? QStringLiteral("#ffffff")
                                                           : QStringLiteral("#111111")));
}

void ThemeSettingsDialog::resetToDefaults()
{
    const auto defaults = AppStyle::defaultSettings();
    m_settings.windowBackground = defaults.windowBackground;
    m_settings.panelBackground = defaults.panelBackground;
    m_settings.menuBarBackground = defaults.menuBarBackground;
    m_settings.menuBackground = defaults.menuBackground;
    m_settings.statusBarBackground = defaults.statusBarBackground;
    m_settings.titleBarBackground = defaults.titleBarBackground;
    m_settings.primaryText = defaults.primaryText;
    m_settings.secondaryText = defaults.secondaryText;
    m_settings.titleBarText = defaults.titleBarText;
    m_settings.borderColor = defaults.borderColor;
    m_settings.accentColor = defaults.accentColor;
    m_settings.buttonBackground = defaults.buttonBackground;
    m_settings.buttonHoverBackground = defaults.buttonHoverBackground;
    m_settings.buttonPressedBackground = defaults.buttonPressedBackground;
    m_settings.tooltipBackground = defaults.tooltipBackground;
    m_settings.tooltipText = defaults.tooltipText;

    for (const auto& refresh : m_refreshers) {
        refresh();
    }
}
