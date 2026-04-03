/********************************************************************************
** Form generated from reading UI file 'SizeVarForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SIZEVARFORM_H
#define UI_SIZEVARFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SizeVarForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    QSpinBox *sb_width;
    QLabel *label_2;
    QSpinBox *sb_height;

    void setupUi(QWidget *SizeVarForm)
    {
        if (SizeVarForm->objectName().isEmpty())
            SizeVarForm->setObjectName("SizeVarForm");
        SizeVarForm->resize(157, 70);
        gridLayout = new QGridLayout(SizeVarForm);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(SizeVarForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        sb_width = new QSpinBox(SizeVarForm);
        sb_width->setObjectName("sb_width");
        sb_width->setMaximum(999999999);

        gridLayout->addWidget(sb_width, 0, 1, 1, 1);

        label_2 = new QLabel(SizeVarForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        sb_height = new QSpinBox(SizeVarForm);
        sb_height->setObjectName("sb_height");
        sb_height->setMaximum(999999999);

        gridLayout->addWidget(sb_height, 1, 1, 1, 1);


        retranslateUi(SizeVarForm);

        QMetaObject::connectSlotsByName(SizeVarForm);
    } // setupUi

    void retranslateUi(QWidget *SizeVarForm)
    {
        SizeVarForm->setWindowTitle(QCoreApplication::translate("SizeVarForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("SizeVarForm", "Width", nullptr));
        label_2->setText(QCoreApplication::translate("SizeVarForm", "Height", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SizeVarForm: public Ui_SizeVarForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SIZEVARFORM_H
