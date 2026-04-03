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

class UdpServer
{
private:
    int sock_fd;
    sockaddr_in server_addr;

public:
    UdpServer() : sock_fd(-1) {
        createSocket();
        bindSocket();
    }
    ~UdpServer()
    {
        if (sock_fd != -1)
            close(sock_fd);
    }

    void createSocket()
    {
        sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
        if(sock_fd < 0)
            throw SocketException("Socket creation failed: ");
    }

    void bindSocket(){
        memset(&server_addr,0,sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        server_addr.sin_port = htons(SERVER_PORT);
        if(bind(sock_fd, (sockaddr*)&server_addr,sizeof(server_addr))<0)
            throw SocketException("Bind failed");
    }

    void handleClient(){
        char buffer[BUFFER_SIZE];
        const char* reply = "ACK";
        sockaddr_in client_addr{};
        socklen_t len = sizeof(client_addr);

        ssize_t r_bytes = recvfrom(sock_fd,buffer, BUFFER_SIZE,0,(sockaddr*)&client_addr,&len);

        if(r_bytes < 0)
            throw SocketException("recvform() failed");
        
        //
        buffer[r_bytes] = '\0';
        cout<<"Client: "<<buffer<<endl;

        sendto(sock_fd,reply,strlen(reply),0,(sockaddr*)&client_addr,len);
        //
        cout<<"Ack Sent\n";
    }

    void run()
    {
        while(true)
        {
            pid_t pid = fork();
            if (pid < 0)
                throw SocketException("fork() failed");
            if(pid == 0)
            {
                //child process
                handleClient();
                _exit(0);
            }
            else
            {
                //parent process
                wait(nullptr);
            }
        }
    }
};


int main()
{
    try{
        UdpServer server;
        cout<<"UDP Fork Server running on port: " << SERVER_PORT<<"\n";
        server.run();
    }
    catch(const SocketException &e)
    {
        cerr<<"Server Error: "<<e.what()<<"\n";
    }
    return 0;
}