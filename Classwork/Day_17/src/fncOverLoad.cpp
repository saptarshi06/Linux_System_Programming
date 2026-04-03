#include <iostream>
using namespace std;

int add(int a, int b){
    cout<<"F1 being called"<<endl;
    return (a+b);
}
float add(float a, float b, float c){
    cout<<"F2 being called"<<endl;
    return (a+b+c);
}
int main(){

    float a=10.1, b=20.3;
    float res = add(a,b);
    cout<<res<<endl; 


    return 0;
}