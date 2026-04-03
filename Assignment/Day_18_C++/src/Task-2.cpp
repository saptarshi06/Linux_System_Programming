/*
Task 2: Utilize Constructors and Destructors
Objective: Understand the use of constructors and destructors.
Steps:
Add a constructor to the Car class to initialize all attributes.
Implement a destructor that prints a message when an object is
destroyed.
*/
#include <iostream>
using namespace std;

class Car{
private:    
    int mfgYear;
    string make;
    string model;
public:
    //Default or non-parameterized constructor
    Car(){
            cout<<"Object got created "<<endl;
            //default values
            mfgYear = 0000;
            make = "Unknown";
            model = "Unknown";
        }
    //Parameterized constructor
    Car( int, string, string);
    //Copy constructor
    Car(Car &);

    void display();

    //Destructor
    ~Car(){
        cout<<"Destructor got invoked"<<endl;
    }
};

//Using scope resolution parameter for parametarized constructor
Car::Car(int mfg, string cmp, string mdl){
    cout<<"Object got created using parameterized constructor"<<endl;
    this->mfgYear = mfg;
    this->make = cmp;
    this->model = mdl;
}

//Using scope resolution parameter for copy constructor
Car::Car(Car &other){
    cout<<"Object got created using copy constructor"<<endl;
    this->mfgYear = other.mfgYear;
    this->make = other.make;
    this->model = other.model;
}

//Display function
void Car::display(){
    cout << "Manufacturing year - " << mfgYear <<endl;
    cout << "Manufacturing company - " << make << endl;
    cout << "Model name - " << model << endl;
}

int main(){
    Car s1(1969, "Ford", "Mustang");
    s1.display();

    return EXIT_SUCCESS;
}

/*
Output:
Object got created using parameterized constructor
Manufacturing year - 1969
Manufacturing company - Ford
Model name - Mustang
Destructor got invoked
*/