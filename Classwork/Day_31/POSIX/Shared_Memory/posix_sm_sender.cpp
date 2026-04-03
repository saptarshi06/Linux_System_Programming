#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>

#define SHM_NAME "/posix_shm"
#define MAX_SIZE 2000

int main()
{
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if(fd == -1){
        perror("shm_open");
        return 1;
    }

    if(ftruncate(fd, MAX_SIZE)){
        perror("ftruncate");
        return 1;
    }

    //PROT_WRITE - write only
    //PROT_READ | PROT_WRITE - read+write
    char *ptr = (char*)mmap(NULL, MAX_SIZE, PROT_WRITE|PROT_READ, MAP_SHARED, fd, 0);
    if(ptr == MAP_FAILED){
        perror("mmap");
        return 1;
    }
    
    strcpy(ptr, "POSIX Shared Memory Example");
    printf("Data written: %s\n", ptr);
    munmap(ptr, MAX_SIZE);
    close(fd);
    return 0;
}