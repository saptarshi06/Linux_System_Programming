// Overriding using virtual keyword

#include <iostream>
using namespace std;

class BC{
    public:
        BC(){
            cout<<"Dc constructor"<<endl;
        }

        ~BC(){
            cout<<"DC destructor"<<endl;
        }
        virtual void display(){cout << "Display function of BC" << endl; }
};

class DC: public BC{
    public:
        DC(){
            cout<<"Dc constructor"<<endl;
        }

        ~DC(){
            cout<<"DC destructor"<<endl;
        }
        void display(){cout << "Display function of DC" << endl; }
        void show(){cout << "DC show method got incoked" << endl;}
};

int main(){

    BC *ptrBC = nullptr;
    DC objDC;
    ptrBC = &objDC;
    ptrBC->display();

    return EXIT_SUCCESS;
}