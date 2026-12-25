#include "Technician.h"
Technician::Technician(int technicianID, Type technicianType)
{
    id = technicianID;
    type = technicianType;
    currentTicket = nullptr;
    status = FREE;
    startTime = -1;
    finishTime = -1;
    releaseTime = -1;
    requestID = -1;
    totalBusyTime = 0;
}
int Technician::getID() const {
    return id;
}
Technician::Type Technician::getType() const {
    return type; 
}
Technician::Status Technician::getStatus() const {
    return status;
}
void Technician::setStatus(Status newStatus) {
    status = newStatus;
}
Ticket* Technician::getCurrentTicket() const {
    return currentTicket;
}
int Technician::getStartTime() const {
    return startTime;
}
int Technician::getFinishTime() const {
    return finishTime;
}
int Technician::getReleaseTime() const {
    return releaseTime;
}
int Technician::getRequestID() const {
    return requestID;
}
int Technician::getTotalBusyTime() const {
    return totalBusyTime;
}
bool Technician::startTicket(Ticket* ticket, int time, int serviceDuration){
    if (ticket == nullptr || status != FREE || currentTicket != nullptr){
        return false;
    }
    if (!ticket->assignToTechnician(id, time, serviceDuration)){
        return false;
    }
    currentTicket = ticket;
    status = BUSY;
    startTime = time;
    finishTime = ticket->getFT();
    releaseTime = -1;
    requestID = ticket->getR_id();
    return true;
}

bool Technician::finishTicket(int time){
    if (status != BUSY || currentTicket == nullptr || time < finishTime){
        return false;
    }
    return currentTicket->completeService(time);
}
void Technician::releaseTicket(int time){
    if (startTime >= 0 && time >= startTime){
        totalBusyTime += time - startTime;
    }
    releaseTime = time;
    currentTicket = nullptr;
    status = FREE;
    startTime = -1;
    finishTime = -1;
    requestID = -1;
}

void Technician::setBusyTestData(int finish, int request){
    finishTime = finish;
    requestID = request;
}