#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <vector>
#include "Engine.h"
#include <iostream>
#include <sstream>
using namespace std;

enum material {
    STEEL = 0,
    ALUMINUM = 1,
    PLASTIC = 2,
    CARBON_FIBER = 3,
    DIAMOND = 4
};

static vector<vector<int>> material_data = {
    // DURABILITY, WEIGHT, COST
    {2, 4, 3}, // Steel
    {3, 3, 2}, // Aluminum
    {4, 2, 1}, // Plastic
    {1, 1, 4}, // Carbon Fiber
    {4, 3, 4} // Diamond
};

static vector material_names = {
    STEEL, ALUMINUM, PLASTIC, CARBON_FIBER, DIAMOND
};

class Vehicle {
protected:
    int mass;
    int volume;
    material mat;
    string name;
    vector<Engine> engines;

public:
    virtual ~Vehicle() = default;

    // Constructors
    Vehicle();
    Vehicle(int volume_p, material mat_p, string name_p);

    // Getters
    int get_mass() const;
    int get_volume() const;
    material get_mat() const;
    string get_name() const;

    // Setters
    void set_volume(int volume_p);
    void set_name(string name_p);
    void set_material(material mat_p);
    virtual void add_engine(Engine engine_p);

    void calculate_mass();

    // Calculates escape chance
    virtual int get_escape_chance() const;

    // Calculates vehicle cost
    virtual int get_cost() const;

    // print out the vehicles custom escape story
    virtual ostream& print (ostream& os) = 0;
    friend ostream& operator << (ostream& os, Vehicle& vehicle);

    // return a representation of vehicle that can be stored in a file
    virtual void save(ostream& outs) const;

    // return a string representing the type of the vehicle
    virtual string get_type() const = 0;
};

#endif //VEHICLE_H