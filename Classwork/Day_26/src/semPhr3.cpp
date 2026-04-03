#include <iostream>
#include <sys/ipc.h>
#include <sys/sem.h>

using namespace std;

union senum{
    int val;
};

int main(){
    key_t key = ftok("ProjectSem", 10);
    int semid = semget(key,1,IPC_CREAT|0666);

    union senum arg;
    arg.val = 1;
    semctl(semid, 0, SETVAL, arg);

    sembuf sb = {0,-1,0};

    //Locking mechanism
    semop(semid,&sb,1);
    /* Operations */
    cout<<"Processing...."<<endl;
    // Unset operation
    sb.sem_op=1;
    semop(semid,&sb,1);

    //Semaphore id removal
    semctl(semid,0,IPC_RMID);

    return 0;
}