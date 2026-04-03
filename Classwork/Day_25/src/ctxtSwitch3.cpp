#include <iostream>
#include <sys/wait.h>

using namespace std;

int main(){
    int i;
    pid_t cpid = fork();
    if(cpid < 0){
        cerr<<"Fork failed"<<endl;
        exit(EXIT_FAILURE);
    }
    else if(cpid == 0){
        cout<<"[Child Process]: "<<endl;
        cout<<"[Child] pid: "<<getpid()<<endl;
        cout<<"Child exiting..."<<endl;
        scanf("%d", &i);
        // exit() means graceful exit
        // _exit() means low level exit- no cleanup
        exit(i);
    }
    else{
        //Parent process
        //Wait status updating
        int status;
        wait(&status);
        cout<<"Parent process: "<<getpid()<<endl;
        cout<<"[Parent] pid: "<<getpid()<<endl;

        //This will only be triggered only when child process crashes or gets killed
        if(status & 0xff){
            cout<<"[Child] has got some signal"<<endl;
        }
        if((int)status/256 == 1){
            cout<<"Child exited with the status: "<<(int)status/256<<endl;
        }
        else{
            cout<<"\nChild exited normally\n";
        }
        // if(WIFEXITED(status)){
        //     cout<<"Child exited with exit exit status: "<<WEXITSTATUS(status)<<endl;
        // }
        //sleep(10);
        //cout<<"Parent exiting .."<<endl;
    }
    return 0;
}