#include "CancellationRecord.h"
CancellationRecord::CancellationRecord(){
    ct = 0;
    rid = 0;
}
CancellationRecord::CancellationRecord(int cancellationTime, int requestID){
    ct = cancellationTime;
    rid = requestID;
}
int CancellationRecord::getCT() {
    return ct;
}
int CancellationRecord::getRID() {
    return rid;
}