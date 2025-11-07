//
// Created by Joey Donohue on 9/30/25.
//

#ifndef BOAT_H
#define BOAT_H
#include <string>
#include <iostream>
#include <sstream>

#include "Vehicle.h"
using namespace std;


class Boat : public Vehicle {
    /*
     *
     *
     *
     *
     */
private:


    public:
    int M_MAX_MOTORS;
    int M_MAX_TANK;
    int M_MAX_PPL;
    int M_MAX_SPEED;
    string boat_type;
    Engine b_engine;
    int motor_count;
    int tank_size;
    int num_passengers;
    float max_speed;

    Boat();
    Boat(int motor_cnt, int tank, int num_passengers, string name_p,string boat_type);


    int get_motor_count();
    int get_tank_size();
    int get_num_passengers();
    int get_max_speed();

    int get_motor_lim();
    int get_speed_lim();
    int get_tank_lim();
    int get_ppl_lim();


    Engine get_engine();
    void set_motor_lim();
    void set_speed_lim();
    void set_tank_lim();
    void set_ppl_lim();
    void set_motor_count(int motorCnt);
    void set_tank_size(int gasAmount);
    void set_num_passengers(int numLJ);
    void set_engine(int engine_choice);

    void calc_max_speed(Boat created_boat, Engine& boat_engine);

    ostream& print(ostream& outs);

    string get_type() const override;
    int get_escape_chance() const override;
    int final_escape_chance(Boat created_boat);
    void save(ostream &outs) const override;



    static Boat* load(stringstream& ins);

};





#endif //BOAT_H
