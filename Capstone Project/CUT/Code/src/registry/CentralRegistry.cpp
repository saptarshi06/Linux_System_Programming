#include <CentralRegistry.h>
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;

// -------- helper: trim --------
static string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace((unsigned char)s[start])) start++;

    size_t end = s.size();
    while (end > start && isspace((unsigned char)s[end - 1])) end--;

    return s.substr(start, end - start);
}

// -------- helper: split by comma --------
static set<string> splitComma(const string& s) {
    set<string> out;
    string item;
    stringstream ss(s);

    while (getline(ss, item, ',')) {
        item = trim(item);
        if (!item.empty()) out.insert(item);
    }
    return out;
}

// -------- helper: join by comma --------
static string joinComma(const set<string>& v) {
    string out;
    bool first = true;

    for (const auto& elm: v){
        if (!first) out += ",";
        out += elm;
        first = false;
    }
    return out;
}

CentralRegistry::CentralRegistry(const string& nodesDBPath,
                                 const string& policiesDBPath)
    : nodesDB(nodesDBPath), policiesDB(policiesDBPath) {}

// ---------------------------
// DB Loading
// ---------------------------
bool CentralRegistry::loadNodesDB() {
    ifstream in(nodesDB);
    if (!in.is_open()) {
        // If file not found, create empty file
        ofstream create(nodesDB);
        return create.is_open();
    }

    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        // register node in memory
        if (nodeStates.find(line) == nodeStates.end()) {
            nodeStates[line] = NodeState{};
        }
    }

    return true;
}

bool CentralRegistry::loadPoliciesDB() {
    ifstream in(policiesDB);
    if (!in.is_open()) {
        // If file not found, create empty file
        ofstream create(policiesDB);
        return create.is_open();
    }

    string line;
    while (getline(in, line)) {
        line = trim(line);
        if (line.empty()) continue;

        // Format:
        // 101 COMPREHENSIVE
        // 102 GRANULAR 101,103

        stringstream ss(line);
        string nodeId, type;
        ss >> nodeId >> type;

        if (nodeId.empty() || type.empty()) continue;

        // only load if node exists
        if (!isRegistered(nodeId)) {
            nodeStates[nodeId] = NodeState{};
        }

        if (type == "COMPREHENSIVE") {
            nodeStates[nodeId].activePolicy = make_unique<ComprehensivePolicy>();
        }
        else if (type == "GRANULAR") {
            string list;
            ss >> list; // comma separated
            set<string> blocked = splitComma(list);
            nodeStates[nodeId].activePolicy = make_unique<GranularPolicy>(blocked);
        }
    }

    return true;
}

// ---------------------------
// Node checks
// ---------------------------
bool CentralRegistry::isRegistered(const string& nodeId) const {
    return nodeStates.find(nodeId) != nodeStates.end();
}

bool CentralRegistry::isAuthorized(const string& nodeId) const {
    auto it = nodeStates.find(nodeId);
    if (it == nodeStates.end()) return false;
    return it->second.authorized;
}

// ---------------------------
// Registration
// ---------------------------
bool CentralRegistry::registerNode(const string& nodeId) {
    if (nodeId.empty()) return false;

    if (isRegistered(nodeId)) {
        return false; // duplicate
    }

    nodeStates[nodeId] = NodeState{};

    // persist to nodesDB
    return persistNode(nodeId);
}

bool CentralRegistry::persistNode(const string& nodeId) {
    ofstream out(nodesDB, ios::app);
    if (!out.is_open()) return false;

    out << nodeId << "\n";
    return true;
}

// ---------------------------
// Policy checks
// ---------------------------
bool CentralRegistry::hasActivePolicy(const string& nodeId) const {
    auto it = nodeStates.find(nodeId);
    if (it == nodeStates.end()) return false;
    return it->second.activePolicy != nullptr;
}

Policy* CentralRegistry::lookupPolicy(const string& nodeId) {
    auto it = nodeStates.find(nodeId);
    if (it == nodeStates.end()) return nullptr;
    return it->second.activePolicy.get();
}

// ---------------------------
// Policy operations
// ---------------------------
bool CentralRegistry::deployPolicy(const string& nodeId, unique_ptr<Policy> policy) {
    if (!isRegistered(nodeId)) return false;
    if (!policy) return false;

    // Prevent redundant deployment
    if (hasActivePolicy(nodeId)) return false;

    nodeStates[nodeId].activePolicy = std::move(policy);

    // persist into policiesDB
    return persistPolicy(nodeId);
}

bool CentralRegistry::retractPolicy(const string& nodeId) {
    if (!isRegistered(nodeId)) return false;
    if (!hasActivePolicy(nodeId)) return false;

    nodeStates[nodeId].activePolicy.reset();

    // remove from policiesDB
    return removePolicy(nodeId);
}

// ---------------------------
// Persistence for policiesDB
// ---------------------------
bool CentralRegistry::persistPolicy(const string& nodeId) {
    if (!isRegistered(nodeId)) return false;
    if (!hasActivePolicy(nodeId)) return false;

    // Rewrite full file to avoid duplicates (safe and simple)
    ofstream out(policiesDB, ios::trunc);
    if (!out.is_open()) return false;

    for (auto& pair : nodeStates) {
        const string& id = pair.first;
        const NodeState& st = pair.second;

        if (!st.activePolicy) continue;

        PolicyType t = st.activePolicy->getType();

        if (t == PolicyType::COMPREHENSIVE) {
            out << id << " COMPREHENSIVE\n";
        }
        else if (t == PolicyType::GRANULAR) {
            // Downcast safely to read blocked list
            const GranularPolicy* gp = dynamic_cast<const GranularPolicy*>(st.activePolicy.get());
            if (gp) {
                out << id << " GRANULAR " << joinComma(gp->getBlockedIds()) << "\n";
            } else {
                // fallback
                out << id << " GRANULAR\n";
            }
        }
    }

    return true;
}

bool CentralRegistry::removePolicy(const string&) {
    // easiest: rewrite full policiesDB based on memory
    ofstream out(policiesDB, ios::trunc);
    if (!out.is_open()) return false;

    for (auto& pair : nodeStates) {
        const string& id = pair.first;
        const NodeState& st = pair.second;

        if (!st.activePolicy) continue;

        PolicyType t = st.activePolicy->getType();

        if (t == PolicyType::COMPREHENSIVE) {
            out << id << " COMPREHENSIVE\n";
        }
        else if (t == PolicyType::GRANULAR) {
            const GranularPolicy* gp = dynamic_cast<const GranularPolicy*>(st.activePolicy.get());
            if (gp) {
                out << id << " GRANULAR " << joinComma(gp->getBlockedIds()) << "\n";
            } else {
                out << id << " GRANULAR\n";
            }
        }
    }

    return true;
}

// ---------------------------
// STATUS helper
// ---------------------------
string CentralRegistry::getPolicyStatusString(const string& nodeId) const {
    auto it = nodeStates.find(nodeId);
    if (it == nodeStates.end()) return "ERROR Not registered";

    if (!it->second.activePolicy) return "STATUS NONE";

    PolicyType t = it->second.activePolicy->getType();
    if (t == PolicyType::COMPREHENSIVE) return "STATUS COMPREHENSIVE";

    if (t == PolicyType::GRANULAR) {
        const GranularPolicy* gp = dynamic_cast<const GranularPolicy*>(it->second.activePolicy.get());
        if (!gp) return "STATUS GRANULAR";

        return "STATUS GRANULAR " + joinComma(gp->getBlockedIds());
    }

    return "STATUS NONE";
}