#include "packagetree.h"
#include <QString>
#include <QTextStream>
#include <QtMath>



// Максимум из двух чисел
static int maxInt(int a, int b) { return a > b ? a : b; }

// Левый поворот узла
void PackageTree::rotateLeft(TreeNode *&x)
{
    TreeNode *y = x->right;
    x->right = y->left;
    y->left = x;
    x = y;
}

// Правый поворот узла
void PackageTree::rotateRight(TreeNode *&y)
{
    TreeNode *x = y->left;
    y->left = x->right;
    x->right = y;
    y = x;
}

// Вставка записи в связный список
bool PackageTree::insertIntoList(ListNode *&head, const PackageRecord &rec)
{
    for (ListNode *cur = head; cur; cur = cur->next) {
        if (cur->data.receiver == rec.receiver && cur->data.date == rec.date && qFuzzyCompare(cur->data.weight, rec.weight))
            return false;
    }
    ListNode *node = new ListNode(rec);
    if (!head || rec.date > head->data.date) {
        node->next = head;
        if (head) head->prev = node;
        head = node;
        return true;
    }
    ListNode *cur = head;
    while (cur->next && cur->next->data.date >= rec.date) {
        cur = cur->next;
    }
    node->next = cur->next;
    if (cur->next) cur->next->prev = node;
    cur->next = node;
    node->prev = cur;
    return true;
}

// Удаление записи из связного списка
bool PackageTree::removeFromList(ListNode *&head, const PackageRecord &rec)
{
    ListNode *cur = head;
    while (cur) {
        if (cur->data.receiver == rec.receiver && cur->data.date == rec.date && qFuzzyCompare(cur->data.weight, rec.weight)) {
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
bool PackageTree::insert(const PackageRecord &rec)
{
    bool heightInc = false;
    return insert(root, rec, heightInc);
}

bool PackageTree::insert(TreeNode *&node, const PackageRecord &rec, bool &heightInc)
{
    if (!node) {
        node = new TreeNode(rec);
        heightInc = true;
        return true;
    }

    if (rec.phone < node->phoneKey) {
        if (!insert(node->left, rec, heightInc)) return false;
        if (heightInc) {
            node = balanceLeft(node, heightInc);
        }
        return true;
    }
    else if (rec.phone > node->phoneKey) {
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
bool PackageTree::remove(const PackageRecord &rec)
{
    bool heightDec = false;
    return remove(root, rec, heightDec);
}

// Поиск минимального узла в поддереве
static TreeNode* findMin(TreeNode* node) {
    return node->left ? findMin(node->left) : node;
}

bool PackageTree::remove(TreeNode *&node, const PackageRecord &rec, bool &heightDec)
{
    if (!node) return false;
    if (rec.phone < node->phoneKey) {
        if (!remove(node->left, rec, heightDec)) return false;
        if (heightDec) {
            node->bf++;
            if (node->bf == 2) {
                if (node->right->bf < 0) rotateRight(node->right);
                rotateLeft(node);
                if (node->bf == 0) heightDec = true;
            } else if (node->bf == 1) heightDec = false;
        }
        return true;
    } else if (rec.phone > node->phoneKey) {
        if (!remove(node->right, rec, heightDec)) return false;
        if (heightDec) {
            node->bf--;
            if (node->bf == -2) {
                if (node->left->bf > 0) rotateLeft(node->left);
                rotateRight(node);
                if (node->bf == 0) heightDec = true;
            } else if (node->bf == -1) heightDec = false;
        }
        return true;
    } else {
        if (rec.receiver.isEmpty()) {
            TreeNode *del = node;
            if (!node->left) node = node->right;
            else if (!node->right) node = node->left;
            else {
                TreeNode *minRight = findMin(node->right);
                node->phoneKey = minRight->phoneKey;
                node->listHead = minRight->listHead;
                minRight->listHead = nullptr;
                remove(node->right, PackageRecord{minRight->phoneKey, {}, 0, {}}, heightDec);
                heightDec = false;
                return true;
            }
            ListNode *cur = del->listHead;
            while (cur) {
                ListNode *tmp = cur;
                cur = cur->next;
                delete tmp;
            }
            delete del;
            heightDec = true;
            return true;
        }
        if (!removeFromList(node->listHead, rec)) return false;
        if (node->listHead) {
            return true;
        }
        TreeNode *del = node;
        if (!node->left) node = node->right;
        else if (!node->right) node = node->left;
        else {
            TreeNode *minRight = findMin(node->right);
            node->phoneKey = minRight->phoneKey;
            node->listHead = minRight->listHead;
            minRight->listHead = nullptr;
            remove(node->right, PackageRecord{node->phoneKey, {}, 0, {}}, heightDec);
            heightDec = false;
            return true;
        }
        delete del;
        heightDec = true;
        return true;
    }
}

// Удаление всех записей по номеру телефона
bool PackageTree::removeAllByPhone(const unsigned long long& phone) {
    bool heightDec = false;
    return remove(root, PackageRecord{phone, {}, 0, {}}, heightDec);
}

// Поиск записей по номеру телефона
ListNode *PackageTree::find(const unsigned long long &phone) const
{
    TreeNode *cur = root;
    while (cur) {
        if (phone < cur->phoneKey) cur = cur->left;
        else if (phone > cur->phoneKey) cur = cur->right;
        else return cur->listHead;
    }
    return nullptr;
}

// Сбор всех записей из дерева
void PackageTree::collect(TreeNode *node, LinkedList<PackageRecord> &out) const
{
    if (!node) return;
    collect(node->left, out);
    for (ListNode *cur = node->listHead; cur; cur = cur->next) out.push_back(cur->data);
    collect(node->right, out);
}

// Получение всех записей
LinkedList<PackageRecord> PackageTree::allRecords() const
{
    LinkedList<PackageRecord> res;
    collect(root, res);
    return res;
}

// Фильтрация записей по получателю
LinkedList<PackageRecord> PackageTree::filterByReceiver(const QString &receiver) const
{
    LinkedList<PackageRecord> res;
    LinkedList<PackageRecord> all = allRecords();
    for (const auto &r : all) {
        if (r.receiver.contains(receiver, Qt::CaseInsensitive)) res.push_back(r);
    }
    return res;
}

// Очистка дерева
void PackageTree::clear()
{
    clear(root);
    root = nullptr;
}

// Балансировка при вставке слева
TreeNode* PackageTree::balanceLeft(TreeNode* node, bool &heightIncreased)
{
    if (node->bf == -1) {
        TreeNode* leftChild = node->left;
        if (leftChild && leftChild->bf == -1) {
            rotateRight(node);
            node->bf = 0;
            node->right->bf = 0;
            heightIncreased = false;
        }
        else if (leftChild && leftChild->bf == 1) {
            TreeNode* leftRightChild = leftChild->right;
            rotateLeft(node->left);
            rotateRight(node);

            if (leftRightChild) {
                if (leftRightChild->bf == -1) {
                    node->right->bf = 1;
                    node->left->bf = 0;
                } else if (leftRightChild->bf == 1) {
                    node->left->bf = -1;
                    node->right->bf = 0;
                } else {
                    node->left->bf = 0;
                    node->right->bf = 0;
                }
                leftRightChild->bf = 0;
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
TreeNode* PackageTree::balanceRight(TreeNode* node, bool &heightIncreased)
{
    if (node->bf == 1) {
        TreeNode* rightChild = node->right;
        if (rightChild && rightChild->bf == 1) {
            rotateLeft(node);
            node->bf = 0;
            node->left->bf = 0;
            heightIncreased = false;
        }
        else if (rightChild && rightChild->bf == -1) {
            TreeNode* rightLeftChild = rightChild->left;
            rotateRight(node->right);
            rotateLeft(node);

            if (rightLeftChild) {
                if (rightLeftChild->bf == 1) {
                    node->left->bf = -1;
                    node->right->bf = 0;
                } else if (rightLeftChild->bf == -1) {
                    node->right->bf = 1;
                    node->left->bf = 0;
                } else {
                    node->left->bf = 0;
                    node->right->bf = 0;
                }
                rightLeftChild->bf = 0;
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

struct NodeInfo {
    TreeNode* node;
    int nodeNumber;
    int x;
    int y;
    unsigned long long phoneKey;
};

static void collectNodesInfo(TreeNode* node, LinkedList<NodeInfo>& nodes, int& nodeCounter, int depth = 0, int position = 0) {
    if (!node) return;

    NodeInfo info;
    info.node = node;
    info.nodeNumber = ++nodeCounter;
    info.y = depth;
    info.x = position;
    info.phoneKey = node->phoneKey;
            nodes.push_back(info);
    
    if (node->left) {
        collectNodesInfo(node->left, nodes, nodeCounter, depth + 1, position - (1 << (3 - depth)));
    }
    if (node->right) {
        collectNodesInfo(node->right, nodes, nodeCounter, depth + 1, position + (1 << (3 - depth)));
    }
}

// Построение диаграммы дерева
QString buildTreeDiagram(TreeNode* root) {
    if (!root) return "";
    
    QString result;
    buildSimpleTree(root, result, 0);
    return result;
}

// Рекурсивное построение простого дерева
static void buildSimpleTree(TreeNode* node, QString& result, int level) {
    if (!node) return;
    
    // Создаем отступы (1 таб для каждого уровня)
    QString indent = QString("\t").repeated(level);
    
    // Формируем строку для узла с балансом
    QString nodeStr = QString("%1%2 (БФ:%3)").arg(indent).arg(node->phoneKey).arg(node->bf);
    
    // Добавляем информацию о связном списке
    if (node->listHead) {
        nodeStr += "\n" + indent + "\t";
        
        ListNode* current = node->listHead;
        bool first = true;
        
        while (current) {
            if (!first) {
                nodeStr += " -> ";
            }
            
            // Форматируем данные узла связного списка
            nodeStr += QString("[%1, %2, %3кг, %4]")
                .arg(current->data.phone)
                .arg(current->data.receiver)
                .arg(current->data.weight)
                .arg(current->data.date.toString("dd.MM.yyyy"));
            
            current = current->next;
            first = false;
        }
    }
    
    result += nodeStr + "\n";
    
    // Рекурсивно обходим левое и правое поддерево
    buildSimpleTree(node->left, result, level + 1);
    buildSimpleTree(node->right, result, level + 1);
}

static QString buildNodesList(TreeNode* root) {
    if (!root) return "";
    
    LinkedList<NodeInfo> nodes;
    int nodeCounter = 0;
    collectNodesInfo(root, nodes, nodeCounter, 0, 0);
    
    QString result = "\n📋 Содержимое узлов:\n";
    result += "═══════════════════════════════════════════════════════\n";
    
    // Сортируем по номеру узла (простая пузырьковая сортировка)
    for (int i = 0; i < nodes.size() - 1; ++i) {
        for (int j = 0; j < nodes.size() - i - 1; ++j) {
            if (nodes.at(j).nodeNumber > nodes.at(j + 1).nodeNumber) {
                NodeInfo temp = nodes.at(j);
                nodes.setAt(j, nodes.at(j + 1));
                nodes.setAt(j + 1, temp);
            }
        }
    }
    
    for (int i = 0; i < nodes.size(); ++i) {
        const NodeInfo& nodeInfo = nodes.at(i);
        result += QString("\n🔵 Узел %1: 📱 %2 (БФ:%3)\n")
                      .arg(nodeInfo.nodeNumber)
                      .arg(nodeInfo.node->phoneKey)
                      .arg(nodeInfo.node->bf);
        
        ListNode* cur = nodeInfo.node->listHead;
        int index = 1;
        
        if (!cur) {
            result += "   └─ [Список пуст]\n";
        } else {
            ListNode* last = cur;
            while (last->next) last = last->next;
            
            while (cur) {
                bool isLast = (cur == last);
                result += QString("   %1─ [%2] 👤 %3 | ⚖️ %4 кг | 📅 %5")
                              .arg(isLast ? "└" : "├")
                              .arg(index)
                              .arg(cur->data.receiver)
                              .arg(QString::number(cur->data.weight, 'f', 2))
                              .arg(cur->data.date.toString("dd.MM.yyyy"));
                
                // Показываем связи в двусвязном списке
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

// Вычисление высоты дерева
int getTreeHeight(TreeNode* node) {
    if (!node) return 0;
    int leftHeight = getTreeHeight(node->left);
    int rightHeight = getTreeHeight(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

static int getNodeCount(TreeNode* node) {
    if (!node) return 0;
    return 1 + getNodeCount(node->left) + getNodeCount(node->right);
}

static int getRecordCount(TreeNode* node) {
    if (!node) return 0;
    int count = 0;
    ListNode* cur = node->listHead;
    while (cur) {
        count++;
        cur = cur->next;
    }
    return count + getRecordCount(node->left) + getRecordCount(node->right);
}

// Отладочная информация о дереве
QString PackageTree::debugString() const
{
    QString res;
    if (!root) {
        res = "🌳 Дерево пустое";
        return res;
    }
    
    // Добавляем статистику дерева
    int nodeCount = getNodeCount(root);
    int recordCount = getRecordCount(root);
    int height = getTreeHeight(root);
    
    res = QString("🌳 Дерево посылок (AVL):\n");
    res += QString("📊 Статистика: %1 узлов, %2 записей, высота %3\n")
               .arg(nodeCount)
               .arg(recordCount)
               .arg(height);
    res += QString("═══════════════════════════════════════════════════════\n\n");
    
    // Добавляем визуальное представление дерева
    res += buildTreeDiagram(root);
    
    // Добавляем список узлов с их содержимым
    res += buildNodesList(root);
    
    return res;
}
