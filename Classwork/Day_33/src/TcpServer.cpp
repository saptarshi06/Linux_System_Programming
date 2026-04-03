#include <iostream>
#include <arpa/inet.h>
#include <cstring>
#include <unistd.h>

using namespace std;

#define PORT 1024

class TcpServer{
private:
    int server_fd, client_fd;
    sockaddr_in server_addr{};
    sockaddr_in client_addr{};
    socklen_t addr_len;

public:
    TcpServer(){
        server_fd = socket(AF_INET, SOCK_STREAM, 0);
        if(server_fd < 0){
            perror("Socket creation failed");
            return;
        }

        // Setting port reusability
        int opt = 1;
        setsockopt(server_fd, SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

        server_addr.sin_addr.s_addr = INADDR_ANY; //Bind sockets to all available networks
        server_addr.sin_family = AF_INET; // IPv4
        server_addr.sin_port = htons(PORT);
        
        if(bind(server_fd,(sockaddr*)&server_addr,sizeof(server_addr)) < 0){
            perror("Bind failed");
            return;
        }

        if(listen(server_fd,5) < 0){
            perror("Listen failed");
            return;
        }
    }

    void start(){
        addr_len = sizeof(client_addr);
        //Create a new socket dedicated to a client
        client_fd = accept(server_fd,(sockaddr*)&client_addr,&addr_len);
        if(client_fd < 0){
            perror("Accept failed");
        }

        //-------Main message loop------//
        // Receive data from client

        while(true){
            char buffer[1024] = {0};
            ssize_t n = recv(client_fd,buffer,sizeof(buffer)-1,0);
            if(n < 0){return;}
            buffer[n] = '\0';
            cout<<"[Client]: "<<buffer<<endl;
                    
            string reply(buffer, n);
            reply = "[Server]: "+reply;

            send(client_fd,reply.c_str(),reply.size(),0);
        }

        // char buffer[1024] = {0};
        // recv(client_fd,buffer,sizeof(buffer),0);
        // cout<<"[Client]: "<<buffer<<endl;
        // const char *reply = "Hello from server";
        // send(client_fd,reply,strlen(reply),0);

        close(client_fd);
    }

    ~TcpServer(){close(server_fd);}
};

int main(){
    TcpServer ts;
    ts.start();
    return 0;
}