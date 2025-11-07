#include "Vehicle.h"
#include "Car.h"
#include "Boat.h"
#include "Engine.h"
#include <fstream>
#include <sstream>
#include "Storage_Manager.h"
#include <iostream>
using namespace std;

const string FILENAME = "..//saved_vehicles.txt";

Vehicle* Storage_Manager::load_vehicle(string name) {
    stringstream ss;
    ifstream file (FILENAME);
    string line;
    Vehicle* vehicle = nullptr;

    while(getline(file, line)) {
        ss << line;
        string vehicle_name;
        string vehicle_type;

        ss >> vehicle_type >> vehicle_name;

        if (vehicle_name == name) {
            if (vehicle_type == "Car") {
                vehicle = Car::load(ss);
            }

            else if (vehicle_type == "Boat") {
                vehicle = Boat::load(ss);
            }
        }

        ss.str("");
    }

    return vehicle;
}

void Storage_Manager::save_vehicle(Vehicle* vehicle) {
    // if the vehicle already exists then don't save it again in the file
    // users can't use the same name for two different vehicles even if ones a boat and ones a car
    if(find(vehicle->get_name())) {
        return;
    }

    ofstream file (FILENAME, ofstream::app);
    if(!file.is_open()) {
        cout << "Can't open file" << endl;
    }

    file << vehicle->get_type() << " " << vehicle->get_name() << " ";
    vehicle->save(file);
    file << endl;
    file.close();
}

bool Storage_Manager::find(string name) {
    ifstream file (FILENAME);
    stringstream ss;
    string line;

    while(getline(file, line)) {
        ss << line;
        string vehicle_name;
        string vehicle_type;

        ss >> vehicle_type >> vehicle_name;

        if (vehicle_name == name) {
            return true;
        }

        ss.str("");
    }

    return false;
}

string Storage_Manager::get_names_in_storage() {
    ifstream file (FILENAME);
    stringstream ss;
    string line;
    string output = "";

    while(getline(file, line)) {
        ss << line;
        string vehicle_name;
        string vehicle_type;

        ss >> vehicle_type >> vehicle_name;
        output += vehicle_name + " ";

        ss.str("");
    }

    return output;
}

