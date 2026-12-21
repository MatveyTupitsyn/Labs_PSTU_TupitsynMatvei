#include <iostream>
using namespace std;

struct Node {
    int key;
    Node *next = nullptr;
    Node(int n, Node* next) {
        key = n;
        this->next = next;
    }
};

struct stack {
    Node *head = nullptr;
    int size = 0;

    void setNode(Node *&temp, int key, Node *next) {
        temp = new Node(key, next);
    }

    // Базовое добавление в начало (вершину стека)
    void push(int n) {
        Node *new_node;
        setNode(new_node, n, head);
        head = new_node;
        size++;
    }

    // Базовое удаление из начала (вершины стека)
    void pop() {
        if (head == nullptr)
            return;
        Node *delete_element = head;
        head = head->next;
        delete delete_element;
        size--;
    }

    // Получение значения верхнего элемента
    int top() {
        if (head != nullptr)
            return head->key;
        return -1;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    // 7. Удаление всего стека
    void clear() {
        while (head != nullptr) {
            pop();
        }
    }

    void print() {
        if (isEmpty()) {
            cout << "Стек пуст" << endl;
            return;
        }
        Node *temp = head;
        while (temp != nullptr) {
            cout << temp->key << ' ';
            temp = temp->next;
        }
        cout << endl;
    }

    // 2.1 Добавление элемента в начало (вершину)
    void pushFront(int n) {
        push(n);
    }

    // 2.2 Добавление элемента в конец (дно стека)
    void pushBack(int n) {
        stack temp;
        while (!isEmpty()) {
            temp.push(top());
            pop();
        }
        push(n);
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 2.3 Добавление элемента по заданному индексу (0 - вершина)
    void insertAt(int index, int n) {
        if (index < 0 || index > size) {
            cout << "Некорректный индекс!" << endl;
            return;
        }
        stack temp;
        for (int i = 0; i < index; i++) {
            temp.push(top());
            pop();
        }
        push(n);
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 3.1 Добавление элемента ПЕРЕД заданным значением (target)
    void insertBefore(int target, int n) {
        stack temp;
        bool found = false;
        while (!isEmpty()) {
            if (top() == target) {
                found = true;
                break;
            }
            temp.push(top());
            pop();
        }
        if (found) {
            push(n);
        } else {
            cout << "Элемент " << target << " не найден." << endl;
        }
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 3.2 Добавление элемента ПОСЛЕ заданного значения (target)
    void insertAfter(int target, int n) {
        stack temp;
        bool found = false;
        while (!isEmpty()) {
            int val = top();
            temp.push(val);
            pop();
            if (val == target) {
                found = true;
                break;
            }
        }
        if (found) {
            push(n);
        } else {
            cout << "Элемент " << target << " не найден." << endl;
        }
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 4.1 Удаление k элементов, начиная с заданного индекса
    void eraseK(int index, int k) {
        if (index < 0 || index >= size || k <= 0) {
            cout << "Некорректные параметры удаления!" << endl;
            return;
        }
        stack temp;
        for (int i = 0; i < index; i++) {
            temp.push(top());
            pop();
        }
        for (int i = 0; i < k && !isEmpty(); i++) {
            pop();
        }
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 4.2 Добавление k элементов, начиная с заданного индекса
    void insertK(int index, int k) {
        if (index < 0 || index > size || k <= 0) {
            cout << "Некорректные параметры вставки!" << endl;
            return;
        }
        stack temp;
        for (int i = 0; i < index; i++) {
            temp.push(top());
            pop();
        }
        cout << "Введите " << k << " элементов для вставки: ";
        stack inputTemp;
        for (int i = 0; i < k; i++) {
            int val;
            cin >> val;
            inputTemp.push(val);
        }
        // Перекладываем в обратном порядке, чтобы сохранить последовательность ввода
        while (!inputTemp.isEmpty()) {
            push(inputTemp.top());
            inputTemp.pop();
        }
        while (!temp.isEmpty()) {
            push(temp.top());
            temp.pop();
        }
    }

    // 6. Сортировка стека методом вставки (по возрастанию от вершины к дну)
    void insertionSort() {
        stack sorted;
        while (!isEmpty()) {
            int curr = top();
            pop();
            // Для сортировки по убыванию поменять знак '<' на '>'
            while (!sorted.isEmpty() && sorted.top() < curr) {
                push(sorted.top());
                sorted.pop();
            }
            sorted.push(curr);
        }
        // Переносим отсортированные элементы обратно в основной стек
        while (!sorted.isEmpty()) {
            push(sorted.top());
            sorted.pop();
        }
    }
};

int main() {
    setlocale(LC_ALL, ".UTF8");
    stack st;

    for (int i = 0; i < 6; i++)
        st.push(i * 10);
    cout << "Исходный стек: ";
    st.print();

    // Пункт 2
    st.pushFront(99);
    st.pushBack(11);
    st.insertAt(2, 55);
    cout << "После вставок в начало (99), конец (11) и по индексу 2 (55): ";
    st.print();

    // Пункт 3
    st.insertBefore(30, 35);
    st.insertAfter(30, 25);
    cout << "После вставки 35 перед 30 и 25 после 30: ";
    st.print();

    // Пункт 4
    st.eraseK(1, 3);
    cout << "После удаления 3 элементов с индекса 1: ";
    st.print();

    st.insertK(2, 2);
    cout << "После добавления 2 элементов с индекса 2: ";
    st.print();

    // Пункт 6
    st.insertionSort();
    cout << "После сортировки вставками (по возрастанию): ";
    st.print();

    // Пункт 7
    st.clear();
    cout << "После полного удаления стека: ";
    st.print();

    return 0;
}
