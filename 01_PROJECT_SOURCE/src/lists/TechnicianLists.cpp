#include "TechnicianLists.h"
bool TechnicianPriorityQueue::contains(Technician* t)
{
    Node* curr = front;
    while (curr != nullptr)
    {
        if (curr->data == t)
        {
            return true;
        }
        curr = curr->next;
    }
    return false;
}
Technician* TechnicianPriorityQueue::remove(Technician* t)
{
    Node* curr = front;
    Node* prev = nullptr;

    while (curr != nullptr)
    {
        if (curr->data == t)
        {
            if (prev == nullptr)
            {
                front = curr->next;
            }
            else
            {
                prev->next = curr->next;
            }

            if (curr == rear)
            {
                rear = prev;
            }

            Technician* result = curr->data;
            delete curr;
            count--;
            return result;
        }

        prev = curr;
        curr = curr->next;
    }

    return nullptr;
}

Technician* TechnicianPriorityQueue::peek()
{
    Technician* t = nullptr;
    if (PriorityQueue<Technician*>::peek(t))
    {
        return t;
    }
    return nullptr;
}

Technician* TechnicianPriorityQueue::remove()
{
    Technician* t = nullptr;
    if (PriorityQueue<Technician*>::dequeue(t))
    {
        return t;
    }
    return nullptr;
}
Technician* TechnicianPriorityQueue::findByRequestID(int RID){
    Node* curr = front;
    while (curr != nullptr){
        if (curr->data != nullptr && curr->data->getRequestID() == RID){
            return curr->data;
        }
        curr = curr->next;
    }
    return nullptr;
}
bool FreeSTQueue::compare(Technician* t1, Technician* t2){
    return t1->getID() < t2->getID();
}
bool FreeGTQueue::compare(Technician* t1, Technician* t2){
    return t1->getID() < t2->getID();
}
bool BusyTechniciansQueue::compare(Technician* t1, Technician* t2){
    if (t1->getFinishTime() != t2->getFinishTime()){
        return t1->getFinishTime() < t2->getFinishTime();
    }
    if (t1->getRequestID() != t2->getRequestID()){
        return t1->getRequestID() < t2->getRequestID();
    }
    return t1->getID() < t2->getID();
}
bool TechnicianLists::addFreeTechnician(Technician* t){
    if (t == nullptr || t->getStatus() != Technician::FREE || isInAnyList(t)){
        return false;
    }
    if (t->getType() == Technician::ST){
        return freeST.insert(t);
    }
    else{
        return freeGT.insert(t);
    }
}
bool TechnicianLists::moveFreeToBusy(Technician* t){
    if (t == nullptr || busy.contains(t)){
        return false;
    }
    Technician* removed = nullptr;
    if (t->getType() == Technician::ST){
        removed = freeST.remove(t);
    }
    else{
        removed = freeGT.remove(t);
    }
    if (removed == nullptr){
        return false;
    }
    if (!busy.insert(removed)){
        if (t->getType() == Technician::ST){
            freeST.insert(t);
        }
        else{
            freeGT.insert(t);
        }
        return false;
    }
    t->setStatus(Technician::BUSY);
    return true;
}
bool TechnicianLists::assignTicket(Technician* technician, Ticket* ticket,int currentTime, int serviceDuration){
    if (technician == nullptr || ticket == nullptr ||technician->getStatus() != Technician::FREE ||technician->getCurrentTicket() != nullptr || busy.contains(technician)){
        return false;
    }
    Technician* removed = nullptr;
    if (technician->getType() == Technician::ST){
        removed = freeST.remove(technician);
    }
    else{
        removed = freeGT.remove(technician);
    }
    if (removed == nullptr){
        return false;
    }
    if (!technician->startTicket(ticket, currentTime, serviceDuration)){
        if (technician->getType() == Technician::ST){
            freeST.insert(technician);
        }
        else {
            freeGT.insert(technician);
        }
        return false;
    }
    busy.insert(technician);
    return true;
}
bool TechnicianLists::moveBusyToFree(Technician* t){
    if (t == nullptr){
        return false;
    }
    int time = t->getFinishTime();
    if (time < 0){
        time = t->getStartTime();
    }
    if (time < 0){
        time = 0;
    }
    return moveBusyToFree(t, time);
}

bool TechnicianLists::moveBusyToFree(Technician* t, int currentTime)
{
    if (t == nullptr)
    {
        return false;
    }
    Ticket* ticket = t->getCurrentTicket();
    if (ticket != nullptr && ticket->getStatus() != Completed &&
        ticket->getStatus() != Canceled)
    {
        return false;
    }
    Technician* removed = busy.remove(t);
    if (removed == nullptr)
    {
        return false;
    }
    t->releaseTicket(currentTime);
    if (t->getType() == Technician::ST){
        return freeST.insert(removed);
    }
    else{
        return freeGT.insert(removed);
    }
}
Technician* TechnicianLists::getNextFreeST() {
    return freeST.peek();
}
Technician* TechnicianLists::getNextFreeGT() {
    return freeGT.peek();
}
Technician* TechnicianLists::getNextBusy() {
    return busy.peek();
}

Technician* TechnicianLists::getBusyAt(int index)
{
    Technician* technician = nullptr;
    if (busy.getAt(index, technician))
    {
        return technician;
    }
    return nullptr;
}

Technician* TechnicianLists::findBusyByRequestID(int RID)
{
    return busy.findByRequestID(RID);
}

Technician* TechnicianLists::removeNextFreeST() {
    return freeST.remove();
}
Technician* TechnicianLists::removeNextFreeGT() {
    return freeGT.remove();
}
Technician* TechnicianLists::removeNextBusy() { 
    return busy.remove();
}
bool TechnicianLists::isInAnyList(Technician* t){
    return freeST.contains(t) || freeGT.contains(t) || busy.contains(t);
}
int TechnicianLists::freeSTSize() {
    return freeST.getCount();
}
int TechnicianLists::freeGTSize() { 
    return freeGT.getCount();
}
int TechnicianLists::busySize() {
    return busy.getCount(); 
}