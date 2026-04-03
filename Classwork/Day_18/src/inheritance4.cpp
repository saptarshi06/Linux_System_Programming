#include <iostream>
#include <string.h>

using namespace std;

class Person{
protected:
    int phone_no;
    char gender;
    string name;
    string address;

    void disp_person(){
        cout<<endl;
        cout<<"Name: "<<name<<endl;
        cout<<"Address: "<<address<<endl;
        cout<<"Gender: "<<gender<<endl;
        cout<<"Phone no: "<<phone_no<<endl;
    }
public:
    Person(string n, char gen, string addr, int phn){
        name = n;
        gender = gen;
        address = addr;
        phone_no = phn;
    }
    Person(){
        cout<<"Constructor Person"<<endl;
    }
    ~Person(){}
};

class Employee: public Person{
private:
    int e_id;
    float e_salary;
    string e_desg;
    string e_proj_id;
public:
    Employee(){
        cout<<"Constructor Person"<<endl;
    }
    Employee(int id, float sal, string des, string p_id, string n, char gen, string addr,int p): Person(n,gen,addr,p){
        e_id = id;
        e_salary = sal;
        e_desg = des;
        e_proj_id = p_id;
    }

    void disp_emp(){
        disp_person();
        cout<<endl;
        cout<<"ID: "<<e_id<<endl;
        cout<<"Salary: "<<e_salary<<endl;
        cout<<"Designation: "<<e_desg<<endl;
        cout<<"Project ID: "<<e_proj_id<<endl;
    }
    ~Employee(){}
};


int main(){

    Employee e1(101, 20000.00, "Project_Eng", "pr01", "Me", 'M',"WB",8888);
    e1.disp_emp();
    return 0;
}