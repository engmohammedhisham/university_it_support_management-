#pragma once
#include "Ticket.h"
class Technician{
public:
    enum Type { ST, GT };
    enum Status { FREE, BUSY };
private:
    int id;
    Type type;
    Ticket* currentTicket;
    Status status;
    int startTime;
    int finishTime;
    int releaseTime;
    int requestID;
    int totalBusyTime;
public:
    Technician(int technicianID, Type technicianType);
    int getID() const;
    Type getType() const;
    Status getStatus() const;
    void setStatus(Status newStatus);
    Ticket* getCurrentTicket() const;
    int getStartTime() const;
    int getFinishTime() const;
    int getReleaseTime() const;
    int getRequestID() const;
    int getTotalBusyTime() const;
    bool startTicket(Ticket* ticket, int time, int serviceDuration);
    bool finishTicket(int time);
    void releaseTicket(int time);
    void setBusyTestData(int finish, int request);
};