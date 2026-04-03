#include <iostream>
using namespace std;

class BC{
    private:
        int bc_x;
    protected:
        int bc_y;
    public:
        int bc_z;
        BC(){
            cout<<"Cnstr of base class started"<<endl;
            bc_x = 10;
            bc_y = 20;
            bc_z = 30;
        }
        void get_bc_x()
        {
            cout<<bc_x<<endl;
        }
        ~BC(){
            cout<<"Destructor of DC got invoked"<<endl;
        }
};

class DC: public BC{
    private:
        int dc_x;
    protected:
        int dc_y;
    public:
        int dc_z;
        DC(){
            dc_x = 1;
            dc_y = 2;
            dc_z =  3;
        }
        //int bc_z;
        void get_dc_x()
        {
            cout<<dc_x<<endl;
        }
        ~DC(){
            cout<<"Destructor of DC got invoked"<<endl;
        }
};

class test: public DC{
    public:
        test(){
            cout<<"\ncnstr of test got invoked\n";
        }
        void disp(){
            cout<<"\nt class - disp()\n";
            get_dc_x();
            cout<<dc_y<<endl;
            cout<<dc_z<<endl;
            get_bc_x();
            cout<<bc_y<<endl;
            cout<<bc_z<<endl;
            
        }
        ~test()
        {
            cout<<"\ndestr of test got invoked\n";
        }
};

int main(){
    //BC b;
    // DC d; 
   
    // cout<<d.dc_z<<endl;
    // cout<<d.bc_z<<endl;
    
    test t;
    t.disp();
    // BC b;
    // b.get_bc_x();
    t.get_bc_x();
    return 0;
}