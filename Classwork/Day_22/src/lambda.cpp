#include <iostream>
using namespace std;

inline void fnc(){cout<<"Inline function"<<endl;}

int main(){
    auto msg = []() {cout<<"Hello"<<endl;};
    msg();

    /*
    Lambda function has read only access, so this below code will
    throw an error.
    */
    //msg = []() {cout<<"Hello changed"<<endl;};
    auto msg1 = []() {cout<<"Hello from another lambda"<<endl;};
    msg1();

    auto add = [] (int x, int y){return x+y;};
    auto swapNo = [] (int x, int y){
        int t = x;
        x = y;
        y = t;
        cout<<x<<" "<<y<<endl;
    };

    int a=10, b=30;
    cout<<add(a,b)<<endl;
    swapNo(10,20);

    return 0;
}