/*
Task 13:
UDP Socket Programming in C++
  Create a basic UDP program in C++:	
  Implement both client and server functionalities within the program.	
  The client sends a message "Hello from Client" to the server.	
  The server receives the message, prints it, and responds with "Hello from Server."	
  The client receives the server's response and displays it.	
*/
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 4004
#define MAXBUFF 1024

using namespace std;

int main()
{
    int sd;
    sockaddr_in serv_addr{}, client_addr{};
    socklen_t len = sizeof(client_addr);
    char buffer[MAXBUFF] = {0};

    // Create UDP socket
    sd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sd < 0)
    {
        perror("socket");
        return 1;
    }

    // Server address setup
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    if (bind(sd, (sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind");
        return 1;
    }

    // Receive message from client
    recvfrom(sd, buffer, MAXBUFF, 0,
             (sockaddr *)&client_addr, &len);

    cout << "Server received: " << buffer << endl;

    // Send response
    const char *reply = "Hello from Server";
    sendto(sd, reply, strlen(reply), 0,
           (sockaddr *)&client_addr, len);

    close(sd);
    return 0;
}

/*
Server Output:
Server received: Hello from Client
*/