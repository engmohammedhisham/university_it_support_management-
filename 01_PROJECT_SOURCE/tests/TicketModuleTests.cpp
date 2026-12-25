#include <cassert>
#include <iostream>
#include "Ticket.h"
#include "AllRequests.h"
#include "WaitingSR.h"
#include "WaitingNR.h"
#include "WaitingUR.h"
#include "CancelledTickets.h"
#include "CompletedTickets.h"
using namespace std;
void testTicket(){
    Ticket t(101, 4, 2, 3, UR, 9);
    assert(t.getR_id() == 101);
    assert(t.getQT() == 4);
    assert(t.getL_id() == 2);
    assert(t.getPC() == 3);
    assert(t.getType() == UR);
    assert(t.getPR() == 9);
    assert(t.getAT() == -1);
    assert(t.getST() == -1);
    assert(t.getFT() == -1);
    assert(t.getTechnicianID() == -1);
    assert(t.getStatus() == New);
    t.setAT(5);
    t.setST(6);
    t.setFT(10);
    t.setStatus(Completed);
    assert(t.getAT() == 5);
    assert(t.getST() == 6);
    assert(t.getFT() == 10);
    assert(t.getStatus() == Completed);
    cout << "Ticket test passed" << endl;
}
void testTicketAssignmentAndCompletion(){
    Ticket t(201, 2, 1, 1, NR);
    assert(!t.assignToTechnician(3, 5, 4));
    t.setStatus(Waiting);
    assert(t.assignToTechnician(3, 5, 4));
    assert(t.getTechnicianID() == 3);
    assert(t.getAT() == 5);
    assert(t.getST() == 5);
    assert(t.getFT() == 9);
    assert(t.getWaitingTime() == 3);
    assert(t.getStatus() == In_Service);
    assert(!t.assignToTechnician(4, 6, 3));
    assert(!t.completeService(8));
    assert(t.getStatus() == In_Service);
    assert(t.completeService(9));
    assert(t.getStatus() == Completed);
    assert(t.getResolutionTime() == 7);
    assert(!t.cancel(10));

    cout << "Ticket assignment and completion test passed" << endl;
}

void testTicketAssignmentValidation()
{
    Ticket invalidTechnician(210, 1, 1, 1, NR);
    invalidTechnician.setStatus(Waiting);
    assert(!invalidTechnician.assignToTechnician(0, 2, 3));

    Ticket invalidTime(211, 5, 1, 1, NR);
    invalidTime.setStatus(Waiting);
    assert(!invalidTime.assignToTechnician(1, 4, 3));

    Ticket invalidDuration(212, 1, 1, 1, NR);
    invalidDuration.setStatus(Waiting);
    assert(!invalidDuration.assignToTechnician(1, 2, 0));

    Ticket fixedTechnician(213, 1, 1, 1, NR);
    fixedTechnician.setStatus(Waiting);
    assert(fixedTechnician.setTechnicianID(7));
    assert(!fixedTechnician.setTechnicianID(8));
    assert(fixedTechnician.assignToTechnician(7, 2, 3));

    cout << "Ticket assignment validation test passed" << endl;
}

void testWaitingNRCancellation()
{
    Ticket t(301, 4, 1, 1, NR);
    t.setStatus(Waiting);

    assert(!t.cancel(3));
    assert(t.cancel(4));
    assert(t.getStatus() == Canceled);
    assert(!t.cancel(5));

    cout << "Waiting NR cancellation test passed" << endl;
}

void testInServiceNRCancellation()
{
    Ticket t(302, 1, 1, 1, NR);
    t.setStatus(Waiting);

    assert(t.assignToTechnician(5, 2, 5));
    assert(t.cancel(3));
    assert(t.getStatus() == Canceled);
    assert(!t.cancel(4));

    Ticket finishMinute(303, 1, 1, 1, NR);
    finishMinute.setStatus(Waiting);
    assert(finishMinute.assignToTechnician(6, 2, 5));
    assert(!finishMinute.cancel(7));
    assert(finishMinute.completeService(7));
    assert(finishMinute.getStatus() == Completed);

    cout << "In-service NR cancellation test passed" << endl;
}

void testInvalidCancellations()
{
    Ticket specialist(401, 1, 1, 3, SR);
    specialist.setStatus(Waiting);
    assert(!specialist.cancel(2));

    Ticket urgent(402, 1, 1, 1, UR, 9);
    urgent.setStatus(Waiting);
    assert(!urgent.cancel(2));

    Ticket notReleased(403, 5, 1, 1, NR);
    assert(!notReleased.cancel(5));

    Ticket completed(404, 1, 1, 1, NR);
    completed.setStatus(Waiting);
    assert(completed.assignToTechnician(2, 2, 2));
    assert(completed.completeService(4));
    assert(!completed.cancel(5));

    cout << "Invalid cancellation tests passed" << endl;
}

void testFIFOQueues()
{
    Ticket t1(1, 0, 1, 1, NR);
    Ticket t2(2, 1, 1, 1, NR);
    Ticket t3(3, 2, 1, 1, SR);
    Ticket* out = nullptr;

    All_Requests reqs;
    assert(reqs.isEmpty());
    reqs.enqueue(&t1);
    reqs.enqueue(&t2);
    assert(reqs.dequeue(out) && out == &t1);
    assert(reqs.dequeue(out) && out == &t2);
    assert(reqs.isEmpty());

    Waiting_SR wsr;
    wsr.enqueue(&t3);
    assert(wsr.dequeue(out) && out == &t3);

    Cancelled_Tickets canc;
    canc.enqueue(&t2);
    canc.enqueue(&t1);
    assert(canc.dequeue(out) && out == &t2);
    assert(canc.dequeue(out) && out == &t1);

    cout << "FIFO queues test passed" << endl;
}

void testWaitingNR()
{
    Ticket t1(11, 0, 1, 1, NR);
    Ticket t2(12, 0, 1, 1, NR);
    Ticket t3(13, 0, 1, 1, NR);
    Ticket t4(14, 0, 1, 1, NR);
    Waiting_NR q;

    q.enqueue(&t1);
    q.enqueue(&t2);
    q.enqueue(&t3);
    q.enqueue(&t4);

    assert(q.removeByTicketID(11) == &t1);
    assert(q.removeByTicketID(13) == &t3);
    assert(q.removeByTicketID(14) == &t4);
    assert(q.removeByTicketID(999) == nullptr);
    assert(q.getCount() == 1);

    Ticket* out = nullptr;
    assert(q.dequeue(out) && out == &t2);
    assert(q.isEmpty());

    cout << "WaitingNR remove test passed" << endl;
}

void testPriorityQueues()
{
    Ticket u1(10, 5, 1, 1, UR, 5);
    Ticket u2(50, 5, 1, 1, UR, 8);
    Ticket u3(40, 3, 1, 1, UR, 8);
    Ticket u4(30, 3, 1, 1, UR, 8);
    Ticket u5(1, 1, 1, 1, UR, 5);
    Waiting_UR wur;

    wur.insert(&u1);
    wur.insert(&u2);
    wur.insert(&u3);
    wur.insert(&u4);
    wur.insert(&u5);

    Ticket* out = nullptr;
    assert(wur.dequeue(out) && out == &u4);
    assert(wur.dequeue(out) && out == &u3);
    assert(wur.dequeue(out) && out == &u2);
    assert(wur.dequeue(out) && out == &u5);
    assert(wur.dequeue(out) && out == &u1);
    assert(wur.isEmpty());

    Ticket c1(10, 0, 1, 1, NR);
    Ticket c2(20, 0, 1, 1, NR);
    Ticket c3(30, 0, 1, 1, SR);
    Ticket c4(25, 0, 1, 1, SR);

    c1.setFT(9);
    c2.setFT(7);
    c3.setFT(8);
    c4.setFT(8);

    Completed_Tickets comp;
    comp.insert(&c1);
    comp.insert(&c3);
    comp.insert(&c2);
    comp.insert(&c4);

    assert(comp.dequeue(out) && out == &c2);
    assert(comp.dequeue(out) && out == &c4);
    assert(comp.dequeue(out) && out == &c3);
    assert(comp.dequeue(out) && out == &c1);
    assert(comp.isEmpty());

    cout << "Priority queues test passed" << endl;
}

int runTicketModuleTests()
{
    testTicket();
    testTicketAssignmentAndCompletion();
    testTicketAssignmentValidation();
    testWaitingNRCancellation();
    testInServiceNRCancellation();
    testInvalidCancellations();
    testFIFOQueues();
    testWaitingNR();
    testPriorityQueues();

    cout << "All Ticket Module tests passed." << endl;
    return 0;
}
