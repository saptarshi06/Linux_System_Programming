#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <iostream>

#define FIFO_NAME "my_fifo"

using namespace std;

int main(){
    int fd;
    char msg[] = "This message is written using FIFO(named pipe)";
    
    mkfifo(FIFO_NAME, 0666); // fifo_name, permission

    fd = open(FIFO_NAME, O_WRONLY); // fifo_name, operation
    if(fd < 0){
        perror("open");
        exit(EXIT_FAILURE);
    }

    write(fd, msg, sizeof(msg));
    close(fd);
    cout<<"Message is written on the FIFO"<<endl;

    cout<<endl;
    return 0;
}
