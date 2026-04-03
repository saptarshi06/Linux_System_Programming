/*
Task 4: Virtual Functions Usage
Objective: Demonstrate polymorphism with virtual functions.
Steps:
• Create a base class Shape with a virtual function draw().
• Derive Circle and Square classes and override draw().
*/
#include <iostream>
using namespace std;

class Shape{
    public:
        virtual void draw(){
            cout<<"Drawing a shape"<<endl;
        }
};

class Circle: public Shape{
    public:
        void draw(){
            cout<<"Drawing a circle"<<endl;
        }
};

class Square: public Shape{
    public:
        void draw(){
            cout<<"Drawing a square"<<endl;
        }
};

int main(){
    Circle cr1;
    Square sq1;
    cr1.draw();
    sq1.draw();

    return 0;
}

/*
Output:
Drawing a circle
Drawing a square
*/