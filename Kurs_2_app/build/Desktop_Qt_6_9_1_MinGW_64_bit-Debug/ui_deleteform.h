/********************************************************************************
** Form generated from reading UI file 'deleteform.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DELETEFORM_H
#define UI_DELETEFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Deleteform
{
public:
    QTextEdit *textEdit;
    QLabel *labelDel;
    QLineEdit *lineEditDelPhone;
    QPushButton *pushButtonDel;

    void setupUi(QWidget *Deleteform)
    {
        if (Deleteform->objectName().isEmpty())
            Deleteform->setObjectName("Deleteform");
        Deleteform->resize(433, 334);
        textEdit = new QTextEdit(Deleteform);
        textEdit->setObjectName("textEdit");
        textEdit->setGeometry(QRect(70, 0, 291, 111));
        labelDel = new QLabel(Deleteform);
        labelDel->setObjectName("labelDel");
        labelDel->setGeometry(QRect(150, 190, 131, 20));
        lineEditDelPhone = new QLineEdit(Deleteform);
        lineEditDelPhone->setObjectName("lineEditDelPhone");
        lineEditDelPhone->setGeometry(QRect(72, 210, 291, 26));
        pushButtonDel = new QPushButton(Deleteform);
        pushButtonDel->setObjectName("pushButtonDel");
        pushButtonDel->setGeometry(QRect(170, 280, 93, 29));

        retranslateUi(Deleteform);

        QMetaObject::connectSlotsByName(Deleteform);
    } // setupUi

    void retranslateUi(QWidget *Deleteform)
    {
        Deleteform->setWindowTitle(QCoreApplication::translate("Deleteform", "Form", nullptr));
        textEdit->setHtml(QCoreApplication::translate("Deleteform", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\202\320\265\320\273\320\265\321\204\320\276\320\275 \320\264\320\273\321\217 \321\203\320\264\320\260\320\273\320\265\320\275\320\270\321\217</span><span style=\" font-size:14pt;\"><br /></span><span style=\" font-size:12pt;\">\320\244\320\276\321\200\320\274\320\260\321\202"
                        ": +79999999999</span></p></body></html>", nullptr));
        labelDel->setText(QCoreApplication::translate("Deleteform", " \320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\202\320\265\320\273\320\265\321\204\320\276\320\275:", nullptr));
        pushButtonDel->setText(QCoreApplication::translate("Deleteform", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Deleteform: public Ui_Deleteform {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DELETEFORM_H
