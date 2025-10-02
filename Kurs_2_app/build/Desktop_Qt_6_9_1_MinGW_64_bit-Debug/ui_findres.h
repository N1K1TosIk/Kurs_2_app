/********************************************************************************
** Form generated from reading UI file 'findres.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FINDRES_H
#define UI_FINDRES_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FindRes
{
public:
    QTextBrowser *textBrowserFindRes;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout;
    QLabel *labelData;
    QLabel *label_2Weight;
    QLabel *label_3Name;
    QLineEdit *lineEditDataResFind;
    QLineEdit *lineEditWeightResFind;
    QLineEdit *lineEditNameResFind;
    QPushButton *pushButtonFindRes;

    void setupUi(QWidget *FindRes)
    {
        if (FindRes->objectName().isEmpty())
            FindRes->setObjectName("FindRes");
        FindRes->resize(429, 325);
        textBrowserFindRes = new QTextBrowser(FindRes);
        textBrowserFindRes->setObjectName("textBrowserFindRes");
        textBrowserFindRes->setGeometry(QRect(70, 0, 256, 91));
        formLayoutWidget = new QWidget(FindRes);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(10, 100, 381, 151));
        formLayout = new QFormLayout(formLayoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        labelData = new QLabel(formLayoutWidget);
        labelData->setObjectName("labelData");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, labelData);

        label_2Weight = new QLabel(formLayoutWidget);
        label_2Weight->setObjectName("label_2Weight");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label_2Weight);

        label_3Name = new QLabel(formLayoutWidget);
        label_3Name->setObjectName("label_3Name");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, label_3Name);

        lineEditDataResFind = new QLineEdit(formLayoutWidget);
        lineEditDataResFind->setObjectName("lineEditDataResFind");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, lineEditDataResFind);

        lineEditWeightResFind = new QLineEdit(formLayoutWidget);
        lineEditWeightResFind->setObjectName("lineEditWeightResFind");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, lineEditWeightResFind);

        lineEditNameResFind = new QLineEdit(formLayoutWidget);
        lineEditNameResFind->setObjectName("lineEditNameResFind");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, lineEditNameResFind);

        pushButtonFindRes = new QPushButton(FindRes);
        pushButtonFindRes->setObjectName("pushButtonFindRes");
        pushButtonFindRes->setGeometry(QRect(230, 290, 171, 29));

        retranslateUi(FindRes);

        QMetaObject::connectSlotsByName(FindRes);
    } // setupUi

    void retranslateUi(QWidget *FindRes)
    {
        FindRes->setWindowTitle(QCoreApplication::translate("FindRes", "Form", nullptr));
        textBrowserFindRes->setHtml(QCoreApplication::translate("FindRes", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:10pt; font-weight:700;\">\320\222\320\262\320\265\320\264\320\270\321\202\320\265 \320\264\320\260\320\275\320\275\321\213\321\213\320\265 \320\264\320\273\321\217 \321\201\320\276\321\201\321\202\320\260\320\262\320\273\320\265\320\275\320\270\321\217 \320\270\321\202\320\276\320\263\320\276\320\262\320\276\320\263\320\276 \320\276\321\202\321\207\321\221\321"
                        "\202\320\260</span></p></body></html>", nullptr));
        labelData->setText(QCoreApplication::translate("FindRes", "\320\224\320\260\321\202\320\260 \320\276\321\202\320\277\321\200\320\260\320\262\320\272\320\270", nullptr));
        label_2Weight->setText(QCoreApplication::translate("FindRes", "\320\222\320\265\321\201 \320\277\320\276\321\201\321\213\320\273\320\272\320\270", nullptr));
        label_3Name->setText(QCoreApplication::translate("FindRes", "\320\244\320\230\320\236 \320\276\321\202\320\277\321\200\320\260\320\262\320\270\321\202\320\265\320\273\321\217", nullptr));
        pushButtonFindRes->setText(QCoreApplication::translate("FindRes", "\320\241\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FindRes: public Ui_FindRes {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FINDRES_H
