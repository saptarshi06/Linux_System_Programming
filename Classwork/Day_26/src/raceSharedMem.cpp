#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstring>
#include <string>
#include <iostream>
#include <unistd.h>
#include <wait.h>
#include <sys/sem.h>

using namespace std;

union senum{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

void sem_lock(int semid){
    struct sembuf sb = {0,-1,0};
    semop(semid, &sb, 1);
}

void sem_unlock(int semid){
    struct sembuf sb = {0,1,0};
    semop(semid, &sb, 1);
}

int main(){
    key_t key = ftok("shmRaceDemo", 10);
    int shmid = shmget(key, sizeof(int), IPC_CREAT | 0666);

    int *counter = (int *)shmat(shmid, nullptr, 0);
    *counter = 0;

    //Semaphore creation
    int semid = semget(key,1,IPC_CREAT|0666);
    senum sm;
    sm.val = 1;
    semctl(semid,0,SETVAL,sm);

    pid_t pid = fork();

    if(pid < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if(pid >= 0){
        for(int i=0; i<100000; i++){
            sem_lock(semid);
            (*counter)++;
            sem_unlock(semid);
        }
    }
    // for(int i=0; i<100000; i++){
    //     (*counter)++;
    // }

    if(pid == 0){
        //Child process
        shmdt(counter);
        return 0;
    }
    else{
        //Parent process
        wait(nullptr);
        // for(int i=0; i<100000; i++){
        //     (*counter)++;
        // }
        cout<<"Final counter "<<counter<<endl;
        cout<<"Expected value: 200000"<<endl;

        cout<<"Value of counter: "<<*counter<<endl;

        // Race condition: Increment operation didn't happen simultaneously
        if(*counter != 200000){
            cout<<"Result: Race condition detected (lost "<<200000-*counter<<" )"<<endl;
        }
        shmdt(counter);
        shmctl(shmid, IPC_RMID, nullptr);
    }

    return 0;
}