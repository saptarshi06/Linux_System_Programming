#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <errno.h>

#define FIFO_PATH "/tmp/my_fifo"
//#define MAX_SIZE 1000

using namespace std;

int main()
{   
    if(mkfifo(FIFO_PATH, 0666) == -1 && errno != EEXIST){
        perror("mkfifo");
        return 1;
    }

    //In POSIX named pipes we use pipes as file descriptor
    //int fd = open(FIFO_PATH, O_WRONLY);
    int fd = open(FIFO_PATH, O_RDWR);
    if(fd == -1){
        perror("open");
        return 1;
    }

    const char *str = "Hello FIFO, from sender";
    write(fd, str, strlen(str));
    cout<<"Message sent"<<endl;
    close(fd);

    // Create named pipe
    //pid_t pid = fork();

    // if (pid == 0)
    // { // Child Process
    //     int fd = open(FIFO_PATH, O_RDONLY);
    //     char buffer[MAX_SIZE];

    //     //n returns number of bytes it has successfully read
    //     int n = read(fd, buffer, sizeof(buffer));
    //     buffer[n] = '\0';

    //     printf("Child received: %s\n", buffer);
    //     close(fd);
    // }
    // else
    // { // Parent Process
    //     int fd = open(FIFO_PATH, O_WRONLY);
    //     const char *str = "Hello FIFO";
    //     write(fd, str, strlen(str));
    //     close(fd);
    // }
    return 0;
}