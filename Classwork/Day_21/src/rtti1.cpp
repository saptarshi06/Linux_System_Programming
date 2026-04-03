#include <iostream>
#include <typeinfo>

using namespace std;

class BC{
    public:
        virtual void show(){}
};

class DC: public BC{
    public:
        void special(){cout<<"Derived class fnc"<<endl;}
};

int main(){
    //BC *b = new DC(); //Safe casting
    BC *b = new BC();
    DC *d;
    try{
        d = dynamic_cast<DC *>(b); //downcasting
    }
    catch(bad_cast &e){
        cout<<"Bad casting"<<endl;
        exit(EXIT_FAILURE);
    }
    cout<<typeid(*b).name()<<endl;
    cout<<typeid(b).name()<<endl;

    if(d != nullptr){
        d->special();
    }
    else{
        cout<<"Casting failed"<<endl;
    }

    //delete b;
    return 0;
}


// class BC{
// };

// class DC: public BC{
// };

// int main(){
//     BC *ptrBC;
//     DC objDC;
//     ptrBC = &objDC;   // upcasting
//     DC *ptrDC = <dynamic_caste>(*ptrBC); // downcasting

//     return 0;
// }