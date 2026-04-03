/*
BC - Employee
DC1 - contractEmp
DC2 - perEmp
*/

#include <iostream>
using namespace std;

class Emp{
    public:
        void show(){
            cout<<"Employee BC"<<endl;
        }
};

class PerEmp: public Emp{
    public:
        void calSal(){
            cout<<"Permanant employee salary calculated"<<endl;
        }
};

class CntrEmp: public Emp{
    public:
        void calWge(){
            cout<<"Contract employee wages calculated"<<endl;
        }
};

// Function to pass objects and it's type
void processEmp(Emp *emp, int type){
    if(type == 1){
        PerEmp *p = static_cast<PerEmp*>(emp);
        p->calSal();
    }
    else if(type == 2){
        CntrEmp *c = static_cast<CntrEmp*>(emp);
        c->calWge();
    }
};

int main(){
    Emp *e1 = new PerEmp();
    Emp *e2 = new CntrEmp();

    processEmp(e1, 1);
    processEmp(e2, 2);

    delete e1;
    delete e2;

    return 0;
}
