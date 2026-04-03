#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <cstring>

using namespace std;

void handle_sigterm(int sig, siginfo_t *info, void *){
    cout<<"Sigterm received: Exiting..."<<endl;
    cout<<"Signal sent by PID: "<<info->si_pid<<endl;
}

int main(){
    struct sigaction sa;
    memset(&sa,0,sizeof(sa));
    //memset(&sa_i,0,sizeof(sa_i));

    sa.sa_sigaction = handle_sigterm;
    //sa_i.sa_handler = handle_sigint;

    sigaction(SIGTERM, &sa, nullptr);
    //sigaction(SIGINT, &sa_i, nullptr);

    while(1){
        cout<<"Server running; PID: "<<getpid()<<endl;
        sleep(2);
    }
    return 0;
}