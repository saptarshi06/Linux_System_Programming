#ifndef GRANULARPOLICY_H
#define GRANULARPOLICY_H

#include <Policy.h>
#include <set>
#include <algorithm>

class GranularPolicy : public Policy {
private:
    std::set<std::string> blockedIds;

public:
    GranularPolicy(const std::set<std::string>& ids) : blockedIds(ids) {}

    bool allows(const std::string& remoteId) const override {
        // allow if remoteId NOT in blocked list
        return std::find(blockedIds.begin(), blockedIds.end(), remoteId) == blockedIds.end();
    }

    PolicyType getType() const override {
        return PolicyType::GRANULAR;
    }

    // extra helper (useful for saving to file)
    const std::set<std::string>& getBlockedIds() const {
        return blockedIds;
    }
};

#endif