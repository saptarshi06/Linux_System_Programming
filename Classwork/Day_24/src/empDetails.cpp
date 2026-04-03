#include <iostream>
#include <string>

// STL containers
#include <vector>
using namespace std;

/*
    Class- Employee [int eid, int salary, string des, string proId]

*/

class Person
{
    protected:
        string name;
    public:
        //Default constructor
        Person(){}

        //Getter
        string getName(){
            return name;
        }
};

class Employee: public Person
{
    // Employee addributes
    int eid;
    int salary;
    string desg;
    string proId;

    public:
        // Constructor
        Employee(){
            cout<<"Enter name: ";
            cin>>name;
            cout<<"Enter eID: ";
            cin>>eid;
            cout<<"Enter Salary: ";
            cin>>salary;
            cout<<"Enter Designation: ";
            cin>>desg;
            cout<<"Enter ProjID: ";
            cin>>proId;
        }

        // Display function
        void display(){
            cout<<"Name: "<<getName()<<endl;
            cout<<"EID: "<<eid<<endl;
            cout<<"Designation: "<<desg<<endl;
            cout<<"ProjectID: "<<proId<<endl;
            cout<<"Salary: "<<salary<<endl;
        }
};

int main()
{
    int n;
    cout<<"No of employee details to be submitted: ";
    cin>>n;
    cout<<endl;

    vector<Employee>* employees = new vector<Employee>();

    for(int i=0; i<n; i++){
        cout<<"Employee "<<i+1<<" details-"<<endl;
        Employee e;
        employees->push_back(e);
        cout<<endl;
    }
    // //Objects
    // Employee e1("Saptarshi", 101, 25000, "Engineer", "MLOps101");
    // Employee e2("Devesh", 102, 25000, "Engineer", "Web001");
    // Employee e3("Tuco", 103, 25000, "Engineer", "Devops1009");
    // Employee e4("Rohan", 104, 25000, "Engineer", "ML999");

    // //Pushing objects
    // employees.push_back(e1);
    // employees.push_back(e2);
    // employees.push_back(e3);
    // employees.push_back(e4);

    //Displaying every object; Iterating over every 'Employee' object
    for(Employee& emp: *employees){
        emp.display();
        cout<<endl;
    }

    return EXIT_SUCCESS;
}
