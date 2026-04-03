#include <iostream>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>

using namespace std;

#define PORT 1024

class TcpClient{
private:
    int client_fd;
    sockaddr_in server_addr;

public:
    TcpClient(){
        client_fd = socket(AF_INET,SOCK_STREAM,0);
        if(client_fd < 0){
            perror("Socket failed");
            return;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);

        // Convert IP to binary form
        inet_pton(AF_INET,"127.0.0.1",&server_addr.sin_addr);
    }
    void connectServer(){
        if(connect(client_fd,(sockaddr*)&server_addr,sizeof(server_addr))<0){
            perror("Connection filed");
            return;
        }

        while(true){
            char msg[1024];
            cout<<"[Client]: ";
            cin.getline(msg,sizeof(msg));
            if(msg == "exit" || msg == "Exit"){return;}
            send(client_fd,msg,strlen(msg),0);
            char buffer[1024] = {0};
            recv(client_fd,buffer,sizeof(buffer),0);
            cout<<buffer<<endl;
        }
        //const char *msg = "Helo from client";
        // send(client_fd,msg,strlen(msg),0);
        // char buffer[1024] = {0};
        // recv(client_fd,buffer,sizeof(buffer),0);
        // cout<<buffer<<endl;
    }

    ~TcpClient(){close(client_fd);}
};

int main(){
    TcpClient tc;
    tc.connectServer();
    return 0;
}