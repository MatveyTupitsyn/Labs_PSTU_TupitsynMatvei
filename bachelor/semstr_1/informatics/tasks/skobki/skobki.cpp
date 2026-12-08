#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

struct Node{
    char key;
    Node *next = nullptr;
    Node(char n, Node* next){
        key = n;
        this->next = next;
    }
};

struct stack{
    Node *head = nullptr;
    int size = 0;
    void setNode(Node *&temp, char key, Node *next){
        temp = new Node(key,next);
    }
    void push(char n){
        Node *new_node;
        setNode(new_node, n,head);
        head = new_node;
        size++;
    }

    char get_head(){
        return head->key;
    }
    void pop(){
        if (head == nullptr)
            return;
        Node *delete_element = head;
        head = head->next;
        delete delete_element;
        size--;
    }

    void clear(){
        while (head != nullptr){
            pop();
        }
    }

    void print(){
        Node *temp = head;
        while(temp != nullptr){
            cout << temp->key << ' ';
            temp = temp->next;
        }
        cout << endl;
    }
};

int main(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    stack st;
    string s;
    bool is_correct = true;
    cout << "Введите скобки без пробелов: ";
    getline(cin,s);
    for (char x: s){
        if (x == '(' || x == '[' || x == '{')
            st.push(x);
        else if ((x == ')' && st.get_head() == '(') || (x == ']' && st.get_head() == '[') || (x == '}' && st.get_head() == '{'))
            st.pop();
        else{
            is_correct = false;
            break;
        }
    }
    if (st.size != 0)
        is_correct = false;
    if (is_correct)
        cout << "Все правильно!!!";
    else
        cout << "Ошибка!!!";
}