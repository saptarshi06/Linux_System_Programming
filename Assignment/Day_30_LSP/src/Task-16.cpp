#include <iostream>
using namespace std;

int main()
{
    int arr[5] = {1, 2, 3, 4, 5};
    int sum = 0;

    // LOGICAL ERROR: should be i < 5
    for (int i = 0; i < 4; i++)
    {
        sum += arr[i];
    }

    cout << "Sum = " << sum << endl;   // Expected: 15, Actual: 10
    return 0;
}