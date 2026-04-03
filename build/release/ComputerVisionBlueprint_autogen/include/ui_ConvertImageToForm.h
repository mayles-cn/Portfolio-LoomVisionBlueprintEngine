/********************************************************************************
** Form generated from reading UI file 'ConvertImageToForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CONVERTIMAGETOFORM_H
#define UI_CONVERTIMAGETOFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ConvertImageToForm
{
public:
    QGridLayout *gridLayout_2;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_5;
    QLabel *label_4;
    QLabel *label_6;
    QLabel *label;
    QGroupBox *groupBox_2;
    QHBoxLayout *horizontalLayout_2;
    QCheckBox *cb_diffuse_dither;
    QCheckBox *cb_ordered_dither;
    QCheckBox *cb_threshold_dither;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QCheckBox *cb_auto_color;
    QCheckBox *cb_color_only;
    QCheckBox *cb_mono_only;
    QComboBox *comboBox_format;
    QGroupBox *groupBox_3;
    QHBoxLayout *horizontalLayout_3;
    QCheckBox *cb_threshold_alpha_dither;
    QCheckBox *cb_ordered_alpha_dither;
    QCheckBox *cb_diffuse_alpha_dither;
    QGroupBox *groupBox_4;
    QGridLayout *gridLayout;
    QCheckBox *cb_auto_dither;
    QCheckBox *cb_prefer_dither;
    QCheckBox *cb_avoid_dither;
    QCheckBox *cb_no_opaque_detection;
    QCheckBox *cb_no_format_conversion;
    QSpinBox *sb_time;

    void setupUi(QWidget *ConvertImageToForm)
    {
        if (ConvertImageToForm->objectName().isEmpty())
            ConvertImageToForm->setObjectName("ConvertImageToForm");
        ConvertImageToForm->resize(607, 340);
        gridLayout_2 = new QGridLayout(ConvertImageToForm);
        gridLayout_2->setObjectName("gridLayout_2");
        label_2 = new QLabel(ConvertImageToForm);
        label_2->setObjectName("label_2");

        gridLayout_2->addWidget(label_2, 1, 0, 1, 1);

        label_3 = new QLabel(ConvertImageToForm);
        label_3->setObjectName("label_3");

        gridLayout_2->addWidget(label_3, 2, 0, 1, 1);

        label_5 = new QLabel(ConvertImageToForm);
        label_5->setObjectName("label_5");

        gridLayout_2->addWidget(label_5, 4, 0, 1, 1);

        label_4 = new QLabel(ConvertImageToForm);
        label_4->setObjectName("label_4");

        gridLayout_2->addWidget(label_4, 3, 0, 1, 1);

        label_6 = new QLabel(ConvertImageToForm);
        label_6->setObjectName("label_6");

        gridLayout_2->addWidget(label_6, 6, 0, 1, 1);

        label = new QLabel(ConvertImageToForm);
        label->setObjectName("label");

        gridLayout_2->addWidget(label, 7, 0, 1, 1);

        groupBox_2 = new QGroupBox(ConvertImageToForm);
        groupBox_2->setObjectName("groupBox_2");
        horizontalLayout_2 = new QHBoxLayout(groupBox_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        cb_diffuse_dither = new QCheckBox(groupBox_2);
        cb_diffuse_dither->setObjectName("cb_diffuse_dither");
        cb_diffuse_dither->setLayoutDirection(Qt::RightToLeft);
        cb_diffuse_dither->setChecked(true);
        cb_diffuse_dither->setAutoExclusive(true);

        horizontalLayout_2->addWidget(cb_diffuse_dither);

        cb_ordered_dither = new QCheckBox(groupBox_2);
        cb_ordered_dither->setObjectName("cb_ordered_dither");
        cb_ordered_dither->setLayoutDirection(Qt::RightToLeft);
        cb_ordered_dither->setAutoExclusive(true);

        horizontalLayout_2->addWidget(cb_ordered_dither);

        cb_threshold_dither = new QCheckBox(groupBox_2);
        cb_threshold_dither->setObjectName("cb_threshold_dither");
        cb_threshold_dither->setLayoutDirection(Qt::RightToLeft);
        cb_threshold_dither->setAutoExclusive(true);

        horizontalLayout_2->addWidget(cb_threshold_dither);


        gridLayout_2->addWidget(groupBox_2, 3, 1, 1, 1);

        groupBox = new QGroupBox(ConvertImageToForm);
        groupBox->setObjectName("groupBox");
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setObjectName("horizontalLayout");
        cb_auto_color = new QCheckBox(groupBox);
        cb_auto_color->setObjectName("cb_auto_color");
        cb_auto_color->setLayoutDirection(Qt::RightToLeft);
        cb_auto_color->setChecked(true);
        cb_auto_color->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_auto_color);

        cb_color_only = new QCheckBox(groupBox);
        cb_color_only->setObjectName("cb_color_only");
        cb_color_only->setLayoutDirection(Qt::RightToLeft);
        cb_color_only->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_color_only);

        cb_mono_only = new QCheckBox(groupBox);
        cb_mono_only->setObjectName("cb_mono_only");
        cb_mono_only->setLayoutDirection(Qt::RightToLeft);
        cb_mono_only->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_mono_only);


        gridLayout_2->addWidget(groupBox, 2, 1, 1, 1);

        comboBox_format = new QComboBox(ConvertImageToForm);
        comboBox_format->setObjectName("comboBox_format");
        comboBox_format->setFocusPolicy(Qt::StrongFocus);
        comboBox_format->setMaxVisibleItems(4);

        gridLayout_2->addWidget(comboBox_format, 1, 1, 1, 1);

        groupBox_3 = new QGroupBox(ConvertImageToForm);
        groupBox_3->setObjectName("groupBox_3");
        horizontalLayout_3 = new QHBoxLayout(groupBox_3);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        cb_threshold_alpha_dither = new QCheckBox(groupBox_3);
        cb_threshold_alpha_dither->setObjectName("cb_threshold_alpha_dither");
        cb_threshold_alpha_dither->setLayoutDirection(Qt::RightToLeft);
        cb_threshold_alpha_dither->setChecked(true);
        cb_threshold_alpha_dither->setAutoExclusive(true);

        horizontalLayout_3->addWidget(cb_threshold_alpha_dither);

        cb_ordered_alpha_dither = new QCheckBox(groupBox_3);
        cb_ordered_alpha_dither->setObjectName("cb_ordered_alpha_dither");
        cb_ordered_alpha_dither->setLayoutDirection(Qt::RightToLeft);
        cb_ordered_alpha_dither->setAutoExclusive(true);

        horizontalLayout_3->addWidget(cb_ordered_alpha_dither);

        cb_diffuse_alpha_dither = new QCheckBox(groupBox_3);
        cb_diffuse_alpha_dither->setObjectName("cb_diffuse_alpha_dither");
        cb_diffuse_alpha_dither->setLayoutDirection(Qt::RightToLeft);
        cb_diffuse_alpha_dither->setAutoExclusive(true);

        horizontalLayout_3->addWidget(cb_diffuse_alpha_dither);


        gridLayout_2->addWidget(groupBox_3, 4, 1, 1, 1);

        groupBox_4 = new QGroupBox(ConvertImageToForm);
        groupBox_4->setObjectName("groupBox_4");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(groupBox_4->sizePolicy().hasHeightForWidth());
        groupBox_4->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(groupBox_4);
        gridLayout->setObjectName("gridLayout");
        cb_auto_dither = new QCheckBox(groupBox_4);
        cb_auto_dither->setObjectName("cb_auto_dither");
        cb_auto_dither->setLayoutDirection(Qt::RightToLeft);
        cb_auto_dither->setChecked(true);
        cb_auto_dither->setAutoExclusive(true);

        gridLayout->addWidget(cb_auto_dither, 0, 0, 1, 1);

        cb_prefer_dither = new QCheckBox(groupBox_4);
        cb_prefer_dither->setObjectName("cb_prefer_dither");
        cb_prefer_dither->setLayoutDirection(Qt::RightToLeft);
        cb_prefer_dither->setAutoExclusive(true);

        gridLayout->addWidget(cb_prefer_dither, 1, 0, 1, 1);

        cb_avoid_dither = new QCheckBox(groupBox_4);
        cb_avoid_dither->setObjectName("cb_avoid_dither");
        cb_avoid_dither->setLayoutDirection(Qt::RightToLeft);
        cb_avoid_dither->setAutoExclusive(true);

        gridLayout->addWidget(cb_avoid_dither, 1, 1, 1, 1);

        cb_no_opaque_detection = new QCheckBox(groupBox_4);
        cb_no_opaque_detection->setObjectName("cb_no_opaque_detection");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(cb_no_opaque_detection->sizePolicy().hasHeightForWidth());
        cb_no_opaque_detection->setSizePolicy(sizePolicy1);
        cb_no_opaque_detection->setLayoutDirection(Qt::RightToLeft);
        cb_no_opaque_detection->setAutoExclusive(true);

        gridLayout->addWidget(cb_no_opaque_detection, 2, 0, 1, 1);

        cb_no_format_conversion = new QCheckBox(groupBox_4);
        cb_no_format_conversion->setObjectName("cb_no_format_conversion");
        cb_no_format_conversion->setLayoutDirection(Qt::RightToLeft);
        cb_no_format_conversion->setAutoExclusive(true);

        gridLayout->addWidget(cb_no_format_conversion, 2, 1, 1, 1);


        gridLayout_2->addWidget(groupBox_4, 6, 1, 1, 1);

        sb_time = new QSpinBox(ConvertImageToForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(999999999);

        gridLayout_2->addWidget(sb_time, 7, 1, 1, 1);


        retranslateUi(ConvertImageToForm);

        comboBox_format->setCurrentIndex(-1);


        QMetaObject::connectSlotsByName(ConvertImageToForm);
    } // setupUi

    void retranslateUi(QWidget *ConvertImageToForm)
    {
        ConvertImageToForm->setWindowTitle(QCoreApplication::translate("ConvertImageToForm", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("ConvertImageToForm", "Format", nullptr));
        label_3->setText(QCoreApplication::translate("ConvertImageToForm", "Color/Mono", nullptr));
        label_5->setText(QCoreApplication::translate("ConvertImageToForm", "Dithering 1-bit alpha mask", nullptr));
        label_4->setText(QCoreApplication::translate("ConvertImageToForm", "Dithering", nullptr));
        label_6->setText(QCoreApplication::translate("ConvertImageToForm", "Color matching vs dithering preference", nullptr));
        label->setText(QCoreApplication::translate("ConvertImageToForm", "Time ms:", nullptr));
        groupBox_2->setTitle(QString());
        cb_diffuse_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Diffuse(default)", nullptr));
        cb_ordered_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Ordererd", nullptr));
        cb_threshold_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Threshold", nullptr));
        groupBox->setTitle(QString());
        cb_auto_color->setText(QCoreApplication::translate("ConvertImageToForm", "Auto color (default)", nullptr));
        cb_color_only->setText(QCoreApplication::translate("ConvertImageToForm", "Color only", nullptr));
        cb_mono_only->setText(QCoreApplication::translate("ConvertImageToForm", "Mono only", nullptr));
        groupBox_3->setTitle(QString());
        cb_threshold_alpha_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Threshold(default)", nullptr));
        cb_ordered_alpha_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Ordered", nullptr));
        cb_diffuse_alpha_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Diffuse", nullptr));
        groupBox_4->setTitle(QString());
        cb_auto_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Auto(default)", nullptr));
        cb_prefer_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Prefer", nullptr));
        cb_avoid_dither->setText(QCoreApplication::translate("ConvertImageToForm", "Avoid", nullptr));
        cb_no_opaque_detection->setText(QCoreApplication::translate("ConvertImageToForm", "No opaque detection", nullptr));
        cb_no_format_conversion->setText(QCoreApplication::translate("ConvertImageToForm", "No format conversion", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ConvertImageToForm: public Ui_ConvertImageToForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CONVERTIMAGETOFORM_H
