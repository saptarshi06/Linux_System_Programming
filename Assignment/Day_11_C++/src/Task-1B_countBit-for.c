#include <stdio.h>

// Function to count no of bits
int countSetBits(int n) {
    int count = 0;
    for (; n > 0; n >>= 1) {
        if (n & 1)
            count++;
    }
    return count;
}

int main() {
    int num = 15;
    printf("Set bits = %d\n", countSetBits(num)); // Printing output and funcation call
    return 0;
}

/*
Output:
Set bits = 4
*/