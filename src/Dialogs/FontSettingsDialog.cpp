#include "FontSettingsDialog.h"

#include <QDialogButtonBox>
#include <QFontDialog>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QWidget>

namespace {

QString fontSummary(const QFont& font)
{
    const int pointSize = font.pointSize() > 0 ? font.pointSize() : 10;
    const QString weightText
        = font.weight() >= QFont::DemiBold ? QStringLiteral(u"\u52a0\u7c97")
                                           : QStringLiteral(u"\u5e38\u89c4");
    const QString italicText
        = font.italic() ? QStringLiteral(u"\uff0c\u659c\u4f53") : QString();
    return QStringLiteral(u"%1 | %2pt | %3%4")
        .arg(font.family())
        .arg(pointSize)
        .arg(weightText)
        .arg(italicText);
}

} // namespace

FontSettingsDialog::FontSettingsDialog(AppStyle::Settings settings, QWidget* parent)
    : QDialog(parent)
    , m_settings(settings)
{
    setWindowTitle(QStringLiteral(u"\u8bbe\u7f6e\u5b57\u4f53"));
    setWindowFlag(Qt::FramelessWindowHint, true);
    resize(620, 420);
    AppStyle::applyWindowFrame(*this);

    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(12, 12, 12, 12);
    rootLayout->setSpacing(10);

    auto* description = new QLabel(
        QStringLiteral(u"\u7edf\u4e00\u8bbe\u7f6e\u5e94\u7528\u3001\u83dc\u5355\u3001"
                        u"\u9762\u677f\u6807\u9898\u4e0e\u72b6\u6001\u680f\u7684\u5b57\u4f53\u3001"
                        u"\u5b57\u53f7\u3001\u52a0\u7c97\u548c\u659c\u4f53\u6837\u5f0f\u3002"),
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

    addFontEditor(formLayout,
                  QStringLiteral(u"\u5e94\u7528\u5168\u5c40\u5b57\u4f53"),
                  &m_settings.applicationFont);
    addFontEditor(formLayout, QStringLiteral(u"\u83dc\u5355\u5b57\u4f53"), &m_settings.menuFont);
    addFontEditor(formLayout,
                  QStringLiteral(u"\u9762\u677f\u6807\u9898\u5b57\u4f53"),
                  &m_settings.panelTitleFont);
    addFontEditor(formLayout,
                  QStringLiteral(u"\u72b6\u6001\u680f\u5b57\u4f53"),
                  &m_settings.statusBarFont);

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

void FontSettingsDialog::addFontEditor(QFormLayout* formLayout,
                                       const QString& title,
                                       QFont* fontTarget)
{
    auto* rowWidget = new QWidget(this);
    auto* rowLayout = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(0, 0, 0, 0);
    rowLayout->setSpacing(8);

    auto* previewLabel = new QLabel(rowWidget);
    previewLabel->setMinimumWidth(280);
    rowLayout->addWidget(previewLabel, 1);

    auto* selectButton = new QPushButton(QStringLiteral(u"\u9009\u62e9\u5b57\u4f53"), rowWidget);
    rowLayout->addWidget(selectButton);

    auto refresh = [this, previewLabel, fontTarget]() { updateFontPreview(previewLabel, *fontTarget); };
    refresh();
    m_refreshers.push_back(refresh);

    connect(selectButton, &QPushButton::clicked, this, [this, title, fontTarget, refresh]() {
        QFontDialog dialog(*fontTarget, this);
        dialog.setOption(QFontDialog::DontUseNativeDialog, true);
        dialog.setWindowFlag(Qt::FramelessWindowHint, true);
        dialog.setWindowTitle(title);
        AppStyle::applyWindowFrame(dialog);
        if (dialog.exec() == QDialog::Accepted) {
            *fontTarget = dialog.selectedFont();
            refresh();
        }
    });

    formLayout->addRow(title, rowWidget);
}

void FontSettingsDialog::updateFontPreview(QLabel* previewLabel, const QFont& font) const
{
    previewLabel->setText(fontSummary(font));
    previewLabel->setFont(font);
}

void FontSettingsDialog::resetToDefaults()
{
    const auto defaults = AppStyle::defaultSettings();
    m_settings.applicationFont = defaults.applicationFont;
    m_settings.menuFont = defaults.menuFont;
    m_settings.panelTitleFont = defaults.panelTitleFont;
    m_settings.statusBarFont = defaults.statusBarFont;

    for (const auto& refresh : m_refreshers) {
        refresh();
    }
}
