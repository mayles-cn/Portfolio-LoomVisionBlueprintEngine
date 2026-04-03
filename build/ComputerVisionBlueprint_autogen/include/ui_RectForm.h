/********************************************************************************
** Form generated from reading UI file 'RectForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RECTFORM_H
#define UI_RECTFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_RectForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label_4;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_5;
    QSpinBox *sb_width;
    QLabel *label_6;
    QSpinBox *sb_height;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *sb_x;
    QLabel *label_2;
    QSpinBox *sb_y;
    QLabel *label_7;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_8;
    QSpinBox *sb_center_x;
    QLabel *label_9;
    QSpinBox *sb_center_y;

    void setupUi(QWidget *RectForm)
    {
        if (RectForm->objectName().isEmpty())
            RectForm->setObjectName("RectForm");
        RectForm->resize(307, 105);
        gridLayout = new QGridLayout(RectForm);
        gridLayout->setObjectName("gridLayout");
        label_4 = new QLabel(RectForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 1, 0, 1, 1);

        label_3 = new QLabel(RectForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_5 = new QLabel(RectForm);
        label_5->setObjectName("label_5");

        horizontalLayout_2->addWidget(label_5);

        sb_width = new QSpinBox(RectForm);
        sb_width->setObjectName("sb_width");
        sb_width->setMaximum(999999999);

        horizontalLayout_2->addWidget(sb_width);

        label_6 = new QLabel(RectForm);
        label_6->setObjectName("label_6");

        horizontalLayout_2->addWidget(label_6);

        sb_height = new QSpinBox(RectForm);
        sb_height->setObjectName("sb_height");
        sb_height->setMaximum(999999999);

        horizontalLayout_2->addWidget(sb_height);


        gridLayout->addLayout(horizontalLayout_2, 1, 1, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(RectForm);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        sb_x = new QSpinBox(RectForm);
        sb_x->setObjectName("sb_x");
        sb_x->setMinimum(-999999999);
        sb_x->setMaximum(999999999);

        horizontalLayout->addWidget(sb_x);

        label_2 = new QLabel(RectForm);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        sb_y = new QSpinBox(RectForm);
        sb_y->setObjectName("sb_y");
        sb_y->setMinimum(-999999999);
        sb_y->setMaximum(999999999);

        horizontalLayout->addWidget(sb_y);


        gridLayout->addLayout(horizontalLayout, 0, 1, 1, 1);

        label_7 = new QLabel(RectForm);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 2, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_8 = new QLabel(RectForm);
        label_8->setObjectName("label_8");

        horizontalLayout_3->addWidget(label_8);

        sb_center_x = new QSpinBox(RectForm);
        sb_center_x->setObjectName("sb_center_x");
        sb_center_x->setReadOnly(true);
        sb_center_x->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_center_x->setMinimum(-999999999);
        sb_center_x->setMaximum(999999999);

        horizontalLayout_3->addWidget(sb_center_x);

        label_9 = new QLabel(RectForm);
        label_9->setObjectName("label_9");

        horizontalLayout_3->addWidget(label_9);

        sb_center_y = new QSpinBox(RectForm);
        sb_center_y->setObjectName("sb_center_y");
        sb_center_y->setReadOnly(true);
        sb_center_y->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_center_y->setMinimum(-999999999);
        sb_center_y->setMaximum(999999999);

        horizontalLayout_3->addWidget(sb_center_y);


        gridLayout->addLayout(horizontalLayout_3, 2, 1, 1, 1);


        retranslateUi(RectForm);

        QMetaObject::connectSlotsByName(RectForm);
    } // setupUi

    void retranslateUi(QWidget *RectForm)
    {
        RectForm->setWindowTitle(QCoreApplication::translate("RectForm", "Form", nullptr));
        label_4->setText(QCoreApplication::translate("RectForm", "Size", nullptr));
        label_3->setText(QCoreApplication::translate("RectForm", "Top left", nullptr));
        label_5->setText(QCoreApplication::translate("RectForm", "W", nullptr));
        label_6->setText(QCoreApplication::translate("RectForm", "H", nullptr));
        label->setText(QCoreApplication::translate("RectForm", "X:", nullptr));
        label_2->setText(QCoreApplication::translate("RectForm", "Y:", nullptr));
        label_7->setText(QCoreApplication::translate("RectForm", "Center", nullptr));
        label_8->setText(QCoreApplication::translate("RectForm", "X:", nullptr));
        label_9->setText(QCoreApplication::translate("RectForm", "Y:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class RectForm: public Ui_RectForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RECTFORM_H
