/********************************************************************************
** Form generated from reading UI file 'GaussianBlurForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GAUSSIANBLURFORM_H
#define UI_GAUSSIANBLURFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_GaussianBlurForm
{
public:
    QVBoxLayout *verticalLayout_3;
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QSpinBox *sb_size_w;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_4;
    QSpinBox *sb_size_h;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_5;
    QDoubleSpinBox *sigmaXSpinBox;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_6;
    QDoubleSpinBox *sigmaYSpinBox;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QComboBox *cb_border;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label_7;
    QSpinBox *sb_time;

    void setupUi(QWidget *GaussianBlurForm)
    {
        if (GaussianBlurForm->objectName().isEmpty())
            GaussianBlurForm->setObjectName("GaussianBlurForm");
        GaussianBlurForm->resize(172, 280);
        verticalLayout_3 = new QVBoxLayout(GaussianBlurForm);
        verticalLayout_3->setObjectName("verticalLayout_3");
        groupBox = new QGroupBox(GaussianBlurForm);
        groupBox->setObjectName("groupBox");
        verticalLayout = new QVBoxLayout(groupBox);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_2 = new QLabel(groupBox);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        sb_size_w = new QSpinBox(groupBox);
        sb_size_w->setObjectName("sb_size_w");
        sb_size_w->setMinimum(1);
        sb_size_w->setMaximum(999999999);
        sb_size_w->setSingleStep(2);

        horizontalLayout->addWidget(sb_size_w);


        verticalLayout->addLayout(horizontalLayout);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_4 = new QLabel(groupBox);
        label_4->setObjectName("label_4");

        horizontalLayout_3->addWidget(label_4);

        sb_size_h = new QSpinBox(groupBox);
        sb_size_h->setObjectName("sb_size_h");
        sb_size_h->setMinimum(1);
        sb_size_h->setMaximum(999999999);
        sb_size_h->setSingleStep(2);

        horizontalLayout_3->addWidget(sb_size_h);


        verticalLayout->addLayout(horizontalLayout_3);


        verticalLayout_3->addWidget(groupBox);

        groupBox_2 = new QGroupBox(GaussianBlurForm);
        groupBox_2->setObjectName("groupBox_2");
        verticalLayout_2 = new QVBoxLayout(groupBox_2);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_5 = new QLabel(groupBox_2);
        label_5->setObjectName("label_5");

        horizontalLayout_4->addWidget(label_5);

        sigmaXSpinBox = new QDoubleSpinBox(groupBox_2);
        sigmaXSpinBox->setObjectName("sigmaXSpinBox");

        horizontalLayout_4->addWidget(sigmaXSpinBox);


        verticalLayout_2->addLayout(horizontalLayout_4);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName("label_6");

        horizontalLayout_5->addWidget(label_6);

        sigmaYSpinBox = new QDoubleSpinBox(groupBox_2);
        sigmaYSpinBox->setObjectName("sigmaYSpinBox");

        horizontalLayout_5->addWidget(sigmaYSpinBox);


        verticalLayout_2->addLayout(horizontalLayout_5);


        verticalLayout_3->addWidget(groupBox_2);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        label = new QLabel(GaussianBlurForm);
        label->setObjectName("label");

        horizontalLayout_6->addWidget(label);

        cb_border = new QComboBox(GaussianBlurForm);
        cb_border->addItem(QString());
        cb_border->addItem(QString());
        cb_border->addItem(QString());
        cb_border->addItem(QString());
        cb_border->addItem(QString());
        cb_border->setObjectName("cb_border");
        cb_border->setEnabled(false);

        horizontalLayout_6->addWidget(cb_border);


        verticalLayout_3->addLayout(horizontalLayout_6);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        label_7 = new QLabel(GaussianBlurForm);
        label_7->setObjectName("label_7");

        horizontalLayout_7->addWidget(label_7);

        sb_time = new QSpinBox(GaussianBlurForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(999999999);

        horizontalLayout_7->addWidget(sb_time);


        verticalLayout_3->addLayout(horizontalLayout_7);


        retranslateUi(GaussianBlurForm);

        cb_border->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(GaussianBlurForm);
    } // setupUi

    void retranslateUi(QWidget *GaussianBlurForm)
    {
        GaussianBlurForm->setWindowTitle(QCoreApplication::translate("GaussianBlurForm", "Form", nullptr));
        groupBox->setTitle(QCoreApplication::translate("GaussianBlurForm", "Size", nullptr));
        label_2->setText(QCoreApplication::translate("GaussianBlurForm", "w", nullptr));
        label_4->setText(QCoreApplication::translate("GaussianBlurForm", "h", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("GaussianBlurForm", "Sigma", nullptr));
        label_5->setText(QCoreApplication::translate("GaussianBlurForm", "x", nullptr));
        label_6->setText(QCoreApplication::translate("GaussianBlurForm", "y", nullptr));
        label->setText(QCoreApplication::translate("GaussianBlurForm", "Border", nullptr));
        cb_border->setItemText(0, QCoreApplication::translate("GaussianBlurForm", "Constant", nullptr));
        cb_border->setItemText(1, QCoreApplication::translate("GaussianBlurForm", "Replicate", nullptr));
        cb_border->setItemText(2, QCoreApplication::translate("GaussianBlurForm", "Reflect", nullptr));
        cb_border->setItemText(3, QCoreApplication::translate("GaussianBlurForm", "Reflect 101", nullptr));
        cb_border->setItemText(4, QCoreApplication::translate("GaussianBlurForm", "Transparent", nullptr));

        label_7->setText(QCoreApplication::translate("GaussianBlurForm", "Time ms:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class GaussianBlurForm: public Ui_GaussianBlurForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GAUSSIANBLURFORM_H
