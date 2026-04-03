#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Employee{
    int eid;
    string ename;
    float esal;

public:
    Employee(): eid(0), ename(""), esal(0.0){}
    Employee(int i, string n, float s): eid(i), ename(n), esal(s){}
    void setValues(){
        cout<<"\nEnter Name, id, sal of Employee\n"<<endl;
        cin>>ename>>eid>>esal;
    }
    void getValues(){
        cout<<"\nName: "<<ename<<"\nID: "<<eid<<"\nSal: "<<esal<<endl;
    }
};

int main(){
    vector <Employee> empv;
    Employee e;
    for(int i=0; i<3; i++){
        e.setValues();
        empv.push_back(e);
    }


    return 0;
}