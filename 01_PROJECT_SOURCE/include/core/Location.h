#pragma once
#include <string>
using namespace std;
class Location{
private:
    int LID;
    string name;
    int ticketCount;
public:
    Location();
    Location(int id, string n);
    int getLID();
    string getName();
    int getTicketCount();
    void incrementTicketCount();
};
class Locations{
private:
    Location* locations;
    int count;
public:
    Locations();
    ~Locations();
    bool initialize(int number);
    bool setLocation(int LID, string name);
    Location* getByLID(int LID);
    bool incrementTicketCount(int LID);
    int getCount();
    Locations(const Locations&) = delete;
    Locations& operator=(const Locations&) = delete;
};
