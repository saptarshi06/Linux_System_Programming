#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>

#define FIFO_PATH "/tmp/my_fifo"
#define MAX_SIZE 1000

int main()
{

    int fd = open(FIFO_PATH, O_RDONLY);
    if(fd == -1){
        perror("open");
        return -1;
    }
    char buffer[MAX_SIZE];

    // n returns number of bytes it has successfully read
    int n = read(fd, buffer, sizeof(buffer));
    if(n > 0){
        buffer[n] = '\0';
        printf("Received message: %s\n", buffer);
    }
   
    close(fd);

    // mkfifo(FIFO_PATH, 0666);
    // // Create named pipe
    // pid_t pid = fork();
    // if (pid == 0)
    // { // Child Process
    //     int fd = open(FIFO_PATH, O_RDONLY);
    //     char buffer[MAX_SIZE];

    //     // n returns number of bytes it has successfully read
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