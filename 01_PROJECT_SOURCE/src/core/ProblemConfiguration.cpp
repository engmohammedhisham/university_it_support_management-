#include "ProblemConfiguration.h"
ProblemConfiguration::ProblemConfiguration() {
    PC = 0;
    category = ' ';
    duration = 0;
}
ProblemConfiguration::ProblemConfiguration(int pc, char c, int d) {
    PC = pc;
    category = c;
    duration = d;
}
int ProblemConfiguration::getPC() {
    return PC;
}
char ProblemConfiguration::getCategory() {
    return category;
}
int ProblemConfiguration::getDuration() {
    return duration;
}

bool ProblemConfiguration::isValidFor(TicketType type) {
    if (type == NR || type == UR) {
        return category == 'B';
    }

    if (type == SR) {
        return category == 'H';
    }
    return false;
}

bool Problem_Configuration::addConfiguration(int pc, char category, int duration) {
    if (pc != getCount() + 1) {
        return false;
    }
    if ((category != 'B' && category != 'H') || duration <= 0) {
        return false;
    }
    ProblemConfiguration item(pc, category, duration);
    return enqueue(item);
}

ProblemConfiguration* Problem_Configuration::findByPC(int pc) {
    Node* current = front;
    while (current != nullptr) {
        if (current->data.getPC() == pc) {
            return &current->data;
        }
        current = current->next;
    }
    return nullptr;
}
bool Problem_Configuration::isValidFor(int pc, TicketType type) {
    ProblemConfiguration* problem = findByPC(pc);
    if (problem == nullptr) {
        return false;
    }
    return problem->isValidFor(type);
}