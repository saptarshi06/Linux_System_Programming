/*
Tasl 10: Templates with Functions
Objective: Write a function template to compare two values.
Steps:
• Define a template function compare that returns the larger of two values.
• Instantiate and test the function with int, float, and string types.
*/
#include <iostream>
#include <string>
using namespace std;

template <typename T>
T maximum(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    int i1 = 10, i2 = 20;
    float f1 = 5.53, f2 = 2.30;
    string s1 = "sam", s2 = "abcd";

    cout << maximum(i1, i2) << endl;
    cout << maximum(f1, f2) << endl;
    cout << maximum(s1, s2) << endl;

    return 0;
}

/*
Output:
20
5.53
sam
*/
