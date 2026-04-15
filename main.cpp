#include <iostream>

struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Функція, яка створює та повертає новий вузол
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

// Функція для додавання елемента в кінець списку (для формування списку)
void appendNode(Node*& head, Node*& tail, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

// Функція для виведення списку на екран
void printList(Node* head) {
    if (head == nullptr) {
        std::cout << "Список порожній." << std::endl;
        return;
    }
    Node* current = head;
    while (current != nullptr) {
        std::cout << current->data << " ";
        current = current->next;
    }
    std::cout << std::endl;
}

// Функція, яка виконує завдання: вставляє V2 перед кожним V1
void insertBeforeValue(Node*& head, int v1, int v2) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == v1) {
            Node* newNode = createNode(v2);

            //  Налаштовуємо вказівники нового вузла
            newNode->next = current;
            newNode->prev = current->prev;

            //  Оновлюємо вказівник 'next' попереднього вузла
            if (current->prev != nullptr) {
                current->prev->next = newNode;
            }
            else {
                // Якщо вставляємо перед першим елементом, новий вузол стає головою
                head = newNode;
            }

            // Оновлюємо вказівник 'prev' поточного вузла
            current->prev = newNode;
        }
        // Переходимо до наступного елемента (пропускаючи щойно вставлений)
        current = current->next;
    }
}

// Функція для звільнення пам'яті (запобігання витоку пам'яті)
void clearList(Node*& head) {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    Node* head = nullptr;
    Node* tail = nullptr;

    // Формування заданого списку
    int initialValues[] = { 10, 20, 30, 20, 40 };
    for (int val : initialValues) {
        appendNode(head, tail, val);
    }

    // Роздруковуємо початковий список
    std::cout << "Початковий список: ";
    printList(head);

    int v1 = 20; // Значення, перед яким потрібно вставити
    int v2 = 99; // Значення, яке вставляємо

    // Вставляємо v2 перед v1
    std::cout << "Вставляємо " << v2 << " перед кожним " << v1 << "..." << std::endl;
    insertBeforeValue(head, v1, v2);

    // Виводимо результат на екран
    std::cout << "Результат:         ";
    printList(head);

    // Очищаємо пам'ять перед завершенням роботи
    clearList(head);

    return 0;
}