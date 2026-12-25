#pragma once
#include "Ticket.h"
#include "Queue.h"
class All_Requests : public Queue<Ticket*>
{
};