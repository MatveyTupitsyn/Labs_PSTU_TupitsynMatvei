#include <clocale>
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
    void sort() { // сортировка вставками с пошаговым выводом
        if (size < 2) return;
        int *a = new int[size];
        int j = 0;
        for (Odinary *p = head; p != nullptr; p = p->next, j++)
            a[j] = p->key;

        cout << "Пошаговая сортировка вставками (однонаправленный список):" << endl;
        for (int i = 1; i < size; i++) {
            int key = a[i];
            int k = i - 1;
            while (k >= 0 && a[k] > key) {
                a[k + 1] = a[k];
                k--;
            }
            a[k + 1] = key;

            cout << "Шаг " << i << " (вставка " << key << "): ";
            for (int m = 0; m < size; m++)
                cout << a[m] << ' ';
            cout << endl;
        }

        Odinary *p = head;
        for (int i = 0; i < size; i++, p = p->next)
            p->key = a[i];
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
    setlocale(LC_ALL,".UTF8");
    List arr;
    arr.pushback(5);
    arr.pushfront(6);
    arr.pushback(7);
    arr.print();
    arr.add_els(3, 2);
    arr.sort();
    arr.print();

}