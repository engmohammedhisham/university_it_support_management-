#pragma once
#include "Ticket.h"
#include "Queue.h"
class Waiting_SR : public Queue<Ticket*>
{
};
