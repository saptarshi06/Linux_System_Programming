#include <pthread.h>
#include <stdio.h>

typedef unsigned long long ULL;
void* foo() {
    for(ULL i=0; i<=190000; i++){
        printf("%lld\n", i);
    }
    printf("Created a new thread\n");
    return NULL;
 }
int main() {
    
    // Create a pthread_t variable to store
    // thread ID
    pthread_t thread1;
    
    // Creating a new thread. 
    pthread_create(&thread1, NULL, foo, NULL);

    //wait for thread to complete
    pthread_join(thread1, NULL);
    return 0;
}