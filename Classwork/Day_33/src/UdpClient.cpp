#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 1024

using namespace std;

class UdpClient{
private:
    int sock_fd;
    sockaddr_in server_addr;
public:
    UdpClient(){
        sock_fd = socket(AF_INET,SOCK_DGRAM,0);
        if(sock_fd < 0){
            perror("Socket creation failed");
            _exit(1);
        }

        memset(&server_addr,0,sizeof(server_addr));

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT);

        if(inet_pton(AF_INET,"127.0.0.1",&server_addr.sin_addr)<0){
            perror("inet_pton");
            _exit(1);
        }
    }
    ~UdpClient(){close(sock_fd);}

    void run(){
        char buffer[1024];
        string msg;
        socklen_t len = sizeof(server_addr);

        while(true){
            cout<<"[Client]: ";
            getline(cin,msg);
            if(msg == "exit")
                return;
            sendto(sock_fd,msg.c_str(),msg.size(),0,(sockaddr*)&server_addr,len);
            ssize_t n = recvfrom(sock_fd,buffer,sizeof(buffer)-1,0,nullptr,nullptr);

            if(n <= 0)
                return;
            
            buffer[n] = '\0';
            cout<<"[Server]: "<<buffer<<endl;
        }

        // cout<<"[Client]: ";
        // getline(cin,msg);
        // //if(msg == "exit")
        // //    return;
        // sendto(sock_fd,msg.c_str(),msg.size(),0,(sockaddr*)&server_addr,len);
        // ssize_t n = recvfrom(sock_fd,buffer,sizeof(buffer)-1,0,nullptr,nullptr);

        // if(n <= 0)
        //     return;
            
        // buffer[n] = '\0';
        // cout<<"[Server]: "<<buffer<<endl;
    }
};

int main(){
    UdpClient cl;
    cl.run();
    return 0;
}