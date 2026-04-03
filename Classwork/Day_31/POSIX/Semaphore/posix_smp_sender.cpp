#include <stdio.h>
#include <fcntl.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <iostream>
#include <cstring>

#define SEM_NAME "/posix_sem"
#define SHM_NAME "/posix_shm"
#define MAX_SIZE 2000

using namespace std;

//Shared memory with semaphore
int main()
{
    int fd = shm_open(SHM_NAME, O_CREAT|O_RDWR,0666);
    ftruncate(fd,MAX_SIZE);

    //Write data
    char *ptr = (char*)mmap(NULL,MAX_SIZE,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0644, 1);

    strcpy(ptr, "Hello from sender");
    cout<<"Messgae sent"<<endl;

    //Signal reader
    sem_post(sem);

    //Cleanup
    munmap(ptr, MAX_SIZE);
    close(fd);
    sem_close(sem);
    
    // sem_t *sem = sem_open(SEM_NAME, O_CREAT, 0644, 1);
    // printf("POSIX Semaphore created\n");
    // sem_close(sem);
    return 0;
}