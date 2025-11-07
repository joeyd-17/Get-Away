//
// Created by Joey Donohue on 9/30/25.
//
#include <iostream>
#include <fstream>
#include "Boat.h"
#include "Vehicle.h"
#include "Engine.h"
#include "Storage_Manager.h"
#include "Car.h"

using namespace std;

void boat_prints(Boat b);
void boat_inputs();

int get_int_from_user(string intInput) {

    while(true) {
        //Checking for empty input
        //Making a string stream from the input
        stringstream ss(intInput);
        int ssInt;
        //Checking to see if the string can't be converted back into an integer
        if(!(ss >> ssInt)) {
            cout<< "Invalid input. Enter an integer: ";
            getline(cin, intInput);
            continue;
        }


        string intRemainder;
        ss>>intRemainder;
        //Checks for an empty string stream after it is converted into an integer
        if(intRemainder.empty() != true) {
            cout<<"Invalid input. Enter an integer: ";
            getline(cin, intInput);
            continue;
        }
        return ssInt;
    }

}
double get_float_from_user(string floatInput) {
    while(true) {
        //Checks the input
        if(floatInput.empty() == true) {
            cout<<"No input. Enter a floating-point number: ";
            getline(cin, floatInput);
            continue;
        }
        //Making a string stream from the input
        stringstream ss(floatInput);
        double ssFloat;
        //Checking to see if the string can't be converted back into an integer
        if(!(ss >> ssFloat)) {
            cout<< "Invalid input. Enter a floating-point number: ";
            getline(cin, floatInput);
            continue;
        }
        string floatRemainder;
        ss>>floatRemainder;
        //Checks for an empty string stream after it is converted into an integer
        if(floatRemainder.empty() != true) {
            cout<<"Invalid input. Enter a floating-point number: ";
            getline(cin, floatInput);
            continue;
        }

        return ssFloat;
    }

}

Engine e1 = Engine(6, 5, true, 5000, true, 4); // slow
Engine e2 = Engine(9, 7, true, 6000, false, 5); // medium
Engine e3 = Engine(11, 6, false, 6200, true, 8); // fast

vector engine_types = {e1, e2, e3};

void boat_inputs() {
    string motor_num_choice;
    string pass_num_choice;
    string tank_size_choice;
    string boat_name;
    int motor_num;
    int pass_num;
    int tank_size;

    Engine boat_engine;


    cout<<"\nYou chose Boat!"<<endl;

    cout<<"Choose your Boat Type!"<<endl;
    cout<<"Cigarette Boat(1)\nMotorboat(2)\nYacht(3)"<<endl;
    cout<<"(1-3): ";
    string boat_choice;
    int boat_choice_int;
    getline(cin, boat_choice);
    boat_choice_int = get_int_from_user(boat_choice);
    switch(boat_choice_int){

        case 1: {
            cout<<"Cigarette Boat"<<endl;

            break;
        }
        case 2: {
            Boat motorboat;
            cout<<"You chose Motorboat!"<<endl;

            cout << "Choose your building material!\n";
            cout << "1. Steel\n2. Aluminum\n3. Plastic\n4. Carbon Fiber\n5. Diamond\n";
            cout << "Enter your choice (1–5): ";

            string mat_choice;
            getline(cin, mat_choice);

            int mat_choice_int = get_int_from_user(mat_choice);
            material boat_mat;

            switch (mat_choice_int) {
                case 1:
                    boat_mat = material::STEEL;
                break;
                case 2:
                    boat_mat = material::ALUMINUM;
                break;
                case 3:
                    boat_mat = material::PLASTIC;
                break;
                case 4:
                    boat_mat = material::CARBON_FIBER;
                break;
                case 5:
                    boat_mat = material::DIAMOND;
                break;
                default:
                    cout << "Invalid choice — defaulting to Steel.\n";
                boat_mat = material::STEEL;
                break;
            }
            motorboat.set_material(boat_mat);


            cout<<"Choose your engine build"<<endl;



            cout<<"\nChoose your number of motors(1-5): ";
            getline(cin, motor_num_choice);
            motor_num = get_int_from_user(motor_num_choice);
            motorboat.set_motor_count(motor_num);

            cout<<"\nChoose your gas tank size(1-40): ";
            getline(cin, tank_size_choice);
            tank_size = get_int_from_user(tank_size_choice);
            motorboat.set_tank_size(tank_size);

            cout<<"\nBring your accomplices!!"<<endl;
            cout<<"How many will you bring?(1-8): ";
            getline(cin, pass_num_choice);
            pass_num = get_int_from_user(pass_num_choice);
            motorboat.set_num_passengers(pass_num);

            cout<<"\n\nName your motorboat! ";
            getline(cin, boat_name);
            motorboat.set_name(boat_name);

            int motor_num_input = motorboat.get_motor_count();
            int tank_size_input = motorboat.get_tank_size();
            int num_ppl_input = motorboat.get_num_passengers();
            string boat_name_input = motorboat.get_name();
            string boat_type_input = motorboat.get_type();

            boat_prints(motorboat);

            break;
        }
        case 3: {
            cout<<"You chose Yacht"<<endl;
            break;
        }
        default: {
            cout<< "Default case!"<<endl;
            break;
        }
    }
}

void boat_prints(Boat motorboat) {
    int motor_num_input = motorboat.get_motor_count();
    int tank_size_input = motorboat.get_tank_size();
    int num_ppl_input = motorboat.get_num_passengers();
    string boat_name = motorboat.get_name();
    string boat_type_input = motorboat.get_type();

    Engine boat_engine;

    Boat user_boat = Boat(motor_num_input, num_ppl_input,
                tank_size_input, boat_name,boat_type_input);
    motorboat.calc_max_speed(user_boat,boat_engine);

    int escape_success = motorboat.final_escape_chance(motorboat);
    int final_speed = user_boat.get_max_speed();

    if(escape_success > 80) {
        cout << "You and your crew of "<< num_ppl_input  << " left your pursuers in"
        " your wake "<< boat_type_input<< ", " << boat_name << "!"<<endl;
    }

    if(escape_success > 60  & escape_success < 80) {
        cout << "You and your crew of "<< num_ppl_input << " just made it to international"
        " waters on your" << boat_type_input<< ", " << boat_name << "!"<<endl;
    }

    if(escape_success > 45 & escape_success < 60 &  final_speed > 20) {
        cout << "You and your crew of "<< num_ppl_input << " were JUST fast enough!\n"
        "A massive shark ate your pursuers and almost got your" << boat_type_input
        << ", " << boat_name << "as well!"<<endl;
    }

    if(escape_success > 45 & escape_success < 60 & final_speed < 20) {
        cout << "You and your crew of "<< num_ppl_input << " were JUST barely too slow!\n"
        "A massive shark ate your pursuers and got your" << boat_type_input
        << ", " << boat_name << "as well!"<<endl;
    }

    if(escape_success < 45 & escape_success > 35 & tank_size_input > 20) {
        cout << "You and your crew of "<< num_ppl_input << " had JUST enough gas to escape!\n"
        "you were at 2 miles to empty when you came upon the the gas dock"
        " at Rendezvous Island on your "<< boat_type_input<< ", "
        << boat_name << "as well!"<<endl;
    }

    if(escape_success < 45 & escape_success > 35 & tank_size_input < 20) {
        cout << "You and your crew of "<< num_ppl_input << " just barely ran out of gas!"
        "you had Rendezvous Island in your sights, but had to resort to using"
        "your 40 year old twice used plastic paddle. While you were paddling"
        "the Coast Guard found you on your" << boat_type_input
        << ", " << boat_name << "!"<<endl;
    }

    if(escape_success < 35 & escape_success > 25) {
        cout << "You and your crew of "<< num_ppl_input << " thought you left your pursuers in "
        " your wake when a giant tidal wave sunk your "<< boat_type_input<< ", " << boat_name << "!"<<endl;
    }

    if(escape_success < 25) {
        cout << "You and your crew of "<< num_ppl_input << " didn't even make it out of the city harbor! "
        "You crashed into your new home for the forseeable future, Barnacle Island Penitentiary in your "
        << boat_type_input<< ", " << boat_name << "!"<<endl;
    }

}

void car_inputs() {
    cout << "Thank you for choosing car!" << endl;

    cout << "How many seats do you want your car to have?" << endl;
    string input;
    cin >> input;
    int num_seats = get_int_from_user(input);

    cout << "How many doors do you want your car to have?" << endl;
    cin >> input;
    int num_doors = get_int_from_user(input);

    cout << "How large do you want your car to be? (any integer will work but negative values will have their absolute value taken)" << endl;
    cin >> input;
    int volume = get_int_from_user(input);

    cout << "Would you like your car to be made out of 1(Steel), 2(Aluminum), 3(Plastic), 4(Carbon Fiber), or 5(Diamond)?" << endl;
    cin >> input;
    while(input != "1" && input != "2" && input != "3" && input != "4" && input != "5") {
        cout << "Please enter a valid option!" << endl;
        cin >> input;
    }

    int mat = get_int_from_user(input);

    cout << "Would you like to use the slow engine(1), the medium engine(2), or the fast engine(3)?" << endl;
    cin >> input;
    while(input != "1" && input != "2" && input != "3") {
        cout << "Please enter a valid option!" << endl;
    }

    Engine e = engine_types[get_int_from_user(input)];
    cout << "Look at your shiny new engine:" << endl;
    cout << e << endl;

    cout << "Finally what would you like to name this car?" << endl;
    cin >> input;

    string name = input;

    Vehicle* car = new Car(num_seats, num_doors, volume, material_names[mat], name, e);
    cout << "Lets see if your car has what it takes?" << endl;
    cout << *car << endl;

    cout << "Would you like to save this car? (y, n)" << endl;
    cin >> input;

    while(input != "y" && input != "n") {
        cout << "Please enter a valid option!" << endl;
        cin >> input;
    }

    switch (input == "y") {
        case 1:
            Storage_Manager::find(car->get_name()) ? cout << "Saved failed a vehicle with that name already exists" << endl :
                cout << "Vehicle save succeeded!" << endl;
            Storage_Manager::save_vehicle(car);

        break;

        case 0:
            cout << "Ok goodbye then." << endl;
        break;
    }
}

int main() {
    string vehicle_choice;
    cout << "Welcome to Get Away!" << endl;
    cout << "You are on the run and need a Vehicle to get away..." << endl;
    cout << "Choose your get away vehicle!" << endl;

    cout << "Would you like to create a new vehicle(1) or load an existing one(2)" << endl;
    string choice;
    cin >> choice;

    while(choice != "1" && choice != "2") {
        cout << "invalid input please only enter only a 1 or a 2" << endl;
        cin >> choice;
    }

    if(choice == "1") {
        cout << "Choose between: Car (1) or Boat (2): ";
        getline(cin, vehicle_choice);
        int v_choice = get_int_from_user(vehicle_choice);

        switch(v_choice) {
            case 1: {
                car_inputs();
                break;
            }

            case 2: {
                boat_inputs();
                break;
            }
        }
    }
    else {
        string input;
        cout << "What is the name of the vehicle you would like to load?" << endl;
        cout << "Possible choices:" << endl;
        cout << Storage_Manager::get_names_in_storage() << endl;

        cin >> input;

        while(!Storage_Manager::find(input)) {
            cout << "Could not find a save for that vehicle!" << endl;
            cin >> input;
        }

        Vehicle* v = Storage_Manager::load_vehicle(input);
        cout << "Here is the vehicle you loaded:" << endl;
        cout << *v << endl;
    }
}