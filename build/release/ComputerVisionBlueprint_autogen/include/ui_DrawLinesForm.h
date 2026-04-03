/********************************************************************************
** Form generated from reading UI file 'DrawLinesForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DRAWLINESFORM_H
#define UI_DRAWLINESFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DrawLinesForm
{
public:
    QGridLayout *gridLayout;
    QSpinBox *sb_time;
    QSpinBox *sb_thickness;
    QLabel *label_6;
    QLabel *label_5;
    QLabel *label_4;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QSpinBox *sb_r;
    QLabel *label_2;
    QSpinBox *sb_g;
    QLabel *label_3;
    QSpinBox *sb_b;

    void setupUi(QWidget *DrawLinesForm)
    {
        if (DrawLinesForm->objectName().isEmpty())
            DrawLinesForm->setObjectName("DrawLinesForm");
        DrawLinesForm->resize(313, 101);
        gridLayout = new QGridLayout(DrawLinesForm);
        gridLayout->setObjectName("gridLayout");
        sb_time = new QSpinBox(DrawLinesForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(99999);

        gridLayout->addWidget(sb_time, 3, 1, 1, 1);

        sb_thickness = new QSpinBox(DrawLinesForm);
        sb_thickness->setObjectName("sb_thickness");
        sb_thickness->setMinimum(1);

        gridLayout->addWidget(sb_thickness, 2, 1, 1, 1);

        label_6 = new QLabel(DrawLinesForm);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 3, 0, 1, 1);

        label_5 = new QLabel(DrawLinesForm);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 2, 0, 1, 1);

        label_4 = new QLabel(DrawLinesForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 1, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(DrawLinesForm);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        sb_r = new QSpinBox(DrawLinesForm);
        sb_r->setObjectName("sb_r");
        sb_r->setMaximum(255);

        horizontalLayout->addWidget(sb_r);

        label_2 = new QLabel(DrawLinesForm);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        sb_g = new QSpinBox(DrawLinesForm);
        sb_g->setObjectName("sb_g");
        sb_g->setMaximum(255);

        horizontalLayout->addWidget(sb_g);

        label_3 = new QLabel(DrawLinesForm);
        label_3->setObjectName("label_3");

        horizontalLayout->addWidget(label_3);

        sb_b = new QSpinBox(DrawLinesForm);
        sb_b->setObjectName("sb_b");
        sb_b->setMaximum(255);

        horizontalLayout->addWidget(sb_b);


        gridLayout->addLayout(horizontalLayout, 1, 1, 1, 1);


        retranslateUi(DrawLinesForm);

        QMetaObject::connectSlotsByName(DrawLinesForm);
    } // setupUi

    void retranslateUi(QWidget *DrawLinesForm)
    {
        DrawLinesForm->setWindowTitle(QCoreApplication::translate("DrawLinesForm", "Form", nullptr));
        label_6->setText(QCoreApplication::translate("DrawLinesForm", "Time ms:", nullptr));
        label_5->setText(QCoreApplication::translate("DrawLinesForm", "Line thickness", nullptr));
        label_4->setText(QCoreApplication::translate("DrawLinesForm", "Line color", nullptr));
        label->setText(QCoreApplication::translate("DrawLinesForm", "R", nullptr));
        label_2->setText(QCoreApplication::translate("DrawLinesForm", "G", nullptr));
        label_3->setText(QCoreApplication::translate("DrawLinesForm", "B", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DrawLinesForm: public Ui_DrawLinesForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DRAWLINESFORM_H
