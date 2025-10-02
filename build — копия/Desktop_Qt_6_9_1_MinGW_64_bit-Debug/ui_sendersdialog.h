/********************************************************************************
** Form generated from reading UI file 'sendersdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SENDERSDIALOG_H
#define UI_SENDERSDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Sendersdialog
{
public:
    QTabWidget *tabWidget;
    QWidget *HashTable;
    QTableWidget *tableWidget;
    QGroupBox *groupBoxControls;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout;
    QLabel *Phone;
    QLabel *Name;
    QLabel *Adress;
    QLineEdit *lineEditPhone;
    QLineEdit *lineEditName;
    QLineEdit *lineEditAdres;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *Add;
    QPushButton *Delete;
    QWidget *Otladka;
    QHBoxLayout *horizontalLayout;
    QPlainTextEdit *debugText;

    void setupUi(QDialog *Sendersdialog)
    {
        if (Sendersdialog->objectName().isEmpty())
            Sendersdialog->setObjectName("Sendersdialog");
        Sendersdialog->resize(1252, 506);
        tabWidget = new QTabWidget(Sendersdialog);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(10, 0, 1231, 501));
        HashTable = new QWidget();
        HashTable->setObjectName("HashTable");
        tableWidget = new QTableWidget(HashTable);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(0, 0, 891, 441));
        groupBoxControls = new QGroupBox(HashTable);
        groupBoxControls->setObjectName("groupBoxControls");
        groupBoxControls->setGeometry(QRect(930, 0, 291, 451));
        formLayoutWidget = new QWidget(groupBoxControls);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(0, 20, 291, 211));
        formLayout = new QFormLayout(formLayoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        Phone = new QLabel(formLayoutWidget);
        Phone->setObjectName("Phone");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, Phone);

        Name = new QLabel(formLayoutWidget);
        Name->setObjectName("Name");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, Name);

        Adress = new QLabel(formLayoutWidget);
        Adress->setObjectName("Adress");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, Adress);

        lineEditPhone = new QLineEdit(formLayoutWidget);
        lineEditPhone->setObjectName("lineEditPhone");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, lineEditPhone);

        lineEditName = new QLineEdit(formLayoutWidget);
        lineEditName->setObjectName("lineEditName");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, lineEditName);

        lineEditAdres = new QLineEdit(formLayoutWidget);
        lineEditAdres->setObjectName("lineEditAdres");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, lineEditAdres);

        verticalLayoutWidget = new QWidget(groupBoxControls);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(190, 380, 101, 67));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        Add = new QPushButton(verticalLayoutWidget);
        Add->setObjectName("Add");

        verticalLayout->addWidget(Add);

        Delete = new QPushButton(verticalLayoutWidget);
        Delete->setObjectName("Delete");

        verticalLayout->addWidget(Delete);

        tabWidget->addTab(HashTable, QString());
        Otladka = new QWidget();
        Otladka->setObjectName("Otladka");
        horizontalLayout = new QHBoxLayout(Otladka);
        horizontalLayout->setObjectName("horizontalLayout");
        debugText = new QPlainTextEdit(Otladka);
        debugText->setObjectName("debugText");
        debugText->setReadOnly(true);

        horizontalLayout->addWidget(debugText);

        tabWidget->addTab(Otladka, QString());

        retranslateUi(Sendersdialog);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Sendersdialog);
    } // setupUi

    void retranslateUi(QDialog *Sendersdialog)
    {
        Sendersdialog->setWindowTitle(QCoreApplication::translate("Sendersdialog", "Dialog", nullptr));
        groupBoxControls->setTitle(QCoreApplication::translate("Sendersdialog", "\"\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\274\320\270\"", nullptr));
        Phone->setText(QCoreApplication::translate("Sendersdialog", "\"\320\242\320\265\320\273\320\265\321\204\320\276\320\275\"", nullptr));
        Name->setText(QCoreApplication::translate("Sendersdialog", "\"\320\244\320\230\320\236\"", nullptr));
        Adress->setText(QCoreApplication::translate("Sendersdialog", "\"\320\220\320\264\321\200\320\265\321\201\"", nullptr));
        Add->setText(QCoreApplication::translate("Sendersdialog", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        Delete->setText(QCoreApplication::translate("Sendersdialog", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(HashTable), QCoreApplication::translate("Sendersdialog", "\320\224\320\260\320\275\320\275\321\213\320\265", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(Otladka), QCoreApplication::translate("Sendersdialog", "\320\236\321\202\320\273\320\260\320\264\320\272\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Sendersdialog: public Ui_Sendersdialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SENDERSDIALOG_H
