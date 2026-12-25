#include <iostream>
#include <cassert>
#include <fstream>
#include <sstream>
#include <string>
#include "Organizer.h"
#include "UI.h"
using namespace std;
static void writeInput(const string& fileName, const string& content){
    ofstream file(fileName.c_str());
    file << content;
}
static void runSilent(Organizer& organizer)
{
    UI ui;
    istringstream modeInput("S\n");
    streambuf* oldInput = cin.rdbuf(modeInput.rdbuf());
    organizer.runSimpleSimulator(ui);
    cin.rdbuf(oldInput);
    cin.clear();
}
static string readOutput()
{
    ifstream file("output.txt");
    ostringstream content;
    content << file.rdbuf();
    return content.str();
}
void testLocations()
{
    Locations locations;
    assert(locations.initialize(2));
    assert(locations.setLocation(1, "CSAI"));
    assert(locations.setLocation(2, "LAB1"));
    assert(locations.incrementTicketCount(2));
    assert(locations.getByLID(2)->getTicketCount() == 1);
    assert(!locations.incrementTicketCount(3));
    cout << "Locations test passed\n";
}
void testProblemConfiguration()
{
    Problem_Configuration problems;
    assert(problems.addConfiguration(1, 'B', 3));
    assert(problems.addConfiguration(2, 'H', 5));
    assert(problems.findByPC(1) != nullptr);
    assert(problems.findByPC(2) != nullptr);
    assert(problems.findByPC(3) == nullptr);

    ProblemConfiguration first;
    assert(problems.peek(first));
    assert(first.getPC() == 1);
    assert(problems.isValidFor(1, NR));
    assert(problems.isValidFor(1, UR));
    assert(!problems.isValidFor(1, SR));
    assert(problems.isValidFor(2, SR));
    assert(!problems.isValidFor(2, NR));
    assert(problems.getCount() == 2);
    cout << "ProblemConfiguration test passed\n";
}
void testCancellationRecords(){
    Cancellation_Records records;
    CancellationRecord first(3, 101);
    CancellationRecord second(5, 102);
    CancellationRecord result;
    assert(records.enqueue(first));
    assert(records.enqueue(second));
    assert(records.dequeue(result) && result.getCT() == 3 && result.getRID() == 101);
    assert(records.dequeue(result) && result.getCT() == 5 && result.getRID() == 102);
    cout << "CancellationRecords test passed\n";
}
void testFileLoading(){
    Organizer organizer;
    assert(organizer.loadInputFile("sample_input.txt"));
    assert(organizer.getLocationCount() == 4);
    assert(organizer.getTicketCount() == 30);
    assert(organizer.getCancellationRecordCount() == 5);
    assert(organizer.getITUnit().getTotalWaitingCount() == 0);
    assert(organizer.getLocationTicketCount(1) == 8);
    assert(organizer.getLocationTicketCount(2) == 8);
    assert(organizer.getLocationTicketCount(3) == 7);
    assert(organizer.getLocationTicketCount(4) == 7);
    cout << "File loading test passed\n";
}

void testInvalidInput()
{
    Organizer first, second, third;
    assert(!first.loadInputFile("tests/invalid_category_input.txt"));
    assert(!second.loadInputFile("tests/invalid_lid_input.txt"));
    assert(!third.loadInputFile("tests/invalid_pc_input.txt"));
    cout << "Invalid input test passed\n";
}

void testProfessorSampleScheduling()
{
    writeInput("tests/phase2_professor_sample.txt",
        "3\n"
        "CSAI LAB1 ADMIN\n"
        "3\n"
        "B 3\n"
        "B 4\n"
        "H 5\n"
        "1 2\n"
        "4\n"
        "NR 1 1 1 1\n"
        "SR 1 2 2 3\n"
        "UR 1 3 3 1 9\n"
        "NR 2 4 2 1\n"
        "1\n"
        "3 4\n");

    Organizer organizer;
    assert(organizer.loadInputFile("tests/phase2_professor_sample.txt"));
    runSilent(organizer);

    assert(organizer.getCompletedCount() == 3);
    assert(organizer.getCancelledCount() == 1);
    assert(organizer.getFinalSimulationTime() == 6);

    const string output = readOutput();
    assert(output.find("4 1 1 0 1 1 3 1") != string::npos);
    assert(output.find("4 3 1 0 1 1 2 3") != string::npos);
    assert(output.find("6 2 1 0 1 1 1 2") != string::npos);
    assert(output.find("Average resolution time: 3.67") != string::npos);
    assert(output.find("Average utilisation: 61.11%") != string::npos);
    cout << "Professor sample scheduling test passed\n";
}

void testInServiceCancellationAndCompletionOrder()
{
    writeInput("tests/phase2_cancellation_sample.txt",
        "1\n"
        "LAB\n"
        "2\n"
        "B 5\n"
        "B 2\n"
        "0 1\n"
        "3\n"
        "NR 1 1 1 1\n"
        "NR 2 2 1 2\n"
        "NR 3 3 1 2\n"
        "2\n"
        "3 1\n"
        "5 2\n");

    Organizer organizer;
    assert(organizer.loadInputFile("tests/phase2_cancellation_sample.txt"));
    runSilent(organizer);

    assert(organizer.getCompletedCount() == 2);
    assert(organizer.getCancelledCount() == 1);
    assert(organizer.getFinalSimulationTime() == 7);

    const string output = readOutput();
    assert(output.find("5 2 2 1 3 3 1 1") != string::npos);
    assert(output.find("7 3 3 2 5 5 1 1") != string::npos);
    assert(output.find("Average busy time: 6.00") != string::npos);
    cout << "In-service cancellation test passed\n";
}

void testArrivalAndCancellationSameMinute()
{
    writeInput("tests/phase2_same_minute_cancel.txt",
        "1\n"
        "LAB\n"
        "1\n"
        "B 2\n"
        "0 1\n"
        "1\n"
        "NR 2 55 1 1\n"
        "1\n"
        "2 55\n");

    Organizer organizer;
    assert(organizer.loadInputFile("tests/phase2_same_minute_cancel.txt"));
    runSilent(organizer);

    assert(organizer.getCompletedCount() == 0);
    assert(organizer.getCancelledCount() == 1);
    assert(organizer.getFinalSimulationTime() == 2);
    assert(readOutput().find("Requests: 1 [NR: 1, SR: 0, UR: 0]") != string::npos);
    cout << "Same-minute arrival/cancellation test passed\n";
}


void testCancellationBeforeRequestReleaseIsIgnored()
{
    writeInput("tests/phase2_unreleased_cancel.txt",
        "1\n"
        "LAB\n"
        "1\n"
        "B 2\n"
        "0 1\n"
        "1\n"
        "NR 3 77 1 1\n"
        "1\n"
        "2 77\n");

    Organizer organizer;
    assert(organizer.loadInputFile("tests/phase2_unreleased_cancel.txt"));
    runSilent(organizer);

    assert(organizer.getCompletedCount() == 1);
    assert(organizer.getCancelledCount() == 0);
    assert(organizer.getFinalSimulationTime() == 5);
    assert(readOutput().find("5 77 3 0 3 3 1 1") != string::npos);
    cout << "Unreleased-request cancellation test passed\n";
}

void testZeroRequestFile()
{
    writeInput("tests/phase2_zero_requests.txt",
        "0\n"
        "0\n"
        "0 0\n"
        "0\n"
        "0\n");

    Organizer organizer;
    assert(organizer.loadInputFile("tests/phase2_zero_requests.txt"));
    runSilent(organizer);

    assert(organizer.getTicketCount() == 0);
    assert(organizer.getCompletedCount() == 0);
    assert(organizer.getCancelledCount() == 0);
    assert(organizer.getFinalSimulationTime() == 1);
    assert(readOutput().find("Average waiting time: 0.00") != string::npos);
    assert(readOutput().find("Average utilisation: 0.00%") != string::npos);
    cout << "Zero-request file test passed\n";
}

int main()
{
    testLocations();
    testProblemConfiguration();
    testCancellationRecords();
    testFileLoading();
    testInvalidInput();
    testProfessorSampleScheduling();
    testInServiceCancellationAndCompletionOrder();
    testArrivalAndCancellationSameMinute();
    testCancellationBeforeRequestReleaseIsIgnored();
    testZeroRequestFile();

    cout << "All Phase 2 integration tests passed.\n";
    return 0;
}
