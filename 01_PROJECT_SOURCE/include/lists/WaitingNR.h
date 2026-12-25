#pragma once
#include "Ticket.h"
#include "Queue.h"
class Waiting_NR : public Queue<Ticket*>{
public:
    Ticket* findByTicketID(int RID){
        Node* current = front;
        while (current != nullptr){
            if (current->data != nullptr &&current->data->getR_id() == RID){
                return current->data;
            }
            current = current->next;
        }
        return nullptr;
    }
    Ticket* removeByTicketID(int RID){
        Node* current = front;
        Node* previous = nullptr;
        while (current != nullptr){
            if (current->data != nullptr &&current->data->getR_id() == RID){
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