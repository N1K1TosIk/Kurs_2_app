#ifndef FINDRES_H
#define FINDRES_H

#include <QDialog>
#include <QDate>

namespace Ui {
class FindRes;
}

class FindRes : public QDialog
{
    Q_OBJECT

public:
    explicit FindRes(QWidget *parent = nullptr);
    ~FindRes();

    QDate getDate() const { return date; }
    double getWeight() const { return weight; }
    QString getSenderFio() const { return fio; }

private slots:
    void on_pushButtonFindRes_clicked();

private:
    Ui::FindRes *ui;

    QDate date;
    double weight = 0.0;
    QString fio;
};

#endif
