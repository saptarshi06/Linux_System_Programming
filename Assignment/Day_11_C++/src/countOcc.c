/*
Q1.
Description
Problem Description
Write a program that takes two comma-separated lists of integers as input. For each integer N in the first list, the program needs to find the count of its occurrence called C in the second list. The program should print the N-C for each integer (one per line of output).

Sample Input 1
7,8,29
29,8,8,8,7,7,8,7
Sample Output 1
7-3
8-4
29-1
Sample Input 2
1,2,3
4,5,6,5,5,3
Sample Output 2
1-0
2-0
3-1
Note: 
The input and the output test cases should be an exact match as shown in the above example, otherwise the test cases will fail and you will be awarded No marks.
*/
#include <stdio.h>

int main() {

    int a[100], b[100];
    int sizeA = 0, sizeB = 0;
    int freq[100] = {0};

    // Input logic with ',' comma seperated integers
    while (scanf("%d", &a[sizeA]) == 1) {
        sizeA++;
        if (getchar() != ',')
            break;
    }

    // Input logic with ',' comma seperated integers
    while (scanf("%d", &b[sizeB]) == 1) {
        sizeB++;
        if (getchar() != ',')
            break;
    }

    // Counting frequency
    for (int i = 0; i < sizeB; i++) {
        freq[b[i]]++;
    }

    // Printing output
    for (int i = 0; i < sizeA; i++) {
        printf("%d-%d\n", a[i], freq[a[i]]);
    }

    return 0;
}

/*
Output:
7,8,29
29,8,8,8,7,7,8,7
7-3
8-4
29-1
*/