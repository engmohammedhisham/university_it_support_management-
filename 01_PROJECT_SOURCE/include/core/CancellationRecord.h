#pragma once
#include "Queue.h"
class CancellationRecord{
private:
    int ct;
    int rid;
public:
    CancellationRecord();
    CancellationRecord(int cancellationTime, int requestID);
    int getCT();
    int getRID();
};
class Cancellation_Records : public Queue<CancellationRecord>
{
};
