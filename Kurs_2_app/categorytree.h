#ifndef CATEGORYTREE_H
#define CATEGORYTREE_H

#include <QString>
#include <QDate>
#include "linkedlist.h"

struct CategoryRecord
{
    QString phone;
    QString sender;
    QString address;
    QString receiver;
    double  weight;
    QDate   date;
};

struct CatListNode
{
    CategoryRecord data;
    CatListNode *prev;
    CatListNode *next;
    inline CatListNode(const CategoryRecord &rec) : data(rec), prev(nullptr), next(nullptr) {}
};

struct CatTreeNode
{
    QDate dateKey;
    CatListNode *listHead;
    int bf;
    CatTreeNode *left;
    CatTreeNode *right;
    explicit CatTreeNode(const CategoryRecord &rec)
        : dateKey(rec.date), listHead(new CatListNode(rec)), bf(0), left(nullptr), right(nullptr) {}
};

class CategoryTree
{
public:
    CategoryTree() noexcept : root(nullptr) {}
    inline ~CategoryTree() { clear(); }

    bool insert(const CategoryRecord &rec);

    bool remove(const CategoryRecord &rec);

    CatListNode *find(const QDate &date) const;

    LinkedList<CategoryRecord> allRecords() const;

    QString debugString() const;

    void clear();

private:
    CatTreeNode *root;

    bool insert(CatTreeNode *&node, const CategoryRecord &rec, bool &heightInc);
    bool remove(CatTreeNode *&node, const CategoryRecord &rec, bool &heightDec);

    void rotateLeft(CatTreeNode *&node);
    void rotateRight(CatTreeNode *&node);
    CatTreeNode* balanceLeft(CatTreeNode* node, bool &heightIncreased);
    CatTreeNode* balanceRight(CatTreeNode* node, bool &heightIncreased);

    bool insertIntoList(CatListNode *&head, const CategoryRecord &rec);
    bool removeFromList(CatListNode *&head, const CategoryRecord &rec);

    void collect(CatTreeNode *node, LinkedList<CategoryRecord> &out) const;
    void clear(CatTreeNode *node);
};

int getCatTreeHeight(CatTreeNode *node);
QString buildCatTreeDiagram(CatTreeNode *root);
static void buildSimpleCatTree(CatTreeNode* node, QString& result, int level);

#endif
