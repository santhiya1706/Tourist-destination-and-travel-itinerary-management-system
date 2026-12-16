#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <queue>
#include <stack>
#include <set>
#include <map>
#include <sstream>
#include <iomanip>
#include <stdexcept>
using namespace std;

struct Destination {
    int id;
    string name, location, category;
    int days;
    double cost;
};

struct Traveler {
    int id;
    string name, contact, preference;
};

struct Trip {
    int id, travelerId, destinationId;
    string startDate, endDate;
    double budget;
    string status;
};

struct Activity {
    int id, tripId, day;
    string name, location, startTime, endTime, notes;
};

struct Booking {
    int id, tripId;
    string type, provider, reference, date, status;
    double amount;
};

struct Expense {
    int id, tripId;
    string category, date, payer;
    double amount;
};

class TravelSystem {
    vector<Destination> destinations;
    vector<Traveler> travelers;
    vector<Trip> trips;
    vector<Activity> activities;
    vector<Booking> bookings;
    vector<Expense> expenses;
    queue<int> waitingTrips;
    stack<int> recentChanges;
    set<int> destinationIds;
    map<int, double> tripExpenses;

    bool blank(string s) {
        return s.find_first_not_of(" \t") == string::npos;
    }

    bool destinationExists(int id) {
        for (const auto &d : destinations) if (d.id == id) return true;
        return false;
    }

    bool travelerExists(int id) {
        for (const auto &t : travelers) if (t.id == id) return true;
        return false;
    }

    bool tripExists(int id) {
        for (const auto &t : trips) if (t.id == id) return true;
        return false;
    }

    bool activityExists(int id) {
        for (const auto &a : activities) if (a.id == id) return true;
        return false;
    }

    bool bookingExists(int id) {
        for (const auto &b : bookings) if (b.id == id) return true;
        return false;
    }

    bool expenseExists(int id) {
        for (const auto &e : expenses) if (e.id == id) return true;
        return false;
    }

    bool validTime(string s) {
        if (s.size() != 5 || s[2] != ':') return false;
        if (!isdigit(s[0]) || !isdigit(s[1]) ||
            !isdigit(s[3]) || !isdigit(s[4])) return false;
        int h = stoi(s.substr(0, 2));
        int m = stoi(s.substr(3, 2));
        return h >= 0 && h < 24 && m >= 0 && m < 60;
    }

    void addDestination() {
        Destination d;
        cout << "Destination ID: "; cin >> d.id;
        if (destinationExists(d.id)) throw runtime_error("Duplicate destination ID.");
        if (d.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Name: "; getline(cin >> ws, d.name);
        cout << "Location: "; getline(cin, d.location);
        cout << "Category: "; getline(cin, d.category);
        cout << "Visit days: "; cin >> d.days;
        cout << "Estimated cost: "; cin >> d.cost;
        if (blank(d.name) || blank(d.location) || blank(d.category))
            throw runtime_error("Required fields cannot be blank.");
        if (d.days <= 0 || d.cost < 0) throw runtime_error("Invalid days or cost.");
        if (destinations.size() >= 50) throw runtime_error("Destination limit (50) reached.");
        destinations.push_back(d);
        destinationIds.insert(d.id);
        cout << "Destination added.\n";
    }

    void listDestinations() {
        if (destinations.empty()) {
            cout << "No destinations found. Add a destination first.\n";
            return;
        }
        cout << "\nID | Name | Location | Category | Visit Days | Estimated Cost\n";
        cout << "------------------------------------------------------------\n";
        for (const Destination &d : destinations) {
            cout << d.id << " | " << d.name << " | " << d.location
                 << " | " << d.category << " | " << d.days
                 << " | Rs." << fixed << setprecision(2) << d.cost << "\n";
        }
    }

    void searchDestination() {
        int id; cout << "Destination ID: "; cin >> id;
        for (const auto &d : destinations) {
            if (d.id == id) {
                cout << d.id << " | " << d.name << " | " << d.location
                     << " | " << d.category << " | " << d.days
                     << " days | Rs." << d.cost << "\n";
                return;
            }
        }
        cout << "Destination not found.\n";
    }

    void updateDestination() {
        int id; cout << "Destination ID to update: "; cin >> id;
        for (auto &d : destinations) {
            if (d.id == id) {
                cout << "New name: "; getline(cin >> ws, d.name);
                cout << "New location: "; getline(cin, d.location);
                cout << "New category: "; getline(cin, d.category);
                cout << "New visit days: "; cin >> d.days;
                cout << "New estimated cost: "; cin >> d.cost;
                if (blank(d.name) || blank(d.location) || d.days <= 0 || d.cost < 0)
                    throw runtime_error("Invalid updated values.");
                cout << "Destination updated.\n";
                return;
            }
        }
        cout << "Destination not found.\n";
    }

    void addTraveler() {
        Traveler t;
        cout << "Traveler ID: "; cin >> t.id;
        if (travelerExists(t.id)) throw runtime_error("Duplicate traveler ID.");
        if (t.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Name: "; getline(cin >> ws, t.name);
        cout << "Contact: "; getline(cin, t.contact);
        cout << "Travel preference: "; getline(cin, t.preference);
        if (blank(t.name) || blank(t.contact) || blank(t.preference))
            throw runtime_error("Required fields cannot be blank.");
        if (travelers.size() >= 50) throw runtime_error("Traveler limit (50) reached.");
        travelers.push_back(t);
        cout << "Traveler registered.\n";
    }

    void listTravelers() {
        if (travelers.empty()) {
            cout << "No travelers found. Register a traveler first.\n";
            return;
        }
        cout << "\nID | Name | Contact | Preference\n";
        cout << "---------------------------------\n";
        for (const Traveler &t : travelers)
            cout << t.id << " | " << t.name << " | " << t.contact
                 << " | " << t.preference << "\n";
    }

    void createTrip() {
        Trip t;
        cout << "Trip ID: "; cin >> t.id;
        if (tripExists(t.id)) throw runtime_error("Duplicate trip ID.");
        if (t.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Traveler ID: "; cin >> t.travelerId;
        cout << "Destination ID: "; cin >> t.destinationId;
        if (!travelerExists(t.travelerId) || !destinationExists(t.destinationId))
            throw runtime_error("Traveler or destination ID does not exist.");
        cout << "Start date (YYYY-MM-DD): "; cin >> t.startDate;
        cout << "End date (YYYY-MM-DD): "; cin >> t.endDate;
        cout << "Budget: "; cin >> t.budget;
        if (t.startDate.size() != 10 || t.endDate.size() != 10 ||
            t.startDate[4] != '-' || t.startDate[7] != '-' ||
            t.endDate[4] != '-' || t.endDate[7] != '-' ||
            t.startDate > t.endDate || t.budget <= 0)
            throw runtime_error("Invalid dates or budget.");
        t.status = "Planned";
        if (trips.size() >= 50) throw runtime_error("Trip limit (50) reached.");
        trips.push_back(t);
        waitingTrips.push(t.id);
        cout << "Trip created with Planned status.\n";
    }

    void listTrips() {
        if (trips.empty()) { cout << "No trips found.\n"; return; }
        cout << "ID | Traveler ID | Destination ID | Start Date | End Date | Budget | Status\n";
        cout << "--------------------------------------------------------------------------\n";
        for (const auto &t : trips)
            cout << t.id << " | " << t.travelerId << " | " << t.destinationId
                 << " | " << t.startDate << " | " << t.endDate
                 << " | Rs." << fixed << setprecision(2) << t.budget
                 << " | " << t.status << "\n";
    }

    void updateTripStatus() {
        int id; string status;
        cout << "Trip ID: "; cin >> id;
        for (auto &t : trips) {
            if (t.id == id) {
                cout << "New status (Planned/Reserved/Confirmed/Cancelled/Completed): ";
                getline(cin >> ws, status);
                if (status != "Planned" && status != "Reserved" &&
                    status != "Confirmed" && status != "Cancelled" &&
                    status != "Completed")
                    throw runtime_error("Status is not allowed.");
                if (t.status == "Cancelled" && status != "Cancelled")
                    throw runtime_error("Cancelled trip cannot be reopened.");
                t.status = status;
                recentChanges.push(id);
                cout << "Trip status updated.\n";
                return;
            }
        }
        cout << "Trip not found.\n";
    }

    void addActivity() {
        Activity a;
        cout << "Activity ID: "; cin >> a.id;
        if (activityExists(a.id)) throw runtime_error("Duplicate activity ID.");
        if (a.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Trip ID: "; cin >> a.tripId;
        if (!tripExists(a.tripId)) throw runtime_error("Trip not found.");
        cout << "Day number: "; cin >> a.day;
        cout << "Activity name: "; getline(cin >> ws, a.name);
        cout << "Location: "; getline(cin, a.location);
        cout << "Start time (HH:MM): "; cin >> a.startTime;
        cout << "End time (HH:MM): "; cin >> a.endTime;
        cout << "Notes: "; getline(cin >> ws, a.notes);
        if (a.day <= 0 || blank(a.name) || blank(a.location) ||
            !validTime(a.startTime) || !validTime(a.endTime) ||
            a.startTime >= a.endTime)
            throw runtime_error("Invalid activity details or time.");
        for (auto old : activities) {
            if (old.tripId == a.tripId && old.day == a.day &&
                a.startTime < old.endTime && old.startTime < a.endTime)
                throw runtime_error("Activity time overlaps another activity.");
        }
        if (activities.size() >= 50) throw runtime_error("Activity limit (50) reached.");
        activities.push_back(a);
        cout << "Activity added.\n";
    }

    void listActivities() {
        if (activities.empty()) { cout << "No activities found.\n"; return; }
        cout << "Activity ID | Trip ID | Day | Name | Time | Location | Notes\n";
        cout << "-------------------------------------------------------------------\n";
        for (const auto &a : activities)
            cout << a.id << " | " << a.tripId << " | " << a.day << " | "
                 << a.name << " | " << a.startTime << "-" << a.endTime
                 << " | " << a.location << " | " << a.notes << "\n";
    }

    void addBooking() {
        Booking b;
        cout << "Booking ID: "; cin >> b.id;
        if (bookingExists(b.id)) throw runtime_error("Duplicate booking ID.");
        if (b.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Trip ID: "; cin >> b.tripId;
        if (!tripExists(b.tripId)) throw runtime_error("Trip not found.");
        cout << "Type (Accommodation/Transport/Activity): "; getline(cin >> ws, b.type);
        cout << "Provider: "; getline(cin, b.provider);
        cout << "Reference: "; getline(cin, b.reference);
        cout << "Date: "; cin >> b.date;
        cout << "Amount: "; cin >> b.amount;
        cout << "Status (Planned/Reserved/Confirmed/Cancelled/Completed): ";
        getline(cin >> ws, b.status);
        if (blank(b.type) || blank(b.provider) || blank(b.reference) ||
            b.amount < 0 || b.date.empty())
            throw runtime_error("Invalid booking details.");
        if (b.status != "Planned" && b.status != "Reserved" &&
            b.status != "Confirmed" && b.status != "Cancelled" &&
            b.status != "Completed")
            throw runtime_error("Invalid booking status.");
        if (bookings.size() >= 50) throw runtime_error("Booking limit (50) reached.");
        bookings.push_back(b);
        cout << "Booking added.\n";
    }

    void listBookings() {
        if (bookings.empty()) { cout << "No bookings found.\n"; return; }
        cout << "Booking ID | Trip ID | Type | Provider | Reference | Date | Amount | Status\n";
        cout << "-------------------------------------------------------------------------------\n";
        for (const auto &b : bookings)
            cout << b.id << " | " << b.tripId << " | " << b.type
                 << " | " << b.provider << " | " << b.reference << " | "
                 << b.date << " | Rs." << fixed << setprecision(2) << b.amount
                 << " | " << b.status << "\n";
    }

    void addExpense() {
        Expense e;
        cout << "Expense ID: "; cin >> e.id;
        if (expenseExists(e.id)) throw runtime_error("Duplicate expense ID.");
        if (e.id <= 0) throw runtime_error("ID must be positive.");
        cout << "Trip ID: "; cin >> e.tripId;
        if (!tripExists(e.tripId)) throw runtime_error("Trip not found.");
        cout << "Category: "; getline(cin >> ws, e.category);
        cout << "Date: "; cin >> e.date;
        cout << "Amount: "; cin >> e.amount;
        cout << "Payer: "; getline(cin >> ws, e.payer);
        if (blank(e.category) || blank(e.payer) || e.amount <= 0 || e.date.empty())
            throw runtime_error("Invalid expense details.");
        if (expenses.size() >= 50) throw runtime_error("Expense limit (50) reached.");
        expenses.push_back(e);
        tripExpenses[e.tripId] += e.amount;
        cout << "Expense recorded.\n";
    }

    void expenseReport() {
        if (expenses.empty()) { cout << "No expenses recorded.\n"; return; }
        double total = 0;
        for (const auto &e : expenses) {
            cout << e.id << " | Trip " << e.tripId << " | " << e.category
                 << " | " << e.date << " | Rs." << e.amount
                 << " | Paid by " << e.payer << "\n";
            total += e.amount;
        }
        cout << "Total actual expenses: Rs." << total << "\n";
        for (const auto &t : trips) {
            double spent = tripExpenses[t.id];
            cout << "Trip " << t.id << ": Budget Rs." << t.budget
                 << ", Spent Rs." << spent << ", Remaining Rs."
                 << t.budget - spent;
            if (spent > t.budget) cout << " (OVER BUDGET)";
            cout << "\n";
        }
    }

    void reports() {
        cout << "\n--- DESTINATIONS ---\n"; listDestinations();
        cout << "\n--- TRIPS ---\n"; listTrips();
        cout << "\n--- ITINERARY ---\n"; listActivities();
        cout << "\n--- BOOKINGS ---\n"; listBookings();
        cout << "\n--- EXPENSES ---\n"; expenseReport();
    }

    void saveText() {
        ofstream f("travel_data.txt");
        if (!f) throw runtime_error("Could not open text file for saving.");
        f << destinations.size() << "\n";
        for (const auto &d : destinations)
            f << d.id << "\n" << d.name << "\n" << d.location << "\n"
              << d.category << "\n" << d.days << "\n" << d.cost << "\n";
        f << travelers.size() << "\n";
        for (const auto &t : travelers)
            f << t.id << "\n" << t.name << "\n" << t.contact << "\n" << t.preference << "\n";
        f << trips.size() << "\n";
        for (const auto &t : trips)
            f << t.id << "\n" << t.travelerId << "\n" << t.destinationId << "\n"
              << t.startDate << "\n" << t.endDate << "\n" << t.budget << "\n" << t.status << "\n";
        f << activities.size() << "\n";
        for (const auto &a : activities)
            f << a.id << "\n" << a.tripId << "\n" << a.day << "\n" << a.name << "\n"
              << a.location << "\n" << a.startTime << "\n" << a.endTime << "\n" << a.notes << "\n";
        f << bookings.size() << "\n";
        for (const auto &b : bookings)
            f << b.id << "\n" << b.tripId << "\n" << b.type << "\n" << b.provider << "\n"
              << b.reference << "\n" << b.date << "\n" << b.status << "\n" << b.amount << "\n";
        f << expenses.size() << "\n";
        for (const auto &e : expenses)
            f << e.id << "\n" << e.tripId << "\n" << e.category << "\n" << e.date
              << "\n" << e.payer << "\n" << e.amount << "\n";
        cout << "Data saved to travel_data.txt\n";
    }

    void loadText() {
        ifstream f("travel_data.txt");
        if (!f) { cout << "No saved text file. Starting with empty data.\n"; return; }
        destinations.clear(); travelers.clear(); trips.clear();
        activities.clear(); bookings.clear(); expenses.clear();
        destinationIds.clear(); tripExpenses.clear();
        int n;
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Destination d; f >> d.id; f.ignore();
            getline(f,d.name); getline(f,d.location); getline(f,d.category);
            f >> d.days >> d.cost; f.ignore();
            destinations.push_back(d); destinationIds.insert(d.id);
        }
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Traveler t; f >> t.id; f.ignore();
            getline(f,t.name); getline(f,t.contact); getline(f,t.preference);
            travelers.push_back(t);
        }
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Trip t; f >> t.id >> t.travelerId >> t.destinationId; f.ignore();
            getline(f,t.startDate); getline(f,t.endDate);
            f >> t.budget; f.ignore(); getline(f,t.status);
            trips.push_back(t);
        }
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Activity a; f >> a.id >> a.tripId >> a.day; f.ignore();
            getline(f,a.name); getline(f,a.location); getline(f,a.startTime);
            getline(f,a.endTime); getline(f,a.notes); activities.push_back(a);
        }
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Booking b; f >> b.id >> b.tripId; f.ignore();
            getline(f,b.type); getline(f,b.provider); getline(f,b.reference);
            getline(f,b.date); getline(f,b.status); f >> b.amount; f.ignore();
            bookings.push_back(b);
        }
        f >> n; f.ignore();
        for (int i=0; i<n; i++) {
            Expense e; f >> e.id >> e.tripId; f.ignore();
            getline(f,e.category); getline(f,e.date); getline(f,e.payer);
            f >> e.amount; f.ignore();
            expenses.push_back(e); tripExpenses[e.tripId] += e.amount;
        }
        cout << "Saved records loaded.\n";
    }

    void saveBinary() {
        ofstream f("travel_binary.dat", ios::binary);
        if (!f) throw runtime_error("Could not open binary file.");
        int n = (int)destinations.size();
        f.write((char*)&n, sizeof(n));
        for (const auto &d : destinations) {
            f.write((char*)&d.id, sizeof(d.id));
            f.write((char*)&d.days, sizeof(d.days));
            f.write((char*)&d.cost, sizeof(d.cost));
            size_t a=d.name.size(), b=d.location.size(), c=d.category.size();
            f.write((char*)&a,sizeof(a)); f.write(d.name.c_str(),a);
            f.write((char*)&b,sizeof(b)); f.write(d.location.c_str(),b);
            f.write((char*)&c,sizeof(c)); f.write(d.category.c_str(),c);
        }
        cout << "Destinations saved in binary file.\n";
    }

    void loadBinary() {
        ifstream f("travel_binary.dat", ios::binary);
        if (!f) { cout << "Binary file not found.\n"; return; }
        destinations.clear(); destinationIds.clear();
        int n; f.read((char*)&n,sizeof(n));
        for (int i=0; i<n; i++) {
            Destination d; size_t a,b,c;
            f.read((char*)&d.id,sizeof(d.id));
            f.read((char*)&d.days,sizeof(d.days));
            f.read((char*)&d.cost,sizeof(d.cost));
            f.read((char*)&a,sizeof(a)); d.name.resize(a); f.read(&d.name[0],a);
            f.read((char*)&b,sizeof(b)); d.location.resize(b); f.read(&d.location[0],b);
            f.read((char*)&c,sizeof(c)); d.category.resize(c); f.read(&d.category[0],c);
            destinations.push_back(d); destinationIds.insert(d.id);
        }
        cout << "Destinations restored from binary file.\n";
    }


    void displayAll() {
        cout << "\n========== ALL SAVED RECORDS ==========";
        cout << "\n[DESTINATIONS]\n"; listDestinations();
        cout << "\n[TRAVELERS]\n"; listTravelers();
        cout << "\n[TRIPS]\n"; listTrips();
        cout << "\n[ITINERARY ACTIVITIES]\n"; listActivities();
        cout << "\n[BOOKINGS]\n"; listBookings();
        cout << "\n[EXPENSE REPORT]\n"; expenseReport();
        cout << "\n=======================================\n";
    }

public:
    void run() {
        int choice;
        do {
            cout << "\n=== TRAVEL ITINERARY MANAGEMENT ===\n"
                 << "1 Add destination  2 List destinations  3 Search destination\n"
                 << "4 Update destination  5 Register traveler  6 List travelers\n"
                 << "7 Create trip  8 List trips  9 Update trip status\n"
                 << "10 Add activity  11 List activities  12 Add booking\n"
                 << "13 List bookings  14 Add expense  15 Expense report\n"
                 << "16 Full report  17 Save text  18 Load text\n"
                 << "19 Save destination binary  20 Load destination binary\n"
                 << "21 Display all records\n"
                 << "0 Exit\nChoice: ";
            if (!(cin >> choice)) {
                cin.clear(); cin.ignore(10000, '\n');
                cout << "Invalid menu input.\n"; continue;
            }
            try {
                switch (choice) {
                    case 1: addDestination(); break;
                    case 2: listDestinations(); break;
                    case 3: searchDestination(); break;
                    case 4: updateDestination(); break;
                    case 5: addTraveler(); break;
                    case 6: listTravelers(); break;
                    case 7: createTrip(); break;
                    case 8: listTrips(); break;
                    case 9: updateTripStatus(); break;
                    case 10: addActivity(); break;
                    case 11: listActivities(); break;
                    case 12: addBooking(); break;
                    case 13: listBookings(); break;
                    case 14: addExpense(); break;
                    case 15: expenseReport(); break;
                    case 16: reports(); break;
                    case 17: saveText(); break;
                    case 18: loadText(); break;
                    case 19: saveBinary(); break;
                    case 20: loadBinary(); break;
                    case 21: displayAll(); break;
                    case 0: cout << "Goodbye.\n"; break;
                    default: cout << "Invalid menu choice.\n";
                }
            } catch (exception &e) {
                cout << "Error: " << e.what() << "\n";
            }
        } while (choice != 0);
    }
};

int main() {
    TravelSystem app;
    app.run();
    return 0;
}
