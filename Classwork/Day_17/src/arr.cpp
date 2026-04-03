#include <iostream>
using namespace std;

int main(){
    int arr[] = {1,42,3,23,6,7,60};
    for(int val:arr){
        cout<<val<<" ";
    }
    cout<<"\n";

    string name = "Sam Cha";
    for(char ch:name){
        cout<<ch;
    }
    cout<<endl;


    return 0;
}