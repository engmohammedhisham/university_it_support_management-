#pragma once
#include "Ticket.h"
#include "WaitingNR.h"
#include "WaitingSR.h"
#include "WaitingUR.h"
#include "TechnicianLists.h"
#include "CompletedTickets.h"
#include "CancelledTickets.h"
#include "ProblemConfiguration.h"
class ITUnit{
private:
    Waiting_NR waitingNR;
    Waiting_SR waitingSR;
    Waiting_UR waitingUR;
    TechnicianLists technicians;
public:
    bool addWaitingTicket(Ticket* ticket);
    bool addFreeTechnician(Technician* technician);
    int assignWaitingTickets(int currentTime,Problem_Configuration& configurations);
    int completeDueServices(int currentTime, Completed_Tickets& finished);
    bool cancelTicket(int RID, int currentTime, Cancelled_Tickets& cancelled);
    bool cancelOneWaitingNR(Cancelled_Tickets& cancelled);
    bool moveOneURToFinished(Completed_Tickets& finished);
    bool moveOneSRToFinished(Completed_Tickets& finished);
    bool moveOneNRToFinished(Completed_Tickets& finished);
    bool moveOneSTToBusy();
    bool moveOneGTToBusy();
    bool moveOneBusyToFree();
    Ticket* getWaitingTicketAt(TicketType type, int index);
    Technician* getBusyTechnicianAt(int index);
    int getWaitingNRCount();
    int getWaitingSRCount();
    int getWaitingURCount();
    int getTotalWaitingCount();
    int getFreeSTCount();
    int getFreeGTCount();
    int getBusyTechnicianCount();
};