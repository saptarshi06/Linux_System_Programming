#include <stdio.h>

int main(){
    int even_val_sum = 0;
    int odd_val_sum = 0;

    int arr[] = {10,32,47,15,20,27};
    int len = sizeof(arr)/sizeof(int);

    // Logic to get even and odd value sum
    for(int i=0; i<len; i++){
        if(arr[i] % 2 == 0){
            even_val_sum += arr[i];
        }
        else{
            odd_val_sum += arr[i];
        }
    }

    // Print statement
    printf("Even value sum: %d\n", even_val_sum);
    printf("Odd value sum: %d\n", odd_val_sum);

    return 0;
}

/*
Output:
Even value sum: 62
Odd value sum: 89
*/