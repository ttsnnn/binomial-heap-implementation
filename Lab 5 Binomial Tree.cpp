#include <iostream>
#include <string>
#include <algorithm>
#include <climits>
#include <stdexcept>
#include <windows.h>
using namespace std;

struct Node {
    int key;
    int degree;
    Node* parent;
    Node* child;
    Node* sibling;

    Node(int k) : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}
};

class BinomialHeap {
private:
    Node* head;

    static void linkTrees(Node* y, Node* z) {
        y->parent = z;
        y->sibling = z->child;
        z->child = y;
        z->degree++;
    }

    static Node* mergeRootLists(Node* h1, Node* h2) {
        if (!h1) return h2;
        if (!h2) return h1;

        Node* head = nullptr;
        Node* tail = nullptr;
        Node* a = h1;
        Node* b = h2;

        if (a->degree <= b->degree) {
            head = a;
            a = a->sibling;
        }
        else {
            head = b;
            b = b->sibling;
        }
        tail = head;

        while (a && b) {
            if (a->degree <= b->degree) {
                tail->sibling = a;
                a = a->sibling;
            }
            else {
                tail->sibling = b;
                b = b->sibling;
            }
            tail = tail->sibling;
        }

        tail->sibling = (a ? a : b);
        return head;
    }

    static Node* unionHeaps(Node* h1, Node* h2) {
        Node* newHead = mergeRootLists(h1, h2);
        if (!newHead) return nullptr;

        Node* prev = nullptr;
        Node* curr = newHead;
        Node* next = curr->sibling;

        while (next) {
            if ((curr->degree != next->degree) ||
                (next->sibling && next->sibling->degree == curr->degree)) {
                prev = curr;
                curr = next;
            }
            else {
                if (curr->key <= next->key) {
                    curr->sibling = next->sibling;
                    linkTrees(next, curr);
                }
                else {
                    if (!prev) newHead = next;
                    else prev->sibling = next;

                    linkTrees(curr, next);
                    curr = next;
                }
            }
            next = curr->sibling;
        }
        return newHead;
    }

    static Node* findMinNode(Node* head) {
        if (!head) return nullptr;
        Node* y = nullptr;
        Node* x = head;
        int minKey = INT_MAX;
        while (x) {
            if (x->key < minKey) {
                minKey = x->key;
                y = x;
            }
            x = x->sibling;
        }
        return y;
    }

    static Node* reverseList(Node* node) {
        Node* prev = nullptr;
        Node* curr = node;
        while (curr) {
            Node* next = curr->sibling;
            curr->sibling = prev;
            curr->parent = nullptr;
            prev = curr;
            curr = next;
        }
        return prev;
    }

    static Node* searchNodeDFS(Node* root, int key) {
        if (!root) return nullptr;
        if (root->key == key) return root;
        Node* res = searchNodeDFS(root->child, key);
        if (res) return res;
        return searchNodeDFS(root->sibling, key);
    }

    static void deleteTree(Node* root) {
        if (!root) return;
        deleteTree(root->child);
        deleteTree(root->sibling);
        delete root;
    }

    static int countNodesDFS(Node* root) {
        if (!root) return 0;
        return 1 + countNodesDFS(root->child) + countNodesDFS(root->sibling);
    }

    static void printTree(Node* root, int indent) {
        if (!root) return;

        for (int i = 0; i < indent; ++i) cout << ' ';
        cout << root->key << " (степінь=" << root->degree << ")\n";

        Node* child = root->child;
        while (child) {
            printTree(child, indent + 2);
            child = child->sibling;
        }
    }

public:
    BinomialHeap() : head(nullptr) {}
    ~BinomialHeap() { deleteTree(head); }

    void insert(int key) {
        Node* node = new Node(key);
        head = unionHeaps(head, node);
    }

    void decreaseKey(Node* x, int newKey) {
        if (!x) return;
        if (newKey > x->key) {
            throw runtime_error("Новий ключ більший за поточний");
        }

        x->key = newKey;
        Node* y = x;
        Node* z = y->parent;

        while (z && y->key < z->key) {
            swap(y->key, z->key);
            y = z;
            z = y->parent;
        }
    }

    bool deleteKey(int key) {
        Node* node = nullptr;
        Node* curr = head;

        while (curr && !node) {
            node = searchNodeDFS(curr, key);
            curr = curr->sibling;
        }
        if (!node) return false;

        decreaseKey(node, INT_MIN);
        extractMin();
        return true;
    }

    int extractMin() {
        if (!head) throw runtime_error("Купа порожня");

        Node* minPrev = nullptr;
        Node* minNode = head;
        Node* prev = nullptr;
        Node* curr = head;
        int minKey = curr->key;

        while (curr) {
            if (curr->key < minKey) {
                minKey = curr->key;
                minPrev = prev;
                minNode = curr;
            }
            prev = curr;
            curr = curr->sibling;
        }

        if (!minPrev) head = minNode->sibling;
        else minPrev->sibling = minNode->sibling;

        Node* childReversed = reverseList(minNode->child);
        int result = minNode->key;
        delete minNode;

        head = unionHeaps(head, childReversed);
        return result;
    }

    int getTotalNodes() const {
        return countNodesDFS(head);
    }

    int getTreeCount() const {
        int count = 0;
        Node* curr = head;
        while (curr) {
            count++;
            curr = curr->sibling;
        }
        return count;
    }

    string getTreeCountBinary() const {
        int count = getTotalNodes();
        if (count == 0) return "0";
        string res;
        while (count > 0) {
            res.push_back((count & 1) ? '1' : '0');
            count >>= 1;
        }
        reverse(res.begin(), res.end());
        return res;
    }

    void printHeap() const {
        if (!head) {
            cout << "Купа порожня.\n";
            return;
        }
        cout << "Біноміальна купа (ліс дерев):\n";
        Node* curr = head;
        int idx = 0;
        while (curr) {
            cout << "Дерево #" << idx++ << " (степінь = " << curr->degree << "):\n";
            printTree(curr, 2);
            curr = curr->sibling;
            cout << "\n";
        }
    }
};

void menu() {
    BinomialHeap heap;
    int choice;

    while (true) {
        cout << "\n===== МЕНЮ БІНОМІАЛЬНОЇ КУПИ =====\n";
        cout << "1. Додати вузол\n";
        cout << "2. Видалити вузол (за ключем)\n";
        cout << "3. Отримати загальну кількість вузлів\n";
        cout << "4. Отримати кількість біноміальних дерев (десяткова і бінарна форма)\n";
        cout << "5. Вивести структуру купи\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";

        if (!(cin >> choice)) break;
        if (choice == 0) break;

        switch (choice) {
        case 1: {
            int key;
            cout << "Введіть ключ: ";
            cin >> key;
            heap.insert(key);
            cout << "Вузол додано: " << key << "\n";
            break;
        }
        case 2: {
            int key;
            cout << "Введіть ключ вузла для видалення: ";
            cin >> key;
            if (heap.deleteKey(key))
                cout << "Вузол із ключем " << key << " видалено.\n";
            else
                cout << "Ключ не знайдено у структурі.\n";
            break;
        }
        case 3: {
            cout << "Загальна кількість вузлів: " << heap.getTotalNodes() << "\n";
            break;
        }
        case 4: {
            int trees = heap.getTreeCount();
            string bin = heap.getTreeCountBinary();
            cout << "Кількість дерев (десяткова): " << trees << "\n";
            cout << "Кількість дерев (бінарна): " << bin << "\n";
            break;
        }
        case 5: {
            heap.printHeap();
            break;
        }
        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    menu();
    return 0;
}