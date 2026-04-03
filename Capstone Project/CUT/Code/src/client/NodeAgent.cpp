#include <NodeAgent.h>

#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

//Constructor: Initializes the agent with the controller's network details
NodeAgent::NodeAgent(const string& ip, int port)
    : sockfd(-1), serverIp(ip), serverPort(port) {}

//Destructor: Ensures the network socket is properly closed on object destruction
NodeAgent::~NodeAgent() {
    closeConnection();
}

//Establishes a TCP connection to the Central Controller
bool NodeAgent::connectToServer() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(serverPort);

    if (inet_pton(AF_INET, serverIp.c_str(), &serverAddr.sin_addr) <= 0) {
        cout << "Invalid server IP.\n";
        return false;
    }

    if (connect(sockfd, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("connect");
        return false;
    }

    return true;
}

//Sends a string message followed by a newline character over the socket
bool NodeAgent::sendLine(const string& line) {
    string msg = line + "\n";
    ssize_t n = send(sockfd, msg.c_str(), msg.size(), 0);
    return n == (ssize_t)msg.size();
}

//Reads data from the socket character-by-character until a newline is reached
bool NodeAgent::recvLine(string& out) {
    out.clear();
    char ch;

    while (true) {
        int n = recv(sockfd, &ch, 1, 0);
        if (n <= 0) return false;
        if (ch == '\n') break;
        out.push_back(ch);
    }
    return true;
}

//Registers a new node with the controller
bool NodeAgent::registerNode(const string& nodeId, string& reply) {
    if (!sendLine("REGISTER " + nodeId)) return false;
    return recvLine(reply);
}

//Verifies if a specific node is currently registered
bool NodeAgent::checkRegistered(const string& nodeId, string& reply) {
    if (!sendLine("CHECK " + nodeId)) return false;
    return recvLine(reply);
}

//Requests a COMPREHENSIVE policy deployment for the node
bool NodeAgent::deployComprehensivePolicy(const string& nodeId, string& reply) {
    if (!sendLine("DEPLOY " + nodeId + " COMPREHENSIVE")) return false;
    return recvLine(reply);
}

//Requests a GRANULAR policy deployment for the node
bool NodeAgent::deployGranularPolicy(const string& nodeId, const string& blockedCsv, string& reply) {
    if (!sendLine("DEPLOY " + nodeId + " GRANULAR " + blockedCsv)) return false;
    return recvLine(reply);
}

bool NodeAgent::retractPolicy(const string& nodeId, string& reply) {
    if (!sendLine("RETRACT " + nodeId)) return false;
    return recvLine(reply);
}

bool NodeAgent::checkPolicyStatus(const string& nodeId, string& reply) {
    if (!sendLine("STATUS " + nodeId)) return false;
    return recvLine(reply);
}

bool NodeAgent::sendSessionRequest(const string& fromId, const string& toId, string& reply) {
    if (!sendLine("SESSION_REQUEST " + fromId + " " + toId)) return false;
    return recvLine(reply);
}

void NodeAgent::closeConnection() {
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
}