/*
Task 14: Range-based Loops
Objective: Use a range-based loop to iterate over a container.
Steps:
• Create an array or vector of integers.
• Iterate over the container using a range-based for loop and print each element.
*/

#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> nums = {12, 89, 34, 10, 56};

    for (int x : nums) {
        cout << x << ", ";
    }
    cout<<endl;

    return 0;
}

/*
Output:
12, 89, 34, 10, 56, 
*/