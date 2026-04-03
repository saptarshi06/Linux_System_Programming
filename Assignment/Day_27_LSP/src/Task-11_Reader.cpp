/*
Task 11: 	
Inter-Process Communication (IPC) Using Shared Memory	
  Implement an IPC mechanism using shared memory in C:	
  Create a shared memory segment and attach it to the process's memory space.	
  Write a string message to the shared memory in one process.	
  Read and display the message from the shared memory in another process.
*/

#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstdlib>

int main() {
    key_t key = 5678;     // Same key as writer
    int size = 1024;

    // Access existing shared memory
    int shmid = shmget(key, size, 0666);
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

    // Read message
    std::cout << "Reader: " << shmaddr << std::endl;

    // Detach and delete shared memory
    shmdt(shmaddr);
    shmctl(shmid, IPC_RMID, NULL);

    return 0;
}

/*
Output:

Writer: Message written.
*/