/********************************************************************************
** Form generated from reading UI file 'ScaleImageForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SCALEIMAGEFORM_H
#define UI_SCALEIMAGEFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ScaleImageForm
{
public:
    QGridLayout *gridLayout;
    QComboBox *cb_aspectRatio;
    QLabel *label;
    QLabel *label_6;
    QSpinBox *sb_time;

    void setupUi(QWidget *ScaleImageForm)
    {
        if (ScaleImageForm->objectName().isEmpty())
            ScaleImageForm->setObjectName("ScaleImageForm");
        ScaleImageForm->resize(319, 70);
        gridLayout = new QGridLayout(ScaleImageForm);
        gridLayout->setObjectName("gridLayout");
        cb_aspectRatio = new QComboBox(ScaleImageForm);
        cb_aspectRatio->addItem(QString());
        cb_aspectRatio->addItem(QString());
        cb_aspectRatio->addItem(QString());
        cb_aspectRatio->setObjectName("cb_aspectRatio");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(cb_aspectRatio->sizePolicy().hasHeightForWidth());
        cb_aspectRatio->setSizePolicy(sizePolicy);

        gridLayout->addWidget(cb_aspectRatio, 0, 1, 1, 1);

        label = new QLabel(ScaleImageForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_6 = new QLabel(ScaleImageForm);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 2, 0, 1, 1);

        sb_time = new QSpinBox(ScaleImageForm);
        sb_time->setObjectName("sb_time");
        sb_time->setReadOnly(true);
        sb_time->setButtonSymbols(QAbstractSpinBox::NoButtons);
        sb_time->setMaximum(99999);

        gridLayout->addWidget(sb_time, 2, 1, 1, 1);


        retranslateUi(ScaleImageForm);

        cb_aspectRatio->setCurrentIndex(1);


        QMetaObject::connectSlotsByName(ScaleImageForm);
    } // setupUi

    void retranslateUi(QWidget *ScaleImageForm)
    {
        ScaleImageForm->setWindowTitle(QCoreApplication::translate("ScaleImageForm", "Form", nullptr));
        cb_aspectRatio->setItemText(0, QCoreApplication::translate("ScaleImageForm", "Ignore Aspect Ratio", nullptr));
        cb_aspectRatio->setItemText(1, QCoreApplication::translate("ScaleImageForm", "Keep Aspect Ratio", nullptr));
        cb_aspectRatio->setItemText(2, QCoreApplication::translate("ScaleImageForm", "Keep Aspect Ratio by Expanding", nullptr));

        label->setText(QCoreApplication::translate("ScaleImageForm", "Aspect Ratio", nullptr));
        label_6->setText(QCoreApplication::translate("ScaleImageForm", "Time ms:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ScaleImageForm: public Ui_ScaleImageForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SCALEIMAGEFORM_H
