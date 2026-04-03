#include <iostream>
using namespace std;

class Person
{

};

class Employee
{
public:
    Person *p;
        Employee(){
            p = new Person();
        }
};

/* Association, Aggregation, Composition */

// class Person{

// };

// class Employee{

// };

int main(){
    Employee e1;
    cout<<"hi"<<endl;
    return 0;
}
