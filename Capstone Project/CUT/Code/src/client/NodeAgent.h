#ifndef NODEAGENT_H
#define NODEAGENT_H

#include <string>

class NodeAgent {
private:
    int sockfd;
    std::string serverIp;
    int serverPort;

    bool sendLine(const std::string& line);
    bool recvLine(std::string& out);

public:
    NodeAgent(const std::string& ip, int port);
    ~NodeAgent();

    bool connectToServer();

    bool registerNode(const std::string& nodeId, std::string& reply);
    bool checkRegistered(const std::string& nodeId, std::string& reply);
    bool deployComprehensivePolicy(const std::string& nodeId, std::string& reply);
    bool deployGranularPolicy(const std::string& nodeId,
                              const std::string& blockedCsv,
                              std::string& reply);
    bool retractPolicy(const std::string& nodeId, std::string& reply);
    bool checkPolicyStatus(const std::string& nodeId, std::string& reply);
    bool sendSessionRequest(const std::string& fromId,
                            const std::string& toId,
                            std::string& reply);

    void closeConnection();
};

#endif