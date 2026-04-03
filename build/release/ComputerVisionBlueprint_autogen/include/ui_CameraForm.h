/********************************************************************************
** Form generated from reading UI file 'CameraForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CAMERAFORM_H
#define UI_CAMERAFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "CustomWidget/CheckBoxReadOnly.h"

QT_BEGIN_NAMESPACE

class Ui_CameraForm
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QComboBox *cb_devices;
    CheckBoxReadOnly *cb_takingFrame;

    void setupUi(QWidget *CameraForm)
    {
        if (CameraForm->objectName().isEmpty())
            CameraForm->setObjectName("CameraForm");
        CameraForm->resize(225, 70);
        verticalLayout = new QVBoxLayout(CameraForm);
        verticalLayout->setObjectName("verticalLayout");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(CameraForm);
        label->setObjectName("label");

        horizontalLayout->addWidget(label);

        cb_devices = new QComboBox(CameraForm);
        cb_devices->setObjectName("cb_devices");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cb_devices->sizePolicy().hasHeightForWidth());
        cb_devices->setSizePolicy(sizePolicy);

        horizontalLayout->addWidget(cb_devices);


        verticalLayout->addLayout(horizontalLayout);

        cb_takingFrame = new CheckBoxReadOnly(CameraForm);
        cb_takingFrame->setObjectName("cb_takingFrame");
        cb_takingFrame->setLayoutDirection(Qt::RightToLeft);

        verticalLayout->addWidget(cb_takingFrame);


        retranslateUi(CameraForm);

        QMetaObject::connectSlotsByName(CameraForm);
    } // setupUi

    void retranslateUi(QWidget *CameraForm)
    {
        CameraForm->setWindowTitle(QCoreApplication::translate("CameraForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("CameraForm", "Device:", nullptr));
        cb_takingFrame->setText(QCoreApplication::translate("CameraForm", "Available frames", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CameraForm: public Ui_CameraForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CAMERAFORM_H
