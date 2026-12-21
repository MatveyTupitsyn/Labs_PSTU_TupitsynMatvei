#include <iostream>
using namespace std;

struct node{
    int key;
    node *next = nullptr;
    node (int n){
        key = n;
    }
};

struct queue{
    node *head = nullptr;
    node *tail = nullptr;
    int size = 0;

    void pushback(int n){
        if (head == nullptr){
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


    queue(int size){//создается очередь с заданным размером
        int n;
        for (int i = 0;i < size;i++){
            cin >> n;
            pushback(n);
        }
    }
    void pop(){//удаляет спереди
        node *temp = head->next;
        delete head;
        head = temp;
        size--;
    }
    
    void remove_elem(int k){// удаление элемента с заданным значением
        if (size == 0){
            cout << "Очередь пуста" << endl;
            return;
        }
        int i = 1;
        while (i <= size){
            if (head->key != k){
                pushback(head->key);
                pop();
                i++;
            }
            else {
                pop();
            }
        }
    }

    void add_elem(int count, int number){
        for (int i = 1; i < number; i++){
            pushback(head->key);
            pop();
        }
        int key;
        for (int i = 1;i <= count;i++){
            cin >> key;
            pushback(key);
        }

        for (int i = 0; i < size - count;i++){
            pushback(head->key);
            pop();
        }
    }

    void print(){
        node *temp = head;
        while (temp != nullptr){
            cout << temp->key << ' ';
            temp = temp->next;
        }
        cout << endl;
    }


    ~queue(){
        while (head != nullptr){
            pop();
        }
    }
}; 

int main(){
    queue q(5);
    q.print();
    q.pop();
    q.pushback(5);
    q.add_elem(5, 2);
    q.print();
    q.remove_elem(5);
    q.print();
}

