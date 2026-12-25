#pragma once
#include "Ticket.h"
#include "PriorityQueue.h"
class Waiting_UR : public PriorityQueue<Ticket*>{
protected:
    bool compare(Ticket* first, Ticket* second) override{
        if (first->getPR() != second->getPR()){
            return first->getPR() > second->getPR();
        }
        if (first->getQT() != second->getQT()){
            return first->getQT() < second->getQT();
        }
        return first->getR_id() < second->getR_id();
    }
};