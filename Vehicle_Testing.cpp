#include "Vehicle.h"
#include <iostream>
#include "Boat.h"
#include "Vehicle.h"
using namespace std;

bool test_vehicle();
bool test_boat();

int main() {
    Engine e = Engine(8, 100, false, 2000, false, 6);
    Engine e2;
    cout << e2.will_run() << endl;
    cout << e.will_run() << endl;

    if (test_vehicle()) {
       cout << "Vehicle Test Cases Passed!" << endl;
    }

    if (test_boat()) {
        cout << "Boat Test Cases Passed" << endl;
    }


    return 0;
}

bool test_vehicle() {
    return true;
}

bool test_boat() {
    Boat boat;
    bool passed = true;

    if(boat.get_motor_count() != 1||boat.get_num_passengers() != 1||
        boat.get_tank_size() != 20) {
        cout << "Failed default constructor test boat" << endl;
        passed = false;
    }

    boat.set_motor_count(3);
    boat.set_tank_size(35);
    boat.set_num_passengers(4);
    boat.set_name("Tester");


    int test_motors = boat.get_motor_count();
    int test_tank_size = boat.get_tank_size();
    int test_num_passengers = boat.get_num_passengers();
    string test_boat_name = boat.get_name();
    string test_boat_type = boat.get_type();

    Boat boat2 = Boat(test_motors,test_tank_size,
        test_num_passengers,test_boat_name,test_boat_type);

    int test_motors2 = boat2.get_motor_count();
    int test_tank_size2 = boat2.get_tank_size();
    int test_num_passengers2 = boat2.get_num_passengers();
    string test_boat_type2 = boat2.get_type();
    string test_boat_name2 = boat2.get_name();

    if (test_boat_type2 != "motorboat"|| test_motors2 != 3 || test_tank_size2 != 35
        || test_num_passengers2 != 4|| test_boat_name2 != "Tester") {
        cout << "Failed getters/non-default constructor"<<endl;
        passed = false;
    }
    Boat boat0;
    boat0.set_motor_count(0);
    boat0.set_tank_size(0);
    boat0.set_num_passengers(0);
    if(boat0.get_motor_count() != 1||boat0.get_num_passengers() != 1||
        boat0.get_tank_size() != 10) {
        cout << "Failed passing 0 to setters test" << endl;
        passed = false;
        }

    Boat boat_neg;
    boat_neg.set_motor_count(-1);
    boat_neg.set_tank_size(-23);
    boat_neg.set_num_passengers(-4);
    if(boat_neg.get_motor_count() != 1||boat_neg.get_num_passengers() != 1||
        boat_neg.get_tank_size() != 10) {
        cout << "Failed passing negatives to setters test" << endl;
        passed = false;
        }



    Engine boat_e = Engine(6, 6, true, 6000,
            false, 5);
    boat2.set_material(STEEL);
    boat2.set_volume(8);
    boat0.set_material(STEEL);
    boat0.set_volume(8);
    boat_neg.set_material(STEEL);
    boat_neg.set_volume(8);
    boat2.calc_max_speed(boat2,boat_e);

    boat0.calc_max_speed(boat0,boat_e);

    boat_neg.calc_max_speed(boat_neg,boat_e);

    if (boat2.get_max_speed() != 21) {
        cout << "Failed calc_max_speed test" << endl;
        passed = false;
    }
    if (boat0.get_max_speed() !=  boat_neg.get_max_speed()) {
        cout << "Failed calc_max_speed improper input test" << endl;
        passed = false;
    }

    int test_chance = boat2.get_escape_chance();
    int test_chance0 = boat0.get_escape_chance();
    int test_chance_neg = boat_neg.get_escape_chance();

    if (test_chance_neg != test_chance0) {
        cout << "Failed get_escape_chance 0, negative test" << endl;
        passed = false;
    }

    if (test_chance != 22) {
        cout << "Failed get_escape_chance test" << endl;
        passed = false;
    }

    int fin_test = boat2.final_escape_chance(boat2);
    int fin_test0 = boat0.final_escape_chance(boat0);
    int fin_test_neg = boat_neg.final_escape_chance(boat_neg);

    if(fin_test != 44) {
        cout << "Failed final_escape_chance test" << endl;
        passed = false;
    }
    if(fin_test0 != fin_test_neg) {
        cout << "Failed final_escape_chance test" << endl;
        passed = false;
    }

    return passed;


}