#include "storage.h"
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;
bool Storage::saveTravelers(const vector<traveler>& travelers) {
    ofstream file("data/travelers.txt");
    if (!file.is_open())
        return false;
    file << travelers.size() << endl;
    for (const traveler& t : travelers) {
        file << t.travelerId << " "
             << t.age << " "
             << t.groupSize << " "
             << quoted(t.name) << " "
             << quoted(t.contact) << " "
             << quoted(t.preference) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadTravelers(vector<traveler>& travelers) {
    ifstream file("data/travelers.txt");
    if (!file.is_open())
        return false;
    size_t size;
    if (!(file >> size))
        return false;
    travelers.clear();
    for (size_t i = 0; i < size; i++) {
        int id, age, groupSize;
        string name, contact, preference;
        if (!(file >> id >> age >> groupSize
                  >> quoted(name)
                  >> quoted(contact)
                  >> quoted(preference)))
            return false;
        travelers.emplace_back(
            age, id, groupSize, name, contact, preference
        );
    }
    file.close();
    return true;
}
bool Storage::saveDestinations(
    const vector<destination>& destinations) {
    ofstream file("data/destinations.txt");
    if (!file.is_open())
        return false;
    file << destinations.size() << endl;
    for (const destination& d : destinations) {
        file << d.destinationId << " "
             << d.days << " "
             << d.cost << " "
             << quoted(d.name) << " "
             << quoted(d.location) << " "
             << quoted(d.description) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadDestinations(
    vector<destination>& destinations) {
    ifstream file("data/destinations.txt");
    if (!file.is_open())
        return false;
    size_t size;
    if (!(file >> size))
        return false;
    destinations.clear();
    for (size_t i = 0; i < size; i++) {
        int id, days;
        double cost;
        string name, location, description;
        if (!(file >> id >> days >> cost
                  >> quoted(name)
                  >> quoted(location)
                  >> quoted(description)))
            return false;
        destinations.emplace_back(
            days, id, name, location, description, cost
        );
    }
    file.close();
    return true;
}
bool Storage::saveTrips(const vector<trip>& trips) {
    ofstream file("data/trips.txt");
    if (!file.is_open())
        return false;
    file << trips.size() << endl;
    for (const trip& t : trips) {
        file << t.tripId << " "
             << t.travelerId << " "
             << t.destinationId << " "
             << t.totalCost << " "
             << quoted(t.startDate) << " "
             << quoted(t.endDate) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadTrips(vector<trip>& trips) {
    ifstream file("data/trips.txt");
    if (!file.is_open())
        return false;
    size_t size;
    if (!(file >> size))
        return false;
    trips.clear();
    for (size_t i = 0; i < size; i++) {
        int tripId, travelerId, destinationId;
        double totalCost;
        string startDate, endDate;
        if (!(file >> tripId >> travelerId >> destinationId
                  >> totalCost
                  >> quoted(startDate)
                  >> quoted(endDate)))
            return false;
        trips.emplace_back(
            tripId, travelerId, destinationId,
            startDate, endDate, totalCost
        );
    }
    file.close();
    return true;
}
bool Storage::saveBookings(const Booking& bookings) {
    ofstream file("data/bookings.txt");
    if (!file.is_open())
        return false;
    file << bookings.getCount() << endl;
    for (int i = 0; i < bookings.getCount(); i++) {
        file << bookings.b[i].bookingId << " "
             << bookings.b[i].travelerId << " "
             << bookings.b[i].tripId << " "
             << bookings.b[i].amount << " "
             << bookings.b[i].bookingDate << " "
             << quoted(bookings.b[i].bookingStatus) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadBookings(Booking& bookings) {
    ifstream file("data/bookings.txt");
    if (!file.is_open())
        return false;
    int size;
    if (!(file >> size) || size < 0 || size > 50)
        return false;
    bookings.count = 0;
    for (int i = 0; i < size; i++) {
        BookingRecord record;
        if (!(file >> record.bookingId
                  >> record.travelerId
                  >> record.tripId
                  >> record.amount
                  >> quoted(record.bookingDate)
                  >> quoted(record.bookingStatus)))
            return false;
        bookings.b[bookings.count] = record;
        bookings.count++;
    }
    file.close();
    return true;
}
bool Storage::saveExpenses(const Expense& expenses) {
    ofstream file("data/expenses.txt");
    if (!file.is_open())
        return false;
    file << expenses.count << endl;
    for (int i = 0; i < expenses.count; i++) {
        file << expenses.e[i].expenseid << " "
             << expenses.e[i].tripid << " "
             << expenses.e[i].amount << " "
             << quoted(expenses.e[i].date) << " "
             << quoted(expenses.e[i].category) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadExpenses(Expense& expenses) {
    ifstream file("data/expenses.txt");
    if (!file.is_open())
        return false;
    int size;
    if (!(file >> size) || size < 0 || size > 50)
        return false;
    expenses.count = 0;
    for (int i = 0; i < size; i++) {
        ExpenseRecord record;
        if (!(file >> record.expenseid
                  >> record.tripid
                  >> record.amount
                  >> quoted(record.date)
                  >> quoted(record.category)))
            return false;
        expenses.e[expenses.count] = record;
        expenses.count++;
    }
    file.close();
    return true;
}
bool Storage::saveItineraries(const Itinerary& itineraries) {
    ofstream file("data/itineraries.txt");
    if (!file.is_open())
        return false;
    file << itineraries.count << endl;
    for (int i = 0; i < itineraries.count; i++) {
        file << itineraries.a[i].actid << " "
             << itineraries.a[i].tripid << " "
             << itineraries.a[i].starttime << " "
             << itineraries.a[i].endtime << " "
             << quoted(itineraries.a[i].actname) << " "
             << quoted(itineraries.a[i].actlocation) << " "
             << quoted(itineraries.a[i].date) << endl;
    }
    file.close();
    return true;
}
bool Storage::loadItineraries(Itinerary& itineraries) {
    ifstream file("data/itineraries.txt");
    if (!file.is_open())
        return false;
    int size;
    if (!(file >> size) || size < 0 || size > 50)
        return false;
    itineraries.setCount(0);
    for (int i = 0; i < size; i++) {
        Activity record;
        if (!(file >> record.actid
                  >> record.tripid
                  >> record.starttime
                  >> record.endtime
                  >> quoted(record.actname)
                  >> quoted(record.actlocation)
                  >> quoted(record.date)))
            return false;
        itineraries.a[itineraries.count] = record;
        itineraries.setCount(itineraries.count + 1);
    }
    file.close();
    return true;
}
