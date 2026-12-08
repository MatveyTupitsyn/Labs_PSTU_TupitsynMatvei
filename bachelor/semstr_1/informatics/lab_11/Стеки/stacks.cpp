#include <cstddef>
#include <iostream>
using namespace std;

struct Node{
    int key;
    Node *next = nullptr;
    Node(int n, Node* next){
        key = n;
        this->next = next;
    }
};

struct stack{
    Node *head = nullptr;
    int size = 0;
    void setNode(Node *&temp, int key, Node *next){
        temp = new Node(key,next);
    }
    void push(int n){
        Node *new_node;
        setNode(new_node, n,head);
        head = new_node;
        size++;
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
    stack st;
    for (int i = 0; i < 10; i++)
        st.push(i);
    st.print();
    st.pop();
    st.print();
}