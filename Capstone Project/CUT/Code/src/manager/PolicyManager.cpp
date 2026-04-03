#include <PolicyManager.h>

using namespace std;

//Constructor: Links the manager to the central registry for policy persistence
PolicyManager::PolicyManager(CentralRegistry& reg) : registry(reg) {}

//Deploys a Comprehensive policy which typically acts as a broad security blanket
//Validates node state and ensures no conflicting active policy exists
bool PolicyManager::deployComprehensivePolicy(const string& nodeId) {
    if (!registry.isRegistered(nodeId)) return false;
    if (!registry.isAuthorized(nodeId)) return false;
    if (registry.hasActivePolicy(nodeId)) return false;

    // Instance creation of a full-access or standard-restriction policy
    unique_ptr<Policy> policy = make_unique<ComprehensivePolicy>();
    return registry.deployPolicy(nodeId, std::move(policy));
}

//Deploys a Granular policy based on a specific blacklist of node IDs
//A set of unique strings identifying nodes to be restricted
bool PolicyManager::deployGranularPolicy(const string& nodeId,
    const set<string>& blockedIds) {
    if (!registry.isRegistered(nodeId)) return false;
    if (!registry.isAuthorized(nodeId)) return false;
    if (registry.hasActivePolicy(nodeId)) return false;

    //Specialized policy construction using the provided blocklist
    unique_ptr<Policy> policy = make_unique<GranularPolicy>(blockedIds);
    return registry.deployPolicy(nodeId, std::move(policy));
}

//Removes the current active policy associated with a node
bool PolicyManager::retractPolicy(const string& nodeId) {
    if (!registry.isRegistered(nodeId)) return false;
    if (!registry.isAuthorized(nodeId)) return false;

    return registry.retractPolicy(nodeId);
}