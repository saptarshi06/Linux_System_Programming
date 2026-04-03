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

int main(){
    sem_t *sem = sem_open(SEM_NAME,0);

    sem_wait(sem);

    int fd = shm_open(SHM_NAME,O_RDWR,0666);
    char *ptr = (char*)mmap(NULL,MAX_SIZE,PROT_READ,MAP_SHARED,fd,0);

    cout<<"Message received: "<<ptr<<endl;

    munmap(ptr,MAX_SIZE);
    close(fd);
    sem_close(sem);

    shm_unlink(SHM_NAME);
    sem_unlink(SEM_NAME);
    
    return 0;
}