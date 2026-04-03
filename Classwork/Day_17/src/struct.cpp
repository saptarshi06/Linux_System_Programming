#include <iostream>
using namespace std;

typedef struct employee{
    int empId;
    int empAge;
    string empName;

    bool checkValidId(){
        if(empId < 0){
            return false;
        }
        return true;
    }
}EMP;

int main(){
    EMP e1;
    e1.empId = 101;
    e1.empAge = 25;
    e1.empName = "Abc Db";

    if(e1.checkValidId()){
        cout<<"Valid Id"<<endl;
    }
    else{
        cout<<"Id not valid !"<<endl;
    }







    return 0;
}