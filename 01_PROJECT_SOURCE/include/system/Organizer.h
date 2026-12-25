#pragma once
#include <string>
using namespace std;
#include "Location.h"
#include "ProblemConfiguration.h"
#include "CancellationRecord.h"
#include "Ticket.h"
#include "Technician.h"
#include "ITUnit.h"
#include "AllRequests.h"
#include "AllTickets.h"
#include "AllTechnicians.h"
#include "CompletedTickets.h"
#include "CancelledTickets.h"
class UI;
class Organizer{
private:
    Locations locations;
    Problem_Configuration problemConfigurations;
    Cancellation_Records cancellationRecords;
    All_Tickets allTickets;
    All_Requests allRequests;
    All_Technicians allTechnicians;
    ITUnit itUnit;
    Completed_Tickets completedTickets;
    Cancelled_Tickets cancelledTickets;
    int ticketLimit;
    bool ticketsDistributed;
    int finalSimulationTime;
    int lastRequestTime;
    int lastCancellationTime;
    bool processArrivals(int currentTime);
    void processCancellations(int currentTime);
    bool writeOutputFile(const string& fileName, int simulationTime);
public:
    Organizer();
    ~Organizer();
    Organizer(const Organizer&) = delete;
    Organizer& operator=(const Organizer&) = delete;
    bool loadInputFile(const string& fileName);
    bool initializeLocations(int number);
    bool setLocation(int id, const string& name);
    bool addProblemConfiguration(int pc, char category, int duration);
    ProblemConfiguration* findByPC(int pc);
    bool prepareTickets(int number);
    bool createTicket(int rid, int qt, int lid, int pc,TicketType type, int priority);
    bool createTechnicians(int stCount, int gtCount);
    bool addCancellationRecord(int ct, int rid);
    bool distributeTickets();
    bool performRandomAction(int randomNumber);
    void runSimpleSimulator(UI& ui);
    void runSimpleSimulator(UI& ui, bool interactive,const string& outputFileName);
    int getTicketCount();
    int getCompletedCount();
    int getCancelledCount();
    int getCancellationRecordCount();
    int getLocationCount();
    int getLocationTicketCount(int LID);
    int getTechnicianCount();
    int getFinalSimulationTime();
    Locations& getLocations();
    ITUnit& getITUnit();
    Completed_Tickets& getCompletedTickets();
    Cancelled_Tickets& getCancelledTickets();
};