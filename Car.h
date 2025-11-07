#ifndef CAR_H
#define CAR_H
#include "Vehicle.h"
#include "Engine.h"
#include <iostream>
#include <sstream>

class Car : public Vehicle {
private:
    int num_seats;
    int num_doors;
    const int MAX_ENGINES = 4;

public:
    // constructors
    Car();
    Car(int num_seats_p, int num_doors_p, int volume_p, material mat_p, string name_p, Engine e);

    // getters
    int get_num_seats() const;
    int get_num_doors() const;
    vector<Engine> get_engines() const;

    // setters
    void set_num_seats(int num_seats_p);
    void set_num_doors(int num_doors_p);

    // calculate car speed
    int get_speed() const;

    // generate a random number of people that need to get into the car
    static int get_num_passengers();

    // override add engine
    void add_engine(Engine engine_p) override;

    // override get escape chance
    int get_escape_chance() const override;

    // print out car
    friend ostream& operator << (ostream& os, Vehicle& vehicle);

    // override print function
    ostream& print (ostream& outs);

    // implement the save function from vehicle
    void save(ostream& outs) const override;

    // allow the user to create a car by loading it through a file
    static Car* load(stringstream& ss);

    string get_type() const override;
};


#endif //CAR_H
