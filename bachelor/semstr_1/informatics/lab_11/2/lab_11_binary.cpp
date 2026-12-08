#include <iostream>
using namespace std;

struct Node{
    int key;
    Node *next = nullptr;
    Node *prev = nullptr;
    Node(int n){
        key = n;
    }
};

struct List{
    Node *head = nullptr;
    Node *tail = nullptr;
    int size = 0;
    void pushfront(int n){
        Node *temp = new Node(n);
        if (head == nullptr){
            head = temp;
            tail = head;
            size++;
            return;
        }
        head->prev = temp;
        temp->next = head;
        head = temp;
        size++;
    }
    void pushback(int n){
        Node *temp = new Node(n);
        if (head == nullptr){
            head = temp;
            tail = head;
            size++;
            return;
        }
        tail->next = temp;
        temp->prev = tail;
        tail = temp;
        size++;
    }
    void print(){// выводит все элементы списка
        Node *p = head;
        while(p){
            cout << p->key << ' ';
            p = p->next;
        }
        cout << endl;
    }

    void popback(){
        if (head == nullptr)
            return;
        else if (head->next == nullptr){
            delete head;
            head = nullptr;
            tail = nullptr;
            size = 0;
        }
        else{
            Node *temp = head;
            while (temp->next != tail)
                temp = temp->next;
            delete temp->next;
            tail = temp;
            temp->next = nullptr;
            size--;
        }
    }
    void popfront(){
        if (head == nullptr)
            return;
        else if (head->next == nullptr){
            delete head;
            head = nullptr;
            tail = nullptr;
            size = 0;
        }
        else{
            Node *temp = head->next;
            delete head;
            head = temp;
            head->prev = nullptr;
            size--;
        }
    }
    Node* get(int index){
        if (index < 0 || index >= size)
            return nullptr;
        Node* temp = head;
        for (int i = 0; i < index; i++)
            temp = temp->next;
        return temp;
    }
    void insert(int index, int n){ // вставляет на место индекса, смещая другие
        Node* new_od = new Node(n);
        Node* p = get(index);
        if (p == nullptr){
            delete new_od;
            return;
        }
        else if (p->next == nullptr){
            pushback(new_od->key);
            delete new_od;
            return;
        }
        new_od->next = p->next;
        p->next = new_od;
        new_od->prev = p;
        p->next->prev = new_od;
        size++;
    }
    void postinsert(int index, int n){// вставляет новый элемент после заданного индекса
        insert(index+1,n);
    }
    void preinsert(int index, int n){// вставляет новый элемент перед заданным индексом
        insert(index-1,n);
    }

    void add_els(int k,int index){
        for (int i = 0;i < k;i++){
            int n;
            cin >> n;
            insert(index,n);
            
        }
    }

    void sort(){//сортировка вставками
        int j = 0, s = size;
        int *a = new int[s];
        for (Node *i = head; i != nullptr ; i = i->next, j++)
            a[j] = i->key;
        for (int i = 0;i < s; i++){
            int min = a[i], k;
            for (int j = i; j < s;j++){
                if (a[j] <= min){
                    min = a[j];
                    k = j;
                }
            }
            a[k] = a[i];
            a[i] = min;
        }

        for (int i = 0; i < s; i++){
            pushback(a[i]);
            popfront();
        }
        delete[] a;
    }

    void deleter(int k, int index){ // удаляем k элементов, начиная с index+1
        Node *start = get(index), *end = start;
        if (start == nullptr){
            for (int i = 0; i < k; i++)
                popfront();
            return;
        }
        for (int i = 0; i < k && end != nullptr; i++)
            end = end->next;
        if (end == nullptr){
            for (int i = 0; i < k; i++)
                popback();
            return;
        }
        Node *temp = start->next;
        for (int i = 0; i < k; i++){
            Node *del_el = temp;
            temp = temp->next;
            delete del_el;
        }
        start->next = end;
    }
    ~List(){
        while(head != nullptr)
            popback();
        head = nullptr;
        size = 0;
    }
};

int main(){
    List arr;
    arr.pushfront(5);
    arr.add_els(5,0);
    arr.print();
    arr.pushback(5);
    arr.print();
    arr.popfront();
    arr.print();
    arr.sort();
    arr.print();
}