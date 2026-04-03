#include <EnforcementEngine.h>
#include <policy/Policy.h>
#include <policy/PolicyType.h>

using namespace std;

//Core logic for validating communication between two nodes based on active security policies
bool EnforcementEngine::checkSession(CentralRegistry& registry,
                                     const string& targetNodeId,
                                     const string& remoteRequesterId,
                                     string& reason) {
    reason.clear();

    // Verification Layer: Ensure both entities exist within the system registry
    if (!registry.isRegistered(targetNodeId)) {
        reason = "Target not registered";
        return false;
    }

    if (!registry.isRegistered(remoteRequesterId)) {
        reason = "Requester not registered";
        return false;
    }

    if (!registry.isAuthorized(targetNodeId)) {
        reason = "Target not authorized";
        return false;
    }

    // Policy Retrieval: Fetch the specific rule set assigned to the target node
    Policy* policy = registry.lookupPolicy(targetNodeId);

    if (policy == nullptr) {
        return true;
    }

    bool allowed = policy->allows(remoteRequesterId);
    string ptype = policyTypeToString(policy->getType());

    //Populate the reason string for logging and transparency
    if (allowed) {
        reason = "by " + ptype + " policy";
    } else {
        reason = "by " + ptype + " policy";
    }

    return allowed;
}