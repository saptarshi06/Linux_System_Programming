#ifndef ENFORCEMENTENGINE_H
#define ENFORCEMENTENGINE_H

#include <string>
#include <registry/CentralRegistry.h>

class EnforcementEngine {
public:
    // Returns true if allowed, false if rejected
    bool checkSession(CentralRegistry& registry,
                      const std::string& targetNodeId,
                      const std::string& remoteRequesterId,
                      std::string& reason);
};

#endif