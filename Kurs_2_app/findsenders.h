#ifndef FINDSENDERS_H
#define FINDSENDERS_H

#include <QDialog>

namespace Ui {
class FindSenders;
}

class FindSendersDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FindSendersDialog(QWidget *parent = nullptr);
    ~FindSendersDialog();

    QString getSearchText() const;

private slots:
    void on_FindButton_clicked();

private:
    Ui::FindSenders *ui;
    QString searchText;
};

#endif
