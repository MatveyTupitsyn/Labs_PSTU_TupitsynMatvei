#include <iostream>
using namespace std;

struct node {
    int key;
    node *next = nullptr;
    node(int n) {
        key = n;
    }
};

struct queue {
    node *head = nullptr;
    node *tail = nullptr;
    int size = 0;

    // Конструктор по умолчанию (нужен для создания временных очередей)
    queue() {}

    // Конструктор создания очереди с заданным размером
    queue(int n_size) {
        int n;
        for (int i = 0; i < n_size; i++) {
            cin >> n;
            pushback(n);
        }
    }

    // Базовое добавление в конец (хвост) очереди
    void pushback(int n) {
        if (head == nullptr) {
            node *temp = new node(n);
            head = temp;
            tail = temp;
            size = 1;
            return;
        }
        node *temp = new node(n);
        tail->next = temp;
        tail = temp;
        size++;
    }

    // Базовое удаление из начала (головы) очереди
    void pop() {
        if (head == nullptr) return;
        node *temp = head->next;
        delete head;
        head = temp;
        if (head == nullptr) {
            tail = nullptr;
        }
        size--;
    }

    // 7. Удаление всей очереди
    void clear() {
        while (head != nullptr) {
            pop();
        }
    }

    void print() {
        if (head == nullptr) {
            cout << "Очередь пуста" << endl;
            return;
        }
        node *temp = head;
        while (temp != nullptr) {
            cout << temp->key << ' ';
            temp = temp->next;
        }
        cout << endl;
    }

    // 2.1 Добавление элемента в начало очереди
    void pushFront(int n) {
        int current_size = size;
        pushback(n);
        for (int i = 0; i < current_size; i++) {
            pushback(head->key);
            pop();
        }
    }

    // 2.2 Добавление элемента в конец очереди (дублирует pushback)
    void pushBack(int n) {
        pushback(n);
    }

    // 2.3 Добавление элемента по заданному индексу (0 - начало)
    void insertAt(int index, int n) {
        if (index < 0 || index > size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        int current_size = size;
        for (int i = 0; i < index; i++) {
            pushback(head->key);
            pop();
        }
        pushback(n);
        for (int i = index; i < current_size; i++) {
            pushback(head->key);
            pop();
        }
    }

    // 3.1 Добавление элемента ПЕРЕД заданным значением (target)
    void insertBefore(int target, int n) {
        int current_size = size;
        bool inserted = false;
        for (int i = 0; i < current_size; i++) {
            if (!inserted && head->key == target) {
                pushback(n);
                inserted = true;
            }
            pushback(head->key);
            pop();
        }
        if (!inserted) {
            cout << "Элемент " << target << " не найден." << endl;
        }
    }

    // 3.2 Добавление элемента ПОСЛЕ заданного значения (target)
    void insertAfter(int target, int n) {
        int current_size = size;
        bool inserted = false;
        for (int i = 0; i < current_size; i++) {
            int val = head->key;
            pushback(val);
            pop();
            if (!inserted && val == target) {
                pushback(n);
                inserted = true;
            }
        }
        if (!inserted) {
            cout << "Элемент " << target << " не найден." << endl;
        }
    }

    // 4.1 Удаление k элементов, начиная с заданного индекса
    void eraseK(int index, int k) {
        if (index < 0 || index >= size || k <= 0) {
            cout << "Некорректные параметры удаления!" << endl;
            return;
        }
        int current_size = size;
        for (int i = 0; i < index; i++) {
            pushback(head->key);
            pop();
        }
        int del_count = (index + k > current_size) ? (current_size - index) : k;
        for (int i = 0; i < del_count; i++) {
            pop();
        }
        for (int i = index + del_count; i < current_size; i++) {
            pushback(head->key);
            pop();
        }
    }

    // 4.2 Добавление k элементов, начиная с заданного индекса
    void insertK(int index, int k) {
        if (index < 0 || index > size || k <= 0) {
            cout << "Некорректные параметры вставки!" << endl;
            return;
        }
        int current_size = size;
        for (int i = 0; i < index; i++) {
            pushback(head->key);
            pop();
        }
        cout << "Введите " << k << " элементов для вставки: ";
        for (int i = 0; i < k; i++) {
            int val;
            cin >> val;
            pushback(val);
        }
        for (int i = index; i < current_size; i++) {
            pushback(head->key);
            pop();
        }
    }

    // 6. Сортировка очереди методом вставки (по возрастанию)
    void insertionSort() {
        queue sorted;
        while (head != nullptr) {
            int curr = head->key;
            pop();

            int sorted_size = sorted.size;
            bool inserted = false;
            for (int i = 0; i < sorted_size; i++) {
                // Для сортировки по убыванию поменять '>' на '<'
                if (!inserted && sorted.head->key > curr) {
                    sorted.pushback(curr);
                    inserted = true;
                }
                sorted.pushback(sorted.head->key);
                sorted.pop();
            }
            if (!inserted) {
                sorted.pushback(curr);
            }
        }
        // Переносим отсортированные элементы обратно в основную очередь
        while (sorted.head != nullptr) {
            pushback(sorted.head->key);
            sorted.pop();
        }
    }

    ~queue() {
        clear();
    }
};

int main() {
    setlocale(LC_ALL, ".UTF8");
    queue q;
    for (int i = 1; i <= 5; i++) {
        q.pushback(i * 10);
    }
    cout << "Исходная очередь: ";
    q.print();

    // Пункт 2
    q.pushFront(99);
    q.pushBack(11);
    q.insertAt(2, 55);
    cout << "После вставок в начало (99), конец (11) и по индексу 2 (55): ";
    q.print();

    // Пункт 3
    q.insertBefore(30, 35);
    q.insertAfter(30, 25);
    cout << "После вставки 35 перед 30 и 25 после 30: ";
    q.print();

    // Пункт 4
    q.eraseK(1, 3);
    cout << "После удаления 3 элементов с индекса 1: ";
    q.print();

    q.insertK(2, 2);
    cout << "После добавления 2 элементов с индекса 2: ";
    q.print();

    // Пункт 6
    q.insertionSort();
    cout << "После сортировки вставками (по возрастанию): ";
    q.print();

    // Пункт 7
    q.clear();
    cout << "После полного удаления очереди: ";
    q.print();

    return 0;
}
