#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QFileDialog>
#include "findsenders.h"
#include <QInputDialog>
#include <QLineEdit>
#include "package.h"
#include <QStandardItemModel>
#include <QMap>
#include <QLocale>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QDir>
#include "categorytree.h"
#include "linkedlist.h"
#include <QRegularExpression>
#include "findres.h"
#include <QHash>
#include "hashtable.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , sendersDialog(nullptr)
    , packageDialog(nullptr)
{
    ui->setupUi(this);


    connect(ui->Show,    &QAction::triggered, this, &MainWindow::showSenders);
    connect(ui->Add,     &QAction::triggered, this, &MainWindow::addSender);
    connect(ui->Delete,  &QAction::triggered, this, &MainWindow::deleteSender);
    connect(ui->Save,    &QAction::triggered, this, &MainWindow::saveSenders);
    connect(ui->Open,    &QAction::triggered, this, &MainWindow::openSenders);
    connect(ui->Find,    &QAction::triggered, this, &MainWindow::findSender);
    connect(ui->action_2, &QAction::triggered, this, &MainWindow::setHashTableSize);


    connect(ui->Show_2,   &QAction::triggered, this, &MainWindow::showPackages);
    connect(ui->Add_2,    &QAction::triggered, this, &MainWindow::addPackageEntry);
    connect(ui->Delete_2, &QAction::triggered, this, &MainWindow::deletePackageEntry);
    connect(ui->Save_2,   &QAction::triggered, this, &MainWindow::savePackages);
    connect(ui->Open_2,   &QAction::triggered, this, &MainWindow::openPackages);
    connect(ui->Find_2,   &QAction::triggered, this, &MainWindow::findPackageReceiver);


    connect(ui->SaveRes, &QAction::triggered, this, &MainWindow::saveCategories);
    connect(ui->Find_res, &QAction::triggered, this, &MainWindow::findCategory);
}

MainWindow::~MainWindow()
{
    delete ui;
    if (sendersDialog) {
        delete sendersDialog;
    }
    if (packageDialog) {
        delete packageDialog;
    }
}


void MainWindow::showSenders()
{
    if (!sendersDialog) {
        sendersDialog = new SendersDialog(this);

        connect(sendersDialog, &QObject::destroyed, this, [this]() { sendersDialog = nullptr; });
    }
    sendersDialog->show();
}

void MainWindow::addSender()
{
    if (!sendersDialog) {
        sendersDialog = new SendersDialog(this);
        connect(sendersDialog, &QObject::destroyed, this, [this]() { sendersDialog = nullptr; });
    }
    sendersDialog->show();
    sendersDialog->addNewEntry();
}

void MainWindow::deleteSender()
{
    if (sendersDialog) {
        sendersDialog->show();
        sendersDialog->deleteSelectedEntry();
    }
}

void MainWindow::saveSenders()
{
    if (sendersDialog) {
        QString fileName = QFileDialog::getSaveFileName(this,
                                                        tr("Сохранить данные"), "",
                                                        tr("Все файлы (*);;Текстовые файлы (*.txt)"));

        if (!fileName.isEmpty()) {
            sendersDialog->saveToFile(fileName);
        }
    }
}

void MainWindow::openSenders()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть данные"), "",
                                                    tr("Все файлы (*);;Текстовые файлы (*.txt)"));

    if (!fileName.isEmpty()) {
        if (!sendersDialog) {
            sendersDialog = new SendersDialog(this);
            connect(sendersDialog, &QObject::destroyed, this, [this]() { sendersDialog = nullptr; });
        }
        sendersDialog->loadFromFile(fileName);
        sendersDialog->show();
        ensureConsistency();
    }
}

void MainWindow::findSender()
{
    if (!sendersDialog) {
        sendersDialog = new SendersDialog(this);
        connect(sendersDialog, &QObject::destroyed, this, [this]() { sendersDialog = nullptr; });
    }
    FindSendersDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        QString phoneStr = dlg.getSearchText();
        bool ok;
        unsigned long long phone = phoneStr.toULongLong(&ok);
        if (ok && phone > 0) {
            sendersDialog->show();
            sendersDialog->applyPhoneSearch(phone);
        }
    }
}

void MainWindow::setHashTableSize()
{
    bool ok;
    int newSize = QInputDialog::getInt(this, tr("Размер хеш-таблицы"), tr("Введите новый размер ( >0 ):"), 10, 1, 10000, 1, &ok);
    if (ok) {
        if (!sendersDialog) {
            sendersDialog = new SendersDialog(this);
            connect(sendersDialog, &QObject::destroyed, this, [this]() { sendersDialog = nullptr; });
        }
        sendersDialog->resizeHashTable(static_cast<size_t>(newSize));
        sendersDialog->show();
    }
}


void MainWindow::showPackages()
{
    if (!packageDialog) {
        packageDialog = new PackageDialog(this);
    }
    packageDialog->show();
}

void MainWindow::addPackageEntry()
{
    if (!packageDialog) {
        packageDialog = new PackageDialog(this);
    }
    packageDialog->show();
    packageDialog->beginNewEntry();
}

void MainWindow::deletePackageEntry()
{
    if (packageDialog) {
        packageDialog->show();
        packageDialog->deleteSelectedEntry();
    }
}

void MainWindow::savePackages()
{
    if (packageDialog) {
        QString fileName = QFileDialog::getSaveFileName(this,
                                                        tr("Сохранить данные"), "",
                                                        tr("Все файлы (*);;Текстовые файлы (*.txt)"));

        if (!fileName.isEmpty()) {
            packageDialog->saveToFile(fileName);
        }
    }
}

void MainWindow::openPackages()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть данные"), "",
                                                    tr("Все файлы (*);;Текстовые файлы (*.txt)"));

    if (!fileName.isEmpty()) {
        if (!packageDialog) {
            packageDialog = new PackageDialog(this);
        }
        packageDialog->loadFromFile(fileName);
        packageDialog->show();
        ensureConsistency();
    }
}

void MainWindow::findPackageReceiver()
{
    if (!packageDialog) {
        packageDialog = new PackageDialog(this);
    }

    FindSendersDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        QString phoneStr = dlg.getSearchText();
        bool ok;
        unsigned long long phone = phoneStr.toULongLong(&ok);
        if (ok) {
            packageDialog->applyPhoneFilter(phone);
            packageDialog->show();
        }
    }
}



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

void MainWindow::showCategories()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    tr("Открыть данные категорий"), "",
                                                    tr("Все файлы (*);;Текстовые файлы (*.txt)"));

    if (fileName.isEmpty()) return;

    categoryTree.clear();

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось открыть файл для чтения"));
        return;
    }

    QTextStream in(&file);

    int totalLines = 0, loaded = 0, skipped = 0;

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;
        ++totalLines;

        QString phone;
        QString sender;
        QString address;
        QString receiver;
        QString weightStr;
        QString dateStr;


        QChar delim = '\0';
        if (line.contains('\t')) delim = '\t';
        else if (line.contains(';')) delim = ';';
        else if (line.contains('|')) delim = '|';

        if (delim != '\0') {
            QStringList parts = line.split(delim);
            if (parts.size() == 6) {
                phone     = parts.at(0).trimmed();
                sender    = parts.at(1).trimmed();
                address   = parts.at(2).trimmed();
                receiver  = parts.at(3).trimmed();
                weightStr = parts.at(4).trimmed();
                dateStr   = parts.at(5).trimmed();
            } else if (parts.size() == 3) {

                sender    = parts.at(0).trimmed();
                weightStr = parts.at(1).trimmed();
                dateStr   = parts.at(2).trimmed();
            } else {
                ++skipped;
                continue;
            }
        } else {

            QStringList tokens = line.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
            if (tokens.size() < 5) { ++skipped; continue; }
            int n = tokens.size();
            dateStr = tokens.at(n-3) + " " + tokens.at(n-2) + " " + tokens.at(n-1);
            weightStr = tokens.at(n-4);
            QStringList fioTokens;
            for (int i = 0; i < n-4; ++i) fioTokens << tokens.at(i);
            sender = fioTokens.join(" ");
        }

        bool okWeight = false;
        weightStr.replace(',', '.');
        double weight = weightStr.toDouble(&okWeight);
        if (!okWeight || weight <= 0) { ++skipped; continue; }

        QDate date = parseRuDate(dateStr);
        if (!date.isValid()) { ++skipped; continue; }


        if (phone.isEmpty()) {
            phone = QString("7999%1").arg(totalLines,6,10,QChar('0'));
        }

        CategoryRecord rec{ phone, sender, address, receiver, weight, date };
        if (!categoryTree.insert(rec)) { ++skipped; continue; }

        ++loaded;
    }

    file.close();


    LinkedList<CategoryRecord> all = categoryTree.allRecords();
    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()
                                              << tr("Телефон")
                                              << tr("Отправитель")
                                              << tr("Адрес")
                                              << tr("Получатель")
                                              << tr("Вес")
                                              << tr("Дата"));
    ui->tableWidget->setRowCount(all.size());
    for (int row = 0; row < all.size(); ++row) {
        const auto &r = all.at(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(r.phone));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(r.sender));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(r.address));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(r.receiver));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(QString::number(r.weight)));
        ui->tableWidget->setItem(row, 5, new QTableWidgetItem(ruLoc.toString(r.date, "dd MMM yyyy")));
    }


    QStandardItemModel *model = new QStandardItemModel(ui->treeViewRes);
    model->setHorizontalHeaderLabels(QStringList() << tr("Дата") << tr("Информация"));
    

    LinkedList<QDate> uniqueDates;
    for (const auto &r : all) {
        bool dateExists = false;
        for (int i = 0; i < uniqueDates.size(); ++i) {
            if (uniqueDates.at(i) == r.date) {
                dateExists = true;
                break;
            }
        }
        if (!dateExists) {
            uniqueDates.push_back(r.date);
        }
    }
    
    for (int i = 0; i < uniqueDates.size(); ++i) {
        QDate date = uniqueDates.at(i);
        QStandardItem *dateItem = new QStandardItem(ruLoc.toString(date, "dd MMM yyyy"));
        
        for (const auto &rec : all) {
            if (rec.date == date) {
                QString childStr = QString("%1 (%2) — %3 кг, %4")
                                       .arg(rec.sender)
                                       .arg(rec.phone)
                                       .arg(rec.weight, 0,'f',2)
                                       .arg(rec.receiver);
                dateItem->appendRow(new QStandardItem(childStr));
            }
        }
        model->appendRow(dateItem);
    }
    ui->treeViewRes->setModel(model);
    ui->treeViewRes->expandAll();


    ui->plainTextEditRes->clear();
    ui->plainTextEditRes->appendPlainText(tr("Файл: %1").arg(fileName));
    ui->plainTextEditRes->appendPlainText(tr("Всего строк: %1, загружено: %2, пропущено: %3").arg(totalLines).arg(loaded).arg(skipped));
    ui->plainTextEditRes->appendPlainText("\n---- Дерево ----");
    ui->plainTextEditRes->appendPlainText(categoryTree.debugString());


    ui->tabWidgetRes->setCurrentWidget(ui->DebugRes);
}

void MainWindow::findCategory()
{

    if (!sendersDialog || !packageDialog || !hasAnySenders() || packageDialog->getPackageTree().allRecords().isEmpty()) {
        QMessageBox::warning(this,
                             tr("Ошибка"),
                             tr("Справочники отправителей и/или посылок пусты. Загрузите или введите данные перед формированием отчёта."));
        return;
    }


    FindRes dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;


    const QDate   targetDate   = dlg.getDate();
    const double  targetWeight = dlg.getWeight();
    const QString targetFio    = dlg.getSenderFio();


    const HashTable &ht = sendersDialog->getHashTable();
    QHash<QString, QString> phoneToName;
    QHash<QString, QString> phoneToAddress;
    const SenderRecord *tbl = ht.getTable();
    size_t cap = ht.getCapacity();
    for (size_t i = 0; i < cap; ++i) {
        if (tbl[i].status == 1) {
            QString phoneStr = QString::number(tbl[i].phone);
            phoneToName.insert(phoneStr, tbl[i].name);
            phoneToAddress.insert(phoneStr, tbl[i].address);
        }
    }


    bool fioFound = false;
    for (auto it = phoneToName.constBegin(); it != phoneToName.constEnd(); ++it) {
        if (it.value().compare(targetFio, Qt::CaseInsensitive) == 0) {
            fioFound = true;
            break;
        }
    }
    if (!fioFound) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Отправитель с таким ФИО не найден в справочнике отправителей. Отчёт не сформирован."));
        return;
    }


    const PackageTree &pt = packageDialog->getPackageTree();
    LinkedList<PackageRecord> pkgs = pt.allRecords();

    categoryTree.clear();

    int matches = 0;
    const double eps = 1e-6;
    for (const auto &p : pkgs) {
        if (p.date != targetDate) continue;
        if (std::fabs(p.weight - targetWeight) > eps) continue;
        QString phoneStr = QString::number(p.phone);
        QString senderName = phoneToName.value(phoneStr);
        if (!senderName.isEmpty() && senderName.compare(targetFio, Qt::CaseInsensitive) == 0) {
            CategoryRecord rec{ phoneStr,
                                senderName,
                                phoneToAddress.value(phoneStr),
                                p.receiver,
                                p.weight,
                                p.date };
            if (categoryTree.insert(rec)) ++matches;
        }
    }

    if (matches == 0) {
        QMessageBox::information(this, tr("Результат"), tr("Записи не найдены"));
        return;
    }


    updateCategoriesView();


    if (ui->tabWidgetRes) {
        ui->tabWidgetRes->setCurrentWidget(ui->DataRes);
    }
}

void MainWindow::updateCategoriesView()
{
    LinkedList<CategoryRecord> all = categoryTree.allRecords();

    ui->tableWidget->setColumnCount(6);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()
                                              << tr("Телефон")
                                              << tr("Отправитель")
                                              << tr("Адрес")
                                              << tr("Получатель")
                                              << tr("Вес")
                                              << tr("Дата"));
    ui->tableWidget->setRowCount(all.size());
    for (int row = 0; row < all.size(); ++row) {
        const auto &r = all.at(row);
        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(r.phone));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(r.sender));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(r.address));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(r.receiver));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(QString::number(r.weight, 'f', 2)));
        ui->tableWidget->setItem(row, 5, new QTableWidgetItem(ruLoc.toString(r.date, "dd MMM yyyy")));
    }


    QStandardItemModel *model = new QStandardItemModel(ui->treeViewRes);
    model->setHorizontalHeaderLabels(QStringList() << tr("Дата") << tr("Информация"));
    

    LinkedList<QDate> uniqueDates;
    for (const auto &r : all) {
        bool dateExists = false;
        for (int i = 0; i < uniqueDates.size(); ++i) {
            if (uniqueDates.at(i) == r.date) {
                dateExists = true;
                break;
            }
        }
        if (!dateExists) {
            uniqueDates.push_back(r.date);
        }
    }
    
    for (int i = 0; i < uniqueDates.size(); ++i) {
        QDate date = uniqueDates.at(i);
        QStandardItem *dateItem = new QStandardItem(ruLoc.toString(date, "dd MMM yyyy"));
        
        for (const auto &rec : all) {
            if (rec.date == date) {
                QString childStr = QString("%1 (%2) — %3 кг, %4")
                                       .arg(rec.sender)
                                       .arg(rec.phone)
                                       .arg(rec.weight, 0,'f',2)
                                       .arg(rec.receiver);
                dateItem->appendRow(new QStandardItem(childStr));
            }
        }
        model->appendRow(dateItem);
    }
    ui->treeViewRes->setModel(model);
    ui->treeViewRes->expandAll();


    ui->plainTextEditRes->appendPlainText("\n---- Текущее дерево ----");
    ui->plainTextEditRes->appendPlainText(categoryTree.debugString());
}

void MainWindow::addCategoryEntry()
{

    bool ok;
    QString sender = QInputDialog::getText(this, tr("ФИО отправителя"), tr("Введите ФИО отправителя:"), QLineEdit::Normal, "", &ok);
    if (!ok || sender.trimmed().isEmpty()) return;


    double weight = QInputDialog::getDouble(this, tr("Вес посылки"), tr("Введите вес (кг):"), 1.0, 0.001, 100000, 3, &ok);
    if (!ok || weight <= 0) return;


    QString dateStr = QInputDialog::getText(this, tr("Дата отправки"), tr("Введите дату (dd MMM yyyy):"), QLineEdit::Normal, "", &ok);
    if (!ok || dateStr.trimmed().isEmpty()) return;

    QDate date = parseRuDate(dateStr);
    if (!date.isValid()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Некорректная дата. Формат: 12 янв 2024"));
        return;
    }

            CategoryRecord rec{ "", sender.trimmed(), "", "", weight, date };
    if (!categoryTree.insert(rec)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Дублирующая запись"));
        return;
    }

    ui->plainTextEditRes->appendPlainText(QDateTime::currentDateTime().toString("hh:mm:ss") + tr(" — Запись добавлена"));

    updateCategoriesView();


    ui->tabWidgetRes->setCurrentWidget(ui->DataRes);
}

void MainWindow::saveCategories()
{
    if (categoryTree.allRecords().isEmpty()) {
        QMessageBox::information(this, tr("Сохранение"), tr("Нет данных для сохранения"));
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this,
                                                    tr("Сохранить данные"),
                                                    QDir::homePath(),
                                                    tr("Текстовые файлы (*.txt);;Все файлы (*)"));
    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Не удалось открыть файл для записи"));
        return;
    }

    QTextStream out(&file);
    const LinkedList<CategoryRecord> recs = categoryTree.allRecords();
    for (const auto &r : recs) {
        out << r.phone << '\t'
            << r.sender << '\t'
            << r.address << '\t'
            << r.receiver << '\t'
            << QString::number(r.weight, 'f', 2) << '\t'
            << ruLoc.toString(r.date, "dd MMM yyyy") << "\n";
    }
    file.close();

    ui->plainTextEditRes->appendPlainText(QDateTime::currentDateTime().toString("hh:mm:ss") + ": " +
                                          tr("Сохранено %1 записей в файл %2").arg(recs.size()).arg(fileName));
}

bool MainWindow::hasSender(const QString& phone) const {
    if (!sendersDialog) return false;
    const HashTable& ht = sendersDialog->getHashTable();
    bool ok;
    unsigned long long phoneNumber = phone.toULongLong(&ok);
    if (!ok || phoneNumber == 0) return false;
    long long key = ht.extractKey(phoneNumber);
    auto [idx, _] = ht.findRecord(key);
    if (idx == -1) return false;
    const SenderRecord rec = ht.getRecord(static_cast<size_t>(idx));
    return rec.status == 1;
}

bool MainWindow::hasAnySenders() const {
    if (!sendersDialog) return false;
    const HashTable& ht = sendersDialog->getHashTable();
    return ht.getOccupiedCount() > 0;
}

void MainWindow::ensureConsistency() {
    if (!packageDialog || !sendersDialog) return;
    const HashTable& ht = sendersDialog->getHashTable();
    PackageTree& pt = const_cast<PackageTree&>(packageDialog->getPackageTree());
    LinkedList<PackageRecord> all = pt.allRecords();
    bool needsRefresh = false;
    for (const auto& p : all) {
        long long key = ht.extractKey(p.phone);
        auto [idx, _] = ht.findRecord(key);
        if (idx == -1 || ht.getRecord(static_cast<size_t>(idx)).status != 1) {
            pt.remove(PackageRecord{p.phone, p.receiver, p.weight, p.date});
            needsRefresh = true;
        }
    }
    if (needsRefresh) {
        packageDialog->refreshTableWidget();
    }
}

void MainWindow::cascadeDeletePackages(const QString& phone) {
    if (packageDialog) {
        bool ok;
        unsigned long long phoneNumber = phone.toULongLong(&ok);
        if (ok) {
            packageDialog->removeAllByPhone(phoneNumber);
        }
    }
}
