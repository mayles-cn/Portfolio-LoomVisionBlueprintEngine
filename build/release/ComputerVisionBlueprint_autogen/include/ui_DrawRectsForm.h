/********************************************************************************
** Form generated from reading UI file 'DrawRectsForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DRAWRECTSFORM_H
#define UI_DRAWRECTSFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DrawRectsForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *sb_r;
    QLabel *label_2;
    QSpinBox *sb_g;
    QLabel *label_3;
    QSpinBox *sb_b;
    QSpinBox *sb_thickness;
    QSpinBox *sb_time;

    void setupUi(QWidget *DrawRectsForm)
    {
        if (DrawRectsForm->objectName().isEmpty())
            DrawRectsForm->setObjectName("DrawRectsForm");
        DrawRectsForm->resize(315, 101);
        gridLayout = new QGridLayout(DrawRectsForm);
        gridLayout->setObjectName("gridLayout");
        label_4 = new QLabel(DrawRectsForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 0, 0, 1, 1);

        label_5 = new QLabel(DrawRectsForm);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 1, 0, 1, 1);

        label_6 = new QLabel(DrawRectsForm);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(DrawRectsForm);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        sb_r = new QSpinBox(DrawRectsForm);
        sb_r->setObjectName("sb_r");
        sb_r->setMaximum(255);

        horizontalLayout->addWidget(sb_r);

        label_2 = new QLabel(DrawRectsForm);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        sb_g = new QSpinBox(DrawRectsForm);
        sb_g->setObjectName("sb_g");
        sb_g->setMaximum(255);

        horizontalLayout->addWidget(sb_g);

        label_3 = new QLabel(DrawRectsForm);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        sb_b = new QSpinBox(DrawRectsForm);
        sb_b->setObjectName("sb_b");
        sb_b->setMaximum(255);

        horizontalLayout->addWidget(sb_b);


        gridLayout->addLayout(horizontalLayout, 0, 1, 1, 1);

        sb_thickness = new QSpinBox(DrawRectsForm);
        sb_thickness->setObjectName("sb_thickness");
        sb_thickness->setMinimum(1);
        sb_thickness->setValue(20);

        gridLayout->addWidget(sb_thickness, 1, 1, 1, 1);

        sb_time = new QSpinBox(DrawRectsForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(99999);

        gridLayout->addWidget(sb_time, 2, 1, 1, 1);


        retranslateUi(DrawRectsForm);

        QMetaObject::connectSlotsByName(DrawRectsForm);
    } // setupUi

    void retranslateUi(QWidget *DrawRectsForm)
    {
        DrawRectsForm->setWindowTitle(QCoreApplication::translate("DrawRectsForm", "Form", nullptr));
        label_4->setText(QCoreApplication::translate("DrawRectsForm", "Rect color", nullptr));
        label_5->setText(QCoreApplication::translate("DrawRectsForm", "Rect thickness", nullptr));
        label_6->setText(QCoreApplication::translate("DrawRectsForm", "Time ms:", nullptr));
        label->setText(QCoreApplication::translate("DrawRectsForm", "R", nullptr));
        label_2->setText(QCoreApplication::translate("DrawRectsForm", "G", nullptr));
        label_3->setText(QCoreApplication::translate("DrawRectsForm", "B", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DrawRectsForm: public Ui_DrawRectsForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DRAWRECTSFORM_H
