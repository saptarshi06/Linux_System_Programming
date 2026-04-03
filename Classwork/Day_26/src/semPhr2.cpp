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
    //cout<<"Semaphore id: "<<semid<<endl;

    // Incrementing semaphore value; SETVAL
    for(int i=0, j=1001; i<nsems; i++, j++){
        semctl(semid, i, SETVAL, j);
    }
    // int rval = semctl(semid, 0, SETVAL, 1001); //1001
    // int rval = semctl(semid, 1, SETVAL, 1002); //2001
    // int rval = semctl(semid, 2, SETVAL, 1003); //3001
    // int rval = semctl(semid, 3, SETVAL, 1004); //4001
    // int rval = semctl(semid, 4, SETVAL, 1005); //5001

    return 0;
}