/********************************************************************************
** Form generated from reading UI file 'CannyForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CANNYFORM_H
#define UI_CANNYFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CannyForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    QDoubleSpinBox *sb_threshold;
    QLabel *label_2;
    QDoubleSpinBox *sb_threshold2;
    QLabel *label_3;
    QSpinBox *sb_apertureSize;
    QLabel *label_4;
    QCheckBox *cb_gradient;

    void setupUi(QWidget *CannyForm)
    {
        if (CannyForm->objectName().isEmpty())
            CannyForm->setObjectName("CannyForm");
        CannyForm->resize(248, 120);
        gridLayout = new QGridLayout(CannyForm);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(CannyForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        sb_threshold = new QDoubleSpinBox(CannyForm);
        sb_threshold->setObjectName("sb_threshold");
        sb_threshold->setMinimum(1.000000000000000);
        sb_threshold->setMaximum(99999.000000000000000);

        gridLayout->addWidget(sb_threshold, 0, 1, 1, 1);

        label_2 = new QLabel(CannyForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        sb_threshold2 = new QDoubleSpinBox(CannyForm);
        sb_threshold2->setObjectName("sb_threshold2");
        sb_threshold2->setMinimum(0.000000000000000);
        sb_threshold2->setMaximum(99999.000000000000000);

        gridLayout->addWidget(sb_threshold2, 1, 1, 1, 1);

        label_3 = new QLabel(CannyForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        sb_apertureSize = new QSpinBox(CannyForm);
        sb_apertureSize->setObjectName("sb_apertureSize");
        sb_apertureSize->setMinimum(3);
        sb_apertureSize->setMaximum(7);
        sb_apertureSize->setSingleStep(2);

        gridLayout->addWidget(sb_apertureSize, 2, 1, 1, 1);

        label_4 = new QLabel(CannyForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        cb_gradient = new QCheckBox(CannyForm);
        cb_gradient->setObjectName("cb_gradient");

        gridLayout->addWidget(cb_gradient, 3, 1, 1, 1);


        retranslateUi(CannyForm);

        QMetaObject::connectSlotsByName(CannyForm);
    } // setupUi

    void retranslateUi(QWidget *CannyForm)
    {
        CannyForm->setWindowTitle(QCoreApplication::translate("CannyForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("CannyForm", "Threshold", nullptr));
        label_2->setText(QCoreApplication::translate("CannyForm", "Threshold 2", nullptr));
        label_3->setText(QCoreApplication::translate("CannyForm", "Aperture size (odd [3,7])", nullptr));
        label_4->setText(QCoreApplication::translate("CannyForm", "L2 gradient", nullptr));
        cb_gradient->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CannyForm: public Ui_CannyForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CANNYFORM_H
