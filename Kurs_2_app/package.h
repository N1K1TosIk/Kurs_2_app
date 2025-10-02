#ifndef PACKAGE_H
#define PACKAGE_H

#include <QDialog>
#include <QString>
#include "packagetree.h"
#include <QDateTime>
#include <QCloseEvent>

namespace Ui {
class package;
}

class PackageDialog : public QDialog
{
    Q_OBJECT
public:
    explicit PackageDialog(QWidget *parent = nullptr);
    ~PackageDialog();

    void addNewEntry();
    void deleteSelectedEntry();
    void deleteRowSelection();
    void beginNewEntry();
    void saveToFile(const QString &fileName);
    void loadFromFile(const QString &fileName);
    void applyPhoneFilter(const unsigned long long &phone);
    void removeAllByPhone(const unsigned long long& phone);

    const PackageTree& getPackageTree() const { return pkgTree; }

    void refreshTableWidget();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_ButtonAddPackage_clicked();
    void on_ButtonDelPackage_clicked();
    void on_tableWidget_itemSelectionChanged();

private:
    Ui::package *ui;

    PackageTree pkgTree;

    bool changesMade = false;

    void filterByPhone(const unsigned long long &phoneFilter);
    void filterByReceiver(const QString &receiverFilter);
    void setupTable();
    void updateDebugText(const QString &message);
};

#endif // PACKAGE_H
