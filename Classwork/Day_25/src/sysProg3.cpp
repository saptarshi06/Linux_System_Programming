#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main(){
    cout<<"Welcome"<<endl;

    if(fork() == 0){
        execl("/home/student/25SUB4508_56136/Classwork/Day_25/bin/sysProg2","sysProg2","sam", "fghfgh", "10", "1001", (char*)0);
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
