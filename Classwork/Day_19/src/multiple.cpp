#include <iostream>
using namespace std;

class A{
    public:
        A(){
            cout<<"Constructor A"<<endl;
        }
};

class B{
    public:
        B(){
            cout<<"Constructor B"<<endl;
        }
};

class C: public A, public B{
    public:
        C(){
            cout<<"Constructor C"<<endl;
        }
};

int main(){
    C c1;
    return EXIT_SUCCESS;
}
