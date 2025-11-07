//
// Created by Joey Donohue on 10/5/25.
//

#ifndef YACHT_H
#define YACHT_H
#include <string>
#include <iostream>
#include <sstream>

#include "Vehicle.h"
#include "Boat.h"


class Yacht: public Boat {

private:
    bool is_dj;
    int num_hot_tubs;
    bool get_away_boat;
    string dj_name;
    int aura_factor;


    Yacht();
    Yacht(int motor_cnt, int tank, int num_passengers,
        string name_p,string boat_type,bool dj, bool boat,
        int num_hot_tubs,string dj_nam);

    void set_is_dj(bool input);
    void set_get_away_boat(bool input);
    void set_num_hot_tubs(int input);
    void set_dj_name(string input);

    bool get_is_dj();
    bool get_get_away_boat();
    int get_num_hot_tubs();
    int get_aura_factor();
    string get_dj_name();


    void calc_aura_factor();
    int get_escape_chance() const override;
    void save(ostream &outs) const override;



    static Boat* load(stringstream& ins);

};
#endif //YACHT_H
