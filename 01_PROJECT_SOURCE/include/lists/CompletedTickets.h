#pragma once
#include "Ticket.h"
#include "PriorityQueue.h"
class Completed_Tickets : public PriorityQueue<Ticket*>{
protected:
    bool compare(Ticket* first, Ticket* second) override{
        if (first->getFT() != second->getFT()){
            return first->getFT() < second->getFT();
        }
        return first->getR_id() < second->getR_id();
    }
};