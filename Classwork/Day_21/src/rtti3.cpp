/*
BC - Employee
DC1 - contractEmp
DC2 - perEmp
*/

#include <iostream>
using namespace std;

class Emp{
    public:
        virtual ~Emp(){}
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

// Function to pass objects
void processEmp(Emp *emp){
    cout<<"Object type: "<<typeid(*emp).name()<<endl;

    if(PerEmp *p = dynamic_cast<PerEmp*>(emp)){
        p->calSal();
    }
    else if(CntrEmp *c = dynamic_cast<CntrEmp*>(emp)){
        c->calWge();
    }
    else{
        cout<<"Unknown employee";
    }
};

int main(){
    Emp *e1 = new PerEmp();
    Emp *e2 = new CntrEmp();

    processEmp(e1);
    processEmp(e2);

    delete e1;
    delete e2;

    return 0;
}
