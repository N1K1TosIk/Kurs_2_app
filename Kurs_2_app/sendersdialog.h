#ifndef SENDERSDIALOG_H
#define SENDERSDIALOG_H

#include <QDialog>
#include <QTableWidgetItem>
#include "hashtable.h"
#include <QCloseEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class Sendersdialog; }
QT_END_NAMESPACE

class SendersDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SendersDialog(QWidget *parent = nullptr);
    ~SendersDialog();

    void addNewEntry();
    void deleteSelectedEntry();
    void saveToFile(const QString &fileName);
    void loadFromFile(const QString &fileName);
    void resizeHashTable(size_t newSize);
    void applyPhoneSearch(const unsigned long long &phone);

    const HashTable& getHashTable() const { return hashTable; }

protected:
    void closeEvent(QCloseEvent *event) override;
    void showEvent(QShowEvent *event) override;

private slots:
    void on_Add_clicked();
    void on_Delete_clicked();
    void on_tableWidget_itemSelectionChanged();

private:
    Ui::Sendersdialog *ui;
    HashTable hashTable;
    bool changesMade = false;
    void setupTable();
    void updateDebugText(const QString &message);
    void clearInputFields();
    void refreshTableWidget();
    bool validatePhone(const QString& phone) const;
    long long getPhoneKey(const unsigned long long& phone) const;
    void filterByPhone(const unsigned long long &phoneFilter);
    void deleteRowSelection();
};

#endif
