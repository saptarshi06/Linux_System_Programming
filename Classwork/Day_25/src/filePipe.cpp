#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <iostream>

using namespace std;

int main(){
    int p_fd[2]; // File descriptor
    // It is pointing to a unnamed pipes
    pipe(p_fd);  // Integer is converted to pipes
    
    //p_fd[0] -> Will be used for reading 
    //p_fd[1] -> Will be used for writing

    //Child process created
    pid_t cpid;

    char buff_r[1024] = {'\0'};
    char buff_w[1024] = {'\0'};
    strcpy(buff_w,"This is a cpp programming class\n");
    cpid = fork();

    if(cpid<0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
     else if(cpid == 0)
    {
        //child process
        write(p_fd[1], buff_w, strlen(buff_w));

    }
    else
    {
        //parent process
        read(p_fd[0], buff_r, sizeof(buff_r));
        cout<<"Read buffer: "<<buff_r<<endl;
    }

    cout<<"\nEnd of Program\n";

    return 0;
}