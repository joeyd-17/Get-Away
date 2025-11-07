//
// Created by Joey Donohue on 10/5/25.
//

#include "Yacht.h"
#include "Boat.h"

#include "Engine.h"

//default constructor
Yacht::Yacht() {
    Boat yacht;
    is_dj = false;
    num_hot_tubs = 1;
    get_away_boat = false;
    string dj_name = "";
    aura_factor = 0;

}
Yacht::Yacht(int motor_cnt, int tank, int num_passengers,
        string name_p,string boat_t,bool dj, bool is_boat,
        int num_hot_tub,string dj_nam) {
    Boat yacht;
    is_dj = dj;
    num_hot_tubs = num_hot_tub;
    get_away_boat = is_boat;
    dj_name = dj_nam;;
    aura_factor = num_passengers;
    motor_count = motor_cnt;
    tank_size = tank;
    boat_type = boat_t;
    yacht.set_name(name_p);
    M_MAX_SPEED = 50;
    M_MAX_MOTORS = 15;
    M_MAX_PPL = 25;
    M_MAX_TANK = 70;
    volume = 20;

}
bool Yacht::get_is_dj() {
    return is_dj;
}
bool Yacht::get_get_away_boat() {
    return get_away_boat;
}
int Yacht::get_num_hot_tubs() {
    return num_hot_tubs;
}
string Yacht::get_dj_name() {
    return dj_name;
}
void Yacht::set_is_dj(bool input) {
    is_dj = input;
}
void Yacht::set_get_away_boat(bool input) {
    get_away_boat = input;
}
void Yacht::set_num_hot_tubs(int input) {
    num_hot_tubs = input;
}
void Yacht::set_dj_name(string input) {
    dj_name = input;
}



