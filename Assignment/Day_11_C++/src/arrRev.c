/*
Q13. reverse the array.
*/

#include <stdio.h>

int main()
{
    // Array declaration
    int arr[] = {10,32,47,15,20,27};
    int len = sizeof(arr)/sizeof(int); // Array length calculation

    // Array reverse logic
    for (int i = 0; i < len/2; i++)
    {
        int temp = arr[i];
        arr[i] = arr[len - i];
        arr[len - i] = temp;
    }

    // Printing reversed array
    printf("Reveresed array\n");
    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}

/*
Output:
Reveresed array
10 27 20 15 47 32
*/