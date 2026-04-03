#include <iostream>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h> // For address translation

#define PORT 4003
#define MAXBUFF 1024

using namespace std;

/*
    // Multiple client connection and concurrent connection //
*/
int main()
{
    int sd, csd, rVal = 0;
    struct sockaddr_in serv_addr, client_addr;
    socklen_t clientAddrLen = 0;
    char msg[MAXBUFF] = {'\0'};

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd == 1)
    {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    cout << "[Server] socket created" << endl;

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    rVal = bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    if (rVal < 0)
    {
        perror("bind");
        exit(EXIT_FAILURE);
    }
    cout << "[Server] bind to 127.0.0.1: " << PORT << "!!" << endl;

    rVal = listen(sd, 5);

    if (rVal < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }
    cout << "[server] listening to the clients" << endl;

    while (1)
    {
        csd = accept(sd, (struct sockaddr *)&client_addr, &clientAddrLen);

        if (csd < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (fork() == 0)
        {
            cout << "[server] client got a connection. Client SD(socket descriptor): "<<csd<< endl;

            strcpy(msg, "\n--------------------------------------------------------\n");
            strcat(msg, "\nHi client !!\n");
            strcat(msg, "\n");

            write(csd, msg, strlen(msg));
            memset(msg, '\0', MAXBUFF);
            read(csd, msg, MAXBUFF);
            cout << "\nMessage [client]: " << msg << endl;
            close(csd);
        }
        // cout << "[server] client got a connection" << endl;

        // strcpy(msg, "\n--------------------------------------------------------\n");
        // strcat(msg, "\nHi client !!\n");
        // strcat(msg, "\n");

        // write(csd, msg, strlen(msg));
        // memset(msg, '\0', MAXBUFF);
        // read(csd, msg, MAXBUFF);
        // cout << "\nMessage [client]: " << msg << endl;
        // close(csd);
    }
    // csd = accept(sd,(struct sockaddr *)&client_addr, &clientAddrLen);

    // if(csd < 0)
    // {
    //     perror("accept");
    //     exit(EXIT_FAILURE);
    // }

    // cout<<"[server] client got a connection"<<endl;

    // strcpy(msg,"\n--------------------------------------------------------\n");
    // strcat(msg,"\n-----------Hi client!!\n");
    // strcat(msg,"\n");

    // write(csd,msg, strlen(msg));
    // memset(msg, '\0', MAXBUFF);
    // read(csd,msg, MAXBUFF);
    // cout<<"\nMessage [client]: "<<msg<<endl;
    // close(csd);

    // while(1);
    close(sd);

    return 0;
}
