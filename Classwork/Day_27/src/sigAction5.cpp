#include <iostream>
#include <csignal>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>

using namespace std;

void handler_sig(int sig){

    //NOHANG- will keep doing it's job
    while(waitpid(-1,nullptr,WNOHANG)>0);
    cout<<"Signal: "<<sig<<endl;
    cout<<endl;
}

int main(){
    struct sigaction sa;
    memset(&sa,0,sizeof(sa));

    sa.sa_handler = handler_sig;
    sa.sa_flags = SA_RESTART;

    //Restarting a signal
    sigaction(SIGCHLD, &sa, nullptr);
    
    if(fork() == 0){
        cout<<"[Child]: "<<getpid()<<endl;
        exit(0);
    }

    int i=0;
    while(i++ <= 10){
        cout<<"[parent]: "<<getpid()<<endl;
        sleep(1);
    }
    return 0;
}