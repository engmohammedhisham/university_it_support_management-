#include "Ticket.h"
#include <limits>
using namespace std;
Ticket::Ticket(int r, int q, int l, int p, TicketType t, int priority){
    r_id = r;
    qt = q;
    l_id = l;
    pc = p;
    T = t;
    pr = priority;
    at = -1;
    st = -1;
    ft = -1;
    technician_id = -1;
    s = New;
}
int Ticket::getR_id() const{
    return r_id;
}
int Ticket::getQT() const{
    return qt;
}
int Ticket::getL_id() const{
    return l_id;
}
int Ticket::getPC() const{
    return pc;
}
int Ticket::getPR() const{
    return pr;
}
int Ticket::getAT() const{
    return at;
}
int Ticket::getST() const{
    return st;
}
int Ticket::getFT() const{
    return ft;
}
int Ticket::getTechnicianID() const{
    return technician_id;
}
TicketType Ticket::getType() const{
    return T;
}
TicketStatus Ticket::getStatus() const{
    return s;
}
void Ticket::setAT(int value){
    at = value;
}
void Ticket::setST(int value){
    st = value;
}
void Ticket::setFT(int value){
    ft = value;
}
void Ticket::setStatus(TicketStatus value){
    s = value;
}
bool Ticket::setTechnicianID(int value){
    if (s != Waiting || value <= 0){
        return false;
    }
    if (technician_id != -1 && technician_id != value){
        return false;
    }
    technician_id = value;
    return true;
}
int Ticket::getWaitingTime() const{
    if (st == -1){
        return -1;
    }
    return st - qt;
}
int Ticket::getResolutionTime() const{
    if (s != Completed || ft == -1){
        return -1;
    }
    return ft - qt;
}
bool Ticket::assignToTechnician(int technicianID, int currentTime, int serviceDuration){
    if (s != Waiting ||technicianID <= 0 ||currentTime < qt ||serviceDuration <= 0 ||at != -1 ||st != -1 ||ft != -1 ||(technician_id != -1 && technician_id != technicianID)){
        return false;
    }

    if (currentTime >numeric_limits<int>::max() - serviceDuration){
        return false;
    }

    if (!setTechnicianID(technicianID)){
        return false;
    }
    at = currentTime;
    st = currentTime;
    ft = currentTime + serviceDuration;
    s = In_Service;
    return true;
}
bool Ticket::completeService(int currentTime){
    if (s != In_Service || ft == -1 || currentTime < ft){
        return false;
    }
    s = Completed;
    return true;
}
bool Ticket::cancel(int currentTime){
    if (T != NR || currentTime < qt){
        return false;
    }
    if (s == Waiting){
        s = Canceled;
        return true;
    }
    if (s == In_Service && currentTime > st && currentTime < ft){
        s = Canceled;
        return true;
    }
    return false;
}