#include <iostream>
using namespace std;

class A{
    public:
        A(){cout<<"Cnstr of A"<<endl;}
};

class B: public A{
    public:
        B(){cout<<"Cnstr of B"<<endl;}
};

int main(){
    B objB;

    return EXIT_SUCCESS;
}