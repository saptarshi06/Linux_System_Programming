#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main(int argc, char *argv[]){
    cout<<"Welcome"<<endl;
    char *temp[argc];
    int i;
    for(i=0; i<argc; i++){
        temp[i] = argv[i+1];
    }
    //Set last index as null
    temp[i] = (char *)0;
    if(fork() == 0){
        //execv("/home/student/25SUB4508_56136/Classwork/Day_25/bin/sysProg2", temp);
        execv(temp[0], temp);
    }
    else{
        wait(0);
    }
    cout<<"End of the program"<<endl;
    return 0;
}
/*
./systemProg3-> ram-> cpu
./systemProg2-> ram-> cpu
*/
