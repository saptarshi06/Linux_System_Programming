#pragma once
#include <iostream>
#include <string>

using namespace std;

class Vehicle{
    protected :
        string wheelType;
        string powerType;
        string breakType;
        string steeringType;
        string makeType;
        int noWheel;
        int noSeat;
};

class twoWheeler{
    protected:
        string modeofAcc;
};

class Cycle: public twoWheeler{
    protected:
        int noGears;
        string cycleType;
};

class Bike: public twoWheeler{
    protected:
        int noGears;
        int powerCC;
        string brand;
        string model;
        string startType;
};