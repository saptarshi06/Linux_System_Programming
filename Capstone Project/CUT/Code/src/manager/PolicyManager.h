#ifndef POLICYMANAGER_H
#define POLICYMANAGER_H

#include <string>
#include <set>

#include <registry/CentralRegistry.h>

class PolicyManager {
private:
    CentralRegistry& registry;

public:
    PolicyManager(CentralRegistry& reg);

    bool deployComprehensivePolicy(const std::string& nodeId);
    bool deployGranularPolicy(const std::string& nodeId,
                              const std::set<std::string>& blockedIds);

    bool retractPolicy(const std::string& nodeId);
};

#endif