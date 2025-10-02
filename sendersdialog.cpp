#include "sendersdialog.h"
#include "deleteformSend.h"
#include "./ui_sendersdialog.h"
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QInputDialog>
#include <QDateTime>
#include "hashtable.h"
#include <QHeaderView>
#include <QRegularExpression>

#include <QFileDialog>
#include <QCloseEvent>
#include "mainwindow.h"

SendersDialog::SendersDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Sendersdialog)
    , hashTable(10)
{

    setAttribute(Qt::WA_DeleteOnClose, false);
    ui->setupUi(this);
    

    ui->lineEditPhone->setPlaceholderText("79001234567");
    
    setupTable();
    refreshTableWidget();
    changesMade = false;
}

SendersDialog::~SendersDialog()
{
    delete ui;
}

void SendersDialog::setupTable()
{
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setHorizontalHeaderLabels({"Индекс", "Телефон", "ФИО", "Адрес"});
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    updateDebugText("Таблица инициализирована");
}

void SendersDialog::refreshTableWidget()
{
    ui->tableWidget->setRowCount(0);
    SenderRecord* records = hashTable.getTable();
    size_t cap = hashTable.getCapacity();


    for (size_t i = 0; i < cap; ++i) {
        if (records[i].status != 1) continue;

        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(i)));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString::number(records[i].phone)));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(records[i].name));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(records[i].address));
    }
}



bool SendersDialog::validatePhone(const QString& phone) const
{
    QRegularExpression re("^7\\d{10}$");
    return re.match(phone).hasMatch();
}

long long SendersDialog::getPhoneKey(const unsigned long long& phone) const
{
    if (phone == 0) return 0;
    
    QString phoneStr = QString::number(phone);
    QString digitsOnly = phoneStr;
    digitsOnly.remove(QRegularExpression("[^0-9]"));
    if (digitsOnly.length() == 11 && digitsOnly.startsWith('7')) {
        return digitsOnly.right(10).toLongLong();
    }
    if (digitsOnly.length() == 10) {
        return digitsOnly.toLongLong();
    }
    return static_cast<long long>(phone % 10000000000LL);
}


static bool isValidRuFio(const QString &fio)
{
    static const QRegularExpression re("^[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+\\s[А-ЯЁ][а-яё]+$");
    return re.match(fio).hasMatch();
}

void SendersDialog::on_Add_clicked()
{
    QString phone = ui->lineEditPhone->text();
    QString name = ui->lineEditName->text();
    QString address = ui->lineEditAdres->text();

    if (phone.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Ошибка в поле 'Телефон': должен быть в формате 79001234567");
        return;
    }
    if (name.trimmed().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Ошибка в поле 'ФИО отправителя': должно состоять из трёх слов, только русские буквы, первая буква каждого слова — заглавная");
        return;
    }


    QRegularExpression reAddr("^г\\.\\s*\\p{L}[\\p{L}\\- ]+,\\s*ул\\.\\s*\\p{L}[\\p{L}\\- ]+,\\s*д\\.\\s*\\d+\\s*[\\p{L}]?$",
                               QRegularExpression::UseUnicodePropertiesOption | QRegularExpression::CaseInsensitiveOption);
    if (!reAddr.match(address).hasMatch()) {
        QMessageBox::warning(this, "Ошибка", "Адрес должен быть в формате:\nг. Город, ул. Улица, д. 10А");
        return;
    }
    if (!validatePhone(phone)) {
        QMessageBox::warning(this, "Ошибка", "Телефон должен быть в формате 79001234567");
        return;
    }
    if (!isValidRuFio(name)) {
        QMessageBox::warning(this, "Ошибка", "ФИО отправителя должно состоять из трёх слов, русские буквы, первая буква заглавная");
        return;
    }
    bool ok;
    unsigned long long phoneNumber = phone.toULongLong(&ok);
    if (!ok || phoneNumber == 0) {
        QMessageBox::warning(this, "Ошибка", "Некорректный номер телефона!");
        return;
    }

    SenderRecord rec;
    rec.phone = phoneNumber;
    rec.name = name;
    rec.address = address;
    rec.key = getPhoneKey(phoneNumber);
    rec.status = 1;

    auto [dupIdx, _dupSteps] = hashTable.findRecord(rec.key);
    if (dupIdx != -1) {
        QMessageBox::warning(this, "Ошибка", "Отправитель с таким номером уже существует!");
        return;
    }


    LinkedList<size_t> visitedIndices;
    size_t primary = hashTable.midSquareHash(rec.key);
    visitedIndices.push_back(primary);
    long long midVal = hashTable.midSquareValue(rec.key);
    size_t attempt = 0;
    size_t index = primary;
    SenderRecord *tbl = hashTable.getTable();
    size_t cap = hashTable.getCapacity();
    while (tbl[index].status == 1) {
        attempt++;
        index = hashTable.secondaryHash(primary, attempt);
        visitedIndices.push_back(index);
        if (attempt >= cap) break;
    }

    if (!hashTable.addRecord(rec)) {
         QMessageBox::warning(this, "Ошибка", "Таблица заполнена — измените размер вручную через меню.");
         return;
    }

    QStringList idxStr;
    idxStr << QString::number(midVal);
    for (int i = 0; i < visitedIndices.size(); ++i) {
        idxStr << QString::number(visitedIndices.at(i));
    }

    auto squareToString = [](long long key) -> QString {
        unsigned __int128 num = static_cast<unsigned __int128>(std::llabs(key));
        unsigned __int128 sq  = num * num;
        if (sq == 0) return "0";
        std::string s;
        while (sq > 0) {
            int d = static_cast<int>(sq % 10);
            s.push_back(static_cast<char>('0' + d));
            sq /= 10;
        }
        std::reverse(s.begin(), s.end());
        return QString::fromStdString(s);
    };

    QString squareStr = squareToString(rec.key);
    updateDebugText(QString("Полный квадрат = %1; Середина квадрата = %2; Хеши для %3 : %4")
                    .arg(squareStr)
                    .arg(midVal)
                    .arg(phone)
                    .arg(idxStr.join(" -> ")));
    clearInputFields();
    updateDebugText("Добавлена новая запись: " + phone + ", " + name);
    refreshTableWidget();
    
    changesMade = true;
}

void SendersDialog::on_Delete_clicked()
{
    deleteRowSelection();
}

void SendersDialog::on_tableWidget_itemSelectionChanged()
{
    QList<QTableWidgetItem*> selectedItems = ui->tableWidget->selectedItems();
    if (!selectedItems.isEmpty()) {
        int row = selectedItems.first()->row();
        ui->lineEditPhone->setText(ui->tableWidget->item(row, 1)->text());
        ui->lineEditName->setText(ui->tableWidget->item(row, 2)->text());
        ui->lineEditAdres->setText(ui->tableWidget->item(row, 3)->text());
    }
}

void SendersDialog::addNewEntry()
{

    hashTable.resize(10);
    clearInputFields();
    refreshTableWidget();
    updateDebugText("Создана новая таблица на 10 слотов");
    changesMade = false;
    ui->lineEditPhone->setFocus();
}

void SendersDialog::deleteRowSelection()
{
    QList<QTableWidgetItem*> sel = ui->tableWidget->selectedItems();
    if (sel.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Выберите запись для удаления");
        return;
    }
    int row = sel.first()->row();
    QString phoneStr = ui->tableWidget->item(row, 1)->text();
    QString name  = ui->tableWidget->item(row, 2)->text();

    bool ok;
    unsigned long long phone = phoneStr.toULongLong(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Ошибка", "Некорректный номер телефона!");
        return;
    }

    long long key = getPhoneKey(phone);
    if (!hashTable.removeRecord(name, key)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось удалить запись!");
        return;
    }

    MainWindow* mw = qobject_cast<MainWindow*>(parentWidget());
    if (mw) {
        mw->cascadeDeletePackages(phoneStr);
    }
    updateDebugText("Удалена запись: " + phoneStr);
    refreshTableWidget();
    changesMade = true;
}

void SendersDialog::deleteSelectedEntry()
{
    Deleteform dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    QString phoneStr = dlg.getPhone();
    bool ok;
    unsigned long long phone = phoneStr.toULongLong(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Ошибка", "Некорректный номер телефона!");
        return;
    }

    long long key = getPhoneKey(phone);
    auto [idx, _] = hashTable.findRecord(key);
    if (idx == -1) {
        QMessageBox::warning(this, "Ошибка", "Такого отправителя нет!");
        return;
    }
    SenderRecord rec = hashTable.getRecord(static_cast<size_t>(idx));
    if (!hashTable.removeRecord(rec.name, key)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось удалить запись!");
        return;
    }

    MainWindow* mw = qobject_cast<MainWindow*>(parentWidget());
    if (mw) {
        mw->cascadeDeletePackages(phoneStr);
    }
    updateDebugText("Удалена запись: " + phoneStr);
    refreshTableWidget();
    changesMade = true;
}



void SendersDialog::saveToFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи");
        return;
    }
    QTextStream out(&file);
    SenderRecord* records = hashTable.getTable();
    size_t cap = hashTable.getCapacity();
    for (size_t i = 0; i < cap; ++i) {
        if (records[i].status == 1) {
            out << records[i].phone << "\t" << records[i].name << "\t" << records[i].address << "\n";
        }
    }
    file.close();
    updateDebugText("Данные сохранены в файл: " + fileName);
    changesMade = false;
}

void SendersDialog::loadFromFile(const QString &fileName)
{
    updateDebugText(QString("Попытка открыть файл: %1").arg(fileName));
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        updateDebugText(QString("Ошибка открытия файла: %1").arg(fileName));
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для чтения");
        return;
    }
    updateDebugText(QString("Файл успешно открыт: %1").arg(fileName));
    hashTable.clear();
    QTextStream in(&file);
    int lineNum = 0;
    int validCount = 0;
    int invalidCount = 0;
    int noSpaceCount = 0;
    int totalLines = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        ++lineNum;
        if (line.isEmpty()) continue;
        ++totalLines;


        QStringList fields = line.split("\t");
        if (fields.size() != 3) {
            updateDebugText(QString("Строка %1: неверный формат — пропущено").arg(lineNum));
            ++invalidCount;
            continue;
        }

        QString phone = fields[0].trimmed();
        QString name = fields[1].trimmed();
        QString address = fields[2].trimmed();

        if (!validatePhone(phone)) {
            updateDebugText(QString("Строка %1: некорректный телефон '%2' — пропущено").arg(lineNum).arg(phone));
            ++invalidCount;
            continue;
        }
        if (!isValidRuFio(name)) {
            updateDebugText(QString("Строка %1: некорректное ФИО '%2' — пропущено").arg(lineNum).arg(name));
            ++invalidCount;
            continue;
        }

        {
            QRegularExpression reAddr("^г\\.\\s*\\p{L}[\\p{L}\\- ]+,\\s*ул\\.\\s*\\p{L}[\\p{L}\\- ]+,\\s*д\\.\\s*\\d+\\s*[\\p{L}]?$",
                                       QRegularExpression::UseUnicodePropertiesOption | QRegularExpression::CaseInsensitiveOption);
            if (!reAddr.match(address).hasMatch()) {
                updateDebugText(QString("Строка %1: некорректный адрес '%2' — пропущено").arg(lineNum).arg(address));
                ++invalidCount;
                continue;
            }
        }

        bool ok;
        unsigned long long phoneNumber = phone.toULongLong(&ok);
        if (!ok || phoneNumber == 0) {
            updateDebugText(QString("Строка %1: некорректный номер телефона '%2' — пропущено").arg(lineNum).arg(phone));
            ++invalidCount;
            continue;
        }

        SenderRecord rec;
        rec.phone = phoneNumber;
        rec.name = name;
        rec.address = address;
        rec.key = getPhoneKey(phoneNumber);
        rec.status = 1;



        auto [dupIdx, _dupSteps] = hashTable.findRecord(rec.key);
        if (dupIdx != -1) {
            updateDebugText(QString("Строка %1: %2 уже есть — пропущено как дубликат")
                            .arg(lineNum)
                            .arg(phone));
            ++invalidCount;
            continue;
        }

        LinkedList<size_t> visitedIndices;
        size_t primary = hashTable.midSquareHash(rec.key);
        visitedIndices.push_back(primary);
        long long midVal = hashTable.midSquareValue(rec.key);
        size_t attempt = 0;
        size_t index = primary;
        SenderRecord *tbl = hashTable.getTable();
        size_t cap = hashTable.getCapacity();
        while (tbl[index].status == 1) {
            attempt++;
            index = hashTable.secondaryHash(primary, attempt);
            visitedIndices.push_back(index);
            if (attempt >= cap) break;
        }

        bool inserted = hashTable.addRecord(rec);

        if (inserted) {
            QStringList idxStr;
            idxStr << QString::number(midVal);
            for (int i = 0; i < visitedIndices.size(); ++i) {
                idxStr << QString::number(visitedIndices.at(i));
            }


            size_t finalIdx = visitedIndices.at(visitedIndices.size() - 1);
            updateDebugText(QString("[hash=%1] Строка %2: %3 | %4 | %5 — добавлено")
                                .arg(finalIdx)
                                .arg(lineNum)
                                .arg(phone)
                                .arg(name)
                                .arg(address));


            auto squareToString = [](long long key) -> QString {
                unsigned __int128 num = static_cast<unsigned __int128>(std::llabs(key));
                unsigned __int128 sq  = num * num;
                if (sq == 0) return "0";
                std::string s;
                while (sq > 0) {
                    int d = static_cast<int>(sq % 10);
                    s.push_back(static_cast<char>('0' + d));
                    sq /= 10;
                }
                std::reverse(s.begin(), s.end());
                return QString::fromStdString(s);
            };

            QString squareStr = squareToString(rec.key);

            updateDebugText(QString("Полный квадрат = %1; Середина квадрата = %2; Хеши для %3 : %4")
                            .arg(squareStr)
                            .arg(midVal)
                            .arg(phone)
                            .arg(idxStr.join(" -> ")));
            ++validCount;
        } else {
            updateDebugText(QString("Строка %1 не была записана - нет мест в таблице").arg(lineNum));
            ++noSpaceCount;
        }
    }

    file.close();
    refreshTableWidget();
    changesMade = false;

    updateDebugText(QString("Всего строк в файле: %1").arg(totalLines));
    updateDebugText(QString("Загружено %1 валидных записей, пропущено %2, не записано из-за нехватки мест: %3")
                        .arg(validCount)
                        .arg(invalidCount)
                        .arg(noSpaceCount));
}

void SendersDialog::updateDebugText(const QString &message)
{
    ui->debugText->appendPlainText(QDateTime::currentDateTime().toString("hh:mm:ss") + ": " + message);
}

void SendersDialog::clearInputFields()
{
    ui->lineEditPhone->clear();
    ui->lineEditName->clear();
    ui->lineEditAdres->clear();
}



void SendersDialog::resizeHashTable(size_t newSize)
{
    hashTable.resize(newSize);
    updateDebugText(QString("Размер хеш-таблицы изменён на %1. Содержимое очищено.").arg(newSize));
    refreshTableWidget();
}







void SendersDialog::applyPhoneSearch(const unsigned long long &phone)
{
    filterByPhone(phone);

    int visibleRows = 0;
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        if (!ui->tableWidget->isRowHidden(row)) ++visibleRows;
    }

    if (visibleRows == 0) {
        QMessageBox::information(this, "Поиск", "Такого отправителя нет!");
        updateDebugText("Поиск не дал результатов: " + QString::number(phone));
    } else {
        updateDebugText(QString("Фильтр по телефону: '%1', найдено %2 записей").arg(phone).arg(visibleRows));
    }
}

void SendersDialog::filterByPhone(const unsigned long long &phoneFilter)
{
    if (phoneFilter == 0) {
        for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
            ui->tableWidget->setRowHidden(row, false);
        }
        return;
    }

    QString phoneFilterStr = QString::number(phoneFilter);
    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        QString currentPhone = ui->tableWidget->item(row, 1)->text();
        bool match = (currentPhone == phoneFilterStr);
        ui->tableWidget->setRowHidden(row, !match);
    }
}


void SendersDialog::closeEvent(QCloseEvent *event)
{
    if (!changesMade) {
        event->accept();
        return;
    }

    QMessageBox::StandardButton reply = QMessageBox::question(this,
                                    "Несохранённые изменения",
                                    "У вас есть несохранённые изменения. Сохранить перед выходом?",
                                    QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);

    if (reply == QMessageBox::Yes) {
        QString fileName = QFileDialog::getSaveFileName(this,
                            "Сохранить файл",
                            "",
                            "Текстовые файлы (*.txt);;Все файлы (*)");
        if (!fileName.isEmpty()) {
            saveToFile(fileName);
            event->accept();
        } else {
            updateDebugText("Операция отменена пользователем.");
            QMessageBox::information(this, "Отмена", "Операция отменена пользователем.");
            event->ignore();
        }
    } else if (reply == QMessageBox::No) {
        updateDebugText("Операция отменена пользователем.");
        event->accept();
    } else {
        updateDebugText("Операция отменена пользователем.");
        event->ignore();
    }
}


void SendersDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    refreshTableWidget();

    for (int row = 0; row < ui->tableWidget->rowCount(); ++row) {
        ui->tableWidget->setRowHidden(row, false);
    }
}
