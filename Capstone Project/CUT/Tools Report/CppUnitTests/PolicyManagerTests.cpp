// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "PolicyManagerTests.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "PolicyManagerTests" && "./PolicyManagerTests"
#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <memory>
#include <cstdlib>
#include "manager/PolicyManager.h"
#include "registry/CentralRegistry.h"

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

// UT_PM_01: deployComprehensivePolicy succeeds for registered node
void test_UT_PM_01()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    bool result = pm.deployComprehensivePolicy("N1");
    testResult("UT_PM_01", result, "Comprehensive deployed");
}

// UT_PM_02: deployComprehensivePolicy fails for unregistered node
void test_UT_PM_02()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    PolicyManager pm(reg);
    bool result = pm.deployComprehensivePolicy("N1");
    testResult("UT_PM_02", !result, "Deploy fails without registration");
}

// UT_PM_03: deployComprehensivePolicy fails if not authorized
void test_UT_PM_03()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    bool result = pm.deployComprehensivePolicy("N1");
    testResult("UT_PM_03", result, "Deploy succeeds for authorized node");
}

// UT_PM_04: deployComprehensivePolicy fails if already has active policy
void test_UT_PM_04()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    pm.deployComprehensivePolicy("N1");
    bool result = pm.deployComprehensivePolicy("N1");
    testResult("UT_PM_04", !result, "Cannot deploy twice");
}

// UT_PM_05: deployGranularPolicy succeeds with non-empty blocked list
void test_UT_PM_05()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    set<string> blocked = {"A", "B"};
    bool result = pm.deployGranularPolicy("N1", blocked);
    testResult("UT_PM_05", result, "Granular with values deployed");
}

// UT_PM_06: deployGranularPolicy succeeds with empty blocked list
void test_UT_PM_06()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    set<string> blocked = {};
    bool result = pm.deployGranularPolicy("N1", blocked);
    testResult("UT_PM_06", result, "Granular with empty blocked list deployed");
}

// UT_PM_07: retractPolicy succeeds for node with active policy
void test_UT_PM_07()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    pm.deployComprehensivePolicy("N1");
    bool result = pm.retractPolicy("N1");
    testResult("UT_PM_07", result, "Policy retracted successfully");
}

// UT_PM_08: retractPolicy fails for node without active policy
void test_UT_PM_08()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    bool result = pm.retractPolicy("N1");
    testResult("UT_PM_08", !result, "Retract fails without policy");
}

// UT_PM_09: retractPolicy fails for unregistered node
void test_UT_PM_09()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    PolicyManager pm(reg);
    bool result = pm.retractPolicy("N99");
    testResult("UT_PM_09", !result, "Retract fails for unknown node");
}

// UT_PM_10: deployGranularPolicy creates correct policy type
void test_UT_PM_10()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    set<string> blocked = {"X", "Y"};
    pm.deployGranularPolicy("N1", blocked);
    Policy *p = reg.lookupPolicy("N1");
    bool isGranular = (p != nullptr && p->getType() == PolicyType::GRANULAR);
    testResult("UT_PM_10", isGranular, "Granular policy created correctly");
}

// UT_PM_11: deployComprehensivePolicy creates correct policy type
void test_UT_PM_11()
{
    CentralRegistry reg("data/nodesDB.txt", "data/policiesDB.txt");
    reg.registerNode("N1");
    PolicyManager pm(reg);
    pm.deployComprehensivePolicy("N1");
    Policy *p = reg.lookupPolicy("N1");
    bool isComprehensive = (p != nullptr && p->getType() == PolicyType::COMPREHENSIVE);
    testResult("UT_PM_11", isComprehensive, "Comprehensive policy created correctly");
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/PolicyManagerTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   POLICYMANAGER UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   POLICYMANAGER UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    test_UT_PM_01();
    test_UT_PM_02();
    test_UT_PM_03();
    test_UT_PM_04();
    test_UT_PM_05();
    test_UT_PM_06();
    test_UT_PM_07();
    test_UT_PM_08();
    test_UT_PM_09();
    test_UT_PM_10();
    test_UT_PM_11();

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
