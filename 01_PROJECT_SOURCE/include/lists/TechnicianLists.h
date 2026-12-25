#pragma once
#include "Technician.h"
#include "PriorityQueue.h"
class TechnicianPriorityQueue : public PriorityQueue<Technician*>{
public:
    bool contains(Technician* t);
    Technician* remove(Technician* t);
    Technician* peek();
    Technician* remove();
    Technician* findByRequestID(int RID);
};
class FreeSTQueue : public TechnicianPriorityQueue
{
protected:
    bool compare(Technician* t1, Technician* t2) override;
};
class FreeGTQueue : public TechnicianPriorityQueue{
protected:
    bool compare(Technician* t1, Technician* t2) override;
};
class BusyTechniciansQueue : public TechnicianPriorityQueue{
protected:
    bool compare(Technician* t1, Technician* t2) override;
};
class TechnicianLists{
private:
    FreeSTQueue freeST;
    FreeGTQueue freeGT;
    BusyTechniciansQueue busy;
public:
    bool addFreeTechnician(Technician* t);
    bool moveFreeToBusy(Technician* t);
    bool assignTicket(Technician* technician, Ticket* ticket,int currentTime, int serviceDuration);
    bool moveBusyToFree(Technician* t);
    bool moveBusyToFree(Technician* t, int currentTime);
    Technician* getNextFreeST();
    Technician* getNextFreeGT();
    Technician* getNextBusy();
    Technician* getBusyAt(int index);
    Technician* findBusyByRequestID(int RID);
    Technician* removeNextFreeST();
    Technician* removeNextFreeGT();
    Technician* removeNextBusy();
    bool isInAnyList(Technician* t);
    int freeSTSize();
    int freeGTSize();
    int busySize();
};
