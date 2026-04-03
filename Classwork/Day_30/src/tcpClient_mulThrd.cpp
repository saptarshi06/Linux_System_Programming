#include <iostream>
#include <cstring>
#include <thread>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <stdexcept>

#define BUFFER_SIZE 1024
#define SERVER_PORT 4003

using namespace std;

class SocketException : public runtime_error
{
public:
    explicit SocketException(const string &msg) : runtime_error(msg) {}
};

class TcpClient
{
private:
    int sock_fd;
    string server_ip;

public:
    explicit TcpClient(const string &ip)
    {
        sock_fd = -1;
        server_ip = ip;
    }
    ~TcpClient()
    {
        if (sock_fd != -1)
            close(sock_fd);
    }

    void connection()
    {
        sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (sock_fd < 0)
            throw SocketException("Socket creation failed");
        sockaddr_in server_addr{};
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(SERVER_PORT);

        if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0)
            throw SocketException("Invalid server Ip");

        if (connect(sock_fd, (sockaddr *)&server_addr, sizeof(server_addr)) < 0)
            throw SocketException("Connection to server failed");

        cout << "Connection to the server at " << server_ip << ": " << SERVER_PORT << endl;
    }

    void startCommun()
    {
        char send_buff[BUFFER_SIZE];
        char recv_buff[BUFFER_SIZE];

        while (true)
        {
            cout << "Client: " << endl;
            cin.getline(send_buff, BUFFER_SIZE);
            if (strcmp(send_buff, "exit") == 0)
            {
                cout << "Closing connection..." << endl;
                break;
            }

            ssize_t s_bytes = write(sock_fd, send_buff, strlen(send_buff));
            if (s_bytes <= 0)
            {
                throw SocketException("Failed to recieve data (Server disconnected)");
            }
            memset(recv_buff, 0, BUFFER_SIZE);
            ssize_t r_bytes = read(sock_fd, recv_buff, BUFFER_SIZE);

            if (r_bytes <= 0)
                throw SocketException("Failed to receive data (Server Disconnection)...");
            cout << recv_buff;
        }
    }
};

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cerr << "Usage: " << argv[0] << " server_ip" << endl;
        return -1;
    }

    try
    {
        TcpClient cl(argv[1]);
        cl.connection();
        cl.startCommun();
    }
    catch (const SocketException &e)
    {
        cerr << "Client Error: " << e.what() << endl;
    }
    return 0;
}