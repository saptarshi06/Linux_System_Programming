#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include <iostream>

#define SHM_NAME "/posix_shm"
#define MAX_SIZE 2000

using namespace std;

int main()
{
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    char *ptr = (char*)mmap(NULL, MAX_SIZE, PROT_READ, MAP_SHARED, fd, 0);

    cout<<"Message received: "<<ptr<<endl;

    munmap(ptr, MAX_SIZE);
    close(fd);
    shm_unlink(SHM_NAME);
    return 0;
}