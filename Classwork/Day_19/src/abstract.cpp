#include <iostream>
#include <string.h>

using namespace std;

//ABC Abstract Base Class
class Animal{
    public:
        virtual void makesound() = 0; //pure virtual function
        virtual void display() = 0;
};

class Cat: public Animal{
    public:
        void display(){cout<<"Cat can walk and jump"<<endl;}
        void makesound(){cout<<"Meow"<<endl;}
};

class Dog: public Animal{
    public:
        void display(){cout<<"Dog can walk and jump"<<endl;}
        void makesound(){cout<<"Bark"<<endl;}
};

int main(){
    Cat c;
    Dog d;

    c.display();
    c.makesound();

    d.display();
    d.makesound();

    Animal *ptrBC;
    ptrBC = &c;
    ptrBC->makesound();
    ptrBC->display();

    ptrBC = &d;
    ptrBC->makesound();
    ptrBC->display();

    return EXIT_SUCCESS;
}
