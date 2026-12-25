#include "Location.h"
Location::Location() {
    LID = 0;
    name = "";
    ticketCount = 0;
}
Location::Location(int id, string n) {
    LID = id;
    name = n;
    ticketCount = 0;
}
int Location::getLID() {
    return LID;
}
string Location::getName() {
    return name;
}
int Location::getTicketCount() {
    return ticketCount;
}
void Location::incrementTicketCount() {
    ticketCount++;
}
Locations::Locations() {
    locations = nullptr;
    count = 0;
}
Locations::~Locations() {
    delete[] locations;
}
bool Locations::initialize(int number) {
    if (number < 0) {
        return false;
    }
    delete[] locations;
    locations = nullptr;
    count = number;
    if (count > 0) {
        locations = new Location[count + 1];
    }
    return true;
}
bool Locations::setLocation(int id, string name) {
    if (id < 1 || id > count) {
        return false;
    }
    locations[id] = Location(id, name);
    return true;
}
Location* Locations::getByLID(int id) {
    if (id < 1 || id > count) {
        return nullptr;
    }
    return &locations[id];
}
bool Locations::incrementTicketCount(int id) {
    Location* location = getByLID(id);
    if (location == nullptr) {
        return false;
    }
    location->incrementTicketCount();
    return true;
}
int Locations::getCount() {
    return count;
}