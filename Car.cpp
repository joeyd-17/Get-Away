#include "Car.h"

Car::Car(){
    num_seats = 2;
    num_doors = 2;
    engines.push_back(Engine());
}

Car::Car(int num_seats_p, int num_doors_p, int volume_p, material mat_p, string name_p, Engine e) : Vehicle(volume_p, mat_p, name_p) {
    num_seats = num_seats_p;
    num_doors = num_doors_p;
    add_engine(e);
}

int Car::get_num_seats() const {
    return num_seats;
}

int Car::get_num_doors() const {
    return num_doors;
}

vector<Engine> Car::get_engines() const {
    return engines;
}

void Car::set_num_seats(int num_seats_p) {
    num_seats = num_seats_p;
}

void Car::set_num_doors(int num_doors_p) {
    num_doors = num_doors_p;
}

int Car::get_speed() const {
    int power = 0;
    // add up the horsepower from all the car's engines
    for(Engine e : engines) {
        if(e.will_run()) {
            power += e.get_hp();
        }
    }

    return power / get_mass();
}

void Car::add_engine(Engine engine_p) {
    if(engines.size() < MAX_ENGINES) {
        engines.push_back(engine_p);
    }
    else {
        engines.pop_back();
        engines.push_back(engine_p);
    }
}

int Car::get_num_passengers() {
    // return a random number between 2 and 10
    return rand() % 10 + 2;
}

int Car::get_escape_chance() const {
    int escape_chance = Vehicle::get_escape_chance();
    // a fast car will have a high chance of escaping
    int speed = get_speed();
    escape_chance += speed > 100 ? 40 : 10;
    // you also don't want to run out of fuel mid-escape
    for(Engine e : engines) {
        escape_chance += e.get_fuel_efficiency() > 30 ? 5 : -2;
    }

    return min(escape_chance, 99);
}

ostream& Car::print(ostream& outs) {
    srand(time(NULL));
    int roll = rand() % 100;
    int num_passengers = get_num_passengers();

    // intro to your escape story
    outs << "You and your " << num_passengers << " friends rush out of the bank." << endl;
    get_num_doors() >= num_passengers ? outs << "Everyone rushes into your car the police are"
                                                       " on their way and you need to get moving!" << endl : outs <<
                                                           "You wait as your friends one by one pile into your car"
                                                           " Time is of the essence and it isn't exactly ideal that your"
                                                           " car only has " << get_num_doors() << " doors." << endl;
    get_num_seats() >= num_passengers ? outs << "Blue and red lights flash, sirens wail hopefully you picked the right"
                                                        " car for the job!" << endl : outs << "The police are right behind you"
                                                        " hopefully if you get caught there"
                                                        " isn't an extra charge for your " << num_passengers - get_num_seats() <<
                                                            " friends who aren't wearing seatbelts!" << endl;

    if(get_escape_chance() >= roll) {
        // you escaped! these are the possible explanations for your escape
        switch(rand() % 3) {
            case 0:
                outs << "You sped down the road at " << get_speed() << "mph there was no way the cops could catch you"
                                                                               " your car was just too fast." << endl;
            break;

            case 1:
                outs << "The police started shooting at your car but the bullets just bounced off your car's armour." <<
                    " The cops knew there was no hope and abandoned the chase." << endl;
            break;

            case 2:
                get_volume() > 100 ? outs << "The sheer size of your car struck fear in the hearts of anyone who saw it." << endl <<
                    "escape was never even a question with a car the size of yours." << endl : outs << "All of a sudden the police chasing you disappeared"
                    " how did this happen? Who knows but your thankful to whoever caused this miracle to happen." << endl;
            break;
        }
        // ending to escape story
        // you can earn up to 10,000,000 dollars!!!
        // too bad you have to share it
        int earnings = (rand() % 10000000 + 5000) / num_passengers;
        // hopefully your vehicle wasn't too expensive
        int net_earnings = earnings - get_cost();
        outs << "The sun was out the birds were chirping and you had just made ";
        net_earnings > 10000 ? outs << net_earnings << " dollars! Best bank heist ever!" :
        outs << earnings << " dollars!" << endl << "too bad your car cost " << get_cost() <<
            " dollars :(" << endl << "maybe next time you'll actually earn something substantial." << endl;
    }

    else {
        // you didn't escape :( these are the excuses you have for not escaping
        vector<Engine> engines = get_engines();
        int min_efficiency = 100;
        for(Engine e : engines) {
            if(e.get_fuel_efficiency() < min_efficiency) {
                min_efficiency = e.get_fuel_efficiency();
            }
        }

        if(min_efficiency < 15) {
            outs << "Clunk, clunk, clunk, your engine sputtered to a halt, your tank was empty. So much for escaping" << endl;
        }
        else if(material_data[get_mat()][0] < 3) {
            outs << "You looked back at the police behind you their cars grew smaller and smaller as you sped away." << endl
            << "SLAM you hit street lamp destroying your fragile car." << endl << "thankfully everyone was alright but now there was no chance of escaping." << endl
            << "Keep your eyes on the road next time." << endl;
        }
        else {
            outs << "For whatever reason your car just stopped working. You and your friends wait in your car for the police to catch you." << endl
            << "Better luck next time" << endl;
        }

        // ending if you don't escape
        outs << "2 years later..." << endl << "You stare at the concrete walls of your cell remembering that day you tried to rob the bank." << endl <<
            "Everything went flawlessly until it was time to get away." << endl << "You let everyone down by choosing a car that wasn't cut out for the job." << endl;
    }

    return outs;
}

// generate a custom escape story
ostream& operator << (ostream& outs, Car& vehicle) {
    vehicle.print(outs);
    return outs;
}

// return a string representing the values of the car object
void Car::save(ostream& outs) const {
    Vehicle::save(outs);
    outs << num_seats << " " << num_doors << " ";

    for(Engine e : engines) {
        // call the engines save function
        e.save(outs);
    }
}

Car* Car::load(stringstream& ss) {
    int seats, doors, volume, m;
    string name;
    material mat;

    // store all the values of the string stream
    ss >> name >> m >> volume >> seats >> doors;
    mat = material_names[m];

    // create a new engine from the remaining values in the string stream
    Engine* e = Engine::load(ss);

    // return a new car object created from the values in the string stream
    Car* car = new Car(seats, doors, volume, mat, name, *e);

    // add the extra engines if any to the car
    while(!ss.eof()) {
        string junk;
        Engine* e = Engine::load(ss);
        car->add_engine(*e);
        ss >> junk;
    }

    // returns a pointer to a car object
    return car;
}

string Car::get_type() const {
    return "Car";
}
