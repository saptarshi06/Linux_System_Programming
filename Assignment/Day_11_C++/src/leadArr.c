/*
Q6. Given an array of positive integers.
Your task is to find the leaders in the array. An element is leader if it is greater than all the elements to its right side.
And the rightmost element is always a leader.

Input Format:
The first line contains an integer, denoting the size of the array.
The second line contains integers denoting the elements of the array.

Constraints
 1<= n<=100-1000<=arr[i]<= 1000, where arr is the ith  element of the array.
 Output Format:
 The output line prints all the leaders in the array.

TESTCASE 1:
 Input:
 6
 6 7 4 3 5 2
 Output:
 2 5 7

TESTCASE 2:
 Input:
 5
 2 6 3 8 4
 Output:
 4 8
*/

#include <stdio.h>

int main()
{

    int size;
    // Read the size of the array
    scanf("%d", &size);

    // Input array
    int arr[size];

    // Array to store selected elements
    int out_arr[size];

    // Counter to track number of elements added to out_arr
    int count = 0;

    // Getting input elements for the array
    for (int i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }

    // Loop to find elements that are NOT smaller than any element to their right
    for (int i = 0; i < size; i++)
    {
        int temp = 1; // Assume current element qualifies

        // Compare current element with elements to its right
        for (int j = i + 1; j < size; j++)
        {
            if (arr[i] < arr[j])
            {
                temp = 0; // Disqualify if a larger element exists to the right
                break;
            }
        }

        // If element qualifies, store it in output array
        if (temp)
        {
            out_arr[count++] = arr[i];
        }
    }

    // Sort the output array in ascending order (simple bubble sort logic)
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (out_arr[i] > out_arr[j])
            {
                int temp = out_arr[i];
                out_arr[i] = out_arr[j];
                out_arr[j] = temp;
            }
        }
    }

    // Print the sorted output array
    for (int i = 0; i < count; i++)
    {
        printf("%d ", out_arr[i]);
    }

    return 0;
}

/*
Output:
6
6 7 4 3 5 2
2 5 7
*/