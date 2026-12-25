#include "UI.h"
#include <limits>
#include <string>
using namespace std;
bool UI::chooseMode(){
    char choice = '\0';
    while (true) {
        cout << "Choose simulation mode:\n";
        cout << "I - Interactive Mode\n";
        cout << "S - Silent Mode\n";
        cout << "Your choice: ";
        if (!(cin >> choice)){
            cin.clear();
            return false;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 'I' || choice == 'i') { 
            return true;
        }
        if (choice == 'S' || choice == 's') {
            return false;
        }
        cout << "Invalid choice. Enter I or S.\n\n";
    }
}
bool UI::readFileNames(string& inputFileName, string& outputFileName){
    string enteredName;
    cout << "Input file name [" << inputFileName << "]: ";
    if (!getline(cin, enteredName)) {
        return false;
    }
    if (!enteredName.empty()) {
        inputFileName = enteredName; 
    }
    cout << "Output file name [" << outputFileName << "]: ";
    if (!getline(cin, enteredName)) { 
        return false;
    }
    if (!enteredName.empty()) {
        outputFileName = enteredName;
    }

    if (inputFileName.empty() || outputFileName.empty()){
        cout << "File names cannot be empty.\n";
        return false;
    }

    if (inputFileName == outputFileName){
        cout << "Input and output file names must be different.\n";
        return false;
    }

    return true;
}
void UI::showLoadedMessage(int ticketCount, bool interactive){
    cout << "\nInput loaded successfully.\n";
    cout << "Total tickets: " << ticketCount << '\n';
    if (interactive){
        cout << "Interactive Mode - Simulation Starts...\n";
    }
    else{
        cout << "Silent Mode\nSimulation Starts...\n";
    }
}
static void printWaitingIDs(const char* label, ITUnit& unit, TicketType type, int count){
    cout << label;
    if (count <= 0){
        cout << "None\n";
        return;
    }
    bool first = true;
    for (int i = 0; i < count; i++){
        Ticket* ticket = unit.getWaitingTicketAt(type, i);
        if (ticket == nullptr) {
            continue;
        }
        if (!first) {
            cout << ", "; 
        }
        cout << ticket->getR_id();
        first = false;
    }
    if (first) {
        cout << "None";
    }
    cout << '\n';
}
void UI::showState(int currentMinute, ITUnit& unit,Completed_Tickets& finished, Cancelled_Tickets& cancelled){
    cout << "\n========================================\n";
    cout << "Minute: " << currentMinute << '\n';
    cout << "========================================\n";
    printWaitingIDs("Waiting UR (priority order): ", unit, UR, unit.getWaitingURCount());
    printWaitingIDs("Waiting SR (FCFS): ", unit, SR, unit.getWaitingSRCount());
    printWaitingIDs("Waiting NR (FCFS): ", unit, NR, unit.getWaitingNRCount());
    cout << "Available technicians: ST = " << unit.getFreeSTCount()<< ", GT = " << unit.getFreeGTCount() << '\n';
    cout << "Working technicians:\n";
    bool anyWorking = false;
    for (int i = 0; i < unit.getBusyTechnicianCount(); i++){
        Technician* technician = unit.getBusyTechnicianAt(i);
        if (technician == nullptr) { 
            continue; 
        }
        Ticket* ticket = technician->getCurrentTicket();
        cout << "  Technician " << technician->getID() << " (";

        if (technician->getType() == Technician::ST)
        {
            cout << "ST";
        }
        else
        {
            cout << "GT";
        }

        cout << ") - Ticket ";

        if (ticket != nullptr)
        {
            cout << ticket->getR_id();
        }
        else
        {
            cout << -1;
        }

        cout << " - Finish at " << technician->getFinishTime() << '\n';
        anyWorking = true;
    }

    if (!anyWorking) { cout << "  None\n"; }

    cout << "Completed ticket IDs (FT, RID order): ";
    bool firstCompleted = true;

    for (int i = 0; i < finished.getCount(); i++)
    {
        Ticket* ticket = nullptr;
        if (!finished.getAt(i, ticket) || ticket == nullptr) {
            continue;
        }

        if (!firstCompleted) {
            cout << ", ";
        }

        cout << ticket->getR_id();
        firstCompleted = false;
    }

    if (firstCompleted) { cout << "None"; }
    cout << '\n';

    cout << "Accepted cancellations: " << cancelled.getCount() << " [";
    bool firstCancelled = true;

    for (int i = 0; i < cancelled.getCount(); i++)
    {
        Ticket* ticket = nullptr;
        if (!cancelled.getAt(i, ticket) || ticket == nullptr) {
            continue;
        }

        if (!firstCancelled) {
            cout << ", ";
        }
        cout << ticket->getR_id();
        firstCancelled = false;
    }
    cout << "]\n";
    cout << "Press Enter to advance to the next minute...";
    cin.get();
}
void UI::showSimulationError(const char* message){
    cout << "\nSimulation error: " << message << '\n';
}
void UI::showEnd(int simulationTime, int completedCount, int cancelledCount,bool outputCreated, bool simulationValid, bool interactive,const string& outputFileName){
    if (interactive){
        cout << "\nSimulation ended.\n";
        cout << "Simulation time: " << simulationTime << '\n';
        cout << "Completed tickets: " << completedCount << '\n';
        cout << "Cancelled tickets: " << cancelledCount << '\n';
    }
    else{
        cout << "\nSimulation ends.\n";
    }
    if (outputCreated){
        cout << "Output file created: " << outputFileName << '\n';
    }
    else{
        cout << "Output file could not be created: " << outputFileName << '\n';
    }

    if (!simulationValid){
        cout << "Simulation did not complete all requests. Check the error above.\n";
    }
}