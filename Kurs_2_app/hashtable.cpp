#include "hashtable.h"
#include <QString>
#include <QRegularExpression>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <string>


HashTable::HashTable(size_t initialCapacity)
    : capacity(std::max(initialCapacity, size_t(1)))
    , compactSize(0)
    , compactCapacity(std::max(initialCapacity, size_t(1)))
{
    table = new SenderRecord[capacity];
    for (size_t i = 0; i < capacity; ++i) {
        table[i] = SenderRecord();
    }
    
    compactArray = new SenderRecord[compactCapacity];
}

HashTable::~HashTable() {
    delete[] table;
    delete[] compactArray;
}

// Вычисление средних цифр квадрата ключа
long long HashTable::midSquareValue(long long key) const {
    if (capacity == 0) return 0;

    unsigned __int128 num = static_cast<unsigned __int128>(std::llabs(key));
    unsigned __int128 squared = num * num;

    std::string squaredStr;
    if (squared == 0) squaredStr = "0";
    while (squared > 0) {
        int digit = static_cast<int>(squared % 10);
        squaredStr.push_back(static_cast<char>('0' + digit));
        squared /= 10;
    }
    std::reverse(squaredStr.begin(), squaredStr.end());

    int digitsNeeded = static_cast<int>(std::log10(static_cast<double>(capacity))) + 1;
    if (digitsNeeded < 1) digitsNeeded = 1;

    int totalLen = static_cast<int>(squaredStr.length());
    int requiredLen = 2 * digitsNeeded;
    if (totalLen < requiredLen) {
        squaredStr = std::string(requiredLen - totalLen, '0') + squaredStr;
        totalLen = requiredLen;
    }

    int start = (totalLen - digitsNeeded) / 2;
    std::string middlePart = squaredStr.substr(static_cast<size_t>(start), static_cast<size_t>(digitsNeeded));

    long long middleVal = std::stoll(middlePart);
    return middleVal;
}

// Хеширование методом средних квадратов
size_t HashTable::midSquareHash(long long key) const {
    if (capacity == 0) return 0;
    long long middleVal = midSquareValue(key);
    return static_cast<size_t>(middleVal % capacity);
}

// Вторичное хеширование для разрешения коллизий
size_t HashTable::secondaryHash(size_t hash, size_t attempt) const {
    return (hash + attempt) % capacity;
}

// Извлечение числового ключа из номера телефона
long long HashTable::extractKey(const unsigned long long& phone) const {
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

size_t HashTable::getCapacity() const {
    return capacity;
}

size_t HashTable::getOccupiedCount() const {
    size_t count = 0;
    for (size_t i = 0; i < capacity; ++i) {
        if (table[i].status == 1) count++;
    }
    return count;
}

SenderRecord HashTable::getRecord(size_t index) const {
    if (index < capacity) {
        return table[index];
    }
    throw std::out_of_range("Index out of range");
}

// Добавление записи в хеш-таблицу
bool HashTable::addRecord(const SenderRecord& record) {
    if (record.key == 0) return false;

    long long key = record.key;
    size_t hash = midSquareHash(key);
    size_t attempt = 0;
    size_t index = hash;
    ssize_t firstDeleted = -1;

    if (table[index].status == 0) {
        table[index] = record;
        table[index].status = 1;
        addToCompactArray(record);
        return true;
    } else if (table[index].status == 2 && firstDeleted == -1) {
        firstDeleted = static_cast<ssize_t>(index);
    } else if (table[index].status == 1 && table[index].key == key) {
        return false;
    }

    while (attempt < capacity) {
        attempt++;
        index = secondaryHash(hash, attempt);

        if (table[index].status == 0) {
            table[index] = record;
            table[index].status = 1;
            addToCompactArray(record);
            return true;
        } else if (table[index].status == 2 && firstDeleted == -1) {
            firstDeleted = static_cast<ssize_t>(index);
        } else if (table[index].status == 1 && table[index].key == key) {
            return false;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted] = record;
        table[firstDeleted].status = 1;
        addToCompactArray(record);
        return true;
    }

    return false;
}

// Поиск записи по ключу
std::pair<int, int> HashTable::findRecord(long long key) const {
    if (key == 0) return { -1, 0 };

    size_t hash = midSquareHash(key);
    size_t attempt = 0;
    int steps = 0;

    if (table[hash].status == 1 && table[hash].key == key) {
        return { static_cast<int>(hash), 1 };
    }

    while (attempt < capacity) {
        steps++;
        size_t index = secondaryHash(hash, attempt);

        if (table[index].status == 0) {
            return { -1, steps };
        }

        if (table[index].status == 1 && table[index].key == key) {
            return { static_cast<int>(index), steps };
        }

        attempt++;
    }

    return { -1, steps };
}

// Удаление записи из хеш-таблицы
bool HashTable::removeRecord(const QString& name, long long key) {
    if (key == 0 || name.isEmpty()) return false;

    auto [foundIndex, steps] = findRecord(key);
    if (foundIndex == -1) {
        return false;
    }

    SenderRecord& foundRecord = table[foundIndex];
    if (foundRecord.name == name && foundRecord.key == key) {
        foundRecord.status = 2;
        removeFromCompactArray(foundRecord);
        return true;
    }

    return false;
}

// Очистка хеш-таблицы
void HashTable::clear() {
    for (size_t i = 0; i < capacity; ++i) {
        table[i] = SenderRecord();
    }
    
    compactSize = 0;
}

SenderRecord* HashTable::getTable() const {
    return table;
}

// Изменение размера хеш-таблицы
void HashTable::resize(size_t newCapacity) {
    if (newCapacity == 0) return;
    delete[] table;
    capacity = newCapacity;
    table = new SenderRecord[capacity];
    for (size_t i = 0; i < capacity; ++i) {
        table[i] = SenderRecord();
    }
    
    delete[] compactArray;
    compactCapacity = newCapacity;
    compactArray = new SenderRecord[compactCapacity];
    compactSize = 0;
}



int HashTable::indexOfInCompactArray(const SenderRecord& record) const {
    for (size_t i = 0; i < compactSize; ++i) {
        if (compactArray[i].name == record.name && compactArray[i].key == record.key) {
            return static_cast<int>(i);
        }
    }
    return -1;
}





void HashTable::resizeCompactArray(size_t newCapacity) {
    if (newCapacity <= compactCapacity) return;
    
    SenderRecord* newArray = new SenderRecord[newCapacity];
    
    for (size_t i = 0; i < compactSize; ++i) {
        newArray[i] = compactArray[i];
    }
    
    delete[] compactArray;
    compactArray = newArray;
    compactCapacity = newCapacity;
}

// Добавление записи в компактный массив
void HashTable::addToCompactArray(const SenderRecord& record) {
    expandIfNeeded();
    
    compactArray[compactSize] = record;
    compactSize++;
}

void HashTable::expandIfNeeded() {
    if (compactSize >= compactCapacity) {
        resizeCompactArray(compactCapacity * 2);
    }
}

void HashTable::removeFromCompactArrayByIndex(size_t index) {
    if (index >= compactSize) {
        return;
    }
    
    compactArray[index] = compactArray[compactSize - 1];
    compactArray[compactSize - 1] = SenderRecord();
    compactSize--;
    
    shrinkIfNeeded();
}

void HashTable::shrinkIfNeeded() {
    if (compactSize > 0 && compactSize < compactCapacity / 4) {
        resizeCompactArray(compactCapacity / 2);
    }
}

// Удаление записи из компактного массива
void HashTable::removeFromCompactArray(const SenderRecord& record) {
    int index = indexOfInCompactArray(record);
    if (index != -1) {
        removeFromCompactArrayByIndex(static_cast<size_t>(index));
    }
}





