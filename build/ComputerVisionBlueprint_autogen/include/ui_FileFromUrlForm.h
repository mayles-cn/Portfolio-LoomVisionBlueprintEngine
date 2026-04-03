/********************************************************************************
** Form generated from reading UI file 'FileFromUrlForm.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FILEFROMURLFORM_H
#define UI_FILEFROMURLFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>
#include "CustomWidget/CheckBoxReadOnly.h"

QT_BEGIN_NAMESPACE

class Ui_FileFromUrlForm
{
public:
    QGridLayout *gridLayout;
    QLabel *label;
    QLineEdit *le_url;
    QHBoxLayout *horizontalLayout_2;
    QSpacerItem *horizontalSpacer;
    QPushButton *pb_request;
    QLabel *label_2;
    QProgressBar *progressBar;
    QLabel *label_3;
    QHBoxLayout *horizontalLayout;
    CheckBoxReadOnly *cb_empty;
    CheckBoxReadOnly *cb_error;
    CheckBoxReadOnly *cb_loaded;

    void setupUi(QWidget *FileFromUrlForm)
    {
        if (FileFromUrlForm->objectName().isEmpty())
            FileFromUrlForm->setObjectName("FileFromUrlForm");
        FileFromUrlForm->resize(610, 128);
        gridLayout = new QGridLayout(FileFromUrlForm);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(FileFromUrlForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 1);

        le_url = new QLineEdit(FileFromUrlForm);
        le_url->setObjectName("le_url");

        gridLayout->addWidget(le_url, 0, 1, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer);

        pb_request = new QPushButton(FileFromUrlForm);
        pb_request->setObjectName("pb_request");
        pb_request->setEnabled(false);

        horizontalLayout_2->addWidget(pb_request);


        gridLayout->addLayout(horizontalLayout_2, 1, 1, 1, 1);

        label_2 = new QLabel(FileFromUrlForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 2, 0, 1, 1);

        progressBar = new QProgressBar(FileFromUrlForm);
        progressBar->setObjectName("progressBar");
        progressBar->setValue(0);

        gridLayout->addWidget(progressBar, 2, 1, 1, 1);

        label_3 = new QLabel(FileFromUrlForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 3, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        cb_empty = new CheckBoxReadOnly(FileFromUrlForm);
        cb_empty->setObjectName("cb_empty");
        cb_empty->setChecked(true);
        cb_empty->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_empty);

        cb_error = new CheckBoxReadOnly(FileFromUrlForm);
        cb_error->setObjectName("cb_error");
        cb_error->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_error);

        cb_loaded = new CheckBoxReadOnly(FileFromUrlForm);
        cb_loaded->setObjectName("cb_loaded");
        cb_loaded->setAutoExclusive(true);

        horizontalLayout->addWidget(cb_loaded);


        gridLayout->addLayout(horizontalLayout, 3, 1, 1, 1);


        retranslateUi(FileFromUrlForm);

        QMetaObject::connectSlotsByName(FileFromUrlForm);
    } // setupUi

    void retranslateUi(QWidget *FileFromUrlForm)
    {
        FileFromUrlForm->setWindowTitle(QCoreApplication::translate("FileFromUrlForm", "Form", nullptr));
        label->setText(QCoreApplication::translate("FileFromUrlForm", "Url", nullptr));
        pb_request->setText(QCoreApplication::translate("FileFromUrlForm", "Request", nullptr));
        label_2->setText(QCoreApplication::translate("FileFromUrlForm", "Progress", nullptr));
        label_3->setText(QCoreApplication::translate("FileFromUrlForm", "File status", nullptr));
        cb_empty->setText(QCoreApplication::translate("FileFromUrlForm", "Empty", nullptr));
        cb_error->setText(QCoreApplication::translate("FileFromUrlForm", "Error", nullptr));
        cb_loaded->setText(QCoreApplication::translate("FileFromUrlForm", "Loaded", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FileFromUrlForm: public Ui_FileFromUrlForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FILEFROMURLFORM_H
