/********************************************************************************
** Form generated from reading UI file 'findsenders.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FINDSENDERS_H
#define UI_FINDSENDERS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FindSenders
{
public:
    QPushButton *FindButton;
    QTextEdit *textEdit;
    QLineEdit *FioEdit;
    QLabel *FioText;

    void setupUi(QWidget *FindSenders)
    {
        if (FindSenders->objectName().isEmpty())
            FindSenders->setObjectName("FindSenders");
        FindSenders->resize(496, 370);
        FindButton = new QPushButton(FindSenders);
        FindButton->setObjectName("FindButton");
        FindButton->setGeometry(QRect(190, 320, 111, 31));
        textEdit = new QTextEdit(FindSenders);
        textEdit->setObjectName("textEdit");
        textEdit->setGeometry(QRect(80, 0, 311, 101));
        textEdit->setReadOnly(true);
        textEdit->setTextInteractionFlags(Qt::TextInteractionFlag::NoTextInteraction);
        FioEdit = new QLineEdit(FindSenders);
        FioEdit->setObjectName("FioEdit");
        FioEdit->setGeometry(QRect(88, 230, 311, 26));
        FioText = new QLabel(FindSenders);
        FioText->setObjectName("FioText");
        FioText->setGeometry(QRect(190, 190, 111, 20));

        retranslateUi(FindSenders);

        QMetaObject::connectSlotsByName(FindSenders);
    } // setupUi

    void retranslateUi(QWidget *FindSenders)
    {
        FindSenders->setWindowTitle(QCoreApplication::translate("FindSenders", "Form", nullptr));
        FindButton->setText(QCoreApplication::translate("FindSenders", "\320\235\320\260\320\271\321\202\320\270", nullptr));
        textEdit->setHtml(QCoreApplication::translate("FindSenders", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\244\320\230\320\236 \320\264\320\273\321\217 \320\277\320\276\320\270\321\201\320\272\320\260</span><span style=\" font-size:14pt;\"><br /></span><span style=\" font-size:12pt;\">\320\244\320\276\321\200\320\274\320\260\321\202: \320\244\320\260\320\274\320\273\320\270\320\273"
                        "\321\217 \320\230\320\274\321\217 \320\236\321\202\321\207\320\265\321\201\320\262\320\276</span></p></body></html>", nullptr));
        FioText->setText(QCoreApplication::translate("FindSenders", "\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\244\320\230\320\236:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FindSenders: public Ui_FindSenders {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FINDSENDERS_H
