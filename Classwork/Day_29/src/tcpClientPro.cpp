#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdexcept>

#define BUFFER_SIZE 1024

using namespace std;

class SocketException : public runtime_error
{
public:
    explicit SocketException(const string &msg) : runtime_error(msg) {}
};

class TcpClient
{
private:
    //Client socket id and port number
    int sock_fd;
    int server_port;
    string server_ip;

public:
    explicit TcpClient(const string &ip, int port) :sock_fd(-1),server_ip(ip),server_port(port){}

    // Destructor
    ~TcpClient()
    {
        if (sock_fd != -1)
        {
            close(sock_fd);
        }
    }

    void createSocket()
    {
        sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (sock_fd < 0)
        {
            throw SocketException("Socket creation failed !");
        }
    }

 void connectSocket()
    {
        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        //server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(server_port);

        if(inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr)< 0)
        {
            throw SocketException("Invalid Server IP");
        }
        if(connect(sock_fd, (struct sockaddr *)&server_addr, 
        sizeof(server_addr))< 0)
        {
            throw SocketException("Connection Failed");
        }

    }


    void communication(){
        char buffer[BUFFER_SIZE];
        while(true){
            string msg;
            cout<<"Enter message: ";
            getline(cin,msg);

            if(msg == "exit"){
                break;
            }

        }
    }
    void start()
    {
        createSocket();
        connectSocket();
        communication();
    }

    void handleClient(int client_fd)
    {  
        char buffer[BUFFER_SIZE];
        ssize_t bytes_read;

        while (true)
        {
            memset(buffer,'\0',BUFFER_SIZE);
            bytes_read = read(client_fd,buffer,BUFFER_SIZE);
            if(bytes_read <= 0){
                cout<<"Client disconnected. PID: "<<getpid()<<endl;
                break;
            }
            cout<<"Client "<<getpid()<<". Buffer "<<buffer<<endl;
            string response = "Server ACK: ";
            response += buffer;
            write(client_fd, response.c_str(), response.size());
        }
        close(client_fd);
    }
};

int main(){

    try{
        TcpClient client("127.0.0.1",4003);
        client.start();

    }catch(const SocketException &ex){
        cerr<<"Client error: "<<ex.what()<<endl;
    }

    return 0;
}
