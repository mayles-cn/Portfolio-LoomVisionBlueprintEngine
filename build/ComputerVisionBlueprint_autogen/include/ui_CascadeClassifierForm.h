/********************************************************************************
** Form generated from reading UI file 'CascadeClassifierForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CASCADECLASSIFIERFORM_H
#define UI_CASCADECLASSIFIERFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>
#include "CustomWidget/CheckBoxReadOnly.h"

QT_BEGIN_NAMESPACE

class Ui_CascadeClassifierForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    CheckBoxReadOnly *cb_loaded;

    void setupUi(QWidget *CascadeClassifierForm)
    {
        if (CascadeClassifierForm->objectName().isEmpty())
            CascadeClassifierForm->setObjectName("CascadeClassifierForm");
        CascadeClassifierForm->resize(94, 33);
        gridLayout = new QGridLayout(CascadeClassifierForm);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(CascadeClassifierForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        cb_loaded = new CheckBoxReadOnly(CascadeClassifierForm);
        cb_loaded->setObjectName("cb_loaded");

        gridLayout->addWidget(cb_loaded, 0, 1, 1, 1);


        retranslateUi(CascadeClassifierForm);

        QMetaObject::connectSlotsByName(CascadeClassifierForm);
    } // setupUi

    void retranslateUi(QWidget *CascadeClassifierForm)
    {
        CascadeClassifierForm->setWindowTitle(QCoreApplication::translate("CascadeClassifierForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("CascadeClassifierForm", "Loaded", nullptr));
        cb_loaded->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CascadeClassifierForm: public Ui_CascadeClassifierForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CASCADECLASSIFIERFORM_H
