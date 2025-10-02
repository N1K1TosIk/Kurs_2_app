#ifndef PACKAGETREE_H
#define PACKAGETREE_H

#include <QString>
#include <QDate>
#include "linkedlist.h"

struct PackageRecord
{
    unsigned long long phone;
    QString receiver;
    double  weight;
    QDate   date;
};

struct ListNode
{
    PackageRecord data;
    ListNode *prev;
    ListNode *next;
    inline ListNode(const PackageRecord &rec) : data(rec), prev(nullptr), next(nullptr) {}
};

struct TreeNode
{
    unsigned long long phoneKey;
    ListNode *listHead;
    int       bf;
    TreeNode *left;
    TreeNode *right;
    explicit TreeNode(const PackageRecord &rec)
        : phoneKey(rec.phone), listHead(new ListNode(rec)), bf(0), left(nullptr), right(nullptr) {}
};

class PackageTree
{
public:
    PackageTree() noexcept : root(nullptr) {}
    inline ~PackageTree() { clear(root); }

    bool insert(const PackageRecord &rec);

    bool remove(const PackageRecord &rec);

    ListNode *find(const unsigned long long &phone) const;

    LinkedList<PackageRecord> allRecords() const;

    LinkedList<PackageRecord> filterByReceiver(const QString &receiver) const;

    QString debugString() const;

    void clear();

    bool removeAllByPhone(const unsigned long long& phone);

private:
    TreeNode *root;

    bool insert(TreeNode *&node, const PackageRecord &rec, bool &heightInc);
    bool remove(TreeNode *&node, const PackageRecord &rec, bool &heightDec);

    void rotateLeft(TreeNode *&node);
    void rotateRight(TreeNode *&node);
    TreeNode* balanceLeft(TreeNode* node, bool &heightIncreased);
    TreeNode* balanceRight(TreeNode* node, bool &heightIncreased);

    void collect(TreeNode *node, LinkedList<PackageRecord> &out) const;
    void clear(TreeNode *node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        ListNode *cur = node->listHead;
        while (cur) {
            ListNode *tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        delete node;
    }

    bool insertIntoList(ListNode *&head, const PackageRecord &rec);
    bool removeFromList(ListNode *&head, const PackageRecord &rec);
};

int getTreeHeight(TreeNode *node);
QString buildTreeDiagram(TreeNode *root);
static void buildSimpleTree(TreeNode* node, QString& result, int level);

#endif
