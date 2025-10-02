/********************************************************************************
** Form generated from reading UI file 'package.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PACKAGE_H
#define UI_PACKAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGroupBox>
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

class Ui_package
{
public:
    QTabWidget *TabWidgetPackage;
    QWidget *DataTabPackage;
    QTableWidget *tableWidget;
    QGroupBox *groupBoxDataPackage;
    QWidget *formLayoutWidget;
    QFormLayout *formLayout;
    QLabel *PhoneLabelPackage;
    QLabel *RecieverLabelPackage;
    QLabel *WeightLabelPackage;
    QLineEdit *lineEditPhonePackage;
    QLineEdit *lineEditRecieverPackage;
    QLineEdit *lineEditWeightPackage;
    QLabel *DataLabelPackage;
    QLineEdit *lineEditDataPackage;
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QPushButton *ButtonAddPackage;
    QPushButton *ButtonDelPackage;
    QWidget *DebuggingTabPackage;
    QPlainTextEdit *plainTextEditPackageDebug;

    void setupUi(QWidget *package)
    {
        if (package->objectName().isEmpty())
            package->setObjectName("package");
        package->resize(1169, 599);
        TabWidgetPackage = new QTabWidget(package);
        TabWidgetPackage->setObjectName("TabWidgetPackage");
        TabWidgetPackage->setGeometry(QRect(-6, -1, 1171, 591));
        DataTabPackage = new QWidget();
        DataTabPackage->setObjectName("DataTabPackage");
        tableWidget = new QTableWidget(DataTabPackage);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(10, 0, 791, 551));
        groupBoxDataPackage = new QGroupBox(DataTabPackage);
        groupBoxDataPackage->setObjectName("groupBoxDataPackage");
        groupBoxDataPackage->setEnabled(true);
        groupBoxDataPackage->setGeometry(QRect(810, 0, 351, 551));
        formLayoutWidget = new QWidget(groupBoxDataPackage);
        formLayoutWidget->setObjectName("formLayoutWidget");
        formLayoutWidget->setGeometry(QRect(10, 30, 311, 251));
        formLayout = new QFormLayout(formLayoutWidget);
        formLayout->setObjectName("formLayout");
        formLayout->setContentsMargins(0, 0, 0, 0);
        PhoneLabelPackage = new QLabel(formLayoutWidget);
        PhoneLabelPackage->setObjectName("PhoneLabelPackage");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, PhoneLabelPackage);

        RecieverLabelPackage = new QLabel(formLayoutWidget);
        RecieverLabelPackage->setObjectName("RecieverLabelPackage");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, RecieverLabelPackage);

        WeightLabelPackage = new QLabel(formLayoutWidget);
        WeightLabelPackage->setObjectName("WeightLabelPackage");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, WeightLabelPackage);

        lineEditPhonePackage = new QLineEdit(formLayoutWidget);
        lineEditPhonePackage->setObjectName("lineEditPhonePackage");

        formLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, lineEditPhonePackage);

        lineEditRecieverPackage = new QLineEdit(formLayoutWidget);
        lineEditRecieverPackage->setObjectName("lineEditRecieverPackage");

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, lineEditRecieverPackage);

        lineEditWeightPackage = new QLineEdit(formLayoutWidget);
        lineEditWeightPackage->setObjectName("lineEditWeightPackage");

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, lineEditWeightPackage);

        DataLabelPackage = new QLabel(formLayoutWidget);
        DataLabelPackage->setObjectName("DataLabelPackage");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, DataLabelPackage);

        lineEditDataPackage = new QLineEdit(formLayoutWidget);
        lineEditDataPackage->setObjectName("lineEditDataPackage");

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, lineEditDataPackage);

        verticalLayoutWidget = new QWidget(groupBoxDataPackage);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(160, 460, 160, 80));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        ButtonAddPackage = new QPushButton(verticalLayoutWidget);
        ButtonAddPackage->setObjectName("ButtonAddPackage");

        verticalLayout->addWidget(ButtonAddPackage);

        ButtonDelPackage = new QPushButton(verticalLayoutWidget);
        ButtonDelPackage->setObjectName("ButtonDelPackage");

        verticalLayout->addWidget(ButtonDelPackage);

        TabWidgetPackage->addTab(DataTabPackage, QString());
        DebuggingTabPackage = new QWidget();
        DebuggingTabPackage->setObjectName("DebuggingTabPackage");
        plainTextEditPackageDebug = new QPlainTextEdit(DebuggingTabPackage);
        plainTextEditPackageDebug->setObjectName("plainTextEditPackageDebug");
        plainTextEditPackageDebug->setGeometry(QRect(20, 10, 961, 531));
        TabWidgetPackage->addTab(DebuggingTabPackage, QString());

        retranslateUi(package);

        TabWidgetPackage->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(package);
    } // setupUi

    void retranslateUi(QWidget *package)
    {
        package->setWindowTitle(QCoreApplication::translate("package", "Form", nullptr));
        groupBoxDataPackage->setTitle(QCoreApplication::translate("package", "\"\320\243\320\277\321\200\320\260\320\262\320\273\320\265\320\275\320\270\320\265 \320\264\320\260\320\275\320\275\321\213\320\274\320\270\"", nullptr));
        PhoneLabelPackage->setText(QCoreApplication::translate("package", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275", nullptr));
        RecieverLabelPackage->setText(QCoreApplication::translate("package", "\320\237\320\276\320\273\321\203\321\207\320\260\321\202\320\265\320\273\321\214", nullptr));
        WeightLabelPackage->setText(QCoreApplication::translate("package", "\320\222\320\265\321\201", nullptr));
        DataLabelPackage->setText(QCoreApplication::translate("package", "\320\224\320\260\321\202\320\260 \320\276\321\202\320\277\321\200\320\260\320\262\320\272\320\270", nullptr));
        ButtonAddPackage->setText(QCoreApplication::translate("package", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        ButtonDelPackage->setText(QCoreApplication::translate("package", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        TabWidgetPackage->setTabText(TabWidgetPackage->indexOf(DataTabPackage), QCoreApplication::translate("package", "\320\224\320\260\320\275\320\275\321\213\320\265", nullptr));
        TabWidgetPackage->setTabText(TabWidgetPackage->indexOf(DebuggingTabPackage), QCoreApplication::translate("package", "\320\236\321\202\320\273\320\260\320\264\320\272\320\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class package: public Ui_package {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PACKAGE_H
