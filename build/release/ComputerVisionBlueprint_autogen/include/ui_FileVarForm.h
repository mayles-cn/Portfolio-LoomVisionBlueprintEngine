/********************************************************************************
** Form generated from reading UI file 'FileVarForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FILEVARFORM_H
#define UI_FILEVARFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QWidget>
#include "CustomWidget/CheckBoxReadOnly.h"

QT_BEGIN_NAMESPACE

class Ui_FileVarForm
{
public:
    QGridLayout *gridLayout;
    QLineEdit *le_path;
    QLabel *label_2;
    QLabel *label;
    QToolButton *tb_find;
    CheckBoxReadOnly *cb_exist;
    QLabel *label_3;
    QLineEdit *le_name;

    void setupUi(QWidget *FileVarForm)
    {
        if (FileVarForm->objectName().isEmpty())
            FileVarForm->setObjectName("FileVarForm");
        FileVarForm->resize(266, 82);
        gridLayout = new QGridLayout(FileVarForm);
        gridLayout->setObjectName("gridLayout");
        le_path = new QLineEdit(FileVarForm);
        le_path->setObjectName("le_path");

        gridLayout->addWidget(le_path, 1, 1, 1, 1);

        label_2 = new QLabel(FileVarForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        label = new QLabel(FileVarForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 2, 1, 1, 1);

        tb_find = new QToolButton(FileVarForm);
        tb_find->setObjectName("tb_find");

        gridLayout->addWidget(tb_find, 1, 2, 1, 1);

        cb_exist = new CheckBoxReadOnly(FileVarForm);
        cb_exist->setObjectName("cb_exist");

        gridLayout->addWidget(cb_exist, 2, 2, 1, 1);

        label_3 = new QLabel(FileVarForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 0, 0, 1, 1);

        le_name = new QLineEdit(FileVarForm);
        le_name->setObjectName("le_name");
        le_name->setReadOnly(true);

        gridLayout->addWidget(le_name, 0, 1, 1, 1);


        retranslateUi(FileVarForm);

        QMetaObject::connectSlotsByName(FileVarForm);
    } // setupUi

    void retranslateUi(QWidget *FileVarForm)
    {
        FileVarForm->setWindowTitle(QCoreApplication::translate("FileVarForm", "Form", nullptr));
        label_2->setText(QCoreApplication::translate("FileVarForm", "Path:", nullptr));
        label->setText(QCoreApplication::translate("FileVarForm", "Exist", nullptr));
        tb_find->setText(QCoreApplication::translate("FileVarForm", "...", nullptr));
        cb_exist->setText(QString());
        label_3->setText(QCoreApplication::translate("FileVarForm", "Name", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FileVarForm: public Ui_FileVarForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FILEVARFORM_H
