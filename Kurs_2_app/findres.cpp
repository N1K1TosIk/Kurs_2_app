#include "findres.h"
#include "ui_findres.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QLocale>
#include <QDate>

static const QLocale ruLoc(QLocale::Russian, QLocale::Russia);
static QDate parseRuDate(const QString &str)
{
    static const QStringList shortRu = {"янв", "фев", "мар", "апр", "май", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"};
    QRegularExpression re("^\\s*(\\d{1,2})\\s+([A-Za-zА-Яа-яёЁ]{3})\\.?\\s+(\\d{4})\\s*$");
    auto m = re.match(str.trimmed());
    if (!m.hasMatch()) return QDate();
    int day = m.captured(1).toInt();
    QString monStr = m.captured(2).toLower();
    int year = m.captured(3).toInt();
    int idx = shortRu.indexOf(monStr);
    if (idx == -1) return QDate();
    return QDate(year, idx + 1, day);
}

FindRes::FindRes(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FindRes)
{
    ui->setupUi(this);

    ui->lineEditDataResFind->setPlaceholderText(tr("12 янв 2024"));
    ui->lineEditWeightResFind->setPlaceholderText(tr("1.5"));
    ui->lineEditNameResFind->setPlaceholderText(tr("Иванов Иван Иванович"));


    ui->lineEditDataResFind->setFocus();
}

FindRes::~FindRes()
{
    delete ui;
}

void FindRes::on_pushButtonFindRes_clicked()
{
    QString dateStr = ui->lineEditDataResFind->text().trimmed();
    QString weightStr = ui->lineEditWeightResFind->text().trimmed().replace(',', '.');
    QString nameStr = ui->lineEditNameResFind->text().trimmed();


    if (dateStr.isEmpty() || weightStr.isEmpty() || nameStr.isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Все поля должны быть заполнены"));
        return;
    }


    QDate d = parseRuDate(dateStr);
    if (!d.isValid()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Некорректная дата. Формат: 12 янв 2024"));
        return;
    }


    bool ok = false;
    double w = weightStr.toDouble(&ok);
    if (!ok || w <= 0) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Вес должен быть положительным числом"));
        return;
    }


    QRegularExpression fioRe("^[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+$");
    if (!fioRe.match(nameStr).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("ФИО должно состоять из трёх слов, только русские буквы, первая буква каждого слова — заглавная"));
        return;
    }


    date = d;
    weight = w;
    fio = nameStr;

    accept();
}
