#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/wait.h>
#include <iostream>

using namespace std;

int main(){
    key_t key = ftok("/home/student/25SUB4508_56136/Classwork/Day_26/shmKey", 10);
    if(key == -1)
    {
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    int nsems = 5; // No of semaphores 5 [0-4]
    int semid = semget(key, nsems, IPC_CREAT | 0666);
    cout<<"Semaphore id: "<<semid<<endl;

    // Standard method to print semaphore values
    ushort val[6];
    int rval = semctl(semid, 0, GETALL, val);
    if(rval == -1){
        perror("semctl");
        return 1;
    }
    for(int i=0; i<nsems; i++){
        cout<<"Value ["<<i<<"] = "<<val[i]<<endl;
    }

    // Printing semaphore values; GETVAL
    for(int i=0; i<nsems; i++){
        int rval = semctl(semid, i, GETVAL);
        cout<<"Sem"<<i+1<<" value: "<<rval<<endl;
    }
    // int rval = semctl(semid, 0, GETVAL, 1001); //1001
    // int rval = semctl(semid, 1, GETVAL, 1002); //2001
    // int rval = semctl(semid, 2, GETVAL, 1003); //3001
    // int rval = semctl(semid, 3, GETVAL, 1004); //4001
    // int rval = semctl(semid, 4, GETVAL, 1005); //5001


    return 0;
}