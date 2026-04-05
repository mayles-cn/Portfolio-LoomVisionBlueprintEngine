#ifndef MANUALNODEFORMS_H
#define MANUALNODEFORMS_H

#include <QAbstractSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

#include "CustomWidgets/CheckBoxReadOnly.h"

namespace Ui {
namespace detail {

inline QLabel* makeLabel(const QString& text, QWidget* parent)
{
    auto* label = new QLabel(parent);
    label->setText(text);
    return label;
}

inline QSpinBox* makeSpinBox(QWidget* parent, int minimum = 0, int maximum = 999999999, int value = 0)
{
    auto* spinBox = new QSpinBox(parent);
    spinBox->setMinimum(minimum);
    spinBox->setMaximum(maximum);
    spinBox->setValue(value);
    return spinBox;
}

inline QDoubleSpinBox* makeDoubleSpinBox(QWidget* parent,
                                         double minimum = 0.0,
                                         double maximum = 999999999.0,
                                         double value = 0.0,
                                         int decimals = 2,
                                         double singleStep = 1.0)
{
    auto* spinBox = new QDoubleSpinBox(parent);
    spinBox->setMinimum(minimum);
    spinBox->setMaximum(maximum);
    spinBox->setDecimals(decimals);
    spinBox->setSingleStep(singleStep);
    spinBox->setValue(value);
    return spinBox;
}

inline void setReadOnlySpinBox(QSpinBox* spinBox, int maximum)
{
    spinBox->setReadOnly(true);
    spinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
    spinBox->setMaximum(maximum);
}

inline QCheckBox* makeCheckBox(const QString& text,
                               QWidget* parent,
                               bool checked = false,
                               bool autoExclusive = false)
{
    auto* checkBox = new QCheckBox(parent);
    checkBox->setText(text);
    checkBox->setChecked(checked);
    checkBox->setAutoExclusive(autoExclusive);
    return checkBox;
}

inline CheckBoxReadOnly* makeReadOnlyCheckBox(const QString& text,
                                              QWidget* parent,
                                              bool checked = false,
                                              bool autoExclusive = false)
{
    auto* checkBox = new CheckBoxReadOnly(parent);
    checkBox->setText(text);
    checkBox->setChecked(checked);
    checkBox->setAutoExclusive(autoExclusive);
    return checkBox;
}

} // namespace detail

class ConvertImageToForm {
public:
    QComboBox* comboBox_format = nullptr;
    QCheckBox* cb_auto_color = nullptr;
    QCheckBox* cb_color_only = nullptr;
    QCheckBox* cb_mono_only = nullptr;
    QCheckBox* cb_diffuse_dither = nullptr;
    QCheckBox* cb_ordered_dither = nullptr;
    QCheckBox* cb_threshold_dither = nullptr;
    QCheckBox* cb_threshold_alpha_dither = nullptr;
    QCheckBox* cb_ordered_alpha_dither = nullptr;
    QCheckBox* cb_diffuse_alpha_dither = nullptr;
    QCheckBox* cb_auto_dither = nullptr;
    QCheckBox* cb_prefer_dither = nullptr;
    QCheckBox* cb_avoid_dither = nullptr;
    QCheckBox* cb_no_opaque_detection = nullptr;
    QCheckBox* cb_no_format_conversion = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* rootLayout = new QGridLayout(parent);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Format"), parent), 0, 0);
        comboBox_format = new QComboBox(parent);
        comboBox_format->setFocusPolicy(Qt::StrongFocus);
        comboBox_format->setMaxVisibleItems(4);
        rootLayout->addWidget(comboBox_format, 0, 1);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Color/Mono"), parent), 1, 0);
        auto* colorGroup = new QGroupBox(parent);
        auto* colorLayout = new QHBoxLayout(colorGroup);
        cb_auto_color = detail::makeCheckBox(QStringLiteral("Auto color (default)"), colorGroup, true, true);
        cb_color_only = detail::makeCheckBox(QStringLiteral("Color only"), colorGroup, false, true);
        cb_mono_only = detail::makeCheckBox(QStringLiteral("Mono only"), colorGroup, false, true);
        colorLayout->addWidget(cb_auto_color);
        colorLayout->addWidget(cb_color_only);
        colorLayout->addWidget(cb_mono_only);
        rootLayout->addWidget(colorGroup, 1, 1);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Dithering"), parent), 2, 0);
        auto* ditherGroup = new QGroupBox(parent);
        auto* ditherLayout = new QHBoxLayout(ditherGroup);
        cb_diffuse_dither = detail::makeCheckBox(QStringLiteral("Diffuse(default)"), ditherGroup, true, true);
        cb_ordered_dither = detail::makeCheckBox(QStringLiteral("Ordererd"), ditherGroup, false, true);
        cb_threshold_dither = detail::makeCheckBox(QStringLiteral("Threshold"), ditherGroup, false, true);
        ditherLayout->addWidget(cb_diffuse_dither);
        ditherLayout->addWidget(cb_ordered_dither);
        ditherLayout->addWidget(cb_threshold_dither);
        rootLayout->addWidget(ditherGroup, 2, 1);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Dithering 1-bit alpha mask"), parent), 3, 0);
        auto* alphaGroup = new QGroupBox(parent);
        auto* alphaLayout = new QHBoxLayout(alphaGroup);
        cb_threshold_alpha_dither = detail::makeCheckBox(QStringLiteral("Threshold(default)"), alphaGroup, true, true);
        cb_ordered_alpha_dither = detail::makeCheckBox(QStringLiteral("Ordered"), alphaGroup, false, true);
        cb_diffuse_alpha_dither = detail::makeCheckBox(QStringLiteral("Diffuse"), alphaGroup, false, true);
        alphaLayout->addWidget(cb_threshold_alpha_dither);
        alphaLayout->addWidget(cb_ordered_alpha_dither);
        alphaLayout->addWidget(cb_diffuse_alpha_dither);
        rootLayout->addWidget(alphaGroup, 3, 1);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Color matching vs dithering preference"), parent), 4, 0);
        auto* preferenceGroup = new QGroupBox(parent);
        auto* preferenceLayout = new QGridLayout(preferenceGroup);
        cb_auto_dither = detail::makeCheckBox(QStringLiteral("Auto(default)"), preferenceGroup, true, true);
        cb_prefer_dither = detail::makeCheckBox(QStringLiteral("Prefer"), preferenceGroup, false, true);
        cb_avoid_dither = detail::makeCheckBox(QStringLiteral("Avoid"), preferenceGroup, false, true);
        cb_no_opaque_detection = detail::makeCheckBox(QStringLiteral("No opaque detection"), preferenceGroup, false, true);
        cb_no_format_conversion = detail::makeCheckBox(QStringLiteral("No format conversion"), preferenceGroup, false, true);
        preferenceLayout->addWidget(cb_auto_dither, 0, 0);
        preferenceLayout->addWidget(cb_prefer_dither, 1, 0);
        preferenceLayout->addWidget(cb_avoid_dither, 1, 1);
        preferenceLayout->addWidget(cb_no_opaque_detection, 2, 0);
        preferenceLayout->addWidget(cb_no_format_conversion, 2, 1);
        rootLayout->addWidget(preferenceGroup, 4, 1);

        rootLayout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 5, 0);
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 999999999);
        rootLayout->addWidget(sb_time, 5, 1);
    }
};

class DrawLinesForm {
public:
    QSpinBox* sb_r = nullptr;
    QSpinBox* sb_g = nullptr;
    QSpinBox* sb_b = nullptr;
    QSpinBox* sb_thickness = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Line color"), parent), 0, 0);

        auto* colorLayout = new QHBoxLayout();
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("R"), parent));
        sb_r = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_r);
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("G"), parent));
        sb_g = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_g);
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("B"), parent));
        sb_b = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_b);
        layout->addLayout(colorLayout, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Line thickness"), parent), 1, 0);
        sb_thickness = detail::makeSpinBox(parent, 1, 999999999, 10);
        layout->addWidget(sb_thickness, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 2, 0);
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 99999);
        layout->addWidget(sb_time, 2, 1);
    }
};

class DrawRectsForm {
public:
    QSpinBox* sb_r = nullptr;
    QSpinBox* sb_g = nullptr;
    QSpinBox* sb_b = nullptr;
    QSpinBox* sb_thickness = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Rect color"), parent), 0, 0);

        auto* colorLayout = new QHBoxLayout();
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("R"), parent));
        sb_r = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_r);
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("G"), parent));
        sb_g = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_g);
        colorLayout->addWidget(detail::makeLabel(QStringLiteral("B"), parent));
        sb_b = detail::makeSpinBox(parent, 0, 255, 0);
        colorLayout->addWidget(sb_b);
        layout->addLayout(colorLayout, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Rect thickness"), parent), 1, 0);
        sb_thickness = detail::makeSpinBox(parent, 1, 999999999, 20);
        layout->addWidget(sb_thickness, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 2, 0);
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 99999);
        layout->addWidget(sb_time, 2, 1);
    }
};

class ImageInfoForm {
public:
    QLineEdit* le_format = nullptr;
    QLineEdit* le_size = nullptr;
    QLineEdit* le_depth = nullptr;
    QLineEdit* le_channels = nullptr;
    QLineEdit* le_bytesPerLine = nullptr;
    QLineEdit* le_totalBytes = nullptr;
    QLineEdit* le_colorSpace = nullptr;
    CheckBoxReadOnly* cb_isGrayScale = nullptr;
    CheckBoxReadOnly* cb_isNull = nullptr;
    CheckBoxReadOnly* cb_hasAlpha = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Format"), parent), 0, 0);
        le_format = new QLineEdit(parent);
        le_format->setReadOnly(true);
        layout->addWidget(le_format, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Size"), parent), 1, 0);
        le_size = new QLineEdit(parent);
        le_size->setReadOnly(true);
        layout->addWidget(le_size, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Depth(bits/pixel)"), parent), 2, 0);
        le_depth = new QLineEdit(parent);
        le_depth->setReadOnly(true);
        layout->addWidget(le_depth, 2, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Channels"), parent), 3, 0);
        le_channels = new QLineEdit(parent);
        le_channels->setReadOnly(true);
        layout->addWidget(le_channels, 3, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Bytes/Line"), parent), 4, 0);
        le_bytesPerLine = new QLineEdit(parent);
        le_bytesPerLine->setReadOnly(true);
        layout->addWidget(le_bytesPerLine, 4, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Total Bytes"), parent), 5, 0);
        le_totalBytes = new QLineEdit(parent);
        le_totalBytes->setReadOnly(true);
        layout->addWidget(le_totalBytes, 5, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Color Space"), parent), 6, 0);
        le_colorSpace = new QLineEdit(parent);
        le_colorSpace->setReadOnly(true);
        layout->addWidget(le_colorSpace, 6, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Is Null"), parent), 7, 0);
        cb_isNull = detail::makeReadOnlyCheckBox(QString(), parent);
        cb_isNull->setFocusPolicy(Qt::StrongFocus);
        layout->addWidget(cb_isNull, 7, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Is Grayscale"), parent), 8, 0);
        cb_isGrayScale = detail::makeReadOnlyCheckBox(QString(), parent);
        layout->addWidget(cb_isGrayScale, 8, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Has Alpha channel"), parent), 9, 0);
        cb_hasAlpha = detail::makeReadOnlyCheckBox(QString(), parent);
        layout->addWidget(cb_hasAlpha, 9, 1);
    }
};

class ScaleImageForm {
public:
    QComboBox* cb_aspectRatio = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Aspect Ratio"), parent), 0, 0);
        cb_aspectRatio = new QComboBox(parent);
        cb_aspectRatio->addItem(QStringLiteral("Ignore Aspect Ratio"));
        cb_aspectRatio->addItem(QStringLiteral("Keep Aspect Ratio"));
        cb_aspectRatio->addItem(QStringLiteral("Keep Aspect Ratio by Expanding"));
        cb_aspectRatio->setCurrentIndex(1);
        layout->addWidget(cb_aspectRatio, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 1, 0);
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 99999);
        layout->addWidget(sb_time, 1, 1);
    }
};

class BlurForm {
public:
    QSpinBox* sb_width = nullptr;
    QSpinBox* sb_height = nullptr;
    QLabel* lbl_warn_width = nullptr;
    QLabel* lbl_warn_height = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* rootLayout = new QVBoxLayout(parent);
        auto* gridLayout = new QGridLayout();
        gridLayout->addWidget(detail::makeLabel(QStringLiteral("Width"), parent), 0, 0);
        sb_width = detail::makeSpinBox(parent, 0, 999999999, 0);
        gridLayout->addWidget(sb_width, 0, 1);
        gridLayout->addWidget(detail::makeLabel(QStringLiteral("Height"), parent), 1, 0);
        sb_height = detail::makeSpinBox(parent, 0, 999999999, 0);
        gridLayout->addWidget(sb_height, 1, 1);
        rootLayout->addLayout(gridLayout);

        lbl_warn_width = detail::makeLabel(QStringLiteral("Width should be > 0"), parent);
        rootLayout->addWidget(lbl_warn_width);
        lbl_warn_height = detail::makeLabel(QStringLiteral("Height should be > 0"), parent);
        rootLayout->addWidget(lbl_warn_height);
    }
};

class CannyForm {
public:
    QDoubleSpinBox* sb_threshold = nullptr;
    QDoubleSpinBox* sb_threshold2 = nullptr;
    QSpinBox* sb_apertureSize = nullptr;
    QCheckBox* cb_gradient = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Threshold"), parent), 0, 0);
        sb_threshold = detail::makeDoubleSpinBox(parent, 1.0, 99999.0, 1.0);
        layout->addWidget(sb_threshold, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Threshold 2"), parent), 1, 0);
        sb_threshold2 = detail::makeDoubleSpinBox(parent, 0.0, 99999.0, 0.0);
        layout->addWidget(sb_threshold2, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Aperture size (odd [3,7])"), parent), 2, 0);
        sb_apertureSize = detail::makeSpinBox(parent, 3, 7, 3);
        sb_apertureSize->setSingleStep(2);
        layout->addWidget(sb_apertureSize, 2, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("L2 gradient"), parent), 3, 0);
        cb_gradient = new QCheckBox(parent);
        layout->addWidget(cb_gradient, 3, 1);
    }
};

class CascadeClassifierForm {
public:
    CheckBoxReadOnly* cb_loaded = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Loaded"), parent), 0, 0);
        cb_loaded = detail::makeReadOnlyCheckBox(QString(), parent);
        layout->addWidget(cb_loaded, 0, 1);
    }
};

class DetectMultiScaleForm {
public:
    QDoubleSpinBox* sb_scaleFactor = nullptr;
    QSpinBox* sb_minNeightbors = nullptr;
    QSpinBox* sb_minSizeW = nullptr;
    QSpinBox* sb_minSizeH = nullptr;
    QSpinBox* sb_maxSizeW = nullptr;
    QSpinBox* sb_maxSizeH = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);

        layout->addWidget(detail::makeLabel(QStringLiteral("Scale factor"), parent), 0, 0);
        sb_scaleFactor = detail::makeDoubleSpinBox(parent, 0.0, 999999999.0, 1.1);
        layout->addWidget(sb_scaleFactor, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Min neighbors"), parent), 1, 0);
        sb_minNeightbors = detail::makeSpinBox(parent, 0, 999999999, 3);
        layout->addWidget(sb_minNeightbors, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Min size"), parent), 2, 0);
        auto* minSizeLayout = new QHBoxLayout();
        minSizeLayout->addWidget(detail::makeLabel(QStringLiteral("W"), parent));
        sb_minSizeW = detail::makeSpinBox(parent, 0, 999999999, 0);
        minSizeLayout->addWidget(sb_minSizeW);
        minSizeLayout->addWidget(detail::makeLabel(QStringLiteral("H"), parent));
        sb_minSizeH = detail::makeSpinBox(parent, 0, 999999999, 0);
        minSizeLayout->addWidget(sb_minSizeH);
        layout->addLayout(minSizeLayout, 2, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Max size"), parent), 3, 0);
        auto* maxSizeLayout = new QHBoxLayout();
        maxSizeLayout->addWidget(detail::makeLabel(QStringLiteral("W"), parent));
        sb_maxSizeW = detail::makeSpinBox(parent, 0, 999999999, 0);
        maxSizeLayout->addWidget(sb_maxSizeW);
        maxSizeLayout->addWidget(detail::makeLabel(QStringLiteral("H"), parent));
        sb_maxSizeH = detail::makeSpinBox(parent, 0, 999999999, 0);
        maxSizeLayout->addWidget(sb_maxSizeH);
        layout->addLayout(maxSizeLayout, 3, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 4, 0);
        sb_time = new QSpinBox(parent);
        sb_time->setReadOnly(true);
        sb_time->setMaximum(999999999);
        layout->addWidget(sb_time, 4, 1);
    }
};

class GaussianBlurForm {
public:
    QSpinBox* sb_size_w = nullptr;
    QSpinBox* sb_size_h = nullptr;
    QDoubleSpinBox* sigmaXSpinBox = nullptr;
    QDoubleSpinBox* sigmaYSpinBox = nullptr;
    QComboBox* cb_border = nullptr;
    QSpinBox* sb_time = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* rootLayout = new QVBoxLayout(parent);

        auto* sizeGroup = new QGroupBox(QStringLiteral("Size"), parent);
        auto* sizeLayout = new QVBoxLayout(sizeGroup);
        auto* sizeRowW = new QHBoxLayout();
        sizeRowW->addWidget(detail::makeLabel(QStringLiteral("w"), sizeGroup));
        sb_size_w = detail::makeSpinBox(sizeGroup, 1, 999999999, 1);
        sb_size_w->setSingleStep(2);
        sizeRowW->addWidget(sb_size_w);
        sizeLayout->addLayout(sizeRowW);
        auto* sizeRowH = new QHBoxLayout();
        sizeRowH->addWidget(detail::makeLabel(QStringLiteral("h"), sizeGroup));
        sb_size_h = detail::makeSpinBox(sizeGroup, 1, 999999999, 1);
        sb_size_h->setSingleStep(2);
        sizeRowH->addWidget(sb_size_h);
        sizeLayout->addLayout(sizeRowH);
        rootLayout->addWidget(sizeGroup);

        auto* sigmaGroup = new QGroupBox(QStringLiteral("Sigma"), parent);
        auto* sigmaLayout = new QVBoxLayout(sigmaGroup);
        auto* sigmaRowX = new QHBoxLayout();
        sigmaRowX->addWidget(detail::makeLabel(QStringLiteral("x"), sigmaGroup));
        sigmaXSpinBox = detail::makeDoubleSpinBox(sigmaGroup);
        sigmaRowX->addWidget(sigmaXSpinBox);
        sigmaLayout->addLayout(sigmaRowX);
        auto* sigmaRowY = new QHBoxLayout();
        sigmaRowY->addWidget(detail::makeLabel(QStringLiteral("y"), sigmaGroup));
        sigmaYSpinBox = detail::makeDoubleSpinBox(sigmaGroup);
        sigmaRowY->addWidget(sigmaYSpinBox);
        sigmaLayout->addLayout(sigmaRowY);
        rootLayout->addWidget(sigmaGroup);

        auto* borderLayout = new QHBoxLayout();
        borderLayout->addWidget(detail::makeLabel(QStringLiteral("Border"), parent));
        cb_border = new QComboBox(parent);
        cb_border->addItems({
            QStringLiteral("Constant"),
            QStringLiteral("Replicate"),
            QStringLiteral("Reflect"),
            QStringLiteral("Reflect 101"),
            QStringLiteral("Transparent")
        });
        cb_border->setCurrentIndex(3);
        borderLayout->addWidget(cb_border);
        rootLayout->addLayout(borderLayout);

        auto* timeLayout = new QHBoxLayout();
        timeLayout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent));
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 999999999);
        timeLayout->addWidget(sb_time);
        rootLayout->addLayout(timeLayout);
    }
};

class HoughLinesPForm {
public:
    QSpinBox* sb_threshold = nullptr;
    QDoubleSpinBox* sb_rho = nullptr;
    QDoubleSpinBox* sb_theta = nullptr;
    QDoubleSpinBox* sb_minLineLength = nullptr;
    QDoubleSpinBox* sb_maxLineGap = nullptr;
    QSpinBox* sb_time = nullptr;
    QCheckBox* cb_running = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Rho"), parent), 0, 0);
        sb_rho = detail::makeDoubleSpinBox(parent, 0.0, 9999999999999.0, 1.0, 15, 1.0);
        layout->addWidget(sb_rho, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Theta"), parent), 1, 0);
        sb_theta = detail::makeDoubleSpinBox(parent, 0.0, 9.0, 0.017453, 15, 0.01);
        layout->addWidget(sb_theta, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Threshold"), parent), 2, 0);
        sb_threshold = detail::makeSpinBox(parent, 80, 999999999, 80);
        layout->addWidget(sb_threshold, 2, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Min line length"), parent), 3, 0);
        sb_minLineLength = detail::makeDoubleSpinBox(parent, 0.0, 9999999999999.0, 30.0, 14, 1.0);
        layout->addWidget(sb_minLineLength, 3, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Max line gap"), parent), 4, 0);
        sb_maxLineGap = detail::makeDoubleSpinBox(parent, 0.0, 9999999999.0, 10.0, 14, 1.0);
        layout->addWidget(sb_maxLineGap, 4, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Time ms:"), parent), 5, 0);
        sb_time = new QSpinBox(parent);
        detail::setReadOnlySpinBox(sb_time, 999999999);
        layout->addWidget(sb_time, 5, 1);

        cb_running = detail::makeCheckBox(QStringLiteral("Running"), parent, false, false);
        layout->addWidget(cb_running, 6, 1);
    }
};

class RectangleForm {
public:
    void setupUi(QWidget* parent)
    {
        new QVBoxLayout(parent);
    }
};

class FileFromUrlForm {
public:
    QLineEdit* le_url = nullptr;
    QPushButton* pb_request = nullptr;
    QProgressBar* progressBar = nullptr;
    CheckBoxReadOnly* cb_empty = nullptr;
    CheckBoxReadOnly* cb_error = nullptr;
    CheckBoxReadOnly* cb_loaded = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Url"), parent), 0, 0);
        le_url = new QLineEdit(parent);
        layout->addWidget(le_url, 0, 1);

        auto* buttonLayout = new QHBoxLayout();
        pb_request = new QPushButton(QStringLiteral("Request"), parent);
        buttonLayout->addWidget(pb_request);
        layout->addLayout(buttonLayout, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Progress"), parent), 2, 0);
        progressBar = new QProgressBar(parent);
        progressBar->setValue(0);
        layout->addWidget(progressBar, 2, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("File status"), parent), 3, 0);
        auto* statusLayout = new QHBoxLayout();
        cb_empty = detail::makeReadOnlyCheckBox(QStringLiteral("Empty"), parent, true, true);
        cb_error = detail::makeReadOnlyCheckBox(QStringLiteral("Error"), parent, false, true);
        cb_loaded = detail::makeReadOnlyCheckBox(QStringLiteral("Loaded"), parent, false, true);
        statusLayout->addWidget(cb_empty);
        statusLayout->addWidget(cb_error);
        statusLayout->addWidget(cb_loaded);
        layout->addLayout(statusLayout, 3, 1);
    }
};

class FileVarForm {
public:
    QLineEdit* le_path = nullptr;
    QToolButton* tb_find = nullptr;
    CheckBoxReadOnly* cb_exist = nullptr;
    QLineEdit* le_name = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Path:"), parent), 0, 0);
        le_path = new QLineEdit(parent);
        layout->addWidget(le_path, 0, 1);
        tb_find = new QToolButton(parent);
        tb_find->setText(QStringLiteral("..."));
        layout->addWidget(tb_find, 0, 2);

        layout->addWidget(detail::makeLabel(QStringLiteral("Exist"), parent), 1, 0);
        cb_exist = detail::makeReadOnlyCheckBox(QString(), parent);
        layout->addWidget(cb_exist, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Name"), parent), 2, 0);
        le_name = new QLineEdit(parent);
        le_name->setReadOnly(true);
        layout->addWidget(le_name, 2, 1, 1, 2);
    }
};

class RectForm {
public:
    QSpinBox* sb_width = nullptr;
    QSpinBox* sb_height = nullptr;
    QSpinBox* sb_x = nullptr;
    QSpinBox* sb_y = nullptr;
    QSpinBox* sb_center_x = nullptr;
    QSpinBox* sb_center_y = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);

        layout->addWidget(detail::makeLabel(QStringLiteral("Top left"), parent), 0, 0);
        auto* topLeftLayout = new QHBoxLayout();
        topLeftLayout->addWidget(detail::makeLabel(QStringLiteral("X:"), parent));
        sb_x = detail::makeSpinBox(parent, -999999999, 999999999, 0);
        topLeftLayout->addWidget(sb_x);
        topLeftLayout->addWidget(detail::makeLabel(QStringLiteral("Y:"), parent));
        sb_y = detail::makeSpinBox(parent, -999999999, 999999999, 0);
        topLeftLayout->addWidget(sb_y);
        layout->addLayout(topLeftLayout, 0, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Size"), parent), 1, 0);
        auto* sizeLayout = new QHBoxLayout();
        sizeLayout->addWidget(detail::makeLabel(QStringLiteral("W"), parent));
        sb_width = detail::makeSpinBox(parent, 0, 999999999, 0);
        sizeLayout->addWidget(sb_width);
        sizeLayout->addWidget(detail::makeLabel(QStringLiteral("H"), parent));
        sb_height = detail::makeSpinBox(parent, 0, 999999999, 0);
        sizeLayout->addWidget(sb_height);
        layout->addLayout(sizeLayout, 1, 1);

        layout->addWidget(detail::makeLabel(QStringLiteral("Center"), parent), 2, 0);
        auto* centerLayout = new QHBoxLayout();
        centerLayout->addWidget(detail::makeLabel(QStringLiteral("X:"), parent));
        sb_center_x = detail::makeSpinBox(parent, -999999999, 999999999, 0);
        detail::setReadOnlySpinBox(sb_center_x, 999999999);
        sb_center_x->setMinimum(-999999999);
        centerLayout->addWidget(sb_center_x);
        centerLayout->addWidget(detail::makeLabel(QStringLiteral("Y:"), parent));
        sb_center_y = detail::makeSpinBox(parent, -999999999, 999999999, 0);
        detail::setReadOnlySpinBox(sb_center_y, 999999999);
        sb_center_y->setMinimum(-999999999);
        centerLayout->addWidget(sb_center_y);
        layout->addLayout(centerLayout, 2, 1);
    }
};

class SizeVarForm {
public:
    QSpinBox* sb_width = nullptr;
    QSpinBox* sb_height = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* layout = new QGridLayout(parent);
        layout->addWidget(detail::makeLabel(QStringLiteral("Width"), parent), 0, 0);
        sb_width = detail::makeSpinBox(parent, 0, 999999999, 0);
        layout->addWidget(sb_width, 0, 1);
        layout->addWidget(detail::makeLabel(QStringLiteral("Height"), parent), 1, 0);
        sb_height = detail::makeSpinBox(parent, 0, 999999999, 0);
        layout->addWidget(sb_height, 1, 1);
    }
};

class CameraForm {
public:
    QComboBox* cb_devices = nullptr;
    CheckBoxReadOnly* cb_takingFrame = nullptr;

    void setupUi(QWidget* parent)
    {
        auto* rootLayout = new QVBoxLayout(parent);
        auto* deviceLayout = new QHBoxLayout();
        deviceLayout->addWidget(detail::makeLabel(QStringLiteral("Device:"), parent));
        cb_devices = new QComboBox(parent);
        deviceLayout->addWidget(cb_devices);
        rootLayout->addLayout(deviceLayout);

        cb_takingFrame = detail::makeReadOnlyCheckBox(QStringLiteral("Available frames"), parent);
        rootLayout->addWidget(cb_takingFrame);
    }
};

} // namespace Ui

#endif //MANUALNODEFORMS_H
