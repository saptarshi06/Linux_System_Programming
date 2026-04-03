#include <iostream>
#include <cstring>    //inclusing c library
using namespace std;

int main(){
    string myStr1 = "Hbf kndfvj";
    //cin >> myStr1;
    string mystr2 = "abc";

    //cout<<"Hello "<<myStr1<<" !"<<endl;
    cout<<"Capacity: "<<myStr1.capacity()<<endl;
    cout<<"Length of the string is: "<<myStr1.length()<<endl;
    myStr1.append("new world");
    cout<<"One string appended..."<<endl;
    cout<<"Length of the string is: "<<myStr1.length()<<endl;

    cout<<"\n";
    //concatination of strings
    cout<<"Before concationation..."<<endl;
    cout<<mystr2<<endl;
    mystr2 += " " + myStr1;
    cout<<"Concatinated string is: "<<mystr2<<endl;

    cout<<"\n";
    cout<<"Character at index 1: "<<mystr2.at(1)<<endl;

    string myName;
    getline(cin, myName);
    cout<<"Hello "<<myName<<"!"<<endl;
    
    char name[50];
    strcpy(name, myName.c_str());
    
    
    return 0;

}