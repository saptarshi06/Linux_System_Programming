#include <ConcurrentServer.h>
#include <utils/DiagnosticLogger.h>

#include <iostream>
#include <cstring>
#include <cerrno>

#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include <sys/socket.h>

using namespace std;

ConcurrentServer::ConcurrentServer(int port,
                                   const string& nodesDBPath,
                                   const string& policiesDBPath)
    : port(port),
      serverFd(-1),
      epollFd(-1),
      controller(nodesDBPath, policiesDBPath)
{}

//Configures a file descriptor to non-blocking mode.
//Essential for edge-triggered or high-concurrency event loops to prevent thread stalling.

void ConcurrentServer::setNonBlocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0) flags = 0;
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}


//Initializes the listener socket, sets SO_REUSEADDR to allow immediate restarts,
//and binds to the specified port.
void ConcurrentServer::setupServerSocket() {
    serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd < 0) {
        perror("socket");
        exit(1);
    }

    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(serverFd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(serverFd, 50) < 0) {
        perror("listen");
        exit(1);
    }

    setNonBlocking(serverFd);

    LOG_INFO("============================================");
    LOG_INFO(" CPEE Controller Server running ");
    LOG_INFO(" Port: " + to_string(port));
    LOG_INFO("============================================");
}

//Creates the epoll instance and registers the server socket to listen for new connections
void ConcurrentServer::setupEpoll() {
    epollFd = epoll_create1(0);
    if (epollFd < 0) {
        perror("epoll_create1");
        exit(1);
    }

    epoll_event ev{};
    ev.events = EPOLLIN;
    ev.data.fd = serverFd;

    if (epoll_ctl(epollFd, EPOLL_CTL_ADD, serverFd, &ev) < 0) {
        perror("epoll_ctl ADD serverFd");
        exit(1);
    }
}

bool ConcurrentServer::start() {
    if (!controller.initialize()) {
        LOG_FATAL("Could not initialize controller (DB load failed).");
        return false;
    }

    setupServerSocket();
    setupEpoll();
    return true;
}

void ConcurrentServer::sendToClient(int clientFd, const string& response) {
    send(clientFd, response.c_str(), response.size(), 0);
}

//Cleans up client state: removes from epoll, closes socket, and clears partial message buffers
void ConcurrentServer::closeClient(int clientFd) {
    epoll_ctl(epollFd, EPOLL_CTL_DEL, clientFd, nullptr);
    close(clientFd);
    recvBuffers.erase(clientFd);
    LOG_INFO("Client disconnected fd=" + to_string(clientFd));
}

//Iteratively accepts all pending connections in the listen queue
void ConcurrentServer::acceptNewClient() {
    sockaddr_in clientAddr{};
    socklen_t len = sizeof(clientAddr);

    while (true) {
        int clientFd = accept(serverFd, (sockaddr*)&clientAddr, &len);
        if (clientFd < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            perror("accept");
            break;
        }

        setNonBlocking(clientFd);

        epoll_event ev{};
        ev.events = EPOLLIN | EPOLLRDHUP;
        ev.data.fd = clientFd;

        if (epoll_ctl(epollFd, EPOLL_CTL_ADD, clientFd, &ev) < 0) {
            perror("epoll_ctl ADD clientFd");
            close(clientFd);
            continue;
        }

        recvBuffers[clientFd] = "";
        LOG_INFO("New client connected fd=" + to_string(clientFd));
    }
}

//Reads incoming data into a per-client buffer
void ConcurrentServer::handleClientRead(int clientFd) {
    char buf[1024];

    while (true) {
        int n = recv(clientFd, buf, sizeof(buf), 0);

        if (n == 0) {
            closeClient(clientFd);
            return;
        }

        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            perror("recv");
            closeClient(clientFd);
            return;
        }

        recvBuffers[clientFd].append(buf, n);

        // Frame extraction: process all complete lines in the buffer
        size_t pos;
        while ((pos = recvBuffers[clientFd].find('\n')) != string::npos) {
            string line = recvBuffers[clientFd].substr(0, pos);
            recvBuffers[clientFd].erase(0, pos + 1);

            if (!line.empty()) {
                string reply = controller.handleMessage(line);
                sendToClient(clientFd, reply);
            }
        }
    }
}

//The core engine loop. Waits for events and dispatches to accept, read, or close handlers
void ConcurrentServer::runEventLoop() {
    const int MAX_EVENTS = 64;
    epoll_event events[MAX_EVENTS];

    while (true) {
        int n = epoll_wait(epollFd, events, MAX_EVENTS, -1);
        if (n < 0) {
            perror("epoll_wait");
            break;
        }

        for (int i = 0; i < n; i++) {
            int fd = events[i].data.fd;

            if (fd == serverFd) {
                acceptNewClient();
                continue;
            }

            if (events[i].events & EPOLLRDHUP) {
                closeClient(fd);
                continue;
            }

            if (events[i].events & EPOLLIN) {
                handleClientRead(fd);
                continue;
            }
        }
    }

    close(serverFd);
    close(epollFd);
}
