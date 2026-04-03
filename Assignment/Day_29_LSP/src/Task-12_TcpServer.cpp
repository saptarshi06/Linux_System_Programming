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
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4003
#define MAXBUFF 1024

using namespace std;

int main()
{
    int sd, csd;
    sockaddr_in serv_addr, client_addr;
    socklen_t clientLen = sizeof(client_addr);

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0)
    {
        perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(sd, SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Bind
    if (bind(sd, (sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind");
        return 1;
    }

    // Listen
    listen(sd, 5);
    cout << "Server listening on port " << PORT << endl;

    // Accept ONE client
    csd = accept(sd, (sockaddr *)&client_addr, &clientLen);
    if (csd < 0)
    {
        perror("accept");
        return 1;
    }

    // Send welcome message
    const char *welcome = "Welcome to the Server!";
    write(csd, welcome, strlen(welcome));
    
    close(csd);
    close(sd);
    return 0;
}

/*
Server Output:
Server listening on port 4003
*/
