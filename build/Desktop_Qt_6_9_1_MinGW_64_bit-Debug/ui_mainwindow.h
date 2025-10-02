/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *Show;
    QAction *Add;
    QAction *Delete;
    QAction *Save;
    QAction *Open;
    QAction *Find;
    QAction *Show_2;
    QAction *Add_2;
    QAction *Delete_2;
    QAction *Save_2;
    QAction *Open_2;
    QAction *Find_2;
    QAction *SaveRes;
    QAction *Find_res;
    QAction *action_2;
    QWidget *centralwidget;
    QTabWidget *tabWidgetRes;
    QWidget *DataRes;
    QTableWidget *tableWidget;
    QWidget *DebugRes;
    QTreeView *treeViewRes;
    QPlainTextEdit *plainTextEditRes;
    QMenuBar *menubar;
    QMenu *Senders;
    QMenu *Package;
    QMenu *Properties;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 600);
        Show = new QAction(MainWindow);
        Show->setObjectName("Show");
        Add = new QAction(MainWindow);
        Add->setObjectName("Add");
        Delete = new QAction(MainWindow);
        Delete->setObjectName("Delete");
        Save = new QAction(MainWindow);
        Save->setObjectName("Save");
        Open = new QAction(MainWindow);
        Open->setObjectName("Open");
        Find = new QAction(MainWindow);
        Find->setObjectName("Find");
        Show_2 = new QAction(MainWindow);
        Show_2->setObjectName("Show_2");
        Add_2 = new QAction(MainWindow);
        Add_2->setObjectName("Add_2");
        Delete_2 = new QAction(MainWindow);
        Delete_2->setObjectName("Delete_2");
        Save_2 = new QAction(MainWindow);
        Save_2->setObjectName("Save_2");
        Open_2 = new QAction(MainWindow);
        Open_2->setObjectName("Open_2");
        Find_2 = new QAction(MainWindow);
        Find_2->setObjectName("Find_2");
        SaveRes = new QAction(MainWindow);
        SaveRes->setObjectName("SaveRes");
        Find_res = new QAction(MainWindow);
        Find_res->setObjectName("Find_res");
        action_2 = new QAction(MainWindow);
        action_2->setObjectName("action_2");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidgetRes = new QTabWidget(centralwidget);
        tabWidgetRes->setObjectName("tabWidgetRes");
        tabWidgetRes->setGeometry(QRect(14, 19, 1171, 521));
        DataRes = new QWidget();
        DataRes->setObjectName("DataRes");
        tableWidget = new QTableWidget(DataRes);
        tableWidget->setObjectName("tableWidget");
        tableWidget->setGeometry(QRect(10, 10, 1141, 481));
        tabWidgetRes->addTab(DataRes, QString());
        DebugRes = new QWidget();
        DebugRes->setObjectName("DebugRes");
        treeViewRes = new QTreeView(DebugRes);
        treeViewRes->setObjectName("treeViewRes");
        treeViewRes->setGeometry(QRect(10, 0, 931, 481));
        plainTextEditRes = new QPlainTextEdit(DebugRes);
        plainTextEditRes->setObjectName("plainTextEditRes");
        plainTextEditRes->setGeometry(QRect(950, 0, 201, 481));
        tabWidgetRes->addTab(DebugRes, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 26));
        Senders = new QMenu(menubar);
        Senders->setObjectName("Senders");
        Senders->setGeometry(QRect(316, 116, 261, 240));
        Package = new QMenu(menubar);
        Package->setObjectName("Package");
        Properties = new QMenu(menubar);
        Properties->setObjectName("Properties");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(Senders->menuAction());
        menubar->addAction(Package->menuAction());
        menubar->addAction(Properties->menuAction());
        Senders->addAction(Show);
        Senders->addAction(Add);
        Senders->addAction(Delete);
        Senders->addAction(Save);
        Senders->addAction(Open);
        Senders->addAction(Find);
        Senders->addAction(action_2);
        Package->addAction(Show_2);
        Package->addAction(Add_2);
        Package->addAction(Delete_2);
        Package->addAction(Save_2);
        Package->addAction(Open_2);
        Package->addAction(Find_2);
        Properties->addAction(SaveRes);
        Properties->addAction(Find_res);

        retranslateUi(MainWindow);

        tabWidgetRes->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        Show->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214", nullptr));
        Add->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        Delete->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        Save->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        Open->setText(QCoreApplication::translate("MainWindow", "\320\241\321\207\320\270\321\202\320\260\321\202\321\214", nullptr));
        Find->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272", nullptr));
        Show_2->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214", nullptr));
        Add_2->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214", nullptr));
        Delete_2->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
        Save_2->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        Open_2->setText(QCoreApplication::translate("MainWindow", "\320\241\321\207\320\270\321\202\320\260\321\202\321\214", nullptr));
        Find_2->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\270\321\201\320\272", nullptr));
        SaveRes->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214", nullptr));
        Find_res->setText(QCoreApplication::translate("MainWindow", "\320\241\321\204\320\276\321\200\320\274\320\270\321\200\320\276\320\262\320\260\321\202\321\214 \320\276\321\202\321\207\321\221\321\202", nullptr));
        action_2->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\264\320\260\321\202\321\214 \321\200\320\260\320\267\320\274\320\265\321\200 \321\205\320\265\321\210-\321\202\320\260\320\261\320\273\320\270\321\206\321\213", nullptr));
        tabWidgetRes->setTabText(tabWidgetRes->indexOf(DataRes), QCoreApplication::translate("MainWindow", "\"\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\320\270 \320\277\320\276\321\201\321\213\320\273\320\276\320\272\"", nullptr));
        tabWidgetRes->setTabText(tabWidgetRes->indexOf(DebugRes), QCoreApplication::translate("MainWindow", "\320\236\321\202\320\273\320\260\320\264\320\272\320\260", nullptr));
        Senders->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\276\321\207\320\275\320\270\320\272 \"\320\236\321\202\320\277\321\200\320\260\320\262\320\270\321\202\320\265\320\273\320\270\"", nullptr));
        Package->setTitle(QCoreApplication::translate("MainWindow", "\320\241\320\277\321\200\320\260\320\262\320\276\321\207\320\275\320\270\320\272 \"\320\237\320\276\321\201\321\213\320\273\320\272\320\270\"", nullptr));
        Properties->setTitle(QCoreApplication::translate("MainWindow", "\320\236\321\202\321\207\321\221\321\202 \"\320\232\320\260\321\202\320\265\320\263\320\276\321\200\320\270\320\270 \320\237\320\276\321\201\321\213\320\273\320\276\320\272\"", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
