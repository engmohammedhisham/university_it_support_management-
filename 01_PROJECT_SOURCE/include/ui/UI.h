#pragma once
#include <iostream>
#include <string>
#include "ITUnit.h"
#include "CompletedTickets.h"
#include "CancelledTickets.h"
using namespace std;
class UI{
public:
    bool chooseMode();
    bool readFileNames(string& inputFileName,string& outputFileName);
    void showLoadedMessage(int ticketCount, bool interactive);
    void showState(int currentMinute,ITUnit& unit,Completed_Tickets& finished,Cancelled_Tickets& cancelled);
    void showSimulationError(const char* message);
    void showEnd(int simulationTime, int completedCount, int cancelledCount,
    bool outputCreated, bool simulationValid, bool interactive,const string& outputFileName);
};