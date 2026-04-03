/*
Task 7: Exception Handling Basics
Objective: Handle exceptions in a function that divides two numbers.
Steps:
• Write a function that takes two integers and divides them.
• Use try-catch blocks to handle division by zero.
*/

#include <iostream>
#include <exception>

using namespace std;

double division(float numer, float deno){
    if(deno == 0){
        throw runtime_error("Division by zero error !");
    }
    return numer/deno;
}

int main(){
    float a=50.0, b=2.0;
    double z;

    try{
        z = division(a, b);
        cout<<"Z = "<<z<<endl; 
    }
    catch(exception &e){
        cerr<<"Error: "<<e.what()<<endl;
    }
    return 0;
}

/*
Output 1:
Z = 25

Output 2:
Error: Division by zero error !
*/