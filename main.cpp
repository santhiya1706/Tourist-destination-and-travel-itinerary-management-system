#include <iostream>
#include <vector>
#include <limits>
#include "storage.h"
using namespace std;
void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
void travelerMenu(vector<traveler>& travelers, Storage& storage) {
    int choice;
    do {
        cout << "\n--- TRAVELER MANAGEMENT ---\n";
        cout << "1. Add Traveler\n";
        cout << "2. Display Travelers\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                traveler t;
                clearInput();
                t.inputDetails();
                travelers.push_back(t);
                storage.saveTravelers(travelers);
                cout << "Traveler added successfully!\n";
                break;
            }
            case 2:
                if (travelers.empty())
                    cout << "No travelers found.\n";
                else {
                    for (traveler& t : travelers)
                        t.display();
                }
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);
}
void destinationMenu(vector<destination>& destinations, Storage& storage) {
    int choice;
    do {
        cout << "\n--- DESTINATION MANAGEMENT ---\n";
        cout << "1. Add Destination\n";
        cout << "2. Display Destinations\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                destination d;
                clearInput();
                d.inputDetails();
                destinations.push_back(d);
                storage.saveDestinations(destinations);
                cout << "Destination added successfully!\n";
                break;
            }
            case 2:
                if (destinations.empty())
                    cout << "No destinations found.\n";
                else {
                    for (destination& d : destinations)
                        d.display();
                }
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);
}
void tripMenu(vector<trip>& trips, Storage& storage) {
    int choice;
    do {
        cout << "\n--- TRIP MANAGEMENT ---\n";
        cout << "1. Add Trip\n";
        cout << "2. Display Trips\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                trip t;
                clearInput();
                t.inputDetails();
                trips.push_back(t);
                storage.saveTrips(trips);
                cout << "Trip added successfully!\n";
                break;
            }
            case 2:
                if (trips.empty())
                    cout << "No trips found.\n";
                else {
                    for (trip& t : trips)
                        t.display();
                }
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 3);
}
void bookingMenu(Booking& bookings, Storage& storage) {
    int choice;
    do {
        cout << "\n--- BOOKING MANAGEMENT ---\n";
        cout << "1. Add Booking\n";
        cout << "2. Display Bookings\n";
        cout << "3. Search Booking\n";
        cout << "4. Update Booking\n";
        cout << "5. Delete Booking\n";
        cout << "6. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                bookings.addBooking();
                storage.saveBookings(bookings);
                break;
            case 2:
                bookings.displayBooking();
                break;
            case 3:
                bookings.searchBooking();
                break;
            case 4:
                bookings.updateBooking();
                storage.saveBookings(bookings);
                break;
            case 5:
                bookings.deleteBooking();
                storage.saveBookings(bookings);
                break;
            case 6:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 6);
}
void expenseMenu(Expense& expenses, Storage& storage) {
    int choice;
    do {
        cout << "\n--- EXPENSE MANAGEMENT ---\n";
        cout << "1. Add Expense\n";
        cout << "2. Display Expenses\n";
        cout << "3. Search Expense\n";
        cout << "4. Update Expense\n";
        cout << "5. Delete Expense\n";
        cout << "6. Check Budget Overrun\n";
        cout << "7. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                expenses.addExpense();
                storage.saveExpenses(expenses);
                break;
            case 2:
                expenses.displayExpense();
                break;
            case 3:
                expenses.searchExpense();
                break;
            case 4:
                expenses.updateExpense();
                storage.saveExpenses(expenses);
                break;
            case 5:
                expenses.deleteExpense();
                storage.saveExpenses(expenses);
                break;
            case 6:
                expenses.overruns();
                break;
            case 7:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 7);
}
void itineraryMenu(Itinerary& itineraries, Storage& storage) {
    int choice;
    do {
        cout << "\n--- ITINERARY MANAGEMENT ---\n";
        cout << "1. Add Activity\n";
        cout << "2. Display Activities\n";
        cout << "3. Search Activity\n";
        cout << "4. Update Activity\n";
        cout << "5. Delete Activity\n";
        cout << "6. Check Time Overlap\n";
        cout << "7. Back\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                itineraries.addActivity();
                storage.saveItineraries(itineraries);
                break;
            case 2:
                itineraries.displayActivity();
                break;
            case 3:
                itineraries.searchActivity();
                break;
            case 4:
                itineraries.updateActivity();
                storage.saveItineraries(itineraries);
                break;
            case 5:
                itineraries.deleteActivity();
                storage.saveItineraries(itineraries);
                break;
            case 6:
                itineraries.overlap();
                break;
            case 7:
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 7);
}
int main() {
    vector<traveler> travelers;
    vector<destination> destinations;
    vector<trip> trips;
    Booking bookings;
    Expense expenses;
    Itinerary itineraries;
    Storage storage;
    storage.loadTravelers(travelers);
    storage.loadDestinations(destinations);
    storage.loadTrips(trips);
    storage.loadBookings(bookings);
    storage.loadExpenses(expenses);
    storage.loadItineraries(itineraries);
    int choice;
    cout << "\n====================================\n";
    cout << "      TRAVEL MANAGEMENT SYSTEM\n";
    cout << "====================================\n";
    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Traveler Management\n";
        cout << "2. Destination Management\n";
        cout << "3. Trip Management\n";
        cout << "4. Booking Management\n";
        cout << "5. Expense Management\n";
        cout << "6. Itinerary Management\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                travelerMenu(travelers, storage);
                break;
            case 2:
                destinationMenu(destinations, storage);
                break;
            case 3:
                tripMenu(trips, storage);
                break;
            case 4:
                bookingMenu(bookings, storage);
                break;
            case 5:
                expenseMenu(expenses, storage);
                break;
            case 6:
                itineraryMenu(itineraries, storage);
                break;
            case 7:
                storage.saveTravelers(travelers);
                storage.saveDestinations(destinations);
                storage.saveTrips(trips);
                storage.saveBookings(bookings);
                storage.saveExpenses(expenses);
                storage.saveItineraries(itineraries);
                cout << "\nThank you for using Travel Management System!\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 7);

    return 0;
}
