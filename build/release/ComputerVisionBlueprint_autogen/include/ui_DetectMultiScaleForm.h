/********************************************************************************
** Form generated from reading UI file 'DetectMultiScaleForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DETECTMULTISCALEFORM_H
#define UI_DETECTMULTISCALEFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DetectMultiScaleForm
{
public:
    QGridLayout *gridLayout;
    QDoubleSpinBox *sb_scaleFactor;
    QSpinBox *sb_minNeightbors;
    QLabel *label_4;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_7;
    QSpinBox *sb_maxSizeW;
    QLabel *label_8;
    QSpinBox *sb_maxSizeH;
    QLabel *label_2;
    QLabel *label;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout;
    QLabel *label_5;
    QSpinBox *sb_minSizeW;
    QLabel *label_6;
    QSpinBox *sb_minSizeH;
    QLabel *label_9;
    QSpinBox *sb_time;

    void setupUi(QWidget *DetectMultiScaleForm)
    {
        if (DetectMultiScaleForm->objectName().isEmpty())
            DetectMultiScaleForm->setObjectName("DetectMultiScaleForm");
        DetectMultiScaleForm->resize(338, 161);
        gridLayout = new QGridLayout(DetectMultiScaleForm);
        gridLayout->setObjectName("gridLayout");
        sb_scaleFactor = new QDoubleSpinBox(DetectMultiScaleForm);
        sb_scaleFactor->setObjectName("sb_scaleFactor");
        sb_scaleFactor->setValue(1.100000000000000);

        gridLayout->addWidget(sb_scaleFactor, 0, 1, 1, 1);

        sb_minNeightbors = new QSpinBox(DetectMultiScaleForm);
        sb_minNeightbors->setObjectName("sb_minNeightbors");
        sb_minNeightbors->setValue(3);

        gridLayout->addWidget(sb_minNeightbors, 1, 1, 1, 1);

        label_4 = new QLabel(DetectMultiScaleForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_7 = new QLabel(DetectMultiScaleForm);
        label_7->setObjectName("label_7");

        horizontalLayout_2->addWidget(label_7);

        sb_maxSizeW = new QSpinBox(DetectMultiScaleForm);
        sb_maxSizeW->setObjectName("sb_maxSizeW");
        sb_maxSizeW->setMaximum(999999999);

        horizontalLayout_2->addWidget(sb_maxSizeW);

        label_8 = new QLabel(DetectMultiScaleForm);
        label_8->setObjectName("label_8");

        horizontalLayout_2->addWidget(label_8);

        sb_maxSizeH = new QSpinBox(DetectMultiScaleForm);
        sb_maxSizeH->setObjectName("sb_maxSizeH");
        sb_maxSizeH->setMaximum(999999999);

        horizontalLayout_2->addWidget(sb_maxSizeH);


        gridLayout->addLayout(horizontalLayout_2, 3, 1, 1, 1);

        label_2 = new QLabel(DetectMultiScaleForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        label = new QLabel(DetectMultiScaleForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_3 = new QLabel(DetectMultiScaleForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_5 = new QLabel(DetectMultiScaleForm);
        label_5->setObjectName("label_5");

        horizontalLayout->addWidget(label_5);

        sb_minSizeW = new QSpinBox(DetectMultiScaleForm);
        sb_minSizeW->setObjectName("sb_minSizeW");
        sb_minSizeW->setMaximum(999999999);

        horizontalLayout->addWidget(sb_minSizeW);

        label_6 = new QLabel(DetectMultiScaleForm);
        label_6->setObjectName("label_6");

        horizontalLayout->addWidget(label_6);

        sb_minSizeH = new QSpinBox(DetectMultiScaleForm);
        sb_minSizeH->setObjectName("sb_minSizeH");
        sb_minSizeH->setMaximum(999999999);

        horizontalLayout->addWidget(sb_minSizeH);


        gridLayout->addLayout(horizontalLayout, 2, 1, 1, 1);

        label_9 = new QLabel(DetectMultiScaleForm);
        label_9->setObjectName("label_9");

        gridLayout->addWidget(label_9, 4, 0, 1, 1);

        sb_time = new QSpinBox(DetectMultiScaleForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setMaximum(999999999);

        gridLayout->addWidget(sb_time, 4, 1, 1, 1);


        retranslateUi(DetectMultiScaleForm);

        QMetaObject::connectSlotsByName(DetectMultiScaleForm);
    } // setupUi

    void retranslateUi(QWidget *DetectMultiScaleForm)
    {
        DetectMultiScaleForm->setWindowTitle(QCoreApplication::translate("DetectMultiScaleForm", "Form", nullptr));
        label_4->setText(QCoreApplication::translate("DetectMultiScaleForm", "Max size", nullptr));
        label_7->setText(QCoreApplication::translate("DetectMultiScaleForm", "W", nullptr));
        label_8->setText(QCoreApplication::translate("DetectMultiScaleForm", "H", nullptr));
        label_2->setText(QCoreApplication::translate("DetectMultiScaleForm", "Min neighbors", nullptr));
        label->setText(QCoreApplication::translate("DetectMultiScaleForm", "Scale factor", nullptr));
        label_3->setText(QCoreApplication::translate("DetectMultiScaleForm", "Min size", nullptr));
        label_5->setText(QCoreApplication::translate("DetectMultiScaleForm", "W", nullptr));
        label_6->setText(QCoreApplication::translate("DetectMultiScaleForm", "H", nullptr));
        label_9->setText(QCoreApplication::translate("DetectMultiScaleForm", "Time ms:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DetectMultiScaleForm: public Ui_DetectMultiScaleForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DETECTMULTISCALEFORM_H
