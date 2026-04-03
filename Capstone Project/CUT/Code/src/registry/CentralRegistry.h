#ifndef CENTRALREGISTRY_H
#define CENTRALREGISTRY_H

#include <string>
#include <map>
#include <memory>
#include <set>

#include <policy/Policy.h>
#include <policy/ComprehensivePolicy.h>
#include <policy/GranularPolicy.h>

struct NodeState {
    bool authorized = true;                 // default true for now
    std::unique_ptr<Policy> activePolicy;   // nullptr if no policy
};

class CentralRegistry {
private:
    std::map<std::string, NodeState> nodeStates;

    std::string nodesDB;
    std::string policiesDB;

public:
    CentralRegistry(const std::string& nodesDBPath,
                    const std::string& policiesDBPath);

    // ---------------------------
    // DB Loading
    // ---------------------------
    bool loadNodesDB();
    bool loadPoliciesDB();

    // ---------------------------
    // Node checks
    // ---------------------------
    bool isAuthorized(const std::string& nodeId) const;
    bool isRegistered(const std::string& nodeId) const;

    // ---------------------------
    // Registration
    // ---------------------------
    bool registerNode(const std::string& nodeId);

    // ---------------------------
    // Policy checks
    // ---------------------------
    bool hasActivePolicy(const std::string& nodeId) const;
    Policy* lookupPolicy(const std::string& nodeId);

    // ---------------------------
    // Policy operations
    // ---------------------------
    bool deployPolicy(const std::string& nodeId, std::unique_ptr<Policy> policy);
    bool retractPolicy(const std::string& nodeId);

    // ---------------------------
    // Persistence
    // ---------------------------
    bool persistNode(const std::string& nodeId);
    bool persistPolicy(const std::string& nodeId);
    bool removePolicy(const std::string& nodeId);

    // helper for STATUS
    std::string getPolicyStatusString(const std::string& nodeId) const;
};

#endif