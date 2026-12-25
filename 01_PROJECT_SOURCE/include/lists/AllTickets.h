#pragma once
#include "Ticket.h"
#include "Queue.h"
class All_Tickets : public Queue<Ticket*>{
public:
    bool containsRID(int rid) const{
        Node* current = front;
        while (current != nullptr){
            if (current->data != nullptr &&current->data->getR_id() == rid){
                return true;
            }
            current = current->next;
        }
        return false;
    }
    Ticket* removeByRID(int rid){
        Node* current = front;
        Node* previous = nullptr;
        while (current != nullptr){
            if (current->data != nullptr &&current->data->getR_id() == rid){
                Ticket* result = current->data;
                if (previous == nullptr){
                    front = current->next;
                }
                else{
                    previous->next = current->next;
                }
                if (current == rear){
                    rear = previous;
                }
                delete current;
                count--;
                return result;
            }
            previous = current;
            current = current->next;
        }
        return nullptr;
    }
};