#include <iostream>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h> // For address translation

#define PORT 4003
#define MAXBUFF 1024

using namespace std;

int main(){
    int sd,csd,rVal=0;
    int clientAddrLen=0;

    struct socketaddr_in serv_addr, client_addr;

    char msg[MAXBUFF] = {'\0'};

    sd = socket(AF_INET,SOCK_STREAM,0);

    if(sd == 1){
        perror("socket");
        exit(EXIT_FAILURE);
    }
    cout<<"[Server] socket created"<<endl;

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    rVal = bind(sd,(struct sockaddr *) &serv_addr, sizeof(serv_addr));

    if(rVal < 0){
        perror("bind");
        exit(EXIT_FAILURE);
    }
    cout<<"[Server] bind to 127.0.0.1: "<<PORT<<"!!"<<endl;
    close(sd);
    return 0;
}
