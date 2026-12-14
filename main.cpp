#include <iostream>
#include <clocale>
#include <limits>

using namespace std;

// Структура узла дерева
struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// --- Вспомогательные функции ---

// Создание нового узла
Node* createNode(int val) {
    return new Node(val);
}

// Вставка элемента в дерево (рекурсивно)
Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return createNode(val);
    }
    if (val < root->data) {
        root->left = insert(root->left, val);
    } else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    // Если равен, ничего не делаем (дубликаты не добавляем)
    return root;
}

// Поиск минимального узла в поддереве
Node* findMin(Node* root) {
    while (root && root->left != nullptr) {
        root = root->left;
    }
    return root;
}

// Удаление узла
Node* deleteNode(Node* root, int val) {
    if (root == nullptr) return root;

    if (val < root->data) {
        root->left = deleteNode(root->left, val);
    } else if (val > root->data) {
        root->right = deleteNode(root->right, val);
    } else {
        // Нашли узел
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Узел с двумя детьми: ищем минимальный в правом поддереве
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// Поиск элемента
Node* search(Node* root, int val) {
    if (root == nullptr || root->data == val) return root;
    if (val < root->data) return search(root->left, val);
    return search(root->right, val);
}

// Вывод дерева (красивый, повернутый на 90 градусов)
void printTree(Node* root, int space = 0) {
    if (root == nullptr) return;
    const int INDENT = 5;
    space += INDENT;
    printTree(root->right, space);
    cout << endl;
    for (int i = INDENT; i < space; i++) cout << " ";
    cout << root->data << endl;
    printTree(root->left, space);
}

// Прямой обход (Preorder: корень-лево-право)
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

// Симметричный обход (Inorder: лево-корень-право)
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Обратный обход (Postorder: лево-право-корень)
void postorder(Node* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Количество узлов
int countNodes(Node* root) {
    if (root == nullptr) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Количество листьев (узлов без детей)
int countLeaves(Node* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return countLeaves(root->left) + countLeaves(root->right);
}

// Высота дерева
int getHeight(Node* root) {
    if (root == nullptr) return 0;
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Поиск максимального узла
Node* findMax(Node* root) {
    while (root && root->right != nullptr) {
        root = root->right;
    }
    return root;
}

// Сумма всех элементов
int sumElements(Node* root) {
    if (root == nullptr) return 0;
    return root->data + sumElements(root->left) + sumElements(root->right);
}

// Глубина элемента (корень - 0)
int getDepth(Node* root, int val, int depth = 0) {
    if (root == nullptr) return -1;
    if (root->data == val) return depth;
    if (val < root->data) return getDepth(root->left, val, depth + 1);
    return getDepth(root->right, val, depth + 1);
}

// Поиск родителя элемента
Node* findParent(Node* root, int val) {
    if (root == nullptr) return nullptr;
    if (root->left && root->left->data == val) return root;
    if (root->right && root->right->data == val) return root;

    if (val < root->data) return findParent(root->left, val);
    return findParent(root->right, val);
}

// Проверка на пустоту
bool isEmpty(Node* root) {
    return root == nullptr;
}

// Очистка дерева (удаление всех узлов)
void clearTree(Node*& root) {
    if (root == nullptr) return;
    clearTree(root->left);
    clearTree(root->right);
    delete root;
    root = nullptr;
}

// --- Главная функция ---

int main() {
    setlocale(LC_ALL, "Russian");

    Node* root = nullptr;
    int choice, val;

    do {
        cout << "\n========== МЕНЕДЖЕР ДЕРЕВЬЕВ ==========\n";
        cout << "1. Добавить элемент\n";
        cout << "2. Удалить элемент\n";
        cout << "3. Найти элемент\n";
        cout << "4. Вывести дерево\n";
        cout << "5. Прямой обход (Preorder)\n";
        cout << "6. Симметричный обход (Inorder)\n";
        cout << "7. Обратный обход (Postorder)\n";
        cout << "8. Количество узлов\n";
        cout << "9. Количество листьев\n";
        cout << "10. Высота дерева\n";
        cout << "11. Минимальный элемент\n";
        cout << "12. Максимальный элемент\n";
        cout << "13. Сумма элементов\n";
        cout << "14. Глубина элемента\n";
        cout << "15. Родитель элемента\n";
        cout << "16. Проверить пустоту дерева\n";
        cout << "17. Очистить дерево\n";
        cout << "18. Выход\n";
        cout << "=======================================\n";
        cout << "Выберите действие: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: введите число!" << endl;
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Введите значение для добавления: ";
                cin >> val;
                root = insert(root, val);
                cout << "Элемент добавлен." << endl;
                break;

            case 2:
                cout << "Введите значение для удаления: ";
                cin >> val;
                if (search(root, val) == nullptr) {
                    cout << "Ошибка: элемент " << val << " не найден!" << endl;
                } else {
                    root = deleteNode(root, val);
                    cout << "Элемент удален." << endl;
                }
                break;

            case 3:
                cout << "Введите значение для поиска: ";
                cin >> val;
                if (search(root, val) != nullptr) {
                    cout << "Элемент " << val << " найден в дереве." << endl;
                } else {
                    cout << "Элемент " << val << " не найден." << endl;
                }
                break;

            case 4:
                if (isEmpty(root)) {
                    cout << "Дерево пусто." << endl;
                } else {
                    cout << "Дерево (повернуто на 90 градусов):" << endl;
                    printTree(root);
                }
                break;

            case 5:
                if (isEmpty(root)) cout << "Дерево пусто." << endl;
                else { cout << "Preorder: "; preorder(root); cout << endl; }
                break;

            case 6:
                if (isEmpty(root)) cout << "Дерево пусто." << endl;
                else { cout << "Inorder: "; inorder(root); cout << endl; }
                break;

            case 7:
                if (isEmpty(root)) cout << "Дерево пусто." << endl;
                else { cout << "Postorder: "; postorder(root); cout << endl; }
                break;

            case 8:
                cout << "Количество узлов: " << countNodes(root) << endl;
                break;

            case 9:
                cout << "Количество листьев: " << countLeaves(root) << endl;
                break;

            case 10:
                cout << "Высота дерева: " << getHeight(root) << endl;
                break;

            case 11:
                if (isEmpty(root)) cout << "Дерево пусто." << endl;
                else cout << "Минимальный элемент: " << findMin(root)->data << endl;
                break;

            case 12:
                if (isEmpty(root)) cout << "Дерево пусто." << endl;
                else cout << "Максимальный элемент: " << findMax(root)->data << endl;
                break;

            case 13:
                cout << "Сумма элементов: " << sumElements(root) << endl;
                break;

            case 14:
                cout << "Введите значение элемента: ";
                cin >> val;
                {
                    int depth = getDepth(root, val);
                    if (depth == -1) cout << "Элемент не найден." << endl;
                    else cout << "Глубина элемента " << val << ": " << depth << endl;
                }
                break;

            case 15:
                cout << "Введите значение элемента: ";
                cin >> val;
                if (isEmpty(root) || root->data == val) {
                    cout << "У элемента " << val << " нет родителя (он корень или дерево пусто)." << endl;
                } else {
                    Node* parent = findParent(root, val);
                    if (parent) cout << "Родитель элемента " << val << ": " << parent->data << endl;
                    else cout << "Элемент не найден." << endl;
                }
                break;

            case 16:
                cout << (isEmpty(root) ? "Дерево пусто." : "Дерево не пусто.") << endl;
                break;

            case 17:
                clearTree(root);
                cout << "Дерево очищено." << endl;
                break;

            case 18:
                clearTree(root);
                cout << "Выход из программы." << endl;
                break;

            default:
                cout << "Неверный пункт меню!" << endl;
        }
    } while (choice != 18);

    return 0;
}
