#include <sys/types.h>
#include <unistd.h>
#include <iostream>

using namespace std;

int main(){
    //pid_t pid = getpid();   // Parent ID
    //pid_t ppid = getppid(); // Parent's parent ID- Bash
    pid_t cpid;  // Child process

    cout<<"System Programming"<<endl;
    // fork()
    cpid = fork();

    if(cpid == 0){
        //Child process
        sleep(5);
        cout<<"\nChild process"<<endl;
        cout<<"[Child] ID: "<<cpid<<endl;
        cout<<"Child's parent ID: "<<getppid()<<endl;
    }
    else{
        //Parent process
        //sleep(5);
        cout<<"\nParent process"<<endl;
        cout<<"[Parent] ID: "<<getpid()<<endl;
        cout<<"Parent's parent ID [Bash Shell PID]: "<<getppid()<<endl;
        cout<<"Parent's child ID: "<<cpid<<endl;
    }

    // cout<<"\nMy own PID: "<<pid<<endl;
    // cout<<"\nMy parent PID: "<<ppid<<endl;
    // cout<<"\nCPID: "<<cpid<<endl;

    //while(1);

    cout<<"Program end !!"<<endl;
    return 0;
}