#include <iostream>
using namespace std;

class EngineCtrlUnit
{
    private:
        int engineRPM;
        int engineTemp;
    public:
        EngineCtrlUnit(int rpm, int temp):engineRPM(rpm), engineTemp(temp){}
        friend class VehicleDig;
};

class VehicleDig
{
    public:
        void runDig(EngineCtrlUnit ecu)
        {
            cout<<"Engine RPM: "<<ecu.engineRPM<<endl;
            cout<<"Engine temperature: "<<ecu.engineTemp<<endl;

            if(ecu.engineRPM > 1000 && ecu.engineTemp > 30)
            {
                cout<<"Engine overheating"<<endl;
            }
            else
            {
                cout<<"Engine temperature is normal"<<endl;
            }
        }
};

int main(){
    EngineCtrlUnit ecu(1500, 40);
    VehicleDig vg;
    vg.runDig(ecu);
    return 0;
}