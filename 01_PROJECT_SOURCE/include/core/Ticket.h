#pragma once
enum TicketType{
    NR, SR, UR
};
enum TicketStatus{
    New, Waiting, In_Service, Completed, Canceled
};
class Ticket{
private:
    int r_id;
    int qt;
    int l_id;
    int pc;
    TicketType T;
    int pr;
    int at;
    int st;
    int ft;
    int technician_id;
    TicketStatus s;
public:
    Ticket(int r, int q, int l, int p, TicketType t, int priority = 0);
    int getR_id() const;
    int getQT() const;
    int getL_id() const;
    int getPC() const;
    int getPR() const;
    int getAT() const;
    int getST() const;
    int getFT() const;
    int getTechnicianID() const;
    TicketType getType() const;
    TicketStatus getStatus() const;
    void setAT(int value);
    void setST(int value);
    void setFT(int value);
    void setStatus(TicketStatus value);
    bool setTechnicianID(int value);
    int getWaitingTime() const;
    int getResolutionTime() const;
    bool assignToTechnician(int technicianID, int currentTime, int serviceDuration);
    bool completeService(int currentTime);
    bool cancel(int currentTime);
};
