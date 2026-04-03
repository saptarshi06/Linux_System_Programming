#include <iostream>
using namespace std;

// Forward declaration of the class
class BreakControlUnit;

class EngineControlUnit
{
    private:
        int engineRPM;
    public:
        EngineControlUnit(int rpm){engineRPM = rpm;}
        friend void SafetyCheckVehicle(const EngineControlUnit &, const BreakControlUnit &);
};

class BreakControlUnit
{
    private:
        int breakPressure;
    public:
        BreakControlUnit(int pressure):breakPressure(pressure){}
        friend void SafetyCheckVehicle(const EngineControlUnit &, const BreakControlUnit &);
};

void SafetyCheckVehicle(const EngineControlUnit &ecu, const BreakControlUnit &bcu)
{
    if((ecu.engineRPM > 4000) && (bcu.breakPressure < 30))
    {
        cout<<"Vehicle not safe to ride"<<endl;
    }
    else
    {
        cout<<"Vehicle in safe status"<<endl;
    }
};

int main()
{
    EngineControlUnit ecu(5000);
    BreakControlUnit bcu(20);

    SafetyCheckVehicle(ecu, bcu);
    return 0;
}