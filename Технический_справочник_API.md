# Технический справочник API проекта
## Полный список функций, переменных и их назначение

---

## 📋 ОГЛАВЛЕНИЕ

1. [Структуры данных](#1-структуры-данных)
2. [Хеш-таблица (HashTable)](#2-хеш-таблица-hashtable)
3. [Дерево посылок (PackageTree)](#3-дерево-посылок-packagetree)
4. [Дерево категорий (CategoryTree)](#4-дерево-категорий-categorytree)
5. [Связанный список (LinkedList)](#5-связанный-список-linkedlist)
6. [Главное окно (MainWindow)](#6-главное-окно-mainwindow)
7. [Диалог отправителей (SendersDialog)](#7-диалог-отправителей-sendersdialog)
8. [Диалог посылок (PackageDialog)](#8-диалог-посылок-packagedialog)
9. [Поиск отправителей (FindSendersDialog)](#9-поиск-отправителей-findsendersdialog)
10. [Поиск результатов (FindRes)](#10-поиск-результатов-findres)
11. [Глобальные функции](#11-глобальные-функции)

---

## 1. СТРУКТУРЫ ДАННЫХ

### 1.1 SenderRecord
**Назначение**: Структура для хранения данных об отправителе

#### Поля:
- `QString phone` - Номер телефона отправителя (основной ключ)
- `QString name` - ФИО отправителя
- `QString address` - Адрес отправителя
- `long long key` - Числовой ключ, извлеченный из номера телефона
- `int status` - Статус записи (0=пустая, 1=занята, 2=удалена)

#### Конструктор:
- `SenderRecord()` - Инициализирует пустую запись

### 1.2 PackageRecord
**Назначение**: Структура для хранения данных о посылке

#### Поля:
- `QString phone` - Номер телефона отправителя
- `QString receiver` - ФИО получателя
- `double weight` - Вес посылки
- `QDate date` - Дата отправки

### 1.3 CategoryRecord
**Назначение**: Структура для хранения категоризованных данных

#### Поля:
- `QString phone` - Номер телефона отправителя
- `QString sender` - ФИО отправителя
- `QString address` - Адрес отправителя
- `QString receiver` - ФИО получателя
- `double weight` - Вес посылки
- `QDate date` - Дата отправки

### 1.4 Узлы для структур данных

#### ListNode (для PackageTree)
**Назначение**: Узел двусвязного списка посылок
- `PackageRecord data` - Данные посылки
- `ListNode *prev` - Указатель на предыдущий элемент
- `ListNode *next` - Указатель на следующий элемент
- `ListNode(const PackageRecord &rec)` - Конструктор

#### TreeNode (для PackageTree)
**Назначение**: Узел AVL-дерева посылок
- `QString phoneKey` - Ключ (номер телефона)
- `ListNode *listHead` - Указатель на начало списка посылок
- `int bf` - Баланс-фактор для AVL-дерева
- `TreeNode *left` - Указатель на левое поддерево
- `TreeNode *right` - Указатель на правое поддерево
- `TreeNode(const PackageRecord &rec)` - Конструктор

#### CatListNode (для CategoryTree)
**Назначение**: Узел двусвязного списка категорий
- `CategoryRecord data` - Данные категории
- `CatListNode *prev` - Указатель на предыдущий элемент
- `CatListNode *next` - Указатель на следующий элемент
- `CatListNode(const CategoryRecord &rec)` - Конструктор

#### CatTreeNode (для CategoryTree)
**Назначение**: Узел AVL-дерева категорий
- `QDate dateKey` - Ключ (дата)
- `CatListNode *listHead` - Указатель на начало списка записей
- `int bf` - Баланс-фактор для AVL-дерева
- `CatTreeNode *left` - Указатель на левое поддерево
- `CatTreeNode *right` - Указатель на правое поддерево
- `CatTreeNode(const CategoryRecord &rec)` - Конструктор

---

## 2. ХЕШ-ТАБЛИЦА (HashTable)

**Назначение**: Хранение и быстрый поиск отправителей с использованием хеширования

### 2.1 Переменные-члены (private)
- `SenderRecord* table` - Основная хеш-таблица
- `size_t capacity` - Размер таблицы
- `SenderRecord* compactArray` - Компактный массив занятых элементов
- `size_t compactSize` - Количество элементов в компактном массиве
- `size_t compactCapacity` - Размер компактного массива

### 2.2 Публичные методы

#### Конструкторы и деструкторы:
- `HashTable(size_t initialCapacity = 10)` - Конструктор с начальным размером
- `~HashTable()` - Деструктор
- `HashTable(const HashTable&) = delete` - Конструктор копирования запрещен
- `HashTable& operator=(const HashTable&) = delete` - Оператор присваивания запрещен

#### Основные операции:
- `bool addRecord(const SenderRecord& record)` - Добавление записи
  - **Параметры**: `record` - запись для добавления
  - **Возвращает**: true если успешно, false если ключ уже существует
  - **Назначение**: Добавляет запись в таблицу с проверкой дубликатов

- `std::pair<int, int> findRecord(long long key) const` - Поиск записи
  - **Параметры**: `key` - ключ для поиска
  - **Возвращает**: пара (индекс, количество попыток) или (-1, 0) если не найдено
  - **Назначение**: Находит запись по ключу, возвращает индекс и статистику

- `bool removeRecord(const QString& name, long long key)` - Удаление записи
  - **Параметры**: `name` - имя для дополнительной проверки, `key` - ключ
  - **Возвращает**: true если успешно удалено
  - **Назначение**: Удаляет запись из таблицы (помечает как удаленную)

- `void clear()` - Очистка таблицы
  - **Назначение**: Очищает всю таблицу и компактный массив

- `void resize(size_t newCapacity)` - Изменение размера
  - **Параметры**: `newCapacity` - новый размер таблицы
  - **Назначение**: Изменяет размер таблицы, очищает все данные

#### Получение информации:
- `size_t getCapacity() const` - Получение размера таблицы
- `size_t getOccupiedCount() const` - Получение количества занятых элементов
- `SenderRecord getRecord(size_t index) const` - Получение записи по индексу
- `SenderRecord* getTable() const` - Получение указателя на таблицу

#### Хеш-функции:
- `long long extractKey(const QString& phone) const` - Извлечение ключа из номера телефона
- `size_t midSquareHash(long long key) const` - Основная хеш-функция (Mid-Square)
- `long long midSquareValue(long long key) const` - Вспомогательная функция для Mid-Square
- `size_t secondaryHash(size_t hash, size_t attempt) const` - Вторичная хеш-функция

#### Работа с компактным массивом:
- `int indexOfInCompactArray(const SenderRecord& record) const` - Поиск в компактном массиве

### 2.3 Приватные методы
- `void resizeCompactArray(size_t newCapacity)` - Изменение размера компактного массива
- `void shrinkIfNeeded()` - Сжатие при необходимости
- `void expandIfNeeded()` - Расширение при необходимости
- `void addToCompactArray(const SenderRecord& record)` - Добавление в компактный массив
- `void removeFromCompactArrayByIndex(size_t index)` - Удаление из компактного массива по индексу
- `void removeFromCompactArray(const SenderRecord& record)` - Удаление из компактного массива

---

## 3. ДЕРЕВО ПОСЫЛОК (PackageTree)

**Назначение**: AVL-дерево для хранения посылок, группированных по номеру телефона

### 3.1 Переменные-члены (private)
- `TreeNode *root` - Корень дерева

### 3.2 Публичные методы

#### Конструкторы и деструкторы:
- `PackageTree() noexcept` - Конструктор по умолчанию
- `~PackageTree()` - Деструктор (вызывает clear())

#### Основные операции:
- `bool insert(const PackageRecord &rec)` - Добавление посылки
  - **Параметры**: `rec` - запись о посылке
  - **Возвращает**: true если успешно добавлено
  - **Назначение**: Добавляет посылку в дерево, группируя по номеру телефона

- `bool remove(const PackageRecord &rec)` - Удаление посылки
  - **Параметры**: `rec` - запись о посылке для удаления
  - **Возвращает**: true если успешно удалено
  - **Назначение**: Удаляет конкретную посылку из дерева

- `ListNode *find(const QString &phone) const` - Поиск посылок по телефону
  - **Параметры**: `phone` - номер телефона
  - **Возвращает**: указатель на начало списка посылок или nullptr
  - **Назначение**: Находит все посылки отправителя

- `void clear()` - Очистка дерева
  - **Назначение**: Удаляет все узлы дерева

- `bool removeAllByPhone(const QString& phone)` - Удаление всех посылок по телефону
  - **Параметры**: `phone` - номер телефона
  - **Возвращает**: true если что-то было удалено
  - **Назначение**: Удаляет все посылки конкретного отправителя

#### Получение данных:
- `LinkedList<PackageRecord> allRecords() const` - Получение всех записей
  - **Возвращает**: список всех посылок в дереве
  - **Назначение**: Собирает все посылки в единый список

- `LinkedList<PackageRecord> filterByReceiver(const QString &receiver) const` - Фильтрация по получателю
  - **Параметры**: `receiver` - имя получателя
  - **Возвращает**: список посылок для конкретного получателя
  - **Назначение**: Находит все посылки для определенного получателя

- `QString debugString() const` - Отладочная информация
  - **Возвращает**: строковое представление дерева
  - **Назначение**: Создает текстовое представление структуры дерева

### 3.3 Приватные методы

#### Рекурсивные операции:
- `bool insert(TreeNode *&node, const PackageRecord &rec, bool &heightInc)` - Рекурсивная вставка
- `bool remove(TreeNode *&node, const PackageRecord &rec, bool &heightDec)` - Рекурсивное удаление

#### AVL-балансировка:
- `void rotateLeft(TreeNode *&node)` - Левый поворот
- `void rotateRight(TreeNode *&node)` - Правый поворот  
- `TreeNode* balanceLeft(TreeNode* node, bool &heightIncreased)` - Балансировка слева
- `TreeNode* balanceRight(TreeNode* node, bool &heightIncreased)` - Балансировка справа

#### Работа со списками:
- `bool insertIntoList(ListNode *&head, const PackageRecord &rec)` - Вставка в список
- `bool removeFromList(ListNode *&head, const PackageRecord &rec)` - Удаление из списка

#### Вспомогательные:
- `void collect(TreeNode *node, LinkedList<PackageRecord> &out) const` - Сбор записей
- `void clear(TreeNode *node)` - Рекурсивная очистка

---

## 4. ДЕРЕВО КАТЕГОРИЙ (CategoryTree)

**Назначение**: AVL-дерево для категоризации посылок по датам

### 4.1 Переменные-члены (private)
- `CatTreeNode *root` - Корень дерева

### 4.2 Публичные методы

#### Конструкторы и деструкторы:
- `CategoryTree() noexcept` - Конструктор по умолчанию
- `~CategoryTree()` - Деструктор

#### Основные операции:
- `bool insert(const CategoryRecord &rec)` - Добавление записи
  - **Параметры**: `rec` - запись для категоризации
  - **Возвращает**: true если успешно добавлено
  - **Назначение**: Добавляет запись в дерево, группируя по дате

- `bool remove(const CategoryRecord &rec)` - Удаление записи
  - **Параметры**: `rec` - запись для удаления
  - **Возвращает**: true если успешно удалено
  - **Назначение**: Удаляет конкретную запись из дерева

- `CatListNode *find(const QDate &date) const` - Поиск по дате
  - **Параметры**: `date` - дата для поиска
  - **Возвращает**: указатель на начало списка записей или nullptr
  - **Назначение**: Находит все записи для определенной даты

- `void clear()` - Очистка дерева
  - **Назначение**: Удаляет все узлы дерева

#### Получение данных:
- `LinkedList<CategoryRecord> allRecords() const` - Получение всех записей
  - **Возвращает**: список всех категоризованных записей
  - **Назначение**: Собирает все записи в единый список

- `QString debugString() const` - Отладочная информация
  - **Возвращает**: строковое представление дерева
  - **Назначение**: Создает текстовое представление структуры дерева

### 4.3 Приватные методы

#### Рекурсивные операции:
- `bool insert(CatTreeNode *&node, const CategoryRecord &rec, bool &heightInc)` - Рекурсивная вставка
- `bool remove(CatTreeNode *&node, const CategoryRecord &rec, bool &heightDec)` - Рекурсивное удаление

#### AVL-балансировка:
- `void rotateLeft(CatTreeNode *&node)` - Левый поворот
- `void rotateRight(CatTreeNode *&node)` - Правый поворот
- `CatTreeNode* balanceLeft(CatTreeNode* node, bool &heightIncreased)` - Балансировка слева
- `CatTreeNode* balanceRight(CatTreeNode* node, bool &heightIncreased)` - Балансировка справа

#### Работа со списками:
- `bool insertIntoList(CatListNode *&head, const CategoryRecord &rec)` - Вставка в список
- `bool removeFromList(CatListNode *&head, const CategoryRecord &rec)` - Удаление из списка

#### Вспомогательные:
- `void collect(CatTreeNode *node, LinkedList<CategoryRecord> &out) const` - Сбор записей
- `void clear(CatTreeNode *node)` - Рекурсивная очистка

---

## 5. СВЯЗАННЫЙ СПИСОК (LinkedList<T>)

**Назначение**: Шаблонный класс двусвязного списка

### 5.1 Внутренние структуры

#### Node (private)
- `T data` - Данные элемента
- `Node *next` - Указатель на следующий элемент
- `Node *prev` - Указатель на предыдущий элемент
- `Node(const T &d)` - Конструктор

### 5.2 Переменные-члены (private)
- `Node *m_head` - Указатель на начало списка
- `Node *m_tail` - Указатель на конец списка
- `std::size_t m_size` - Размер списка

### 5.3 Публичные методы

#### Конструкторы и деструкторы:
- `LinkedList()` - Конструктор по умолчанию
- `LinkedList(const LinkedList &other)` - Конструктор копирования
- `LinkedList(LinkedList &&other) noexcept` - Конструктор перемещения
- `~LinkedList()` - Деструктор

#### Операторы:
- `LinkedList &operator=(const LinkedList &other)` - Оператор присваивания
- `LinkedList &operator=(LinkedList &&other) noexcept` - Оператор перемещения

#### Основные операции:
- `void push_back(const T &value)` - Добавление в конец
  - **Параметры**: `value` - значение для добавления
  - **Назначение**: Добавляет элемент в конец списка

- `void clear()` - Очистка списка
  - **Назначение**: Удаляет все элементы списка

#### Доступ к элементам:
- `T &at(std::size_t index)` - Доступ к элементу по индексу
  - **Параметры**: `index` - индекс элемента
  - **Возвращает**: ссылку на элемент
  - **Исключения**: std::out_of_range при неверном индексе

- `const T &at(std::size_t index) const` - Константный доступ к элементу
- `void setAt(std::size_t index, const T &value)` - Изменение элемента по индексу

#### Информация о списке:
- `std::size_t size() const` - Получение размера списка
- `bool isEmpty() const` - Проверка на пустоту

#### Итераторы:
- `iterator begin()` - Итератор на начало
- `iterator end()` - Итератор на конец
- `const_iterator begin() const` - Константный итератор на начало
- `const_iterator end() const` - Константный итератор на конец

### 5.4 Классы итераторов

#### iterator
- `iterator(Node *p)` - Конструктор
- `bool operator!=(const iterator &other) const` - Оператор неравенства
- `iterator &operator++()` - Префиксный инкремент
- `T &operator*() const` - Оператор разыменования

#### const_iterator
- `const_iterator(Node *p)` - Конструктор
- `bool operator!=(const const_iterator &other) const` - Оператор неравенства
- `const_iterator &operator++()` - Префиксный инкремент
- `const T &operator*() const` - Оператор разыменования

---

## 6. ГЛАВНОЕ ОКНО (MainWindow)

**Назначение**: Основное окно приложения, координирующее все компоненты

### 6.1 Переменные-члены (private)
- `Ui::MainWindow *ui` - Указатель на UI
- `SendersDialog *sendersDialog` - Диалог отправителей
- `PackageDialog *packageDialog` - Диалог посылок
- `CategoryTree categoryTree` - Дерево категорий

### 6.2 Публичные методы

#### Конструкторы и деструкторы:
- `MainWindow(QWidget *parent = nullptr)` - Конструктор
- `~MainWindow()` - Деструктор

#### Проверка данных:
- `bool hasSender(const QString& phone) const` - Проверка существования отправителя
  - **Параметры**: `phone` - номер телефона
  - **Возвращает**: true если отправитель существует
  - **Назначение**: Проверяет наличие отправителя в системе

- `bool hasAnySenders() const` - Проверка наличия отправителей
  - **Возвращает**: true если есть хотя бы один отправитель
  - **Назначение**: Проверяет наличие отправителей в системе

#### Обеспечение целостности:
- `void ensureConsistency()` - Обеспечение целостности данных
  - **Назначение**: Проверяет и поддерживает целостность данных между структурами

- `void cascadeDeletePackages(const QString& phone)` - Каскадное удаление посылок
  - **Параметры**: `phone` - номер телефона отправителя
  - **Назначение**: Удаляет все посылки при удалении отправителя

### 6.3 Приватные слоты

#### Управление отправителями:
- `void showSenders()` - Показ диалога отправителей
- `void addSender()` - Добавление отправителя
- `void deleteSender()` - Удаление отправителя
- `void saveSenders()` - Сохранение отправителей в файл
- `void openSenders()` - Загрузка отправителей из файла
- `void findSender()` - Поиск отправителя
- `void setHashTableSize()` - Установка размера хеш-таблицы

#### Управление посылками:
- `void showPackages()` - Показ диалога посылок
- `void addPackageEntry()` - Добавление посылки
- `void deletePackageEntry()` - Удаление посылки
- `void savePackages()` - Сохранение посылок в файл
- `void openPackages()` - Загрузка посылок из файла
- `void findPackageReceiver()` - Поиск посылки по получателю

#### Управление категориями:
- `void showCategories()` - Показ категорий
- `void findCategory()` - Поиск категории
- `void addCategoryEntry()` - Добавление в категорию
- `void updateCategoriesView()` - Обновление вида категорий
- `void saveCategories()` - Сохранение категорий

---

## 7. ДИАЛОГ ОТПРАВИТЕЛЕЙ (SendersDialog)

**Назначение**: Диалог для управления отправителями

### 7.1 Переменные-члены (private)
- `Ui::Sendersdialog *ui` - Указатель на UI
- `HashTable hashTable` - Хеш-таблица отправителей
- `bool changesMade` - Флаг изменений

### 7.2 Публичные методы

#### Конструкторы и деструкторы:
- `SendersDialog(QWidget *parent = nullptr)` - Конструктор
- `~SendersDialog()` - Деструктор

#### Основные операции:
- `void addNewEntry()` - Добавление новой записи
  - **Назначение**: Добавляет нового отправителя в таблицу

- `void deleteSelectedEntry()` - Удаление выбранной записи
  - **Назначение**: Удаляет выбранного отправителя

- `void resizeHashTable(size_t newSize)` - Изменение размера таблицы
  - **Параметры**: `newSize` - новый размер
  - **Назначение**: Изменяет размер хеш-таблицы

#### Работа с файлами:
- `void saveToFile(const QString &fileName)` - Сохранение в файл
  - **Параметры**: `fileName` - имя файла
  - **Назначение**: Сохраняет данные отправителей в файл

- `void loadFromFile(const QString &fileName)` - Загрузка из файла
  - **Параметры**: `fileName` - имя файла
  - **Назначение**: Загружает данные отправителей из файла

#### Поиск и фильтрация:
- `void applyPhoneSearch(const QString &phone)` - Поиск по телефону
  - **Параметры**: `phone` - номер телефона
  - **Назначение**: Фильтрует отправителей по номеру телефона

#### Доступ к данным:
- `const HashTable& getHashTable() const` - Получение хеш-таблицы
  - **Возвращает**: константную ссылку на хеш-таблицу
  - **Назначение**: Предоставляет доступ к данным для других компонентов

### 7.3 Защищенные методы
- `void closeEvent(QCloseEvent *event) override` - Обработка закрытия
- `void showEvent(QShowEvent *event) override` - Обработка показа

### 7.4 Приватные слоты
- `void on_Add_clicked()` - Нажатие кнопки "Добавить"
- `void on_Delete_clicked()` - Нажатие кнопки "Удалить"
- `void on_tableWidget_itemSelectionChanged()` - Изменение выбора в таблице

### 7.5 Приватные методы
- `void setupTable()` - Настройка таблицы
- `void updateDebugText(const QString &message)` - Обновление отладочного текста
- `void clearInputFields()` - Очистка полей ввода
- `void refreshTableWidget()` - Обновление виджета таблицы
- `bool validatePhone(const QString& phone) const` - Валидация номера телефона
- `long long getPhoneKey(const QString& phone) const` - Получение ключа из номера
- `void filterByPhone(const QString &phoneFilter)` - Фильтрация по телефону
- `void deleteRowSelection()` - Удаление выбранной строки

---

## 8. ДИАЛОГ ПОСЫЛОК (PackageDialog)

**Назначение**: Диалог для управления посылками

### 8.1 Переменные-члены (private)
- `Ui::package *ui` - Указатель на UI
- `PackageTree pkgTree` - Дерево посылок
- `bool changesMade` - Флаг изменений

### 8.2 Публичные методы

#### Конструкторы и деструкторы:
- `PackageDialog(QWidget *parent = nullptr)` - Конструктор
- `~PackageDialog()` - Деструктор

#### Основные операции:
- `void addNewEntry()` - Добавление новой записи
  - **Назначение**: Добавляет новую посылку

- `void deleteSelectedEntry()` - Удаление выбранной записи
  - **Назначение**: Удаляет выбранную посылку

- `void deleteRowSelection()` - Удаление выбранной строки
  - **Назначение**: Удаляет выбранную строку из таблицы

- `void beginNewEntry()` - Начало ввода новой записи
  - **Назначение**: Подготавливает форму для ввода новой посылки

#### Работа с файлами:
- `void saveToFile(const QString &fileName)` - Сохранение в файл
  - **Параметры**: `fileName` - имя файла
  - **Назначение**: Сохраняет данные посылок в файл

- `void loadFromFile(const QString &fileName)` - Загрузка из файла
  - **Параметры**: `fileName` - имя файла
  - **Назначение**: Загружает данные посылок из файла

#### Фильтрация:
- `void applyPhoneFilter(const QString &phone)` - Фильтр по телефону
  - **Параметры**: `phone` - номер телефона
  - **Назначение**: Показывает только посылки конкретного отправителя

- `void removeAllByPhone(const QString& phone)` - Удаление всех посылок по телефону
  - **Параметры**: `phone` - номер телефона
  - **Назначение**: Удаляет все посылки конкретного отправителя

#### Доступ к данным:
- `const PackageTree& getPackageTree() const` - Получение дерева посылок
  - **Возвращает**: константную ссылку на дерево посылок
  - **Назначение**: Предоставляет доступ к данным для других компонентов

- `void refreshTableWidget()` - Обновление таблицы
  - **Назначение**: Обновляет отображение таблицы посылок

### 8.3 Защищенные методы
- `void closeEvent(QCloseEvent *event) override` - Обработка закрытия

### 8.4 Приватные слоты
- `void on_ButtonAddPackage_clicked()` - Нажатие кнопки "Добавить посылку"
- `void on_ButtonDelPackage_clicked()` - Нажатие кнопки "Удалить посылку"
- `void on_tableWidget_itemSelectionChanged()` - Изменение выбора в таблице

### 8.5 Приватные методы
- `void filterByPhone(const QString &phoneFilter)` - Фильтрация по телефону
- `void setupTable()` - Настройка таблицы
- `void filterByReceiver(const QString &receiverFilter)` - Фильтрация по получателю
- `void updateDebugText(const QString &message)` - Обновление отладочного текста

---

## 9. ПОИСК ОТПРАВИТЕЛЕЙ (FindSendersDialog)

**Назначение**: Диалог для поиска отправителей

### 9.1 Переменные-члены (private)
- `Ui::FindSenders *ui` - Указатель на UI
- `QString searchText` - Текст для поиска

### 9.2 Публичные методы

#### Конструкторы и деструкторы:
- `FindSendersDialog(QWidget *parent = nullptr)` - Конструктор
- `~FindSendersDialog()` - Деструктор

#### Получение данных:
- `QString getSearchText() const` - Получение текста поиска
  - **Возвращает**: текст для поиска
  - **Назначение**: Возвращает введенный пользователем текст

### 9.3 Приватные слоты
- `void on_FindButton_clicked()` - Нажатие кнопки "Найти"
  - **Назначение**: Обрабатывает нажатие кнопки поиска

---

## 10. ПОИСК РЕЗУЛЬТАТОВ (FindRes)

**Назначение**: Диалог для поиска результатов по различным критериям

### 10.1 Переменные-члены (private)
- `Ui::FindRes *ui` - Указатель на UI
- `QDate date` - Дата для поиска
- `double weight` - Вес для поиска (по умолчанию 0.0)
- `QString fio` - ФИО для поиска

### 10.2 Публичные методы

#### Конструкторы и деструкторы:
- `FindRes(QWidget *parent = nullptr)` - Конструктор
- `~FindRes()` - Деструктор

#### Получение данных:
- `QDate getDate() const` - Получение даты
  - **Возвращает**: выбранную дату
  - **Назначение**: Возвращает дату для поиска

- `double getWeight() const` - Получение веса
  - **Возвращает**: введенный вес
  - **Назначение**: Возвращает вес для поиска

- `QString getSenderFio() const` - Получение ФИО отправителя
  - **Возвращает**: введенное ФИО
  - **Назначение**: Возвращает ФИО для поиска

### 10.3 Приватные слоты
- `void on_pushButtonFindRes_clicked()` - Нажатие кнопки "Найти результат"
  - **Назначение**: Обрабатывает нажатие кнопки поиска

---

## 11. ГЛОБАЛЬНЫЕ ФУНКЦИИ

### 11.1 Функции для PackageTree
- `int getTreeHeight(TreeNode *node)` - Получение высоты дерева
  - **Параметры**: `node` - узел дерева
  - **Возвращает**: высоту дерева
  - **Назначение**: Вычисляет высоту AVL-дерева

- `QString buildTreeDiagram(TreeNode *root)` - Построение диаграммы дерева
  - **Параметры**: `root` - корень дерева
  - **Возвращает**: текстовое представление дерева
  - **Назначение**: Создает визуальную диаграмму дерева

### 11.2 Функции для CategoryTree
- `int getCatTreeHeight(CatTreeNode *node)` - Получение высоты дерева категорий
  - **Параметры**: `node` - узел дерева
  - **Возвращает**: высоту дерева
  - **Назначение**: Вычисляет высоту AVL-дерева категорий

- `QString buildCatTreeDiagram(CatTreeNode *root)` - Построение диаграммы дерева категорий
  - **Параметры**: `root` - корень дерева
  - **Возвращает**: текстовое представление дерева
  - **Назначение**: Создает визуальную диаграмму дерева категорий

---

## 📊 СВОДНАЯ ТАБЛИЦА СЛОЖНОСТИ

| Операция | HashTable | PackageTree | CategoryTree | LinkedList |
|----------|-----------|-------------|--------------|------------|
| Поиск | O(1) среднее, O(n) худшее | O(log n) | O(log n) | O(n) |
| Вставка | O(1) среднее | O(log n) | O(log n) | O(1) в конец |
| Удаление | O(1) среднее | O(log n) | O(log n) | O(1) известный узел |
| Память | O(n) | O(n) | O(n) | O(n) |

## 🔧 ОСОБЕННОСТИ РЕАЛИЗАЦИИ

1. **Хеш-таблица**: Статическая с ручным управлением размером
2. **AVL-деревья**: Автоматическая балансировка через повороты
3. **Связанные списки**: Двусвязные с поддержкой итераторов
4. **Компактный массив**: Для быстрого доступа к занятым элементам хеш-таблицы
5. **Каскадное удаление**: Автоматическое удаление связанных данных
6. **Валидация данных**: Проверка целостности во всех операциях

---

*Данный справочник содержит полное описание всех функций, переменных и их назначения в проекте системы управления посылками.* 