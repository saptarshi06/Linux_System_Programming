#include <iostream>
#include <csignal>
#include <unistd.h>
#include <cstring>
#include <sys/wait.h>

using namespace std;

void handler_sig(int sig){

    cout<<"Signal: "<<sig<<endl;
    cout<<endl;
}

int main(){
    struct sigaction sa,old_sa;

    memset(&sa,0,sizeof(sa));
    memset(&old_sa,0,sizeof(old_sa));

    sa.sa_handler = handler_sig;

    sigaction(SIGINT,&sa,&old_sa);
    sleep(5);
    sigaction(SIGINT,&sa,nullptr);
}