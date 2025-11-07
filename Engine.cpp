#include "Engine.h"
#include <ostream>
#include <sstream>

Engine::Engine() {
    bore = 8;
    stroke = 8;
    is_na = true;
    rpm_limit = 6000;
    is_diesel = false;
    cylinder_count = 3;
}

Engine::Engine(double bore_p, double stroke_p, bool is_na_p, int rpm_limit_p, bool is_diesel_p, int cylinder_count_p) {
    // don't allow the user to give the engine negative or 0 values
    bore = max(abs(bore_p), 1.0);
    stroke = max(abs(stroke_p), 1.0);
    is_na = is_na_p;
    rpm_limit = max(abs(rpm_limit_p), 500);
    is_diesel = is_diesel_p;
    cylinder_count = max(abs(cylinder_count_p), 1);
}

// Getters
double Engine::get_bore() const {
    return bore;
}

double Engine::get_stroke() const {
    return stroke;
}

bool Engine::get_na() const {
    return is_na;
}

int Engine::get_rpm_limit() const {
    return rpm_limit;
}

bool Engine::get_fuel_type() const {
    return is_diesel;
}

int Engine::get_cylinder_count() const {
    return cylinder_count;
}

// Setters
void Engine::set_bore(const double bore_p) {
    bore = max(abs(bore_p), 1.0);
}

void Engine::set_stroke(const double stroke_p) {
    stroke = max(abs(stroke_p), 1.0);
}

void Engine::set_na(const bool is_na_p) {
    is_na = is_na_p;
}

void Engine::set_rpm_limit(const int rpm_limit_p) {
    rpm_limit = max(abs(rpm_limit_p), 500);
}

void Engine::set_fuel_type(const bool is_diesel_p) {
    is_diesel = is_diesel_p;
}

void Engine::set_cylinder_count(const int cylinder_count_p) {
    cylinder_count = max(abs(cylinder_count_p), 1);
}

double Engine::get_fuel_efficiency() const {
    // convert from horsepower to watts
    double engine_w = get_hp() * 745.7;
    // calculate fuel flow in liters per second
    // diesel has a higher power density than gas
    double lhv = is_diesel ? 42.5e6 : 44.0e6;
    double bsfc = get_displacement() / 1.5e5;
    double fuel_w = (bsfc * lhv);
    // return the energy the engine is producing divided by the amount of energy in the fuel it burns
    return min(100.0, (engine_w / fuel_w) * 100);
}

double Engine::get_hp() const {
    // typically torque drops by 10% at peak horsepower
    // to compensate for diesels having more torque I have diesel engines lose 20% torque
    double torque = get_torque();
    double torque_at_peak_hp = is_diesel ? torque * 0.80 : torque * 0.9;
    // the formula to convert torque to horsepower is (torque * rpm) / 5252
    // here we assume the rpm_limit is where the engine makes peak horsepower
    return (torque_at_peak_hp * rpm_limit) / 5252;
}

double Engine::get_torque() const {
    // convert from cubic centimeters to cubic inches
    double displacement_in = get_displacement() / 16.387;
    // calculate the leverage of a piston
    double leverage = 0.7 + 0.3 * (stroke / bore);
    // typically the average engine makes 1.2 lb-ft of torque per cubic inch of displacement
    // a diesel should have more torque per ci than a gas engine I set this value at 1.3 lb-ft
    double torque = is_diesel ? displacement_in * leverage * 1.3 : displacement_in * leverage * 1.2;
    // estimate that the engine will make 50% more torque if it has forced induction
    return is_na ? torque : torque * 1.5;
}

// Use formula to calculate displacement from bore and stroke
// Measured in cubic centimeters
double Engine::get_displacement() const {
    double single_cylinder_area = (M_PI / 4) * pow(bore, 2);
    double single_cylinder_volume = single_cylinder_area * stroke;

    return single_cylinder_volume * cylinder_count;
}

// determine if the engine will run
bool Engine::will_run() const {
    // calculate mean piston speed
    double mps = ((2 * (stroke + 1)) / 100 * rpm_limit) / 60;
    // diesels have a lower tolerance for mean piston speed
    // so if the engine is diesel it won't run if the mps >= 15 and gas won't run if mps >= 20
    return is_diesel ? mps < 15 : mps < 20;
}

// overload << operator to print engine stats
ostream& operator << (ostream& outs, const Engine& e) {
    outs << "--------------------------" << endl;
    outs << "Displacement : " << e.get_displacement() << " cc" << endl;
    outs << "Torque: " << e.get_torque() << " lb-ft" << endl;
    outs << "Horse Power: " << e.get_hp() << endl;
    outs << "Fuel Efficiency: " << e.get_fuel_efficiency() << "%" << endl;
    e.will_run() ? outs << "Your engine will run!" << endl : outs << "Your engine will not run!" << endl;
    outs << "--------------------------" << endl;

    return outs;
}

void Engine::save(ostream &outs) const {
    outs << bore << " " << stroke << " " << is_na << " ";
    outs << rpm_limit << " " << is_diesel << " " << cylinder_count << " ";
}

Engine* Engine::load(stringstream& ss) {
    double bore, stroke;
    int rpm, cylinders;
    bool is_na, is_diesel;

    // load all the values of an engine from the string stream and create a new engine
    ss >> bore >> stroke >> is_na >> rpm >> is_diesel >> cylinders;
    Engine* e = new Engine(bore, stroke, is_na, rpm, is_diesel, cylinders);

    return e;
}
