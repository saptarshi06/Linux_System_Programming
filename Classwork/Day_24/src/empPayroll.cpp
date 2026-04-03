#include <iostream>
#include <string>
using namespace std;

class Employee{
    public:
        virtual void calculateSalary() = 0;
    virtual ~Employee() {}    
};

class FullTimeEmployee: public Employee{

    public:
        void calculateSalary() override {

        }
};

class PartTimeEmployee: public Employee{
    public:
        void calculateSalary() override {

        }
};

int main(){


    return EXIT_SUCCESS;
}

