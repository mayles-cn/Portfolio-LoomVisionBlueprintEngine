/********************************************************************************
** Form generated from reading UI file 'HoughLinesPForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOUGHLINESPFORM_H
#define UI_HOUGHLINESPFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HoughLinesPForm
{
public:
    QGridLayout *gridLayout;
    QSpinBox *sb_threshold;
    QLabel *label_8;
    QLabel *label_5;
    QLabel *label_2;
    QLabel *label;
    QLabel *label_7;
    QLabel *label_4;
    QDoubleSpinBox *sb_rho;
    QSpinBox *sb_time;
    QDoubleSpinBox *sb_minLineLength;
    QLabel *label_3;
    QLabel *label_6;
    QDoubleSpinBox *sb_theta;
    QDoubleSpinBox *sb_maxLineGap;
    QCheckBox *cb_running;

    void setupUi(QWidget *HoughLinesPForm)
    {
        if (HoughLinesPForm->objectName().isEmpty())
            HoughLinesPForm->setObjectName("HoughLinesPForm");
        HoughLinesPForm->resize(281, 177);
        gridLayout = new QGridLayout(HoughLinesPForm);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setVerticalSpacing(1);
        gridLayout->setContentsMargins(-1, 9, -1, -1);
        sb_threshold = new QSpinBox(HoughLinesPForm);
        sb_threshold->setObjectName("sb_threshold");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(sb_threshold->sizePolicy().hasHeightForWidth());
        sb_threshold->setSizePolicy(sizePolicy);
        sb_threshold->setMinimum(80);
        sb_threshold->setMaximum(999999999);

        gridLayout->addWidget(sb_threshold, 3, 3, 1, 1);

        label_8 = new QLabel(HoughLinesPForm);
        label_8->setObjectName("label_8");

        gridLayout->addWidget(label_8, 0, 0, 1, 1);

        label_5 = new QLabel(HoughLinesPForm);
        label_5->setObjectName("label_5");
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(label_5->sizePolicy().hasHeightForWidth());
        label_5->setSizePolicy(sizePolicy1);

        gridLayout->addWidget(label_5, 3, 0, 1, 1);

        label_2 = new QLabel(HoughLinesPForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 2, 0, 1, 1);

        label = new QLabel(HoughLinesPForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 1, 0, 1, 1);

        label_7 = new QLabel(HoughLinesPForm);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 6, 0, 1, 1);

        label_4 = new QLabel(HoughLinesPForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 5, 0, 1, 1);

        sb_rho = new QDoubleSpinBox(HoughLinesPForm);
        sb_rho->setObjectName("sb_rho");
        sb_rho->setDecimals(15);
        sb_rho->setValue(1.000000000000000);

        gridLayout->addWidget(sb_rho, 1, 3, 1, 1);

        sb_time = new QSpinBox(HoughLinesPForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(999999999);

        gridLayout->addWidget(sb_time, 6, 3, 1, 1);

        sb_minLineLength = new QDoubleSpinBox(HoughLinesPForm);
        sb_minLineLength->setObjectName("sb_minLineLength");
        sb_minLineLength->setDecimals(14);
        sb_minLineLength->setMinimum(0.000000000000000);
        sb_minLineLength->setMaximum(9999999999999.000000000000000);
        sb_minLineLength->setValue(30.000000000000000);

        gridLayout->addWidget(sb_minLineLength, 4, 3, 1, 1);

        label_3 = new QLabel(HoughLinesPForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 4, 0, 1, 1);

        label_6 = new QLabel(HoughLinesPForm);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 1, 1, 1, 1);

        sb_theta = new QDoubleSpinBox(HoughLinesPForm);
        sb_theta->setObjectName("sb_theta");
        sb_theta->setDecimals(15);
        sb_theta->setMaximum(9.000000000000000);
        sb_theta->setSingleStep(0.010000000000000);
        sb_theta->setValue(0.017453000000000);

        gridLayout->addWidget(sb_theta, 2, 3, 1, 1);

        sb_maxLineGap = new QDoubleSpinBox(HoughLinesPForm);
        sb_maxLineGap->setObjectName("sb_maxLineGap");
        sb_maxLineGap->setDecimals(14);
        sb_maxLineGap->setMaximum(9999999999.000000000000000);
        sb_maxLineGap->setValue(10.000000000000000);

        gridLayout->addWidget(sb_maxLineGap, 5, 3, 1, 1);

        cb_running = new QCheckBox(HoughLinesPForm);
        cb_running->setObjectName("cb_running");
        cb_running->setLayoutDirection(Qt::RightToLeft);

        gridLayout->addWidget(cb_running, 7, 3, 1, 1);


        retranslateUi(HoughLinesPForm);

        QMetaObject::connectSlotsByName(HoughLinesPForm);
    } // setupUi

    void retranslateUi(QWidget *HoughLinesPForm)
    {
        HoughLinesPForm->setWindowTitle(QCoreApplication::translate("HoughLinesPForm", "Form", nullptr));
        label_8->setText(QString());
        label_5->setText(QCoreApplication::translate("HoughLinesPForm", "Threshold", nullptr));
        label_2->setText(QCoreApplication::translate("HoughLinesPForm", "Theta", nullptr));
        label->setText(QCoreApplication::translate("HoughLinesPForm", "Rho", nullptr));
        label_7->setText(QCoreApplication::translate("HoughLinesPForm", "Time ms:", nullptr));
        label_4->setText(QCoreApplication::translate("HoughLinesPForm", "Max line gap", nullptr));
        label_3->setText(QCoreApplication::translate("HoughLinesPForm", "Min line length", nullptr));
        label_6->setText(QString());
        cb_running->setText(QCoreApplication::translate("HoughLinesPForm", "Running", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HoughLinesPForm: public Ui_HoughLinesPForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOUGHLINESPFORM_H
