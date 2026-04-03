/*
Task 11: STL Vectors
Objective: Use STL vector to store integers and manipulate them.
Steps:
• Create a vector<int> and populate it with some numbers.
• Write functions to find the sum and average of the numbers in the vector.
*/
#include <iostream>
#include <vector>
using namespace std;

int summation(vector<int> &v){
    int sum = 0;
    for(int val: v){
        sum += val;
    }
    return sum;
}

void average(vector<int> &v){
    int sum = summation(v);
    float avg = static_cast<float>(sum)/v.size();
    cout<<"Average of the numbers is: "<<avg<<endl;
}


int main(){
    vector<int> vec;

    vec.push_back(15);
    vec.push_back(23);
    vec.push_back(11);
    vec.push_back(38);
    vec.push_back(45);

    cout<<"Summation of the values in vector: "<<summation(vec)<<endl;
    average(vec);

    return 0;
}

/*
Output:
Summation of the values in vector: 132       
Average of the numbers is: 26.4
*/