#include <iostream>
#include <csignal>
#include <unistd.h>

using namespace std;

int menuDisp(){
    int ch;
    cout<<"Press numeric values as specified:"<<endl;
    cout<<"1. Add"<<endl;
    cout<<"2. Subtr"<<endl;
    cout<<"3. Multp"<<endl;
    cout<<"4. Divs"<<endl;
    cout<<"5. Exit"<<endl;
    cin>>ch;

    return ch;
}

void whLoop(){
        while(1){
        //cout<<"Running...PID "<<getpid()<<endl;
        //sleep(2);

        switch(menuDisp()){
            case 1:
                cout<<"Addition\n";
                break;
            case 2:
                cout<<"Subtraction\n";
                break;
            case 3:
                cout<<"Multiplication\n";
                break;
            case 4:
                cout<<"Division\n";
                break;
            case 5:
                return;
            default:
                cout<<"Enter the correct choice\n";
        }
    }
}

void handle_signal(int sig){
    if(sig == SIGINT){
        cout<<"(Not specivied) Signal received"<<endl;
        whLoop();
    }
    
    // exit(EXIT_FAILURE);
}

int main(){
    signal(SIGINT, handle_signal);
    whLoop();
    //signal(SIGINT, handle_signal);

    return 0;
}