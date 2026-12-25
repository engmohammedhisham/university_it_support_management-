#pragma once
template <class T>
class PriorityQueue {
protected:
    struct Node {
        T data;
        Node* next;
    };
    Node* front;
    Node* rear;
    int count;
    virtual bool compare(T a, T b) = 0;
public:
    PriorityQueue() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }
    virtual ~PriorityQueue() {
        clear();
    }
    bool isEmpty() const {
        return front == nullptr;
    }
    bool insert(T value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;
        if (isEmpty() || compare(value, front->data)) {
            newNode->next = front;
            front = newNode;
            if (rear == nullptr) {
                rear = newNode;
            }
        }
        else {
            Node* current = front;
            while (current->next != nullptr && !compare(value, current->next->data)) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
            if (newNode->next == nullptr) {
                rear = newNode;
            }
        }

        count++;
        return true;
    }
    bool dequeue(T& value) {
        if (isEmpty()) {
            return false;
        }
        Node* temp = front;
        value = front->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        count--;
        return true;
    }
    bool peek(T& value) const {
        if (isEmpty()) {
            return false;
        }
        value = front->data;
        return true;
    }
    bool getAt(int index, T& value) const {
        if (index < 0 || index >= count) {
            return false;
        }
        Node* current = front;
        for (int i = 0; i < index; i++) {
            current = current->next;
        }
        value = current->data;
        return true;
    }
    int getCount() const {
        return count;
    }
    void clear() {
        while (front != nullptr) {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }
};