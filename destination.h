#ifndef DESTINATION_H
#define DESTINATION_H
#include <string>
using namespace std;
class Storage;
class destination {
private:
    friend class Storage;
    int days, destinationId;
    string name, location, description;
    double cost;
public:
    void display();
    int getId();
    destination(int d, int id, string n, string l, string desc, double c);
    destination();
    void inputDetails();
    string getName();
    string getLocation();
    string getDescription();
    int getDays();
    double getCost();
};
#endif
