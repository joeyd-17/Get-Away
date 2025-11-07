#ifndef ENGINE_H
#define ENGINE_H
#include <string>
#include <cmath>
#include <algorithm>
using namespace std;

class Engine {
private:
    double bore;
    double stroke;
    bool is_na;
    int rpm_limit;
    bool is_diesel;
    int cylinder_count;

public:
    // Constructors
    Engine();
    Engine(double bore_p, double stroke_p, bool is_na_p, int rpm_limit_p, bool is_diesel_p, int cylinder_count_p);

    // Destructor
    ~Engine() = default;

    // Getters
    double get_bore() const;
    double get_stroke() const;
    bool get_na() const;
    int get_rpm_limit() const;
    bool get_fuel_type() const;
    int get_cylinder_count() const;

    // Setters
    void set_bore(double bore_p);
    void set_stroke(double stroke_p);
    void set_na(bool is_na_p);
    void set_rpm_limit(int rpm_limit_p);
    void set_fuel_type(bool is_diesel_p);
    void set_cylinder_count(int cylinder_count_p);

    // Calculate Fuel efficiency from object characteristics
    double get_fuel_efficiency() const;

    // Calculate Horse Power from characteristics
    double get_hp() const;

    // Calculate Torque from characteristics
    double get_torque() const;

    // Calculate Displacement from bore and stroke
    double get_displacement() const;

    // determine if the engine will run
    bool will_run() const;

    friend ostream& operator << (ostream& outs, const Engine& e);

    // save engine to a file
    void save(ostream& outs) const;

    // create engine from string stream input
    static Engine* load(stringstream& ss);
};



#endif //ENGINE_H
