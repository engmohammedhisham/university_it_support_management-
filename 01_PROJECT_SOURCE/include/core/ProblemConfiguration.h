#pragma once
#include "Ticket.h"
#include "Queue.h"
class ProblemConfiguration{
private:
    int PC;
    char category;
    int duration;
public:
    ProblemConfiguration();
    ProblemConfiguration(int pc, char c, int d);
    int getPC();
    char getCategory();
    int getDuration();
    bool isValidFor(TicketType type);
};
class Problem_Configuration : public Queue<ProblemConfiguration>{
public:
    bool addConfiguration(int pc, char category, int duration);
    ProblemConfiguration* findByPC(int pc);
    bool isValidFor(int pc, TicketType type);
};
