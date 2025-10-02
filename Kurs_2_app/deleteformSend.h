#ifndef DELETEFORMSEND_H
#define DELETEFORMSEND_H

#include <QDialog>
#include <QString>

namespace Ui {
class DeleteformSend;
}

class Deleteform : public QDialog
{
    Q_OBJECT

public:
    explicit Deleteform(QWidget *parent = nullptr);
    ~Deleteform();

    QString getPhone() const;

private slots:
    void on_pushButtonDelSend_clicked();

private:
    Ui::DeleteformSend *ui;
    QString phone;
};

#endif
