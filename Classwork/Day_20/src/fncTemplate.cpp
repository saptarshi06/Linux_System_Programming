#include <iostream>
#include <string>
using namespace std;

template <typename T>
void swapped(T &a, T &b)
{
    cout<<"Type of T: "<<typeid(T).name()<<endl;
    cout<<"Type of T: "<<typeid(a).name()<<endl;

    if(typeid(T) == typeid(int)){
        cout<<"Type of T is integer !!"<<endl;
    }
    T t;
    t = a;
    a = b;
    b = t;
}

template <typename T1, typename T2>
auto add(T1 v1, T2 v2)
{
    return (v1+v2); 
}

int main()
{
    int a = 10;
    int b = 20;
    float x = 20.5, y = 30.6;
    string s1 = "abc", s2 = "xyz";

    cout<<"Befor swap"<<endl;
    cout<<"[int, int]"<<a<<" "<<b<<endl;
    cout<<"[float, float]"<<x<<" "<<y<<endl;
    cout<<"[string, string]"<<s1<<" "<<s2<<endl;
    cout<<endl;

    swapped(a,b);
    swapped(x, y);
    swapped(s1,s2);
    cout<<"Swap [int, int]"<<a<<" "<<b<<endl;
    cout<<"Swap [float, float]"<<x<<" "<<y<<endl;
    cout<<"Swap [string, string]"<<s1<<" "<<s2<<endl;

    cout<<add(10,20.5)<<endl;
    cout<<add(20.5,10)<<endl;

    return 0;
}