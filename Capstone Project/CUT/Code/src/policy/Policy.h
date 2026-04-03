#ifndef POLICY_H
#define POLICY_H

#include <string>
#include <PolicyType.h>

class Policy {
public:
    virtual ~Policy() {}

    // return true if the remoteId is allowed
    virtual bool allows(const std::string& remoteId) const = 0;

    // return policy type
    virtual PolicyType getType() const = 0;
};

#endif