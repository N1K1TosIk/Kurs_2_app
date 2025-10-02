#ifndef DELFORMPACK_H
#define DELFORMPACK_H

#include <QDialog>
#include <QString>
#include <QDate>

namespace Ui {
class DelFormPack;
}

class DelFormPack : public QDialog
{
    Q_OBJECT

public:
    explicit DelFormPack(QWidget *parent = nullptr);
    ~DelFormPack();

    QString getPhone() const;
    QString getReceiver() const;
    double  getWeight() const;
    QDate   getDate() const;

private slots:
    void on_pushButton_clicked();

private:
    Ui::DelFormPack *ui;

    QString phone;
    QString receiver;
    double  weight = 0.0;
    QDate   date;
};

#endif
