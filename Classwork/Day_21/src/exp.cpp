#include <iostream>
#include <exception>

using namespace std;
/*
Overriding the default "what" exception
Structure can inherit from class
To inherit from class, place what() in public
*/
struct MyException : public exception {
   const char * what () const throw () {
      return "C++ Exception";
   }
};

double division (float numer, float deno){
    if(deno == 0){
        throw("Division by zero error !");
    }
    return numer/deno;
}

int main(){
    // float a=50.0, b=0.0;
    // double z;

    /*
    double z;
    z = division(a, b);
    cout<<"Z = "<<z<<endl;
    */

    try{
        float a=50.0, b=0.0;
        double z;
            throw MyException();
            //int *n = new int[10000000];
            z = division(a, b);
            cout<<"Z = "<<z<<endl;
    }
    catch(const char *e){
        cerr<<e<<endl;
    }
    catch(exception &e){
        cerr<<"Error: "<<e.what()<<endl;
    }
    return 0;
}
