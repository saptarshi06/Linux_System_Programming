#ifndef CENTRALCONTROLLER_H
#define CENTRALCONTROLLER_H

#include <string>
#include <registry/CentralRegistry.h>
#include <manager/PolicyManager.h>
#include <engine/EnforcementEngine.h>

class CentralController {
private:
    CentralRegistry registry;
    PolicyManager policyManager;
    EnforcementEngine engine;

public:
    CentralController(const std::string& nodesDBPath,
                      const std::string& policiesDBPath);

    bool initialize();

    std::string handleMessage(const std::string& msg);

private:
    std::string handleRegister(const std::string& nodeId);
    std::string handleCheck(const std::string& nodeId);
    std::string handleDeploy(const std::string& nodeId,
                             const std::string& policyType,
                             const std::string& extra);
    std::string handleRetract(const std::string& nodeId);
    std::string handleStatus(const std::string& nodeId);
    std::string handleSessionRequest(const std::string& fromId,
                                     const std::string& toId);
};

#endif