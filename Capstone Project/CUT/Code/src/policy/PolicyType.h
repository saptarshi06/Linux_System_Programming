#ifndef POLICYTYPE_H
#define POLICYTYPE_H

#include <string>

enum class PolicyType {
    COMPREHENSIVE,
    GRANULAR
};

inline std::string policyTypeToString(PolicyType type) {
    switch (type) {
        case PolicyType::COMPREHENSIVE: return "COMPREHENSIVE";
        case PolicyType::GRANULAR: return "GRANULAR";
    }
    return "UNKNOWN";
}

#endif