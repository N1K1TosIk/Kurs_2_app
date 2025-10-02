#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "sendersdialog.h"
#include "package.h"
#include "categorytree.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    bool hasSender(const QString& phone) const;
    bool hasAnySenders() const;
    void ensureConsistency();
    void cascadeDeletePackages(const QString& phone);

private slots:
    void showSenders();
    void addSender();
    void deleteSender();
    void saveSenders();
    void openSenders();
    void findSender();
    void setHashTableSize();

    void showPackages();
    void addPackageEntry();
    void deletePackageEntry();
    void savePackages();
    void openPackages();
    void findPackageReceiver();

    void showCategories();
    void findCategory();
    void addCategoryEntry();
    void updateCategoriesView();
    void saveCategories();

private:
    Ui::MainWindow *ui;
    SendersDialog *sendersDialog;
    PackageDialog *packageDialog;

    CategoryTree categoryTree;
};
#endif
