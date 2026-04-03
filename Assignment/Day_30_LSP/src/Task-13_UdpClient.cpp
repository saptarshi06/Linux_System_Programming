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
    sockaddr_in serv_addr{};
    socklen_t len = sizeof(serv_addr);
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
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send message to server
    const char *msg = "Hello from Client";
    sendto(sd, msg, strlen(msg), 0,
           (sockaddr *)&serv_addr, len);

    // Receive response from server
    recvfrom(sd, buffer, MAXBUFF, 0,
             (sockaddr *)&serv_addr, &len);
    cout << "Client received: " << buffer << endl;

    close(sd);
    return 0;
}

/*
Client Output:
Client received: Hello from Server
*/