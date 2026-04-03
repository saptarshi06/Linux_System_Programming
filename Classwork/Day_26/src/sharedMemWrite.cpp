#include <iostream>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <cstring>
#include <string>

using namespace std;

int main(){
    // Key generation
    key_t key = ftok("/home/student/25SUB4508_56136/Classwork/Day_26/shmKey", 10);
    
    // Error handling
    if(key == -1){
        perror("ftok");
        exit(EXIT_FAILURE);
    }


    // Shared memory space
    int shmid = shmget(key, 1024, IPC_CREAT | 0666);
    if(shmid == -1){
        perror("shmget");
        return 1;
    }

    char *str1 = (char *)shmat(shmid, (void *)0,0);

    //Message input
    string data;
    cout<<"\nEnter Message: ";
    getline(cin, data);

    //Output
    //cout<<"Data written to shared memory: "<<data<<endl;

    strncpy(str1,data.c_str(), 1024);
    cout<<"Data writtern to shared mem: "<<str1<<endl;
    shmdt(str1);
    
    return 0;
}

