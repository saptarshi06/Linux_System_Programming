/*
Task 15: Using the auto Keyword
Objective: Practice the use of auto to simplify code.
Steps:
• Declare a few variables with auto, initializing them with different types.
• Print the types of the variables using typeid().name().
*/

#include <iostream>
#include <typeinfo>
#include <string>
using namespace std;

int main() {
    auto a = 10;
    auto b = 3.14;
    auto c = 'x';
    auto d = string("abcde");

    cout << typeid(a).name() << endl;
    cout << typeid(b).name() << endl;
    cout << typeid(c).name() << endl;
    cout << typeid(d).name() << endl;

    return 0;
}

/*
Output:
i
d
c
NSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE
*/