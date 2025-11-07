#include "Vehicle.h"

Vehicle::Vehicle() {
    volume = 1;
    mat = material::PLASTIC;
    name = "Default Name";

    calculate_mass();
}

Vehicle::Vehicle(int volume_p, material mat_p, string name_p) {
    volume = max(abs(volume_p), 1);
    mat = mat_p;
    name = name_p;

    mass = material_data[mat][2] * volume;
}

int Vehicle::get_mass() const {
    return mass;
}

int Vehicle::get_volume() const {
    return volume;
}

material Vehicle::get_mat() const {
    return mat;
}

string Vehicle::get_name() const {
    return name;
}

void Vehicle::set_name(string name_p) {
    name = name_p;
}

void Vehicle::set_material(material mat_p) {
    mat = mat_p;

}

void Vehicle::set_volume(int volume_p) {
    volume = volume_p;
}

void Vehicle::add_engine(Engine engine_p) {
    engines.push_back(engine_p);
}

void Vehicle::calculate_mass() {
    mass = material_data[mat][2] * volume;
}

int Vehicle::get_escape_chance() const {
    int escape_chance = 0;

    // if the volume of the vehicle is less than 10 increase escape chance by 20
    escape_chance += volume < 10 ? 30 : 0;
    // the larger the mass the lower the escape chance
    escape_chance += 300 / mass;
    // having low durability also effects escape chance
    escape_chance += 3 * material_data[mat][1];

    return min(escape_chance, 99);
}

int Vehicle::get_cost() const {
    return material_data[mat][2] * volume * 1000;
}

ostream& operator << (ostream& outs, Vehicle& vehicle) {
    vehicle.print(outs);
    return outs;
}

// add vehicle data to the ostream
void Vehicle::save(ostream &outs) const {
    outs << name << " " << mat << " " << volume << " ";
}
