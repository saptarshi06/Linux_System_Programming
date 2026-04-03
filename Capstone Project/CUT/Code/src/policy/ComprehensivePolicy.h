#ifndef COMPREHENSIVEPOLICY_H
#define COMPREHENSIVEPOLICY_H

#include <Policy.h>

class ComprehensivePolicy : public Policy {
public:
    bool allows(const std::string& remoteId) const override {
        (void)remoteId;
        // comprehensive policy blocks ALL incoming session requests
        return false;
    }

    PolicyType getType() const override {
        return PolicyType::COMPREHENSIVE;
    }
};

#endif