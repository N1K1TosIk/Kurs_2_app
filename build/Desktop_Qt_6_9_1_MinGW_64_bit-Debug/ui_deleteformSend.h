/********************************************************************************
** Form generated from reading UI file 'deleteformSend.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DELETEFORMSEND_H
#define UI_DELETEFORMSEND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DeleteformSend
{
public:
    QTextEdit *textEditDelSend;
    QLabel *labelDelSend;
    QLineEdit *lineEditDelPhoneSend;
    QPushButton *pushButtonDelSend;

    void setupUi(QWidget *DeleteformSend)
    {
        if (DeleteformSend->objectName().isEmpty())
            DeleteformSend->setObjectName("DeleteformSend");
        DeleteformSend->resize(433, 334);
        textEditDelSend = new QTextEdit(DeleteformSend);
        textEditDelSend->setObjectName("textEditDelSend");
        textEditDelSend->setGeometry(QRect(70, 0, 291, 111));
        labelDelSend = new QLabel(DeleteformSend);
        labelDelSend->setObjectName("labelDelSend");
        labelDelSend->setGeometry(QRect(150, 190, 131, 20));
        lineEditDelPhoneSend = new QLineEdit(DeleteformSend);
        lineEditDelPhoneSend->setObjectName("lineEditDelPhoneSend");
        lineEditDelPhoneSend->setGeometry(QRect(72, 210, 291, 26));
        pushButtonDelSend = new QPushButton(DeleteformSend);
        pushButtonDelSend->setObjectName("pushButtonDelSend");
        pushButtonDelSend->setGeometry(QRect(170, 280, 93, 29));

        retranslateUi(DeleteformSend);

        QMetaObject::connectSlotsByName(DeleteformSend);
    } // setupUi

    void retranslateUi(QWidget *DeleteformSend)
    {
        DeleteformSend->setWindowTitle(QCoreApplication::translate("DeleteformSend", "Form", nullptr));
        textEditDelSend->setHtml(QCoreApplication::translate("DeleteformSend", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\202\320\265\320\273\320\265\321\204\320\276\320\275 \320\264\320\273\321\217 \321\203\320\264\320\260\320\273\320\265\320\275\320\270\321\217</span><span style=\" font-size:14pt;\"><br /></span><span style=\" font-size:12pt;\">\320\244\320\276\321\200\320\274\320\260\321\202"
                        ": +79999999999</span></p></body></html>", nullptr));
        labelDelSend->setText(QCoreApplication::translate("DeleteformSend", " \320\222\320\262\320\265\320\264\320\270\321\202\320\265 \321\202\320\265\320\273\320\265\321\204\320\276\320\275:", nullptr));
        pushButtonDelSend->setText(QCoreApplication::translate("DeleteformSend", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DeleteformSend: public Ui_DeleteformSend {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DELETEFORMSEND_H
