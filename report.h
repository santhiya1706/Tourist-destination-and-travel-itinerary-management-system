
#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <string>
#include "expense.h"
#include "itinerary.h"
#include "booking.h"
using namespace std;

// Separate structure for report destination details
struct ReportDestination {
    int destinationId;
    int tripId;
    string name;
    string location;
};

class Report {
private:
    ReportDestination destinations[50];
    Activity activities[50];
    Booking bookings[50];
    Expense expenses[50];
    int dCount;
    int aCount;
    int bCount;
    int eCount;
public:
    Report();
    void adddestination(ReportDestination d);
    void addActivity(Activity a);
    void addBooking(Booking b);
    void addExpense(Expense e);
    void Day(int id);
    void Destination(int id);
    void BookingStatusReport(int id);
    void ExpenseSummaryReport(int id);
    void BudgetReport(int id, double budget);
    void AllReports(int id, double budget);
};
#endif
