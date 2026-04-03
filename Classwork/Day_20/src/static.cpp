#include <iostream>
using namespace std;

class A
{
    public:
        // static variable
        static int countA;
        A(){
            countA ++;
        }
        void dispCount(){cout<<"Count is: "<<countA<<endl;}
};

// Using scope resolution operator to 
int A::countA = 0;

int main(){

}