#include <stdio.h>

int main(){
    int even_pos_val_sum = 0;
    int odd_pos_val_sum = 0;

    int arr[] = {10,32,47,15,20,27};
    int len = sizeof(arr)/sizeof(int);

    // Main logic to get even and odd position value sum
    for(int i=0; i<len; i++){
        if(i % 2 == 0){
            even_pos_val_sum += arr[i];
        }
        else{
            odd_pos_val_sum += arr[i];
        }
    }

    // Print statement
    printf("Even place value sum: %d\n", even_pos_val_sum);
    printf("Odd value sum: %d\n", odd_pos_val_sum);
    return 0;
}

/*
Output:
Even place value sum: 77
Odd value sum: 74
*/