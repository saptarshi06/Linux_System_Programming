#include <iostream>
#include <signal.h>
#include <unistd.h>
#include <cstring>

using namespace std;

void handle_sigterm(int sig){
    cout<<"Sigterm received: Exiting..."<<endl;
}

void handle_sigint(int sig){
    cout<<"Sigterm received: Restarting..."<<endl;
}

int main(){
    struct sigaction sa_t, sa_i;
    memset(&sa_t,0,sizeof(sa_t));
    memset(&sa_i,0,sizeof(sa_i));

    sa_t.sa_handler = handle_sigterm;
    sa_i.sa_handler = handle_sigint;

    sigaction(SIGTERM, &sa_t, nullptr);
    sigaction(SIGINT, &sa_i, nullptr);

    while(1){
        cout<<"Server running; PID: "<<getpid()<<endl;
        sleep(2);
    }
    return 0;
}