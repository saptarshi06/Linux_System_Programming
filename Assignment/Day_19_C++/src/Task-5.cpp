/*
Task 5: Abstract Class and Pure Virtual Functions
Objective: Define an abstract class with a pure virtual function.
Steps:
• Modify the Shape class to make draw() a pure virtual function.
• Ensure derived classes implement the draw() function.
*/
#include <iostream>
using namespace std;

class Shape{
    public:
        virtual void draw() = 0;
};

class Circle: public Shape{
    public:
        void draw() override {cout<<"Drawing circle !!"<<endl;}
};

class Square: public Shape{
    public:
        void draw() override {cout<<"Drawing square !!"<<endl;}
};

int main(){
    Circle c1;
    Square sq1;
    c1.draw();
    sq1.draw();
    return 0;
}

/*
Output:
Drawing circle !!
Drawing square !!
*/