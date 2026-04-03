#include <iostream>
#include <vector>

using namespace std;

int main(){
    vector <int> v1;

    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;
    
    v1.push_back(20);
    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;

    v1.push_back(45);
    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;

    v1.push_back(67);
    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;

    v1.push_back(-10);
    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;

    v1.push_back(22);
    cout<<"Size of the vector: "<<v1.size()<<endl;
    cout<<"Capacity of vecror: "<<v1.capacity()<<endl;

    for(auto item: v1){
        cout<<item<<", ";
    }
    cout<<endl;

    for(int i=0; i<v1.size(); i++){
        cout<<v1.at(i)<<", ";
    }
    cout<<endl;

    cout<<"v1[6]= "<<v1[6]<<endl;
    cout<<"v1.at(6)= "<<v1.at(6)<<endl;

    return 0;
}