#include "findsenders.h"
#include "ui_findsenders.h"
#include <QRegularExpression>
#include <QMessageBox>

FindSendersDialog::FindSendersDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FindSenders)
{
    ui->setupUi(this);
    if (ui->textEdit) {
        ui->textEdit->setReadOnly(true);
        ui->textEdit->setHtml("<p align=\"center\" style=\" margin-top:12px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:14pt; font-weight:700;\">Введите телефон для поиска</span><span style=\" font-size:14pt;\"><br /></span><span style=\" font-size:12pt;\">Формат: 79001234567</span></p>");
    }
    
    ui->PhoneEdit->setPlaceholderText("79001234567");
    
    ui->PhoneEdit->setFocus();
}

FindSendersDialog::~FindSendersDialog()
{
    delete ui;
}

QString FindSendersDialog::getSearchText() const
{
    return searchText;
}

void FindSendersDialog::on_FindButton_clicked()
{
    QString input = ui->PhoneEdit->text().trimmed();

    QRegularExpression re("^7\\d{10}$");
    if (!re.match(input).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Телефон должен быть в формате 79001234567"));
        return;
    }

    searchText = input;
    accept();
}
