#include <iostream>
using namespace std;

int sum(int a, int b){
    return a+b;
}

int main(){
    int a,b;
    cin >> a >> b;

    int res = sum(a,b);
    cout<<"Summation of "<<a<<" and "<<b<<" is: "<<res<<endl;

    return 0;
}