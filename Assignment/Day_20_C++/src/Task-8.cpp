/*
Task 8: Namespaces Introduction
Objective: Demonstrate the use of namespaces.
Steps:
• Define two namespaces with the same function name but different implementations.
• Call both functions in the main() demonstrating the use of namespaces.
*/
#include <iostream>
using namespace std;

namespace A {
    void show() {
        cout << "A implementation" << endl;
    }
}

namespace B {
    void show() {
        cout << "B implementation" << endl;
    }
}

int main() {
    A::show();   // calls namespace A
    B::show();    // calls namespace B
    return 0;
}

/*
Output:
A implementation
B implementation
*/
