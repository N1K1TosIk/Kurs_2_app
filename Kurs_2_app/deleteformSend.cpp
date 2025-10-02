#include "deleteformSend.h"
#include "ui_deleteformSend.h"
#include <QRegularExpression>
#include <QMessageBox>

Deleteform::Deleteform(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeleteformSend)
{
    ui->setupUi(this);
    

    if (ui->textEditDelSend) {
        ui->textEditDelSend->setHtml("<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">Введите телефон для удаления</span><span style=\" font-size:14pt;\"><br /></span><span style=\" font-size:12pt;\">Формат: 79001234567</span></p>");
    }
    

    if (ui->lineEditDelPhoneSend) {
        ui->lineEditDelPhoneSend->setPlaceholderText("79001234567");
        ui->lineEditDelPhoneSend->setFocus();
    }
}

Deleteform::~Deleteform()
{
    delete ui;
}

QString Deleteform::getPhone() const
{
    return phone;
}

void Deleteform::on_pushButtonDelSend_clicked()
{
    QString input = ui->lineEditDelPhoneSend->text().trimmed();
    QRegularExpression re("^7\\d{10}$");
    if (!re.match(input).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Телефон должен быть в формате 79001234567"));
        return;
    }

    phone = input;
    accept();
}
