/********************************************************************************
** Form generated from reading UI file 'delformpack.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DELFORMPACK_H
#define UI_DELFORMPACK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DelFormPack
{
public:
    QTextEdit *textEdit;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout;
    QLabel *labelPhonePack;
    QLabel *labelNamePack;
    QLabel *labelWeightPack;
    QLabel *labelDataPack;
    QLineEdit *lineEditPhonePack;
    QLineEdit *lineEditNamePack;
    QLineEdit *lineEditWeightPack;
    QLineEdit *lineEditDataPack;
    QPushButton *pushButton;

    void setupUi(QWidget *DelFormPack)
    {
        if (DelFormPack->objectName().isEmpty())
            DelFormPack->setObjectName("DelFormPack");
        DelFormPack->resize(405, 358);
        textEdit = new QTextEdit(DelFormPack);
        textEdit->setObjectName("textEdit");
        textEdit->setGeometry(QRect(70, 0, 261, 121));
        formLayoutWidget = new QWidget(DelFormPack);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(10, 140, 381, 141));
        formLayout = new QFormLayout(formLayoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        labelPhonePack = new QLabel(formLayoutWidget);
        labelPhonePack->setObjectName("labelPhonePack");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, labelPhonePack);

        labelNamePack = new QLabel(formLayoutWidget);
        labelNamePack->setObjectName("labelNamePack");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, labelNamePack);

        labelWeightPack = new QLabel(formLayoutWidget);
        labelWeightPack->setObjectName("labelWeightPack");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, labelWeightPack);

        labelDataPack = new QLabel(formLayoutWidget);
        labelDataPack->setObjectName("labelDataPack");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, labelDataPack);

        lineEditPhonePack = new QLineEdit(formLayoutWidget);
        lineEditPhonePack->setObjectName("lineEditPhonePack");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, lineEditPhonePack);

        lineEditNamePack = new QLineEdit(formLayoutWidget);
        lineEditNamePack->setObjectName("lineEditNamePack");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, lineEditNamePack);

        lineEditWeightPack = new QLineEdit(formLayoutWidget);
        lineEditWeightPack->setObjectName("lineEditWeightPack");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, lineEditWeightPack);

        lineEditDataPack = new QLineEdit(formLayoutWidget);
        lineEditDataPack->setObjectName("lineEditDataPack");

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, lineEditDataPack);

        pushButton = new QPushButton(DelFormPack);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(150, 310, 93, 29));

        retranslateUi(DelFormPack);

        QMetaObject::connectSlotsByName(DelFormPack);
    } // setupUi

    void retranslateUi(QWidget *DelFormPack)
    {
        DelFormPack->setWindowTitle(QCoreApplication::translate("DelFormPack", "Form", nullptr));
        textEdit->setHtml(QCoreApplication::translate("DelFormPack", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\264\320\260\320\275\320\275\321\213\320\265 \320\264\320\273\321\217 \321\203\320\264\320\260\320\273\320\265\320\275\320\270\321\217</span></p></body></html>", nullptr));
        labelPhonePack->setText(QCoreApplication::translate("DelFormPack", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        labelNamePack->setText(QCoreApplication::translate("DelFormPack", "\320\244\320\270\320\276 \320\277\320\276\320\273\321\203\321\207\320\260\321\202\320\265\320\273\321\217", nullptr));
        labelWeightPack->setText(QCoreApplication::translate("DelFormPack", "\320\222\320\265\321\201 \320\277\320\276\321\201\321\213\320\273\320\272\320\270", nullptr));
        labelDataPack->setText(QCoreApplication::translate("DelFormPack", "\320\224\320\260\321\202\320\260 \320\276\321\202\320\277\321\200\320\260\320\262\320\272\320\270", nullptr));
        pushButton->setText(QCoreApplication::translate("DelFormPack", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DelFormPack: public Ui_DelFormPack {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DELFORMPACK_H
