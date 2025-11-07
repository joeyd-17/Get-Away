#include <iostream>
#include "Engine.h"
#include "Car.h"
#include "Vehicle.h"
#include <vector>

#include "Boat.h"
#include "Storage_Manager.h"

#include "Car.h"
using namespace std;

int main() {
    Engine e = Engine(10, 8, false, 6000, false, 6);
    Engine e2 = Engine(4, 4, false, 6000, false, 4);
    Vehicle* car = new Car(3, 3, 10, STEEL, "Franklyn", e);
    Vehicle* boat = new Boat(6, 6, 6, "fred", "sail");

    Vehicle* car2 = new Car(3, 3, 10, STEEL, "Frankly", e2);

    car->add_engine(e2);
    Storage_Manager::save_vehicle(car2);
    Storage_Manager::save_vehicle(car);
    Vehicle* v = Storage_Manager::load_vehicle("Franklyn");
    cout << *v << endl;
}
