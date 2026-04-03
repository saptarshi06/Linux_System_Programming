#include <CentralController.h>
#include <utils/StringUtil.h>
#include <utils/DiagnosticLogger.h>

#include <sstream>

using namespace std;

// Constructor initializes the registry with database paths and links the policy manager.
CentralController::CentralController(const string& nodesDBPath,
                                     const string& policiesDBPath)
    : registry(nodesDBPath, policiesDBPath),
      policyManager(registry) {}

// Loads required database files and verifies initialization status
bool CentralController::initialize() {
    bool ok1 = registry.loadNodesDB();
    bool ok2 = registry.loadPoliciesDB();

    if (!ok1) {
        LOG_FATAL("Failed to load NodesDB file");
        return false;
    }
    if (!ok2) {
        LOG_FATAL("Failed to load PoliciesDB file");
        return false;
    }

    LOG_INFO("CentralController initialized successfully.");
    return true;
}

//Handles new node registration requests
//Validates nodeId uniqueness before persisting to registry
string CentralController::handleRegister(const string& nodeId) {
    if (nodeId.empty()) return "ERROR Missing nodeId\n";

    if (registry.isRegistered(nodeId)) {
        LOG_WARNING("REGISTER duplicate: " + nodeId);
        return "ERROR Duplicate nodeId\n";
    }

    bool ok = registry.registerNode(nodeId);
    if (!ok) {
        LOG_FATAL("REGISTER failed: " + nodeId);
        return "ERROR Register failed\n";
    }

    LOG_INFO("Node registered: " + nodeId);
    return "REGISTERED " + nodeId + "\n";
}

//Verifies if a node is both registered and authorized in the system
string CentralController::handleCheck(const string& nodeId) {
    if (nodeId.empty()) return "ERROR Missing nodeId\n";

    if (!registry.isRegistered(nodeId)) {
        return "NOT_REGISTERED\n";
    }
    if (!registry.isAuthorized(nodeId)) {
        return "NOT_AUTHORIZED\n";
    }
    return "OK\n";
}

//Deploys security policies (COMPREHENSIVE or GRANULAR) to a specific node
string CentralController::handleDeploy(const string& nodeId,
                                       const string& policyType,
                                       const string& extra) {
    if (nodeId.empty() || policyType.empty())
        return "ERROR Invalid DEPLOY format\n";

    if (!registry.isRegistered(nodeId)) return "ERROR Not registered\n";
    if (!registry.isAuthorized(nodeId)) return "ERROR Not authorized\n";
    if (registry.hasActivePolicy(nodeId))
        return "ERROR Already active policy\n";

    if (policyType == "COMPREHENSIVE") {
        bool ok = policyManager.deployComprehensivePolicy(nodeId);
        if (!ok) return "ERROR Deploy failed\n";
        LOG_INFO("Policy deployed COMPREHENSIVE by " + nodeId);
        return "DEPLOYED COMPREHENSIVE\n";
    }

    if (policyType == "GRANULAR") {
        if (extra.empty()) return "ERROR Missing blocked list\n";
        set<string> blocked = StringUtil::split(extra, ',');
        bool ok = policyManager.deployGranularPolicy(nodeId, blocked);
        if (!ok) return "ERROR Deploy failed\n";
        LOG_INFO("Policy deployed GRANULAR by " + nodeId + " blocked=" + extra);
        return "DEPLOYED GRANULAR\n";
    }

    return "ERROR Unknown policy type\n";
}

//Removes the active policy from the specified node
string CentralController::handleRetract(const string& nodeId) {
    if (nodeId.empty()) return "ERROR Missing nodeId\n";
    if (!registry.isRegistered(nodeId)) return "ERROR Not registered\n";
    if (!registry.isAuthorized(nodeId)) return "ERROR Not authorized\n";

    bool ok = policyManager.retractPolicy(nodeId);
    if (!ok) return "ERROR No active policy\n";

    LOG_INFO("Policy retracted by " + nodeId);
    return "RETRACTED\n";
}

//Retrieves the current policy status string for a validated node
string CentralController::handleStatus(const string& nodeId) {
    if (nodeId.empty()) return "ERROR Missing nodeId\n";
    if (!registry.isRegistered(nodeId)) return "ERROR Not registered\n";
    if (!registry.isAuthorized(nodeId)) return "ERROR Not authorized\n";

    string status = registry.getPolicyStatusString(nodeId);
    return status + "\n";
}

//Validates and authorizes a connection request between two nodes
string CentralController::handleSessionRequest(const string& fromId,
                                               const string& toId) {
    string reason;
    bool allowed = engine.checkSession(registry, toId, fromId, reason);

    if (fromId == toId) {
        LOG_WARNING("SESSION Rejected: Self connection " + fromId);
        return "REJECTED Self Connection not allowed\n";
    }

    if (allowed) {
        LOG_INFO("SESSION Allowed from " + fromId + " to " + toId);
        return "CONNECTED " + reason + "\n";
    } else {
        LOG_WARNING("SESSION Rejected from " + fromId + " to " + toId + " reason=" + reason);
        return "REJECTED " + reason + "\n";
    }
}

//Primary entry point for processing raw incoming commands
string CentralController::handleMessage(const string& msgRaw) {
    string msg = StringUtil::trim(msgRaw);
    if (msg.empty()) return "ERROR Empty message\n";

    stringstream ss(msg);
    string cmd;
    ss >> cmd;

    if (cmd == "REGISTER") {
        string nodeId; ss >> nodeId;
        return handleRegister(nodeId);
    }
    if (cmd == "CHECK") {
        string nodeId; ss >> nodeId;
        return handleCheck(nodeId);
    }
    if (cmd == "DEPLOY") {
        string nodeId, type, extra;
        ss >> nodeId >> type >> extra;
        return handleDeploy(nodeId, type, extra);
    }
    if (cmd == "RETRACT") {
        string nodeId; ss >> nodeId;
        return handleRetract(nodeId);
    }
    if (cmd == "STATUS") {
        string nodeId; ss >> nodeId;
        return handleStatus(nodeId);
    }
    if (cmd == "SESSION_REQUEST") {
        string fromId, toId; ss >> fromId >> toId;
        return handleSessionRequest(fromId, toId);
    }

    LOG_WARNING("Unknown command: " + msg);
    return "ERROR Unknown command\n";
}