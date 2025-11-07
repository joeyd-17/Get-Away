cmake_minimum_required(VERSION 3.15)
project(M1OEP)

set(CMAKE_CXX_STANDARD 17)

add_executable(M2OEP main.cpp
        Vehicle.cpp
        Vehicle.h
        Boat.cpp
        Boat.h
        Engine.h
        Engine.cpp
        Car.h
        Car.cpp
        Storage_Manager.cpp
        Storage_Manager.cpp
)

add_executable(Vehicle_Testing
Vehicle.h Vehicle.cpp Vehicle_Testing.cpp
        Engine.h
        Engine.cpp
        Boat.cpp
        Boat.h
        )

add_executable(Test_Engine
    Engine.cpp
    Engine.h
    Engine_Test.cpp
)

add_executable(
        Test_Car
        test_car.cpp
        Car.h
        Car.cpp
        Engine.h
        Engine.cpp
        Vehicle.h
        Vehicle.cpp
        Storage_Manager.h
        Storage_Manager.cpp
        Boat.cpp
        Boat.h
)
