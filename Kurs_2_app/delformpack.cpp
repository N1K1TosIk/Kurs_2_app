#include "delformpack.h"
#include "ui_delformpack.h"
#include <QRegularExpression>
#include <QMessageBox>
#include <QLocale>

static const QLocale ruLoc(QLocale::Russian, QLocale::Russia);

static QDate parseRuDate(const QString &str)
{
    static const QStringList shortRu = {"янв", "фев", "мар", "апр", "май", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"};
    QRegularExpression re("^\\s*(\\d{1,2})\\s+([а-яё]{3})\\.?\\s+(\\d{4})\\s*$");
    auto m = re.match(str.trimmed());
    if (!m.hasMatch()) return QDate();
    int day = m.captured(1).toInt();
    QString monStr = m.captured(2);
    int year = m.captured(3).toInt();
    int idx = shortRu.indexOf(monStr);
    if (idx == -1) return QDate();
    return QDate(year, idx+1, day);
}

DelFormPack::DelFormPack(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DelFormPack)
{
    ui->setupUi(this);
    

    if (ui->lineEditPhonePack) {
        ui->lineEditPhonePack->setPlaceholderText("79001234567");
        ui->lineEditPhonePack->setFocus();
    }
}

DelFormPack::~DelFormPack()
{
    delete ui;
}

QString DelFormPack::getPhone() const { return phone; }
QString DelFormPack::getReceiver() const { return receiver; }
double  DelFormPack::getWeight() const { return weight; }
QDate   DelFormPack::getDate() const { return date; }

void DelFormPack::on_pushButton_clicked()
{
    QString phoneInput = ui->lineEditPhonePack->text().trimmed();
    QString recvInput  = ui->lineEditNamePack->text().trimmed();
    QString weightStr  = ui->lineEditWeightPack->text().trimmed();
    QString dateStr    = ui->lineEditDataPack->text().trimmed();


    QRegularExpression rePhone("^7\\d{10}$");
    if (!rePhone.match(phoneInput).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Телефон должен быть в формате 79001234567"));
        return;
    }


    static const QRegularExpression reFio("^[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+$");
    if (!reFio.match(recvInput).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("ФИО получателя должно состоять из трёх слов, русские буквы, первая буква заглавная"));
        return;
    }

    bool ok = false;
    double w = weightStr.replace(',', '.').toDouble(&ok);
    if (!ok || w <= 0) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Вес должен быть положительным числом"));
        return;
    }

    QDate d = parseRuDate(dateStr);
    if (!d.isValid()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Дата должна быть в формате DD мес YYYY, месяц строчными буквами"));
        return;
    }

    phone = phoneInput;
    receiver = recvInput;
    weight = w;
    date = d;

    accept();
}
