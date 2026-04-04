#include "CanvasSettingsDialog.h"

#include <QColorDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>

CanvasSettingsDialog::CanvasSettingsDialog(AppStyle::Settings settings, QWidget* parent)
    : QDialog(parent)
    , m_settings(settings)
{
    setWindowTitle(QStringLiteral(u"\u8bbe\u7f6e\u753b\u5e03"));
    setWindowFlag(Qt::FramelessWindowHint, true);
    resize(560, 520);
    AppStyle::applyWindowFrame(*this);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(12, 12, 12, 12);
    rootLayout->setSpacing(10);

    auto* description = new QLabel(
        QStringLiteral(u"\u7edf\u4e00\u8bbe\u7f6e\u8282\u70b9\u753b\u5e03\u80cc\u666f\u3001"
                        u"\u7f51\u683c\u3001\u8282\u70b9\u5916\u89c2\u4e0e\u8fde\u7ebf\u72b6\u6001\u989c\u8272\u3002"),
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

    addColorEditor(formLayout, QStringLiteral(u"\u753b\u5e03\u80cc\u666f"), &m_settings.canvasBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u7ec6\u7f51\u683c"), &m_settings.canvasFineGrid);
    addColorEditor(formLayout, QStringLiteral(u"\u7c97\u7f51\u683c"), &m_settings.canvasCoarseGrid);
    addColorEditor(formLayout, QStringLiteral(u"\u8282\u70b9\u80cc\u666f"), &m_settings.nodeBackground);
    addColorEditor(formLayout, QStringLiteral(u"\u8282\u70b9\u8fb9\u6846"), &m_settings.nodeBorder);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8282\u70b9\u9009\u4e2d\u8fb9\u6846"),
                   &m_settings.nodeSelectedBorder);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8fde\u7ebf\u6784\u5efa\u4e2d"),
                   &m_settings.connectionConstructionColor);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8fde\u7ebf\u9ed8\u8ba4"),
                   &m_settings.connectionNormalColor);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8fde\u7ebf\u9009\u4e2d"),
                   &m_settings.connectionSelectedColor);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8fde\u7ebf\u9009\u4e2d\u5149\u6655"),
                   &m_settings.connectionSelectedHaloColor);
    addColorEditor(formLayout,
                   QStringLiteral(u"\u8fde\u7ebf\u60ac\u505c"),
                   &m_settings.connectionHoveredColor);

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

void CanvasSettingsDialog::addColorEditor(QFormLayout* formLayout,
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

void CanvasSettingsDialog::updateColorButton(QPushButton* button, const QColor& color) const
{
    const QString hexText = color.name(QColor::HexRgb).toUpper();
    button->setText(hexText);
    button->setStyleSheet(QStringLiteral(
                              "QPushButton { background-color: %1; color: %2; border: 1px solid #5c6370; }")
                              .arg(hexText)
                              .arg(color.lightness() < 140 ? QStringLiteral("#ffffff")
                                                           : QStringLiteral("#111111")));
}

void CanvasSettingsDialog::resetToDefaults()
{
    const auto defaults = AppStyle::defaultSettings();
    m_settings.canvasBackground = defaults.canvasBackground;
    m_settings.canvasFineGrid = defaults.canvasFineGrid;
    m_settings.canvasCoarseGrid = defaults.canvasCoarseGrid;
    m_settings.nodeBackground = defaults.nodeBackground;
    m_settings.nodeBorder = defaults.nodeBorder;
    m_settings.nodeSelectedBorder = defaults.nodeSelectedBorder;
    m_settings.connectionConstructionColor = defaults.connectionConstructionColor;
    m_settings.connectionNormalColor = defaults.connectionNormalColor;
    m_settings.connectionSelectedColor = defaults.connectionSelectedColor;
    m_settings.connectionSelectedHaloColor = defaults.connectionSelectedHaloColor;
    m_settings.connectionHoveredColor = defaults.connectionHoveredColor;

    for (const auto& refresh : m_refreshers) {
        refresh();
    }
}
