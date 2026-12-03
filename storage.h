#ifndef STORAGE_H
#define STORAGE_H
#include <vector>
#include "traveler.h"
#include "destination.h"
#include "trip.h"
#include "booking.h"
#include "expense.h"
#include "itinerary.h"
using namespace std;
class Storage {
public:
    bool saveTravelers(const vector<traveler>& travelers);
    bool loadTravelers(vector<traveler>& travelers);
    bool saveDestinations(const vector<destination>& destinations);
    bool loadDestinations(vector<destination>& destinations);
    bool saveTrips(const vector<trip>& trips);
    bool loadTrips(vector<trip>& trips);
    bool saveBookings(const Booking& bookings);
    bool loadBookings(Booking& bookings);
    bool saveExpenses(const Expense& expenses);
    bool loadExpenses(Expense& expenses);
    bool saveItineraries(const Itinerary& itineraries);
    bool loadItineraries(Itinerary& itineraries);
};
#endif
