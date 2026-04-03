/*
Task 12:
TCP Socket Programming in C++
Develop a simple client-server application using TCP sockets in C++: 
The server listens on a specified port and accepts a client connection. 
Once connected, the server sends a message "Welcome to the Server!" to the client. 
The client receives the message and prints it to the console. 
*/

#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 4003
#define MAXBUFF 1024

using namespace std;

int main()
{
    int sd;
    sockaddr_in serv_addr;
    char msg[MAXBUFF] = {0};

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0)
    {
        perror("socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sd, (sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("connect");
        return 1;
    }

    // Receive welcome message
    read(sd, msg, MAXBUFF);
    cout << "Server: " << msg << endl;

    close(sd);
    return 0;
}

/*
Client Output:
Server: Welcome to the Server!
*/