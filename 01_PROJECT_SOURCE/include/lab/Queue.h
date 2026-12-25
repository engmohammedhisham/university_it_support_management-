#pragma once
template <class T>
class Queue{
protected:
    struct Node{
        T data;
        Node* next;
    };
    Node* front;
    Node* rear;
    int count;
public:
    Queue(){
        front = nullptr;
        rear = nullptr;
        count = 0;
    }
    virtual ~Queue(){
        clear();
    }
    bool isEmpty() const{
        return front == nullptr;
    }
    bool enqueue(T value){
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;
        if (isEmpty()){
            front = newNode;
        }
        else{
            rear->next = newNode;
        }
        rear = newNode;
        count++;
        return true;
    }
    bool dequeue(T& value){
        if (isEmpty()){
            return false;
        }
        Node* temp = front;
        value = temp->data;
        front = front->next;
        if (front == nullptr){
            rear = nullptr;
        }
        delete temp;
        count--;
        return true;
    }
    bool peek(T& value) const{
        if (isEmpty()){
            return false;
        }
        value = front->data;
        return true;
    }
    bool getAt(int index, T& value) const{
        if (index < 0 || index >= count){
            return false;
        }
        Node* current = front;
        for (int i = 0; i < index; i++){
            current = current->next;
        }
        value = current->data;
        return true;
    }
    int getCount() const{
        return count;
    }

    void clear(){
        while (front != nullptr){
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }
};