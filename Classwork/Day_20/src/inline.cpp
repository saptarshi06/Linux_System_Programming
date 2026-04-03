#include <iostream>
using namespace std;

template <typename T>
inline T max_num(T num1, T num2){
    return (num1 > num2) ? num1 : num2;
}

int main(){
    int a=10, b=20;
    cout<<max_num(a,b)<<endl;
    return 0;
}