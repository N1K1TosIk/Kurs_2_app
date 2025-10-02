#include "categorytree.h"
#include <QString>
#include <QtMath>



// Левый поворот узла
static void rotateLeft(CatTreeNode *&x)
{
    CatTreeNode *y = x->right;
    x->right = y->left;
    y->left = x;
    x = y;
}

// Правый поворот узла
static void rotateRight(CatTreeNode *&y)
{
    CatTreeNode *x = y->left;
    y->left = x->right;
    x->right = y;
    y = x;
}

// Вставка записи в связный список
bool CategoryTree::insertIntoList(CatListNode *&head, const CategoryRecord &rec)
{
    for (CatListNode *cur = head; cur; cur = cur->next) {
        if (cur->data.phone == rec.phone && qFuzzyCompare(cur->data.weight, rec.weight))
            return false;
    }
    CatListNode *node = new CatListNode(rec);
    node->next = head;
    if (head) head->prev = node;
    head = node;
    return true;
}

// Удаление записи из связного списка
bool CategoryTree::removeFromList(CatListNode *&head, const CategoryRecord &rec)
{
    CatListNode *cur = head;
    while (cur) {
        if (cur->data.phone == rec.phone && qFuzzyCompare(cur->data.weight, rec.weight)) {
            if (cur->prev) cur->prev->next = cur->next;
            if (cur->next) cur->next->prev = cur->prev;
            if (cur == head) head = cur->next;
            delete cur;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

// Вставка записи в дерево
bool CategoryTree::insert(const CategoryRecord &rec)
{
    bool heightInc = false;
    return insert(root, rec, heightInc);
}

bool CategoryTree::insert(CatTreeNode *&node, const CategoryRecord &rec, bool &heightInc)
{
    if (!node) {
        node = new CatTreeNode(rec);
        heightInc = true;
        return true;
    }

    if (rec.date < node->dateKey) {
        if (!insert(node->left, rec, heightInc)) return false;
        if (heightInc) {
            node = balanceLeft(node, heightInc);
        }
        return true;
    }
    else if (rec.date > node->dateKey) {
        if (!insert(node->right, rec, heightInc)) return false;
        if (heightInc) {
            node = balanceRight(node, heightInc);
        }
        return true;
    }
    else {
        return insertIntoList(node->listHead, rec);
    }
}

// Удаление записи из дерева
bool CategoryTree::remove(const CategoryRecord &rec)
{
    bool heightDec = false;
    return remove(root, rec, heightDec);
}

// Поиск минимального узла в поддереве
static CatTreeNode* findMinNode(CatTreeNode* node) {
    return node->left ? findMinNode(node->left) : node;
}

bool CategoryTree::remove(CatTreeNode *&node, const CategoryRecord &rec, bool &heightDec)
{
    if (!node) return false;
    if (rec.date < node->dateKey) {
        if (!remove(node->left, rec, heightDec)) return false;
        if (heightDec) {
            node->bf++;
            if (node->bf == 2) {
                if (node->right && node->right->bf < 0) rotateRight(node->right);
                rotateLeft(node);
                if (node->bf == 0) heightDec = true;
            } else if (node->bf == 1) heightDec = false;
        }
        return true;
    } else if (rec.date > node->dateKey) {
        if (!remove(node->right, rec, heightDec)) return false;
        if (heightDec) {
            node->bf--;
            if (node->bf == -2) {
                if (node->left && node->left->bf > 0) rotateLeft(node->left);
                rotateRight(node);
                if (node->bf == 0) heightDec = true;
            } else if (node->bf == -1) heightDec = false;
        }
        return true;
    } else {
        if (rec.phone.isEmpty()) {
            CatTreeNode *del = node;
            if (!node->left) node = node->right;
            else if (!node->right) node = node->left;
            else {
                CatTreeNode *minRight = findMinNode(node->right);
                node->dateKey = minRight->dateKey;
                node->listHead = minRight->listHead;
                minRight->listHead = nullptr;
                remove(node->right, CategoryRecord{"", "", "", "", 0, minRight->dateKey}, heightDec);
                heightDec = false;
                return true;
            }
            CatListNode *cur = del->listHead;
            while (cur) {
                CatListNode *tmp = cur;
                cur = cur->next;
                delete tmp;
            }
            delete del;
            heightDec = true;
            return true;
        }
        if (!removeFromList(node->listHead, rec)) return false;
        if (node->listHead) return true;

        CatTreeNode *del = node;
        if (!node->left) node = node->right;
        else if (!node->right) node = node->left;
        else {
            CatTreeNode *minRight = findMinNode(node->right);
            node->dateKey = minRight->dateKey;
            node->listHead = minRight->listHead;
            minRight->listHead = nullptr;
            remove(node->right, CategoryRecord{"", "", "", "", 0, minRight->dateKey}, heightDec);
            heightDec = false;
            return true;
        }
        delete del;
        heightDec = true;
        return true;
    }
}

// Поиск записей по дате
CatListNode *CategoryTree::find(const QDate &date) const
{
    CatTreeNode *cur = root;
    while (cur) {
        if (date < cur->dateKey) cur = cur->left;
        else if (date > cur->dateKey) cur = cur->right;
        else return cur->listHead;
    }
    return nullptr;
}

// Сбор всех записей из дерева
void CategoryTree::collect(CatTreeNode *node, LinkedList<CategoryRecord> &out) const
{
    if (!node) return;
    collect(node->left, out);
    for (CatListNode *cur = node->listHead; cur; cur = cur->next) out.push_back(cur->data);
    collect(node->right, out);
}

// Получение всех записей
LinkedList<CategoryRecord> CategoryTree::allRecords() const
{
    LinkedList<CategoryRecord> res;
    collect(root, res);
    return res;
}

void CategoryTree::rotateLeft(CatTreeNode *&node) { ::rotateLeft(node); }
void CategoryTree::rotateRight(CatTreeNode *&node) { ::rotateRight(node); }

// Балансировка при вставке слева
CatTreeNode* CategoryTree::balanceLeft(CatTreeNode* node, bool &heightIncreased)
{
    if (node->bf == -1) {
        CatTreeNode* leftChild = node->left;
        if (leftChild && leftChild->bf == -1) {
            rotateRight(node);
            node->bf = 0;
            node->right->bf = 0;
            heightIncreased = false;
        } else if (leftChild && leftChild->bf == 1) {
            CatTreeNode* lr = leftChild->right;
            rotateLeft(node->left);
            rotateRight(node);
            if (lr) {
                if (lr->bf == -1) {
                    node->right->bf = 1;
                    node->left->bf = 0;
                } else if (lr->bf == 1) {
                    node->left->bf = -1;
                    node->right->bf = 0;
                } else {
                    node->left->bf = node->right->bf = 0;
                }
                lr->bf = 0;
            }
            heightIncreased = false;
        }
    } else if (node->bf == 0) {
        node->bf = -1;
    } else {
        node->bf = 0;
        heightIncreased = false;
    }
    return node;
}

// Балансировка при вставке справа
CatTreeNode* CategoryTree::balanceRight(CatTreeNode* node, bool &heightIncreased)
{
    if (node->bf == 1) {
        CatTreeNode* rightChild = node->right;
        if (rightChild && rightChild->bf == 1) {
            rotateLeft(node);
            node->bf = 0;
            node->left->bf = 0;
            heightIncreased = false;
        } else if (rightChild && rightChild->bf == -1) {
            CatTreeNode* rl = rightChild->left;
            rotateRight(node->right);
            rotateLeft(node);
            if (rl) {
                if (rl->bf == 1) {
                    node->left->bf = -1;
                    node->right->bf = 0;
                } else if (rl->bf == -1) {
                    node->right->bf = 1;
                    node->left->bf = 0;
                } else {
                    node->left->bf = node->right->bf = 0;
                }
                rl->bf = 0;
            }
            heightIncreased = false;
        }
    } else if (node->bf == 0) {
        node->bf = 1;
    } else {
        node->bf = 0;
        heightIncreased = false;
    }
    return node;
}

struct CatNodeInfo {
    CatTreeNode* node;
    int nodeNumber;
    int x;
    int y;
    QDate dateKey;
};

static void collectCatNodesInfo(CatTreeNode* node, LinkedList<CatNodeInfo>& nodes, int& nodeCounter, int depth = 0, int position = 0) {
    if (!node) return;
    
    CatNodeInfo info;
    info.node = node;
    info.nodeNumber = ++nodeCounter;
    info.y = depth;
    info.x = position;
    info.dateKey = node->dateKey;
            nodes.push_back(info);
    
    if (node->left) {
        collectCatNodesInfo(node->left, nodes, nodeCounter, depth + 1, position - (1 << (3 - depth)));
    }
    if (node->right) {
        collectCatNodesInfo(node->right, nodes, nodeCounter, depth + 1, position + (1 << (3 - depth)));
    }
}

// Построение диаграммы дерева категорий
QString buildCatTreeDiagram(CatTreeNode* root) {
    if (!root) return "";
    
    QString result;
    buildSimpleCatTree(root, result, 0);
    return result;
}

// Рекурсивное построение простого дерева категорий
static void buildSimpleCatTree(CatTreeNode* node, QString& result, int level) {
    if (!node) return;
    
    // Создаем отступы (1 таб для каждого уровня)
    QString indent = QString("\t").repeated(level);
    
    // Формируем строку для узла с балансом
    QString nodeStr = QString("%1%2 (БФ:%3)").arg(indent).arg(node->dateKey.toString("dd.MM.yyyy")).arg(node->bf);
    
    // Добавляем информацию о связном списке
    if (node->listHead) {
        nodeStr += "\n" + indent + "\t";
        
        CatListNode* current = node->listHead;
        bool first = true;
        
        while (current) {
            if (!first) {
                nodeStr += " -> ";
            }
            
            // Форматируем данные узла связного списка
            nodeStr += QString("[%1, %2, %3, %4, %5кг, %6]")
                .arg(current->data.phone)
                .arg(current->data.sender)
                .arg(current->data.address)
                .arg(current->data.receiver)
                .arg(current->data.weight)
                .arg(current->data.date.toString("dd.MM.yyyy"));
            
            current = current->next;
            first = false;
        }
    }
    
    result += nodeStr + "\n";
    
    // Рекурсивно обходим левое и правое поддерево
    buildSimpleCatTree(node->left, result, level + 1);
    buildSimpleCatTree(node->right, result, level + 1);
}

static QString buildCatNodesList(CatTreeNode* root) {
    if (!root) return "";
    
    LinkedList<CatNodeInfo> nodes;
    int nodeCounter = 0;
    collectCatNodesInfo(root, nodes, nodeCounter, 0, 0);
    
    QString result = "\n📋 Содержимое узлов:\n";
    result += "═══════════════════════════════════════════════════════\n";
    
    for (int i = 0; i < nodes.size() - 1; ++i) {
        for (int j = 0; j < nodes.size() - i - 1; ++j) {
            if (nodes.at(j).nodeNumber > nodes.at(j + 1).nodeNumber) {
                CatNodeInfo temp = nodes.at(j);
                nodes.setAt(j, nodes.at(j + 1));
                nodes.setAt(j + 1, temp);
            }
        }
    }
    
    for (int i = 0; i < nodes.size(); ++i) {
        const CatNodeInfo& nodeInfo = nodes.at(i);
        result += QString("\n🔵 Узел %1: 📅 %2 (БФ:%3)\n")
                      .arg(nodeInfo.nodeNumber)
                      .arg(nodeInfo.node->dateKey.toString("dd.MM.yyyy"))
                      .arg(nodeInfo.node->bf);
        
        CatListNode* cur = nodeInfo.node->listHead;
        int index = 1;
        
        if (!cur) {
            result += "   └─ [Список пуст]\n";
        } else {
            CatListNode* last = cur;
            while (last->next) last = last->next;
            
            while (cur) {
                bool isLast = (cur == last);
                result += QString("   %1─ [%2] 👤 %3 (%4)")
                              .arg(isLast ? "└" : "├")
                              .arg(index)
                              .arg(cur->data.sender)
                              .arg(cur->data.phone);
                
                if (!cur->data.address.isEmpty()) {
                    result += QString(" | 🏠 %1").arg(cur->data.address);
                }
                
                result += QString(" → 🎯 %1 | ⚖️ %2 кг")
                              .arg(cur->data.receiver)
                              .arg(QString::number(cur->data.weight, 'f', 2));
                
                if (cur->prev || cur->next) {
                    result += " (";
                    if (cur->prev) result += "←";
                    if (cur->prev && cur->next) result += "↔";
                    if (cur->next) result += "→";
                    result += ")";
                }
                result += "\n";
                
                cur = cur->next;
                index++;
            }
        }
    }
    
    return result;
}

// Вычисление высоты дерева категорий
int getCatTreeHeight(CatTreeNode* node) {
    if (!node) return 0;
    int leftHeight = getCatTreeHeight(node->left);
    int rightHeight = getCatTreeHeight(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

static int getCatNodeCount(CatTreeNode* node) {
    if (!node) return 0;
    return 1 + getCatNodeCount(node->left) + getCatNodeCount(node->right);
}

static int getCatRecordCount(CatTreeNode* node) {
    if (!node) return 0;
    int count = 0;
    CatListNode* cur = node->listHead;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count + getCatRecordCount(node->left) + getCatRecordCount(node->right);
}

// Отладочная информация о дереве категорий
QString CategoryTree::debugString() const
{
    QString res;
    if (!root) {
        res = "🌳 Дерево пустое";
        return res;
    }

    int nodeCount = getCatNodeCount(root);
    int recordCount = getCatRecordCount(root);
    int height = getCatTreeHeight(root);
    
    res = QString("🌳 Дерево категорий (AVL):\n");
    res += QString("📊 Статистика: %1 узлов, %2 записей, высота %3\n")
               .arg(nodeCount)
               .arg(recordCount)
               .arg(height);
    res += QString("═══════════════════════════════════════════════════════\n\n");
    
    res += buildCatTreeDiagram(root);

    res += buildCatNodesList(root);
    
    return res;
}

// Рекурсивная очистка дерева
void CategoryTree::clear(CatTreeNode *node)
{
    if (!node) return;
    clear(node->left);
    clear(node->right);
    CatListNode *cur = node->listHead;
    while (cur) {
        CatListNode *tmp = cur;
        cur = cur->next;
        delete tmp;
    }
    delete node;
}

// Очистка дерева категорий
void CategoryTree::clear()
{
    clear(root);
    root = nullptr;
}
