#include <iostream>
using namespace std;

struct Odinary{
    int key;
    Odinary* next;
    Odinary(int a){
        key = a;
        next = nullptr;
    }
};
struct List{
    Odinary *head, *tail;
    int size = 0;
    List(){
        head = nullptr;
        tail = nullptr;
    }
    void pushfront(int n){ // добавляем елемент n перед всеми стоящими
        Odinary *temp = new Odinary(n);
        if (head == nullptr){ // если все изначально пусто, новый узел делаем головой
            head = temp;
            tail = head;
            size++;
            return;
        }
        temp->next = head; //новый узел - голова
        head = temp;
        size++; // увеличиваем размер
    }
    
    void pushback(int n){ // новый элемент со значением n будет добавлен в конец списка, станет новым "хвостом" 
        Odinary *temp = new Odinary(n);
        if (head == nullptr){
            head = temp;
            tail = head;
            size++;
            return;
        }
        tail->next = temp;
        tail = temp;
        size++;
    }
    void print(){// выводит все элементы списка
        Odinary *p = head;
        while(p){
            cout << p->key << ' ';
            p = p->next;
        }
        cout << endl;
    }
    
    void popback(){ //удаляет последний элемент в списке
        if (head == nullptr)
            return;
        else if (head->next == nullptr){
            delete head;
            head = nullptr;
            size = 0;
        }
        else{
            Odinary *temp = head;
            while (temp->next != tail)
                temp = temp->next;
            delete temp->next;
            tail = temp;
            temp->next = nullptr;
            size--;
        }
    }

    void popfront(){ //удаляет первый элемент в списке
        if (head == nullptr)
            return;
        else if (head->next == nullptr){
            delete head;
            head = nullptr;
            size = 0;
        }
        else {
            Odinary *temp = head->next;
            delete head;
            head = temp;
            size--;
        }
    }
    Odinary* get(int index){//возвращает элемент, находящийся под этим индексом
        if (index < 0 || index >= size)
            return nullptr;
        Odinary* temp = head;
        for (int i = 0; i < index; i++)
            temp = temp->next;
        return temp;
    }
    void insert(int index, int n){ // вставляет на место индекса, смещая другие
        Odinary* new_od = new Odinary(n);
        Odinary* p = get(index);
        if (p == nullptr)
            return;
        else if (p->next == nullptr){
            pushback(new_od->key);
            return;
        }
        new_od->next = p->next;
        p->next = new_od;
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
            index++;
            
        }
    }
    void sort(){//сортировка вставками
        int j = 0, s = size;
        int *a = new int[s];
        for (Odinary *i = head; i != nullptr ; i = i->next, j++)
            a[j] = i->key;
        for (int i = 0;i < s; i++){
            int min = a[i], k = i;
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
        Odinary *start = get(index), *end = start;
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
        Odinary *temp = start->next;
        for (int i = 0; i < k; i++){
            Odinary *del_el = temp;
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
    arr.pushback(5);
    arr.pushfront(6);
    arr.pushback(7);
    arr.print();
    arr.add_els(3, 2);
    arr.sort();
    arr.print();

}