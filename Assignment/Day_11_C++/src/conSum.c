/*
Q1.
Problem Statement:
Given an unsorted array a of size N of non-negative integers, 
find a continuous sub-array which adds to a given number sum.

Input Format:
The first line contains an integer, denoting the size of the array. 
The second line contains integers denoting the elements 
of the array.
The last line contains an integer, denoting the sum. 

Constraints
1<= n<=100
1<=arr<= 1000, where arr is the ith element of the array.
1<= n<=100000

Output Format:
The output line contains integers denoting the indexes.

TESTCASE 1:
Input:
7
[1, 4, 0, 0, 3, 10, 5]

sum = 7
Output: 
Sum found between indexes 1 and 4

TESTCASE 2:
Input:
2
[1, 4]
sum = 0
Output: 
No subarray found
*/
#include <stdio.h>
#include <stdlib.h>

int main(){
    int size;
    int arr[10000];
    char s[500];
    int target, start=0, current_sum=0;
    
    scanf("%d", &size);
    
    // input for array
    // Read the array line
    scanf(" %[^\n]", s);

    //Parse integers from the string
    int i = 0, idx = 0;
    while (s[i] != '\0' && idx < size) {
        if (s[i] == '-' || (s[i] >= '0' && s[i] <= '9')) {

            arr[idx++] = atoi(&s[i]);
            // atoi(&s[i]) convets a number till non neumeric value
            // if string stores [-7, 1, ...]
            // &s[1] = "-7, 1, ...]" 
            // then atoi(&s[1]) will convert from '-' till a non neumeric value that is till 7
            // increases i value after converting a number
            if (s[i] == '-') i++;
            while (s[i] >= '0' && s[i] <= '9') i++;

        } else {
            // Skips if character is not '-' or a number
            i++;
        }
    }

    // Target value input
    printf("sum = ");
    scanf("%d", &target);

    // Logic to find Subarray
    for (int end = 0; end < size; end++) {
        current_sum += arr[end];

        while (current_sum > target && start <= end) {
            current_sum = current_sum - arr[start];
            start++;
        }

        if (current_sum == target) {
            printf("Sum found between indexes %d and %d\n", start, end);
            return 0;
        }
    }

    printf("No subarray found\n");
    return 0;
}

/*
[1, 4, 0, 0, 3, 10, 5]
sum = 7
Sum found between indexes 1 and 4
*/