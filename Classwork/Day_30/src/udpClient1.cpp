#include <iostream>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <stdexcept>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 4003

using namespace std;

class SocketException : public runtime_error
{
public:
    explicit SocketException(const string &msg) : runtime_error(msg) {}
};

class UdpClient{
    private:
        int sock_fd;
        sockaddr_in server_addr;
    public:
        explicit UdpClient(const string &ip): sock_fd(-1){
            createSocket();
            setupServer(ip);
        }
        ~UdpClient(){
            if(sock_fd != -1)
                close(sock_fd);
        }
    private:
        void createSocket(){
            sock_fd = socket(AF_INET,SOCK_DGRAM,0);
            if(sock_fd < 0)
                throw SocketException("Socket creation failed");   
        }

        void setupServer(const string &ip){
            memset(&server_addr,0,sizeof(server_addr));
            server_addr.sin_family = AF_INET;
            server_addr.sin_port = htons(SERVER_PORT);
            if(inet_pton(AF_INET,ip.c_str(),&server_addr.sin_addr)==0)
                throw SocketException("Invalid server IP");
        }
    public:
        void sendMessage(const string &msg){
            char buffer[BUFFER_SIZE];
            socklen_t len = sizeof(server_addr);
            sendto(sock_fd,msg.c_str(),msg.length(),0,(sockaddr*)&server_addr,len);
            recvfrom(sock_fd,buffer,BUFFER_SIZE,0,nullptr,nullptr);
            cout<<"Server: "<<buffer<<endl;
        }
};

int main(){
    try{
        UdpClient cl("127.0.0.1");
        string msg;
        while(true){
            cout<<"Client: ";
            getline(cin,msg);
            if(msg == "exit")
                break;
            cl.sendMessage(msg);
        }
    }
    catch(const SocketException &exp){
        cerr<<"Client error: "<<exp.what()<<endl;
    }

    return 0;
}