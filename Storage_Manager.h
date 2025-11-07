#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

class Storage_Manager {
public:
    static Vehicle* load_vehicle(string name);
    static void save_vehicle(Vehicle* vehicle);
    static bool find(string name);
    static string get_names_in_storage();
};



#endif //STORAGE_MANAGER_H
