#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 1024

using namespace std;

class UdpServer{
private:
    int sock_fd;
    sockaddr_in server_addr{};
public:
    UdpServer(){
        sock_fd = socket(AF_INET,SOCK_DGRAM,0);
        if(sock_fd < 0){
            perror("Socket failed");
            _exit(1); // Posix exit
        }

        memset(&server_addr,0,sizeof(server_addr));

        server_addr.sin_family = AF_INET; //IPv4
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(PORT);

        if(bind(sock_fd,(sockaddr*)&server_addr,sizeof(server_addr))<0){
            perror("Bind failed");
            _exit(1);
        }
        cout<<"Server connected on port "<<PORT<<endl;
    }

    ~UdpServer(){close(sock_fd);}

    void run(){
        char buffer[1024];

        sockaddr_in client_addr{};
        socklen_t len = sizeof(client_addr);

        while(true){
            ssize_t n = recvfrom(sock_fd,buffer,sizeof(buffer)-1,0,(sockaddr*)&client_addr,&len);
            if(n <= 0)
                return;
            buffer[n] = '\0';
            cout<<inet_ntoa(client_addr.sin_addr)<<": "<<buffer<<endl;
            string reply = "Server ack ";
            reply += buffer;

            sendto(sock_fd, reply.c_str(),reply.size(),0,(sockaddr*)&client_addr,len);
        }

        // ssize_t n = recvfrom(sock_fd,buffer,sizeof(buffer)-1,0,(sockaddr*)&client_addr,&len);
        // if(n <= 0)
        //     return;
        // buffer[n] = '\0';
        // cout<<inet_ntoa(client_addr.sin_addr)<<": "<<buffer<<endl;
        // string reply = "Server ack ";
        // reply += buffer;

        // sendto(sock_fd, reply.c_str(),reply.size(),0,(sockaddr*)&client_addr,len);
    }
};

int main(){
    UdpServer srv;
    srv.run();

    return 0;
}