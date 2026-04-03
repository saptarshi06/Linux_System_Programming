#include <iostream>
#include <csignal>
#include <unistd.h>
#include <cstring>

using namespace std;

void handler_sig(int sig){
    cout<<"Signal: "<<sig<<endl;
}

int main(){
    struct sigaction sa;
    memset(&sa,0,sizeof(sa));

    sa.sa_handler = handler_sig;
    sa.sa_flags = SA_RESTART;

    //Restarting a signal
    sigaction(SIGINT, &sa, nullptr);
    char buff[100];
    read(STDIN_FILENO,buff,sizeof(buff));
    cout<<"Entered bufffer message: "<<buff<<endl;

    return 0;
}