#include <stdio.h>

// Function to compute GCD using Euclidean algorithm
int gcd(int a, int b);

int main()
{
    int n;
    int i, j;
    int maxGCD = 0;

    // Read number of elements
    printf("n= ");
    scanf("%d", &n);

    int arr[n];

    // Read array elements (comma-separated input expected)
    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
        if (i < n - 1)
            scanf(",");
    }

    // Try removing each element once
    for (i = 0; i < n; i++)
    {
        int currentGCD = 0;

        // Compute GCD of remaining elements
        for (j = 0; j < n; j++)
        {
            if (j != i)
            {
                if (currentGCD == 0)
                    currentGCD = arr[j];
                else
                    currentGCD = gcd(currentGCD, arr[j]);
            }
        }

        // Track maximum GCD found
        if (currentGCD > maxGCD)
            maxGCD = currentGCD;
    }

    // Print result
    printf("%d", maxGCD);

    return 0;
}

// GCD helper function
int gcd(int a, int b)
{
    while (b != 0)
    {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

/*
Output:
n= 5
4,12,8,3,5,10
1
*/