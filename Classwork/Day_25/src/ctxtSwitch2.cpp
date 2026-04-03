#include <sys/types.h>
#include <unistd.h>
#include <iostream>
#include <sys/wait.h>

using namespace std;

int main(){
    pid_t cpid1, cpid2;

    cpid1 = fork();

    if(cpid1 == 0){
        //Child process
        for(int i=0; i<10; i++){
            cout<<"[Child] "<<i<<endl;
            sleep(1);
        }
    }
    else{
        //Parent process
        wait(0);
        for(int i=0; i<10; i++){
            cout<<"[Parent] "<<i<<endl;
            sleep(1);
        }
    }
    // cpid2 = fork();
    // fork();

    // cout<<"Hello World"<<endl;
    
    return 0;
}
