/********************************************************************************
** Form generated from reading UI file 'BlurForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_BLURFORM_H
#define UI_BLURFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_BlurForm
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QLabel *label;
    QSpinBox *sb_width;
    QLabel *label_2;
    QSpinBox *sb_height;
    QLabel *lbl_warn_width;
    QLabel *lbl_warn_height;

    void setupUi(QWidget *BlurForm)
    {
        if (BlurForm->objectName().isEmpty())
            BlurForm->setObjectName("BlurForm");
        BlurForm->resize(182, 114);
        verticalLayout = new QVBoxLayout(BlurForm);
        verticalLayout->setObjectName("verticalLayout");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(BlurForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        sb_width = new QSpinBox(BlurForm);
        sb_width->setObjectName("sb_width");
        sb_width->setMinimum(0);
        sb_width->setMaximum(999999999);

        gridLayout->addWidget(sb_width, 0, 1, 1, 1);

        label_2 = new QLabel(BlurForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        sb_height = new QSpinBox(BlurForm);
        sb_height->setObjectName("sb_height");
        sb_height->setMinimum(0);
        sb_height->setMaximum(999999999);

        gridLayout->addWidget(sb_height, 1, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        lbl_warn_width = new QLabel(BlurForm);
        lbl_warn_width->setObjectName("lbl_warn_width");

        verticalLayout->addWidget(lbl_warn_width);

        lbl_warn_height = new QLabel(BlurForm);
        lbl_warn_height->setObjectName("lbl_warn_height");

        verticalLayout->addWidget(lbl_warn_height);


        retranslateUi(BlurForm);

        QMetaObject::connectSlotsByName(BlurForm);
    } // setupUi

    void retranslateUi(QWidget *BlurForm)
    {
        BlurForm->setWindowTitle(QCoreApplication::translate("BlurForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("BlurForm", "Width", nullptr));
        label_2->setText(QCoreApplication::translate("BlurForm", "Height", nullptr));
        lbl_warn_width->setText(QCoreApplication::translate("BlurForm", "Width should be > 0", nullptr));
        lbl_warn_height->setText(QCoreApplication::translate("BlurForm", "Height should be > 0", nullptr));
    } // retranslateUi

};

namespace Ui {
    class BlurForm: public Ui_BlurForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_BLURFORM_H
