// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "RegistryTests.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "RegistryTests" && "./RegistryTests"
#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <memory>
#include <cstdlib>
#include "registry/CentralRegistry.h"
#include "policy/ComprehensivePolicy.h"
#include "policy/GranularPolicy.h"

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;

void testResult(const string &testName, bool condition, const string &details = "")
{
    string message;
    if (condition)
    {
        message = "PASS: " + testName;
        if (!details.empty())
            message += " (" + details + ")";
        passCount++;
    }
    else
    {
        message = "FAIL: " + testName;
        if (!details.empty())
            message += " (" + details + ")";
        failCount++;
    }
    cout << message << endl;
    if (logFile.is_open())
        logFile << message << endl;
}

// UT_REG_01: registerNode successfully
void test_UT_REG_01()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    bool result = reg.registerNode("N1");
    testResult("UT_REG_01", result, "Node N1 registered");
}

// UT_REG_02: registerNode duplicate fails
void test_UT_REG_02()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool result = reg.registerNode("N1");
    testResult("UT_REG_02", !result, "Duplicate registration rejected");
}

// UT_REG_03: registerNode empty nodeId fails
void test_UT_REG_03()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    bool result = reg.registerNode("");
    testResult("UT_REG_03", !result, "Empty nodeId rejected");
}

// UT_REG_04: isAuthorized returns true for registered node (default)
void test_UT_REG_04()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool result = reg.isAuthorized("N1");
    testResult("UT_REG_04", result, "Registered node authorized by default");
}

// UT_REG_05: isAuthorized returns false for unknown node
void test_UT_REG_05()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    bool result = reg.isAuthorized("UNKNOWN");
    testResult("UT_REG_05", !result, "Unknown node not authorized");
}

// UT_REG_06: isRegistered returns true after registration
void test_UT_REG_06()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool result = reg.isRegistered("N1");
    testResult("UT_REG_06", result, "Registered node found");
}

// UT_REG_07: isRegistered returns false for unregistered
void test_UT_REG_07()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    bool result = reg.isRegistered("N2");
    testResult("UT_REG_07", !result, "Unregistered node not found");
}

// UT_REG_08: deployPolicy succeeds with ComprehensivePolicy
void test_UT_REG_08()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto policy = make_unique<ComprehensivePolicy>();
    bool result = reg.deployPolicy("N1", move(policy));
    testResult("UT_REG_08", result, "ComprehensivePolicy deployed");
}

// UT_REG_09: deployPolicy succeeds with GranularPolicy
void test_UT_REG_09()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    set<string> blocked = {"A", "B"};
    auto policy = make_unique<GranularPolicy>(blocked);
    bool result = reg.deployPolicy("N1", move(policy));
    testResult("UT_REG_09", result, "GranularPolicy deployed");
}

// UT_REG_10: deployPolicy fails for unregistered node
void test_UT_REG_10()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    auto policy = make_unique<ComprehensivePolicy>();
    bool result = reg.deployPolicy("N99", move(policy));
    testResult("UT_REG_10", !result, "Deploy fails for unregistered node");
}

// UT_REG_11: deployPolicy fails if already has active policy
void test_UT_REG_11()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto p1 = make_unique<ComprehensivePolicy>();
    auto p2 = make_unique<ComprehensivePolicy>();
    reg.deployPolicy("N1", move(p1));
    bool result = reg.deployPolicy("N1", move(p2));
    testResult("UT_REG_11", !result, "Cannot deploy twice (already active)");
}

// UT_REG_12: hasActivePolicy returns false after registration
void test_UT_REG_12()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool result = reg.hasActivePolicy("N1");
    testResult("UT_REG_12", !result, "No policy initially");
}

// UT_REG_13: hasActivePolicy returns true after deployment
void test_UT_REG_13()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto policy = make_unique<ComprehensivePolicy>();
    reg.deployPolicy("N1", move(policy));
    bool result = reg.hasActivePolicy("N1");
    testResult("UT_REG_13", result, "Policy active after deploy");
}

// UT_REG_14: lookupPolicy returns nullptr when no policy
void test_UT_REG_14()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    Policy *result = reg.lookupPolicy("N1");
    testResult("UT_REG_14", result == nullptr, "nullptr for no policy");
}

// UT_REG_15: lookupPolicy returns valid policy after deployment
void test_UT_REG_15()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto policy = make_unique<ComprehensivePolicy>();
    reg.deployPolicy("N1", move(policy));
    Policy *result = reg.lookupPolicy("N1");
    bool isValidComprehensive = (result != nullptr && result->getType() == PolicyType::COMPREHENSIVE);
    testResult("UT_REG_15", isValidComprehensive, "Valid policy retrieved");
}

// UT_REG_16: getPolicyStatusString returns COMPREHENSIVE
void test_UT_REG_16()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto policy = make_unique<ComprehensivePolicy>();
    reg.deployPolicy("N1", move(policy));
    string result = reg.getPolicyStatusString("N1");
    bool hasComprehensive = (result.find("COMPREHENSIVE") != string::npos);
    testResult("UT_REG_16", hasComprehensive, "Status contains COMPREHENSIVE");
}

// UT_REG_17: getPolicyStatusString returns GRANULAR
void test_UT_REG_17()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N2");
    set<string> blocked = {"A", "B"};
    auto policy = make_unique<GranularPolicy>(blocked);
    reg.deployPolicy("N2", move(policy));
    string result = reg.getPolicyStatusString("N2");
    bool hasGranular = (result.find("GRANULAR") != string::npos);
    testResult("UT_REG_17", hasGranular, "Status contains GRANULAR");
}

// UT_REG_18: retractPolicy succeeds with active policy
void test_UT_REG_18()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    auto policy = make_unique<ComprehensivePolicy>();
    reg.deployPolicy("N1", move(policy));
    bool result = reg.retractPolicy("N1");
    testResult("UT_REG_18", result, "Policy retracted successfully");
}

// UT_REG_19: retractPolicy fails for unregistered node
void test_UT_REG_19()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    bool result = reg.retractPolicy("N99");
    testResult("UT_REG_19", !result, "Retract fails for unknown node");
}

// UT_REG_20: retractPolicy fails without active policy
void test_UT_REG_20()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool result = reg.retractPolicy("N1");
    testResult("UT_REG_20", !result, "Retract fails without active policy");
}

// UT_REG_21: persistNode and persistPolicy persistence
void test_UT_REG_21()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    bool persist_node = reg.persistNode("N1");
    testResult("UT_REG_21", persist_node, "Node persistence called");
}

// UT_REG_22: multiple nodes with different policies can coexist
void test_UT_REG_22()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    reg.registerNode("N2");

    auto p1 = make_unique<ComprehensivePolicy>();
    set<string> blocked = {"A"};
    auto p2 = make_unique<GranularPolicy>(blocked);

    bool deploy1 = reg.deployPolicy("N1", move(p1));
    bool deploy2 = reg.deployPolicy("N2", move(p2));

    Policy *lookup1 = reg.lookupPolicy("N1");
    Policy *lookup2 = reg.lookupPolicy("N2");

    bool different = (lookup1 != nullptr && lookup2 != nullptr &&
                      lookup1->getType() != lookup2->getType());
    testResult("UT_REG_22", deploy1 && deploy2 && different, "Multiple policies coexist");
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/RegistryTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   REGISTRY UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   REGISTRY UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    test_UT_REG_01();
    test_UT_REG_02();
    test_UT_REG_03();
    test_UT_REG_04();
    test_UT_REG_05();
    test_UT_REG_06();
    test_UT_REG_07();
    test_UT_REG_08();
    test_UT_REG_09();
    test_UT_REG_10();
    test_UT_REG_11();
    test_UT_REG_12();
    test_UT_REG_13();
    test_UT_REG_14();
    test_UT_REG_15();
    test_UT_REG_16();
    test_UT_REG_17();
    test_UT_REG_18();
    test_UT_REG_19();
    test_UT_REG_20();
    test_UT_REG_21();
    test_UT_REG_22();

    cout << "\n"
         << header << endl;
    cout << "TEST SUMMARY" << endl;
    cout << header << endl;
    cout << "Passed: " << passCount << " / " << (passCount + failCount) << endl;
    cout << "Failed: " << failCount << " / " << (passCount + failCount) << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "TEST SUMMARY" << endl;
        logFile << header << endl;
        logFile << "Passed: " << passCount << " / " << (passCount + failCount) << endl;
        logFile << "Failed: " << failCount << " / " << (passCount + failCount) << endl;
        logFile << header << "\n"
                << endl;
        logFile.close();
    }

    return failCount == 0 ? 0 : 1;
}
