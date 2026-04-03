#include <iostream>
#include <csignal>
#include <unistd.h>

using namespace std;

/*
    Calculator program
*/
void display(){
    cout<<"/*\n";
    cout<<"     We are doing error checking\n";
    cout<<"*/\n";
}

void sigCheck(int sig){
    cout<<"\nSignal number: "<<sig<<endl;
    if(sig == 8)
    {
        cout<<"\nDivide by zero Error"<<endl;
        _exit(EXIT_FAILURE);
    }
    else if(sig == 11)
    {
        cout<<"\nAllocate space/memory"<<endl;
        _exit(EXIT_FAILURE);
    }
    else if(sig == 2)
    {
        display();
    }
    
    else if(sig == 19)
    {
        cout<<"\nProgram running in background; PID: "<<getpid()<<endl;
    }
    else if(sig == SIGCHLD)
    {
        cout<<"\nSignal is passed to the child; PID: "<<getpid()<<endl;
        exit(EXIT_FAILURE);
    }
    else{
        cout<<"Recieved some signal\n";
    }
}

int main(){
    //int a=10,b=0;
    //int z;
    //char *ptr;
    signal(SIGINT, sigCheck);
    signal(SIGFPE, sigCheck);
    signal(SIGSEGV, sigCheck);
    signal(SIGSTOP, sigCheck);
    signal(SIGHUP, sigCheck);
    signal(SIGCHLD, sigCheck);
    
    //display();

    while(1);

    cout<<"\nExiting..."<<endl;
    return 0;
}