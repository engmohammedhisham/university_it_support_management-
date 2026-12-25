#include "Organizer.h"
#include "FileLoader.h"
#include "UI.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
Organizer::Organizer(){
    ticketLimit = 0;
    ticketsDistributed = false;
    finalSimulationTime = 0;
    lastRequestTime = 0;
    lastCancellationTime = 0;
}
Organizer::~Organizer(){
    Ticket* ticket = nullptr;
    while (allTickets.dequeue(ticket)) { 
        delete ticket;
    }
    Technician* technician = nullptr;
    while (allTechnicians.dequeue(technician)) { 
        delete technician;
    }
}

bool Organizer::loadInputFile(const string& fileName){
    FileLoader loader;
    return loader.load(fileName, *this);
}

bool Organizer::initializeLocations(int number){
    return locations.initialize(number);
}

bool Organizer::setLocation(int id, const string& name){
    return locations.setLocation(id, name);
}
bool Organizer::addProblemConfiguration(int pc, char category, int duration){
    return problemConfigurations.addConfiguration(pc, category, duration);
}
ProblemConfiguration* Organizer::findByPC(int pc){
    return problemConfigurations.findByPC(pc);
}
bool Organizer::prepareTickets(int number){
    if (number < 0 || allTickets.getCount() != 0 || ticketLimit != 0) {
        return false;
    }
    ticketLimit = number;
    return true;
}

bool Organizer::createTicket(int rid, int qt, int lid, int pc, TicketType type, int priority){
    if (allTickets.getCount() >= ticketLimit || rid <= 0 || qt < 1 ||qt < lastRequestTime || locations.getByLID(lid) == nullptr ||allTickets.containsRID(rid)){
        return false;
    }
    Ticket* ticket = new Ticket(rid, qt, lid, pc, type, priority);
    if (!allTickets.enqueue(ticket)){
        delete ticket;
        return false;
    }
    if (!allRequests.enqueue(ticket)){
        Ticket* rollback = allTickets.removeByRID(rid);
        delete rollback;
        return false;
    }
    locations.incrementTicketCount(lid);
    lastRequestTime = qt;
    return true;
}
bool Organizer::createTechnicians(int stCount, int gtCount){
    if (stCount < 0 || gtCount < 0 || allTechnicians.getCount() != 0) { 
        return false;
    }
    int id = 1;
    for (int i = 0; i < stCount; i++){
        Technician* technician = new Technician(id++, Technician::ST);
        if (!allTechnicians.enqueue(technician)){
            delete technician;
            return false;
        }
        if (!itUnit.addFreeTechnician(technician)) {
            return false;
        }
    }

    for (int i = 0; i < gtCount; i++){
        Technician* technician = new Technician(id++, Technician::GT);
        if (!allTechnicians.enqueue(technician)){
            delete technician;
            return false;
        }

        if (!itUnit.addFreeTechnician(technician)) { 
            return false;
        }
    }
    return true;
}
bool Organizer::addCancellationRecord(int ct, int rid){
    if (ct < 1 || rid <= 0 || ct < lastCancellationTime) { 
        return false;
    }
    CancellationRecord record(ct, rid);
    if (!cancellationRecords.enqueue(record)) {
        return false;
    }
    lastCancellationTime = ct;
    return true;
}
bool Organizer::distributeTickets(){
    ticketsDistributed = true;
    return true;
}
bool Organizer::processArrivals(int currentTime){
    Ticket* ticket = nullptr;
    while (allRequests.peek(ticket) && ticket != nullptr &&ticket->getQT() == currentTime){
        if (!allRequests.dequeue(ticket)) { 
            return false;
        }
        if (!itUnit.addWaitingTicket(ticket)) {
            return false; 
        }
    }
    return true;
}
void Organizer::processCancellations(int currentTime){
    CancellationRecord record;
    while (cancellationRecords.peek(record) && record.getCT() == currentTime){
        if (!cancellationRecords.dequeue(record)) { 
            break; 
        }
        itUnit.cancelTicket(record.getRID(), currentTime, cancelledTickets);
    }
}

bool Organizer::performRandomAction(int randomNumber){
    if (randomNumber < 1 || randomNumber > 100) { 
        return false;
    }

    if (randomNumber >= 10 && randomNumber < 20) {
        return itUnit.moveOneURToFinished(completedTickets);
    }
    if (randomNumber >= 20 && randomNumber < 30) {
        return itUnit.moveOneSRToFinished(completedTickets);
    }
    if (randomNumber >= 30 && randomNumber < 45) { 
        return itUnit.moveOneNRToFinished(completedTickets); 
    }
    if (randomNumber >= 45 && randomNumber < 50) {
        return itUnit.cancelOneWaitingNR(cancelledTickets);
    }
    if (randomNumber >= 50 && randomNumber < 60) {
        return itUnit.moveOneSTToBusy(); 
    }
    if (randomNumber >= 60 && randomNumber < 70) {
        return itUnit.moveOneGTToBusy();
    }
    if (randomNumber >= 70 && randomNumber < 85) {
        return itUnit.moveOneBusyToFree();
    }
    return false;
}
void Organizer::runSimpleSimulator(UI& ui){
    const bool interactive = ui.chooseMode();
    runSimpleSimulator(ui, interactive, "output.txt");
}
void Organizer::runSimpleSimulator(UI& ui, bool interactive, const string& outputFileName){
    if (!ticketsDistributed){
        ui.showSimulationError("Input records have not been prepared.");
        return;
    }
    ui.showLoadedMessage(getTicketCount(), interactive);
    int currentTime = 1;
    bool simulationValid = true;
    while (true){
        itUnit.completeDueServices(currentTime, completedTickets);
        if (!processArrivals(currentTime)){
            simulationValid = false;
            ui.showSimulationError("Could not insert an arriving ticket.");
            break;
        }
        processCancellations(currentTime);
        itUnit.assignWaitingTickets(currentTime, problemConfigurations);
        if (interactive) { ui.showState(currentTime, itUnit, completedTickets, cancelledTickets); }

        const bool allInputsConsumed = allRequests.isEmpty() && cancellationRecords.isEmpty();
        const bool allQueuesEmpty = itUnit.getTotalWaitingCount() == 0 &&
            itUnit.getBusyTechnicianCount() == 0;

        if (allInputsConsumed && allQueuesEmpty) { break; }

        if (allInputsConsumed && itUnit.getBusyTechnicianCount() == 0 &&
            itUnit.getTotalWaitingCount() > 0)
        {
            simulationValid = false;
            ui.showSimulationError("Simulation cannot continue: waiting tickets have no eligible available technician.");
            break;
        }

        if (currentTime == numeric_limits<int>::max())
        {
            simulationValid = false;
            ui.showSimulationError("Simulation time limit reached.");
            break;
        }

        currentTime++;
    }

    finalSimulationTime = currentTime;
    const bool outputCreated = writeOutputFile(outputFileName, finalSimulationTime);

    ui.showEnd(finalSimulationTime, completedTickets.getCount(),
        cancelledTickets.getCount(), outputCreated,
        simulationValid, interactive, outputFileName);
}

bool Organizer::writeOutputFile(const string& fileName, int simulationTime)
{
    ofstream output(fileName.c_str());
    if (!output.is_open()) { return false; }

    int requestNR = 0, requestSR = 0, requestUR = 0;
    int completedNR = 0, completedSR = 0, completedUR = 0;
    double waitingTotal = 0.0, resolutionTotal = 0.0;

    Ticket* ticket = nullptr;

    for (int i = 0; i < allTickets.getCount(); i++)
    {
        if (!allTickets.getAt(i, ticket) || ticket == nullptr) { continue; }

        if (ticket->getType() == NR) {
            requestNR++;
        }
        else if (ticket->getType() == SR) {
            requestSR++;
        }
        else if (ticket->getType() == UR) {
            requestUR++;
        }

        if (ticket->getStatus() == Completed)
        {
            if (ticket->getType() == NR) {
                completedNR++; 
            }
            else if (ticket->getType() == SR) {
                completedSR++; 
            }
            else if (ticket->getType() == UR) {
                completedUR++;
            }

            waitingTotal += ticket->getWaitingTime();
            resolutionTotal += ticket->getFT() - ticket->getQT();
        }
    }

    output << "FT RID QT WT ST AT TID LID\n";

    for (int i = 0; i < completedTickets.getCount(); i++){
        if (!completedTickets.getAt(i, ticket) || ticket == nullptr) {
            continue; 
        }

        output << ticket->getFT() << ' '
            << ticket->getR_id() << ' '
            << ticket->getQT() << ' '
            << ticket->getWaitingTime() << ' '
            << ticket->getST() << ' '
            << ticket->getAT() << ' '
            << ticket->getTechnicianID() << ' '
            << ticket->getL_id() << '\n';
    }

    const int totalRequests = requestNR + requestSR + requestUR;
    const int totalCompleted = completedNR + completedSR + completedUR;
    const int totalCancelled = cancelledTickets.getCount();
    const int technicianCount = allTechnicians.getCount();

    int specialistCount = 0, generalCount = 0, totalBusyTime = 0;
    Technician* technician = nullptr;

    for (int i = 0; i < technicianCount; i++)
    {
        if (!allTechnicians.getAt(i, technician) || technician == nullptr) { continue; }

        if (technician->getType() == Technician::ST) { specialistCount++; }
        else {
            generalCount++;
        }

        totalBusyTime += technician->getTotalBusyTime();
    }

    double averageWaiting = 0.0;
    if (totalCompleted > 0) { 
        averageWaiting = waitingTotal / totalCompleted;
    }

    double averageResolution = 0.0;
    if (totalCompleted > 0) { 
        averageResolution = resolutionTotal / totalCompleted;
    }

    double averageBusy = 0.0;
    if (technicianCount > 0) { 
        averageBusy = static_cast<double>(totalBusyTime) / technicianCount;
    }

    double averageUtilization = 0.0;
    if (technicianCount > 0 && simulationTime > 0){
        averageUtilization = 100.0 * totalBusyTime /(static_cast<double>(technicianCount) * simulationTime);
    }
    output << fixed << setprecision(2);
    output << "\nRequests: " << totalRequests
        << " [NR: " << requestNR
        << ", SR: " << requestSR
        << ", UR: " << requestUR << "]\n";
    output << "Completed: " << totalCompleted
        << " [NR: " << completedNR
        << ", SR: " << completedSR
        << ", UR: " << completedUR << "]\n";
    output << "Cancelled: " << totalCancelled << '\n';
    output << "Locations: " << locations.getCount() << '\n';
    output << "Technicians: " << technicianCount
        << " [Specialist: " << specialistCount
        << ", General: " << generalCount << "]\n";
    output << "Average waiting time: " << averageWaiting << '\n';
    output << "Average resolution time: " << averageResolution << '\n';
    output << "Average busy time: " << averageBusy << '\n';
    output << "Simulation time: " << simulationTime << '\n';
    output << "Average utilisation: " << averageUtilization << "%\n";

    output << "\nIndividual busy times:";

    for (int i = 0; i < technicianCount; i++)
    {
        if (!allTechnicians.getAt(i, technician) || technician == nullptr) { continue; }

        output << " technician " << technician->getID()
            << " = " << technician->getTotalBusyTime() << ';';
    }
    output << " Total = " << totalBusyTime << " minutes.\n";
    output << "\nTickets by location:\n";

    for (int lid = 1; lid <= locations.getCount(); lid++)
    {
        Location* location = locations.getByLID(lid);
        if (location != nullptr)
        {
            output << "Location " << lid << " (" << location->getName()<< "): " << location->getTicketCount() << '\n';
        }
    }
    output.close();
    return output.good();
}
int Organizer::getTicketCount() { 
    return allTickets.getCount();
}
int Organizer::getCompletedCount() { 
    return completedTickets.getCount(); 
}
int Organizer::getCancelledCount() {
    return cancelledTickets.getCount();
}
int Organizer::getCancellationRecordCount() {
    return cancellationRecords.getCount();
}
int Organizer::getLocationCount() {
    return locations.getCount();
}
int Organizer::getTechnicianCount() { 
    return allTechnicians.getCount(); 
}
int Organizer::getFinalSimulationTime() { 
    return finalSimulationTime;
}

int Organizer::getLocationTicketCount(int lid){
    Location* location = locations.getByLID(lid);
    if (location == nullptr) {
        return -1;
    }
    return location->getTicketCount();
}

Locations& Organizer::getLocations() {
    return locations;
}
ITUnit& Organizer::getITUnit() {
    return itUnit;
}
Completed_Tickets& Organizer::getCompletedTickets() { 
    return completedTickets;
}
Cancelled_Tickets& Organizer::getCancelledTickets() { 
    return cancelledTickets;
}