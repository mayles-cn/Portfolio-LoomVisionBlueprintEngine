/********************************************************************************
** Form generated from reading UI file 'ImageInfoForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_IMAGEINFOFORM_H
#define UI_IMAGEINFOFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QWidget>
#include "CustomWidget/CheckBoxReadOnly.h"

QT_BEGIN_NAMESPACE

class Ui_ImageInfoForm
{
public:
    QGridLayout *gridLayout;
    QLineEdit *le_format;
    CheckBoxReadOnly *cb_isGrayScale;
    CheckBoxReadOnly *cb_isNull;
    QLabel *label_2;
    QLabel *label_4;
    QLabel *label_3;
    CheckBoxReadOnly *cb_hasAlpha;
    QLabel *label;

    void setupUi(QWidget *ImageInfoForm)
    {
        if (ImageInfoForm->objectName().isEmpty())
            ImageInfoForm->setObjectName("ImageInfoForm");
        ImageInfoForm->resize(242, 96);
        gridLayout = new QGridLayout(ImageInfoForm);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setVerticalSpacing(6);
        gridLayout->setContentsMargins(-1, -1, -1, 2);
        le_format = new QLineEdit(ImageInfoForm);
        le_format->setObjectName("le_format");
        le_format->setReadOnly(true);

        gridLayout->addWidget(le_format, 1, 1, 1, 1);

        cb_isGrayScale = new CheckBoxReadOnly(ImageInfoForm);
        cb_isGrayScale->setObjectName("cb_isGrayScale");
        cb_isGrayScale->setLayoutDirection(Qt::LeftToRight);

        gridLayout->addWidget(cb_isGrayScale, 2, 1, 1, 1);

        cb_isNull = new CheckBoxReadOnly(ImageInfoForm);
        cb_isNull->setObjectName("cb_isNull");
        cb_isNull->setFocusPolicy(Qt::StrongFocus);

        gridLayout->addWidget(cb_isNull, 0, 1, 1, 1);

        label_2 = new QLabel(ImageInfoForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 0, 0, 1, 1);

        label_4 = new QLabel(ImageInfoForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        label_3 = new QLabel(ImageInfoForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        cb_hasAlpha = new CheckBoxReadOnly(ImageInfoForm);
        cb_hasAlpha->setObjectName("cb_hasAlpha");

        gridLayout->addWidget(cb_hasAlpha, 3, 1, 1, 1);

        label = new QLabel(ImageInfoForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 1, 0, 1, 1);


        retranslateUi(ImageInfoForm);

        QMetaObject::connectSlotsByName(ImageInfoForm);
    } // setupUi

    void retranslateUi(QWidget *ImageInfoForm)
    {
        ImageInfoForm->setWindowTitle(QCoreApplication::translate("ImageInfoForm", "Form", nullptr));
        cb_isGrayScale->setText(QString());
        cb_isNull->setText(QString());
        label_2->setText(QCoreApplication::translate("ImageInfoForm", "Is Null", nullptr));
        label_4->setText(QCoreApplication::translate("ImageInfoForm", "Has Alpha channel", nullptr));
        label_3->setText(QCoreApplication::translate("ImageInfoForm", "Is Grayscale", nullptr));
        cb_hasAlpha->setText(QString());
        label->setText(QCoreApplication::translate("ImageInfoForm", "Format", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ImageInfoForm: public Ui_ImageInfoForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_IMAGEINFOFORM_H
