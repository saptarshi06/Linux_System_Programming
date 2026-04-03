/*
Task 9: Smart Pointers
Objective: Illustrate the use of std::unique_ptr.
Steps:
• Create a std::unique_ptr to a new Car object.
• Use the unique_ptr to access Car member functions.
*/
#include <iostream>
#include <memory>

using namespace std;

class Car {
private:
    string brand;
public:
    Car(string brand){
        this->brand = brand;
        cout<<"Car created"<<endl;
    }

    void brndName() {
        cout<<"Car is of "<<brand<<" company." <<endl;
    }

    ~Car() {
        //cout<<"Car destroyed\n";
    }
};

int main() {
    unique_ptr<Car> carPtr = make_unique<Car>("Porsche");
    carPtr->brndName();

    return 0;
}

/*
Output:
Car created
Car is of Porsche company.
*/