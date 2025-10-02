#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <QString>
#include <utility>
#include <cstddef>

struct SenderRecord {
    unsigned long long phone;
    QString name;
    QString address;
    long long key;
    int status;
    inline SenderRecord() : phone(0), name(""), address(""), key(0), status(0) {}
};

class HashTable {
private:
    SenderRecord* table;
    size_t capacity;
    
    SenderRecord* compactArray;
    size_t compactSize;
    size_t compactCapacity;

public:
    size_t midSquareHash(long long key) const;
    long long midSquareValue(long long key) const;
    explicit HashTable(size_t initialCapacity = 10);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    size_t getCapacity() const;
    size_t getOccupiedCount() const;
    SenderRecord getRecord(size_t index) const;
    size_t secondaryHash(size_t hash, size_t attempt) const;
    long long extractKey(const unsigned long long& phone) const;
    bool addRecord(const SenderRecord& record);
    std::pair<int, int> findRecord(long long key) const;
    bool removeRecord(const QString& name, long long key);
    void clear();
    SenderRecord* getTable() const;
    void resize(size_t newCapacity);
    
    // Методы для работы с компактным массивом
    
    int indexOfInCompactArray(const SenderRecord& record) const;

private:
    void resizeCompactArray(size_t newCapacity);
    void shrinkIfNeeded();
    void expandIfNeeded();
    void addToCompactArray(const SenderRecord& record);
    void removeFromCompactArrayByIndex(size_t index);
    void removeFromCompactArray(const SenderRecord& record);
};

#endif
