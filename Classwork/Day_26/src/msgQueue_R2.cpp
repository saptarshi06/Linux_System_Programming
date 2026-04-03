//msgQ_w.cpp

#include <iostream>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <cstring>
#include <string>

#define MSG_SIZE 100

using namespace std;

struct Message{
    long msg_type;
    char msg_txt[MSG_SIZE];
};

int main(){
    //Key will remain same after compilation
    key_t key = ftok("/home/student/25SUB4508_56136/Classwork/Day_26/progfile", 10);
    if(key == -1){
        perror("ftok");
        exit(EXIT_FAILURE);
    }

    //create a msg queue and get the id
    int msgid = msgget(key, IPC_CREAT | 0666);
    if(msgid == -1){
        // perror("ftok");
        // exit(EXIT_FAILURE);
        cerr<<"Error creating message queue"<<endl;
        return EXIT_FAILURE;
    }

    Message msg;
    //msg.msg_type = 1;
    //string content = "Hello from the sender!";
    //strncpy(msg.msg_txt, content.c_str(), MSG_SIZE);

    if(msgrcv(msgid, &msg, sizeof(msg.msg_txt), 2, 0)==-1){
        perror("msgrcv");
        return 1;
    }
    cout<<"MSGID: "<<msgid<<endl;
    cout<<"Message Received: "<<msg.msg_txt<<endl;

    // Deleting the message
    msgctl(msgid,IPC_RMID, NULL);
    return 0;
}