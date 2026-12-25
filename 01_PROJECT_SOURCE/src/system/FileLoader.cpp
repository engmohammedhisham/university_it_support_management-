#include "FileLoader.h"
#include "Organizer.h"
#include <fstream>
#include <iostream>
#include <string>
bool FileLoader::load(const string& fileName, Organizer& organizer){
    ifstream input(fileName.c_str());
    if (!input.is_open()){
        cout << "Cannot open input file: " << fileName << "\n";
        return false;
    }
    int locationCount = 0;
    if (!(input >> locationCount) || locationCount < 0 ||!organizer.initializeLocations(locationCount)){
        return false;
    }
    for (int i = 1; i <= locationCount; i++){
        string name;
        if (!(input >> name) || !organizer.setLocation(i, name)){
            return false;
        }
    }
    int problemCount = 0;
    if (!(input >> problemCount) || problemCount < 0){
        return false;
    }

    for (int pc = 1; pc <= problemCount; pc++){
        char category;
        int duration;
        if (!(input >> category >> duration) ||!organizer.addProblemConfiguration(pc, category, duration)){
            return false;
        }
    }
    int stCount = 0;
    int gtCount = 0;
    if (!(input >> stCount >> gtCount) || stCount < 0 || gtCount < 0 ||!organizer.createTechnicians(stCount, gtCount)){
        return false;
    }
    int requestCount = 0;
    if (!(input >> requestCount) || requestCount < 0 ||!organizer.prepareTickets(requestCount)){
        return false;
    }
    for (int i = 0; i < requestCount; i++){
        string typeText;
        int qt = 0, rid = 0, lid = 0, pc = 0;
        int priority = 0;
        TicketType type;
        if (!(input >> typeText >> qt >> rid >> lid >> pc)){
            return false;
        }
        if (typeText == "NR"){
            type = NR;
        }
        else if (typeText == "SR"){
            type = SR;
        }
        else if (typeText == "UR"){
            type = UR;
            if (!(input >> priority) || priority <= 0){
                return false;
            }
        }
        else{
            return false;
        }
        if (qt < 1 || rid <= 0 || lid < 1 || lid > locationCount){
            return false;
        }
        ProblemConfiguration* problem = organizer.findByPC(pc);
        if (problem == nullptr || !problem->isValidFor(type)){
            return false;
        }
        if (!organizer.createTicket(rid, qt, lid, pc, type, priority)){
            return false;
        }
    }
    int cancellationCount = 0;
    if (!(input >> cancellationCount) || cancellationCount < 0){
        return false;
    }
    for (int i = 0; i < cancellationCount; i++){
        int ct = 0, rid = 0;
        if (!(input >> ct >> rid) || !organizer.addCancellationRecord(ct, rid)){
            return false;
        }
    }
    return organizer.distributeTickets();
}