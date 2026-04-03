#ifndef CONCURRENTSERVER_H
#define CONCURRENTSERVER_H

#include <string>
#include <unordered_map>
#include <controller/CentralController.h>

class ConcurrentServer {
private:
    int port;
    int serverFd;
    int epollFd;

    CentralController controller;

    std::unordered_map<int, std::string> recvBuffers;

    void setupServerSocket();
    void setupEpoll();
    void setNonBlocking(int fd);

    void acceptNewClient();
    void handleClientRead(int clientFd);
    void closeClient(int clientFd);
    void sendToClient(int clientFd, const std::string& response);

public:
    ConcurrentServer(int port,
                     const std::string& nodesDBPath,
                     const std::string& policiesDBPath);

    bool start();
    void runEventLoop();
};

#endif