#include <iostream>
//#include <vector>
#include <Windows.h>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int value) {
    if (!root) return new Node(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else
        root->right = insertNode(root->right, value);

    return root;
}

Node* searchNode(Node* root, int value) {
    if (!root || root->data == value) return root;

    if (value < root->data)
        return searchNode(root->left, value);
    else
        return searchNode(root->right, value);
}

Node* findMin(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int value) {
    if (!root) return nullptr;

    if (value < root->data)
        root->left = deleteNode(root->left, value);
    else if (value > root->data)
        root->right = deleteNode(root->right, value);
    else {
        // 1. Немає дітей
        if (!root->left && !root->right) {
            delete root;
            return nullptr;
        }
        // 2. Один нащадок
        else if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // 3. Два нащадки
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// ===== ВИВІД ДЕРЕВА (симетричний) =====
void printTree(Node* root) {
    if (!root) return;

    printTree(root->left);
    cout << root->data << " ";
    printTree(root->right);
}

int getHeight(Node* root) {
    if (!root) return 0;

    int left = getHeight(root->left);
    int right = getHeight(root->right);

    return max(left, right) + 1;
}

void printPathWithDepth(Node* root, int depth) {
    if (!root) return;

    cout << root->data << " ";

    if (depth == 1) return;

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    if (leftHeight >= rightHeight)
        printPathWithDepth(root->left, depth - 1);
    else
        printPathWithDepth(root->right, depth - 1);
}

void printLongestPath(Node* root) {
    if (!root) return;

    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);

    cout << root->data << " ";

    if (leftHeight >= rightHeight)
        printLongestPath(root->left);
    else
        printLongestPath(root->right);
}

Node* createTree() {
    Node* root = nullptr;
    int n, value;

    cout << "Скільки елементів: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> value;
        root = insertNode(root, value);
    }

    return root;
}

void menu() {
    cout << "\n--- МЕНЮ ---\n";
    cout << "1. Створити дерево\n";
    cout << "2. Додати вузол\n";
    cout << "3. Видалити вузол\n";
    cout << "4. Пошук вузла\n";
    cout << "5. Вивести дерево\n";
    cout << "6. Максимальна глибина\n";
    cout << "7. Найдовший шлях\n";
    cout << "0. Вихід\n";
}

int main() {
    Node* root = nullptr;
    int choice, value;

    do {
        menu();
        cin >> choice;

        switch (choice) {
        case 1:
            root = createTree();
            break;

        case 2:
            cout << "Введіть значення: ";
            cin >> value;
            root = insertNode(root, value);
            break;

        case 3:
            cout << "Введіть значення для видалення: ";
            cin >> value;
            root = deleteNode(root, value);
            break;

        case 4:
            cout << "Введіть значення для пошуку: ";
            cin >> value;
            if (searchNode(root, value))
                cout << "Знайдено\n";
            else
                cout << "Не знайдено\n";
            break;

        case 5:
            printTree(root);
            cout << endl;
            break;

        case 6:
            cout << "Глибина: " << getHeight(root) << endl;
            break;

        case 7:
            cout << "Найдовший шлях: ";
            printLongestPath(root);
            cout << endl;
            break;

        }

    } while (choice != 0);

    return 10;
}