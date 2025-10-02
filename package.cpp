#include "package.h"
#include "ui_package.h"
#include "deleteformSend.h"
#include "delformpack.h"
#include "mainwindow.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QLocale>
#include "linkedlist.h"
#include <QDateTime>
#include <QMap>
#include <QShortcut>
#include <QTextCursor>
#include <QFileDialog>
#include <QCloseEvent>

static const QLocale ruLoc(QLocale::Russian, QLocale::Russia);

static QDate parseRuDate(const QString &str);

static bool isValidRuFio(const QString &fio)
{
    static const QRegularExpression re("^[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+$");
    return re.match(fio).hasMatch();
}

static unsigned long long parsePhoneNumber(const QString &phoneStr)
{
    bool ok;
    unsigned long long phone = phoneStr.toULongLong(&ok);
    return ok ? phone : 0;
}

static QString formatPhoneNumber(unsigned long long phone)
{
    return QString::number(phone);
}

static QString formatRuDateShort(const QDate &date)
{
    static const QStringList shortRu = {"янв", "фев", "мар", "апр", "май", "июн", "июл", "авг", "сен", "окт", "ноя", "дек"};
    if (!date.isValid()) return "";
    return QString("%1 %2 %3")
            .arg(date.day(), 2, 10, QChar('0'))
            .arg(shortRu.at(date.month()-1))
            .arg(date.year());
}

PackageDialog::PackageDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::package)
{
    ui->setupUi(this);


    setupTable();
    

    ui->lineEditPhonePackage->setPlaceholderText("79001234567");


    auto delShort = new QShortcut(QKeySequence::Delete, this);
    connect(delShort, &QShortcut::activated, this, &PackageDialog::deleteSelectedEntry);


    ui->ButtonDelPackage->setEnabled(false);

    changesMade = false;
}

PackageDialog::~PackageDialog()
{
    delete ui;
}

void PackageDialog::setupTable()
{
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()
                                               << tr("Телефон")
                                               << tr("Получатель")
                                               << tr("Вес")
                                               << tr("Дата отправки"));


    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);


    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
}

void PackageDialog::addNewEntry()
{
    const QString phone = ui->lineEditPhonePackage->text().trimmed();
    const QString receiver = ui->lineEditRecieverPackage->text().trimmed();
    const QString weightStr = ui->lineEditWeightPackage->text().trimmed();
    const QString dateStr = ui->lineEditDataPackage->text().trimmed();

    if (phone.trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Ошибка в поле 'Телефон отправителя': должен быть в формате 79001234567"));
        return;
    }
    if (receiver.trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Ошибка в поле 'ФИО получателя': должно состоять из трёх слов, только русские буквы, первая буква каждого слова — заглавная"));
        return;
    }
    if (weightStr.trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Ошибка в поле 'Вес': должен быть положительным числом"));
        return;
    }
    if (dateStr.trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Ошибка в поле 'Дата отправки': дата должна быть в формате DD MMM YYYY (например, 12 янв 2024)"));
        return;
    }

    if (!isValidRuFio(receiver)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("ФИО получателя должно состоять из трёх слов, русские буквы, первая буква каждого слова — заглавная"));
        return;
    }

    bool ok = false;
    const double weight = weightStr.toDouble(&ok);
    if (!ok || weight <= 0) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Вес должен быть положительным числом"));
        return;
    }


    QRegularExpression rePhone("^7\\d{10}$");
    if (!rePhone.match(phone).hasMatch()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Телефон должен быть в формате 79001234567"));
        return;
    }


    unsigned long long phoneNumber = parsePhoneNumber(phone);
    if (phoneNumber == 0) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Некорректный номер телефона"));
        return;
    }

    MainWindow* mw = qobject_cast<MainWindow*>(parentWidget());
    if (mw && !mw->hasSender(formatPhoneNumber(phoneNumber))) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Отправитель с таким телефоном не найден!"));
        return;
    }


    QDate date = parseRuDate(dateStr);
    if (!date.isValid()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Некорректная дата. Формат: 12 янв 2024 (месяц строчными буквами)"));
        return;
    }


    updateDebugText(tr("Ключ вставки: %1").arg(phoneNumber));
    PackageRecord rec{ phoneNumber, receiver, weight, date };
    if (!pkgTree.insert(rec)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Дублирующая запись"));
        return;
    }


    refreshTableWidget();


    ui->lineEditPhonePackage->clear();
    ui->lineEditRecieverPackage->clear();
    ui->lineEditWeightPackage->clear();
    ui->lineEditDataPackage->clear();


    ui->ButtonDelPackage->setEnabled(false);

    updateDebugText(tr("Запись успешно добавлена"));

    changesMade = true;
}

void PackageDialog::deleteRowSelection()
{
     const auto selectedRows = ui->tableWidget->selectionModel()->selectedRows();
     if (selectedRows.isEmpty()) {
         QMessageBox::warning(this, tr("Ошибка"), tr("Выберите запись для удаления"));
         return;
     }

     for (int i = selectedRows.count() - 1; i >= 0; --i) {
         int row = selectedRows.at(i).row();

         unsigned long long phone = parsePhoneNumber(ui->tableWidget->item(row, 0)->text());
         QString receiver = ui->tableWidget->item(row, 1)->text();
         double  weight   = ui->tableWidget->item(row, 2)->text().toDouble();
         QString dateStr  = ui->tableWidget->item(row, 3)->text();
         QDate   date     = parseRuDate(dateStr);

         PackageRecord rec{ phone, receiver, weight, date };
         if (!pkgTree.remove(rec)) {
             QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось удалить запись: %1 | %2 | %3 кг | %4")
                                   .arg(phone)
                                   .arg(receiver)
                                   .arg(QString::number(weight, 'f', 2))
                                   .arg(dateStr));
             continue;
         }

         updateDebugText(tr("Удалена посылка: %1 | %2 | %3 кг | %4")
                         .arg(phone)
                         .arg(receiver)
                         .arg(QString::number(weight, 'f', 2))
                         .arg(dateStr));
     }

     refreshTableWidget();
     ui->ButtonDelPackage->setEnabled(false);
     changesMade = true;
}

void PackageDialog::deleteSelectedEntry()
{
     DelFormPack dlg(this);
     if (dlg.exec() != QDialog::Accepted) return;

     unsigned long long phone = parsePhoneNumber(dlg.getPhone());
     QString receiver = dlg.getReceiver();
     double  weight   = dlg.getWeight();
     QDate   date     = dlg.getDate();

     PackageRecord rec{ phone, receiver, weight, date };

     if (!pkgTree.remove(rec)) {
         QMessageBox::warning(this, tr("Ошибка"), tr("Такая посылка не найдена"));
         return;
     }

     updateDebugText(tr("Удалена посылка: %1 | %2 | %3 кг | %4")
                     .arg(phone)
                     .arg(receiver)
                     .arg(QString::number(weight, 'f', 2))
                     .arg(formatRuDateShort(date)));

     refreshTableWidget();
     ui->ButtonDelPackage->setEnabled(false);
     changesMade = true;
}

void PackageDialog::beginNewEntry()
{

    ui->lineEditPhonePackage->clear();
    ui->lineEditRecieverPackage->clear();
    ui->lineEditWeightPackage->clear();
    ui->lineEditDataPackage->clear();

    ui->lineEditPhonePackage->setFocus();


    ui->tableWidget->clearSelection();
    ui->ButtonDelPackage->setEnabled(false);
}

void PackageDialog::refreshTableWidget()
{
    LinkedList<PackageRecord> all = pkgTree.allRecords();
    ui->tableWidget->setRowCount(all.size());
    for (int row = 0; row < all.size(); ++row) {
        const auto &p = all.at(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(formatPhoneNumber(p.phone)));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(p.receiver));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(p.weight)));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(formatRuDateShort(p.date)));
    }


    if (ui->plainTextEditPackageDebug) {
        ui->plainTextEditPackageDebug->appendPlainText("\n---- Текущее дерево ----");
        ui->plainTextEditPackageDebug->appendPlainText(pkgTree.debugString());


        ui->plainTextEditPackageDebug->moveCursor(QTextCursor::End);
    }
}

void PackageDialog::saveToFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось открыть файл для записи"));
        return;
    }

    QTextStream out(&file);
    const LinkedList<PackageRecord> records = pkgTree.allRecords();
    for (const auto &p : records) {
        out << formatPhoneNumber(p.phone) << '\t' << p.receiver << '\t' << QString::number(p.weight, 'f', 2) << '\t' << ruLoc.toString(p.date, "dd MMM yyyy") << "\n";
    }

    file.close();
    updateDebugText(tr("Сохранено %1 записей в файл: %2").arg(records.size()).arg(fileName));
    changesMade = false;
}

void PackageDialog::applyPhoneFilter(const unsigned long long &phone)
{
    filterByPhone(phone);
}

void PackageDialog::filterByPhone(const unsigned long long &phoneFilter)
{
    if (phoneFilter == 0) {
        refreshTableWidget();
        return;
    }

    ui->tableWidget->setRowCount(0);
    int row = 0;
    LinkedList<PackageRecord> all = pkgTree.allRecords();
    for (const auto &p : all) {
        if (p.phone != phoneFilter)
            continue;
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(formatPhoneNumber(p.phone)));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(p.receiver));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(p.weight)));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(formatRuDateShort(p.date)));
        ++row;
    }

    if (row == 0) {
        QMessageBox::information(this, tr("Поиск"), tr("Таких посылок нет!"));
        updateDebugText(tr("Поиск не дал результатов: %1").arg(phoneFilter));
    }

    updateDebugText(tr("Фильтр по телефону: '%1'").arg(phoneFilter));
}

void PackageDialog::loadFromFile(const QString &fileName)
{

    MainWindow* mw = qobject_cast<MainWindow*>(parentWidget());
    if (mw && !mw->hasAnySenders()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Справочник отправителей пуст. Сначала добавьте отправителей."));
        return;
    }
    updateDebugText(tr("Попытка загрузить данные из файла: %1").arg(fileName));
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        updateDebugText(tr("Ошибка открытия файла: %1").arg(fileName));
        QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось открыть файл для чтения"));
        return;
    }

    pkgTree.clear();
    QTextStream in(&file);

    int totalLines = 0;
    int loadedLines = 0;
    int skippedLines = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        ++totalLines;


        QChar delim = '\0';
        if (line.contains('\t')) delim = '\t';
        else if (line.contains(';')) delim = ';';
        else if (line.contains('|')) delim = '|';

        QString phone;
        QString receiver;
        QString weightStr;
        QString dateStr;

        if (delim != '\0') {

            QStringList parts = line.split(delim);
            if (parts.size() != 4) {
                ++skippedLines;
                updateDebugText(tr("Строка %1: неправильное количество полей — пропущена").arg(totalLines));
                continue;
            }
            phone    = parts.at(0).trimmed();
            receiver = parts.at(1).trimmed();
            weightStr= parts.at(2).trimmed();
            dateStr  = parts.at(3).trimmed();
        } else {

            QStringList tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
            if (tokens.size() < 5) {
                ++skippedLines;
                updateDebugText(tr("Строка %1: недостаточно данных — пропущена").arg(totalLines));
                continue;
            }

            int n = tokens.size();
            dateStr = tokens.at(n-3) + " " + tokens.at(n-2) + " " + tokens.at(n-1);
            weightStr = tokens.at(n-4);
            QStringList fioTokens;
            for (int i = 0; i < n-4; ++i) fioTokens << tokens.at(i);
            receiver = fioTokens.join(" ");
        }

        if (phone.isEmpty()) {
            phone = QString("7999%1").arg(totalLines,6,10,QChar('0'));
        }
        if (!isValidRuFio(receiver)) {
            ++skippedLines;
            updateDebugText(tr("Строка %1: некорректное ФИО '%2' — пропущена").arg(totalLines).arg(receiver));
            continue;
        }

        weightStr.replace(',', '.');
        bool ok = false;
        double weight = weightStr.toDouble(&ok);
        if (!ok || weight <= 0) {
            ++skippedLines;
            updateDebugText(tr("Строка %1: некорректный вес '%2' — пропущена").arg(totalLines).arg(weightStr));
            continue;
        }


        QDate date = parseRuDate(dateStr);
        if (!date.isValid()) {
            ++skippedLines;
            updateDebugText(tr("Строка %1: некорректная дата '%2' — пропущена").arg(totalLines).arg(dateStr));
            continue;
        }


        unsigned long long phoneNumber = parsePhoneNumber(phone);
        if (phoneNumber == 0) {
            ++skippedLines;
            updateDebugText(tr("Строка %1: некорректный номер телефона '%2' — пропущена").arg(totalLines).arg(phone));
            continue;
        }

        MainWindow* mw = qobject_cast<MainWindow*>(parentWidget());
        if (mw && !mw->hasSender(phone)) {
            ++skippedLines;
            updateDebugText(tr("Строка %1: отправитель с телефоном '%2' не найден — пропущена").arg(totalLines).arg(phone));
            continue;
        }


        updateDebugText(tr("Ключ вставки: %1").arg(phoneNumber));

        PackageRecord rec{ phoneNumber, receiver, weight, date };
        if (!pkgTree.insert(rec)) {

            ++skippedLines;
            updateDebugText(tr("Строка %1: дублирующая запись — пропущена").arg(totalLines));
            continue;
        }

        ++loadedLines;
    }

    file.close();


    updateDebugText(tr("Завершена загрузка. Всего строк: %1, успешно: %2, пропущено: %3")
                        .arg(totalLines).arg(loadedLines).arg(skippedLines));

    changesMade = false;

    refreshTableWidget();
}



void PackageDialog::filterByReceiver(const QString &receiverFilter)
{
    if (receiverFilter.trimmed().isEmpty()) {
        refreshTableWidget();
        return;
    }

    ui->tableWidget->setRowCount(0);
    int row = 0;
    LinkedList<PackageRecord> all = pkgTree.allRecords();
    for (const auto &p : all) {
        if (!p.receiver.contains(receiverFilter, Qt::CaseInsensitive))
            continue;
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(p.phone));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(p.receiver));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(p.weight)));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(formatRuDateShort(p.date)));
        ++row;
    }
}

void PackageDialog::updateDebugText(const QString &message)
{
    if (ui->plainTextEditPackageDebug) {
        ui->plainTextEditPackageDebug->appendPlainText(QDateTime::currentDateTime().toString("hh:mm:ss") + ": " + message);
    }
}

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

    return QDate(year, idx + 1, day);
}

void PackageDialog::removeAllByPhone(const unsigned long long& phone) {
    pkgTree.removeAllByPhone(phone);
    refreshTableWidget();
    changesMade = true;
}


void PackageDialog::on_ButtonAddPackage_clicked()
{
    addNewEntry();
}

void PackageDialog::on_ButtonDelPackage_clicked()
{
    deleteRowSelection();
}

void PackageDialog::on_tableWidget_itemSelectionChanged()
{
    const bool hasSel = !ui->tableWidget->selectionModel()->selectedRows().isEmpty();
    ui->ButtonDelPackage->setEnabled(hasSel);
    if (hasSel) {
        int row = ui->tableWidget->selectionModel()->selectedRows().first().row();
        ui->lineEditPhonePackage->setText(ui->tableWidget->item(row, 0)->text());
        ui->lineEditRecieverPackage->setText(ui->tableWidget->item(row, 1)->text());
        ui->lineEditWeightPackage->setText(ui->tableWidget->item(row, 2)->text());
        ui->lineEditDataPackage->setText(ui->tableWidget->item(row, 3)->text());
    }
}


void PackageDialog::closeEvent(QCloseEvent *event)
{
    if (!changesMade) {
        event->accept();
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this,
                                    tr("Несохранённые изменения"),
                                    tr("У вас есть несохранённые изменения. Сохранить перед выходом?"),
                                    QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

    if (reply == QMessageBox::Yes) {
        QString fileName = QFileDialog::getSaveFileName(this,
                            tr("Сохранить файл"),
                            "",
                            tr("Текстовые файлы (*.txt);;Все файлы (*)"));
        if (!fileName.isEmpty()) {
            saveToFile(fileName);
            event->accept();
        } else {
            updateDebugText(tr("Операция отменена пользователем."));
            QMessageBox::information(this, tr("Отмена"), tr("Операция отменена пользователем."));
            event->ignore();
        }
    } else if (reply == QMessageBox::No) {
        updateDebugText(tr("Операция отменена пользователем."));
        event->accept();
    } else {
        updateDebugText(tr("Операция отменена пользователем."));
        event->ignore();
    }
}
