#include "ITUnit.h"
bool ITUnit::addWaitingTicket(Ticket* ticket){
    if (ticket == nullptr || ticket->getStatus() == Canceled ||ticket->getStatus() == Completed || ticket->getStatus() == In_Service){
        return false;
    }
    ticket->setStatus(Waiting);
    if (ticket->getType() == NR){
        return waitingNR.enqueue(ticket);
    }
    if (ticket->getType() == SR){
        return waitingSR.enqueue(ticket);
    }
    if (ticket->getType() == UR){
        return waitingUR.insert(ticket);
    }
    return false;
}
bool ITUnit::addFreeTechnician(Technician* technician){
    return technicians.addFreeTechnician(technician);
}

int ITUnit::assignWaitingTickets(int currentTime,Problem_Configuration& configurations){
    int assigned = 0;
    Ticket* ticket = nullptr;
    Ticket* removed = nullptr;
    Technician* technician = nullptr;
    ProblemConfiguration* problem = nullptr;
    while (waitingUR.peek(ticket)){
        if (ticket == nullptr){
            break;
        }
        problem = configurations.findByPC(ticket->getPC());
        if (problem == nullptr || !problem->isValidFor(UR)){
            break;
        }
        technician = technicians.getNextFreeGT();
        if (technician == nullptr){
            technician = technicians.getNextFreeST();
        }
        if (technician == nullptr){
            break;
        }
        if (!technicians.assignTicket(technician, ticket, currentTime,problem->getDuration()))
        {
            break;
        }
        if (!waitingUR.dequeue(removed) || removed != ticket){
            break;
        }
        assigned++;
    }

    while (waitingSR.peek(ticket))
    {
        if (ticket == nullptr)
        {
            break;
        }

        problem = configurations.findByPC(ticket->getPC());
        if (problem == nullptr || !problem->isValidFor(SR))
        {
            break;
        }

        technician = technicians.getNextFreeST();
        if (technician == nullptr)
        {
            break;
        }

        if (!technicians.assignTicket(technician, ticket, currentTime,problem->getDuration()))
        {
            break;
        }

        if (!waitingSR.dequeue(removed) || removed != ticket)
        {
            break;
        }

        assigned++;
    }

    while (waitingNR.peek(ticket))
    {
        if (ticket == nullptr)
        {
            break;
        }

        problem = configurations.findByPC(ticket->getPC());
        if (problem == nullptr || !problem->isValidFor(NR))
        {
            break;
        }

        technician = technicians.getNextFreeGT();
        if (technician == nullptr)
        {
            break;
        }

        if (!technicians.assignTicket(technician, ticket, currentTime,
            problem->getDuration()))
        {
            break;
        }

        if (!waitingNR.dequeue(removed) || removed != ticket)
        {
            break;
        }

        assigned++;
    }

    return assigned;
}

int ITUnit::completeDueServices(int currentTime, Completed_Tickets& finished)
{
    int completed = 0;

    while (true)
    {
        Technician* technician = technicians.getNextBusy();
        if (technician == nullptr || technician->getFinishTime() > currentTime)
        {
            break;
        }

        Ticket* ticket = technician->getCurrentTicket();
        if (ticket == nullptr || !technician->finishTicket(currentTime))
        {
            break;
        }

        if (!finished.insert(ticket))
        {
            break;
        }

        if (!technicians.moveBusyToFree(technician, currentTime))
        {
            break;
        }

        completed++;
    }

    return completed;
}

bool ITUnit::cancelTicket(int RID, int currentTime,
    Cancelled_Tickets& cancelled)
{
    Ticket* ticket = waitingNR.findByTicketID(RID);
    if (ticket != nullptr)
    {
        if (!ticket->cancel(currentTime))
        {
            return false;
        }

        Ticket* removed = waitingNR.removeByTicketID(RID);
        if (removed == nullptr)
        {
            return false;
        }

        return cancelled.enqueue(removed);
    }

    Technician* technician = technicians.findBusyByRequestID(RID);
    if (technician == nullptr)
    {
        return false;
    }

    ticket = technician->getCurrentTicket();
    if (ticket == nullptr || ticket->getR_id() != RID ||
        !ticket->cancel(currentTime))
    {
        return false;
    }

    if (!cancelled.enqueue(ticket))
    {
        return false;
    }

    return technicians.moveBusyToFree(technician, currentTime);
}

bool ITUnit::cancelOneWaitingNR(Cancelled_Tickets& cancelled)
{
    Ticket* ticket = nullptr;
    if (!waitingNR.dequeue(ticket))
    {
        return false;
    }

    ticket->setStatus(Canceled);
    return cancelled.enqueue(ticket);
}

bool ITUnit::moveOneURToFinished(Completed_Tickets& finished)
{
    Ticket* ticket = nullptr;
    if (!waitingUR.dequeue(ticket))
    {
        return false;
    }
    ticket->setStatus(Completed);
    return finished.insert(ticket);
}

bool ITUnit::moveOneSRToFinished(Completed_Tickets& finished)
{
    Ticket* ticket = nullptr;
    if (!waitingSR.dequeue(ticket))
    {
        return false;
    }
    ticket->setStatus(Completed);
    return finished.insert(ticket);
}

bool ITUnit::moveOneNRToFinished(Completed_Tickets& finished)
{
    Ticket* ticket = nullptr;
    if (!waitingNR.dequeue(ticket))
    {
        return false;
    }
    ticket->setStatus(Completed);
    return finished.insert(ticket);
}

bool ITUnit::moveOneSTToBusy()
{
    Technician* technician = technicians.getNextFreeST();
    return technician != nullptr && technicians.moveFreeToBusy(technician);
}

bool ITUnit::moveOneGTToBusy()
{
    Technician* technician = technicians.getNextFreeGT();
    return technician != nullptr && technicians.moveFreeToBusy(technician);
}

bool ITUnit::moveOneBusyToFree()
{
    Technician* technician = technicians.getNextBusy();
    return technician != nullptr && technicians.moveBusyToFree(technician);
}

Ticket* ITUnit::getWaitingTicketAt(TicketType type, int index)
{
    Ticket* ticket = nullptr;

    if (type == UR)
    {
        if (waitingUR.getAt(index, ticket))
        {
            return ticket;
        }
        return nullptr;
    }

    if (type == SR)
    {
        if (waitingSR.getAt(index, ticket))
        {
            return ticket;
        }
        return nullptr;
    }

    if (type == NR)
    {
        if (waitingNR.getAt(index, ticket))
        {
            return ticket;
        }
        return nullptr;
    }

    return nullptr;
}

Technician* ITUnit::getBusyTechnicianAt(int index)
{
    return technicians.getBusyAt(index);
}

int ITUnit::getWaitingNRCount() {
    return waitingNR.getCount(); 
}
int ITUnit::getWaitingSRCount() {
    return waitingSR.getCount();
}
int ITUnit::getWaitingURCount() { 
    return waitingUR.getCount();
}
int ITUnit::getTotalWaitingCount(){
    return waitingNR.getCount() + waitingSR.getCount() + waitingUR.getCount();
}

int ITUnit::getFreeSTCount() {
    return technicians.freeSTSize(); 
}
int ITUnit::getFreeGTCount() {
    return technicians.freeGTSize();
}
int ITUnit::getBusyTechnicianCount() {
    return technicians.busySize();
}