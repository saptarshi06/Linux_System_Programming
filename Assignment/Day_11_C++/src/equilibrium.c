/*
Given an array A of N positive numbers. The task is to find the position 
where equilibrium first occurs in the array. Equilibrium position in an array is a position such that the sum of elements before it is equal to the sum of   elements after it.

Input Format:
The first line contains an integer, denoting the size of the array. 
The second line contains integers denoting the elements 
of the array.
Constraints
1<= n<=100
1<=arr<= 1000, where arr is the ith element of the array.

Output Format:
The output line contains integer denoting an equilibrium
index (if any) or -1 (if no equilibrium indexes exist).

TESTCASE 1:
Input:
7
[-7, 1, 5, 2, -4, 3, 0]

o/p
3

I/p
5
[0 0 0 0 -1]

o/p
4
*/

#include <stdio.h>
#include <stdlib.h>
int main(){
    int size;
    int arr[100];
    char s[300];
    //int size = sizeof(arr) / sizeof(arr[0]);
    int sum = 0, left_sum = 0, right_sum = 0;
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
            /*
            if string stores [-7, 1, ...]
            &s[1] = "-7, 1, ...]" 
            then atoi(&s[1]) will convert from '-' till a non neumeric value that is till 7
            */
            // increases i value after converting a number
            if (s[i] == '-') i++;
            while (s[i] >= '0' && s[i] <= '9') i++;

        } else {
            // skips if character is not '-' or a number
            i++;
        }
    }

    for(int i=0; i<size; i++){
        sum += arr[i];
    }

    // Equilibrium logic
    for(int i=1; i<size; i++){
        left_sum += arr[i-1];
        right_sum = sum - left_sum - arr[i];
        if(left_sum == right_sum){
            printf("%d\n", i);
            return 0;
        }
    }

    printf("%d\n", size-1);
    return 0;
}

/*
Output:
7
[-7,1,5,2,-4,3,0]
3
*/