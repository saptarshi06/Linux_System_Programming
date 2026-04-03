/*
Task 11: 	
Inter-Process Communication (IPC) Using Shared Memory	
  Implement an IPC mechanism using shared memory in C++:	
  Create a shared memory segment and attach it to the process's memory space.	
  Write a string message to the shared memory in one process.	
  Read and display the message from the shared memory in another process.
*/

#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstring>
#include <cstdlib>

int main() {
    key_t key = 5678;       // Shared memory key
    int size = 1024;       // Size of shared memory

    // Create shared memory
    int shmid = shmget(key, size, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget failed");
        return 1;
    }

    // Attach shared memory
    char* shmaddr = (char*) shmat(shmid, NULL, 0);
    if (shmaddr == (char*) -1) {
        perror("shmat failed");
        return 1;
    }

    // Write message
    const char* message = "Hello from shared memory!";
    strcpy(shmaddr, message);

    std::cout << "Writer: Message written.\n";

    // Detach
    shmdt(shmaddr);
    return 0;
}

/*
Output:

Reader: Hello from shared memory!
*/
