#pragma once
#include "Ticket.h"
#include "Queue.h"
class Cancelled_Tickets : public Queue<Ticket*>
{
};
