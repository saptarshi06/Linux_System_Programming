#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <iostream>

#define FIFO_NAME "my_fifo"

using namespace std;

int main(){
    int fd;
    char msg[1024]; //= "This message is written using FIFO(named pipe)";
    
    // We don't create fifo again for read operation
    //mkfifo(FIFO_NAME, 0666); // fifo_name, permission

    fd = open(FIFO_NAME, O_RDONLY); // fifo_name, operation
    if(fd < 0){
        perror("open");
        exit(EXIT_FAILURE);
    }

    read(fd, msg, sizeof(msg));
    close(fd);
    cout<<"Message is read: "<<msg<<endl;

    cout<<endl;
    return 0;
}
