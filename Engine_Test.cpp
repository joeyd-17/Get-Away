#include "Engine.h"
#include <iostream>

bool test_engine();

int main() {
    if(test_engine()) {
        cout << "All engine test cases passed" << endl;
    }

    return 0;
}

bool test_engine() {
    bool passed = true;

    // test the default constructor
    Engine e = Engine();
    if(e.get_bore() != 8 || e.get_stroke() != 8 || e.get_na() != true
        || e.get_rpm_limit() != 6000 || e.get_fuel_type() != false || e.get_cylinder_count() != 3) {
        cout << "Failed default constructor test case" << endl;
        passed = false;
    }

    // make sure the user can't set engine stats to negative or 0 values and test the constructor
    Engine e2 = Engine(-4, 7, false, 0, true, 6);
    if(e2.get_bore() != 4 || e2.get_stroke() != 7 || e2.get_na() != false
        || e2.get_rpm_limit() != 500 || e2.get_fuel_type() != true || e2.get_cylinder_count() != 6) {
        cout << "Failed constructor test case" << endl;
        passed = false;
    }

    // create 100 random engines to make sure none of the calculations done result in a negative or 0 value
    for(int i = 0; i < 100; i++) {
        double bore = rand() % 100;
        double stroke = rand() % 100;
        int rpm_limit = rand() % 10000;
        int cylinder_count = rand() % 16;
        bool is_na = rand() % 2 == 0;
        bool is_diesel = rand() % 2 == 0;

        Engine e3 = Engine(bore, stroke, is_na, rpm_limit, is_diesel,cylinder_count);
        if(e3.get_displacement() <= 0 || e3.get_torque() <= 0 || e3.get_fuel_efficiency() <= 0 || e3.get_hp() <= 0) {
            cout << "Failed negative or 0 engine stats test cases for engine: " << endl << e3 << endl;
            passed = false;
        }
    }

    return passed;
}