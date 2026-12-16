#ifndef TRIP_H
#define TRIP_H
#include <string>
using namespace std;
class Storage;
class trip {
private:
    friend class Storage;
    int travelerId, destinationId, tripId;
    string startDate, endDate;
    double totalCost;
public:
    void display();
    int getId();
    int getTravelerId();
    int getDestinationId();
    string getStartDate();
    string getEndDate();
    double getTotalCost();
    trip(int tid, int trid, int did, string start, string end, double cost);
    void inputDetails();
    trip();
};
#endif
