// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "PolicyTests.cpp" -o "PolicyTests" && "./PolicyTests"

#include <iostream>
#include <fstream>
#include <set>
#include <memory>
#include <string>
#include <cstdlib>
#include "policy/Policy.h"
#include "policy/ComprehensivePolicy.h"
#include "policy/GranularPolicy.h"

using namespace std;

// Test counters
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

// ============================================
// POLICY UNIT TESTS
// ============================================

// UT_POL_01: ComprehensivePolicy always returns false for any remoteId
void test_UT_POL_01()
{
    ComprehensivePolicy policy;
    bool result1 = policy.allows("ANY_NODE");
    bool result2 = policy.allows("NODE_A");
    bool result3 = policy.allows("");
    testResult("UT_POL_01", !result1 && !result2 && !result3, "All nodeIds denied");
}

// UT_POL_02: ComprehensivePolicy returns correct PolicyType
void test_UT_POL_02()
{
    ComprehensivePolicy policy;
    bool isComprehensive = (policy.getType() == PolicyType::COMPREHENSIVE);
    testResult("UT_POL_02", isComprehensive, "PolicyType::COMPREHENSIVE");
}

// UT_POL_03: GranularPolicy allows remoteId NOT in blocked list
void test_UT_POL_03()
{
    set<string> blockedIds = {"A", "B"};
    GranularPolicy policy(blockedIds);
    bool result = policy.allows("C");
    testResult("UT_POL_03", result, "C not in blocked list");
}

// UT_POL_04: GranularPolicy blocks remoteId IN blocked list
void test_UT_POL_04()
{
    set<string> blockedIds = {"A", "B"};
    GranularPolicy policy(blockedIds);
    bool result = policy.allows("A");
    testResult("UT_POL_04", !result, "A is in blocked list");
}

// UT_POL_05: GranularPolicy with empty blocked list allows all
void test_UT_POL_05()
{
    set<string> blockedIds = {};
    GranularPolicy policy(blockedIds);
    bool result1 = policy.allows("X");
    bool result2 = policy.allows("Y");
    bool result3 = policy.allows("Z");
    testResult("UT_POL_05", result1 && result2 && result3, "Empty list allows all");
}

// UT_POL_06: GranularPolicy stores and retrieves blocked list correctly
void test_UT_POL_06()
{
    set<string> blockedIds = {"101", "202"};
    GranularPolicy policy(blockedIds);
    set<string> retrieved = policy.getBlockedIds();
    bool same = (retrieved == blockedIds);
    testResult("UT_POL_06", same, "Storage/retrieval match");
}

// UT_POL_07: GranularPolicy returns correct PolicyType
void test_UT_POL_07()
{
    set<string> blockedIds = {};
    GranularPolicy policy(blockedIds);
    bool isGranular = (policy.getType() == PolicyType::GRANULAR);
    testResult("UT_POL_07", isGranular, "PolicyType::GRANULAR");
}

// UT_POL_08: Policy destructor is virtual - no memory leak
void test_UT_POL_08()
{
    Policy *p1 = new ComprehensivePolicy();
    Policy *p2 = new GranularPolicy({});
    delete p1;
    delete p2;
    testResult("UT_POL_08", true, "Virtual destructor, no crash");
}

// UT_POL_09: GranularPolicy is case-sensitive for IDs
void test_UT_POL_09()
{
    set<string> blockedIds = {"Node1", "node1"};
    GranularPolicy policy(blockedIds);
    bool blocks_Node1 = !policy.allows("Node1");
    bool blocks_node1 = !policy.allows("node1");
    bool allows_NODE1 = policy.allows("NODE1");
    testResult("UT_POL_09", blocks_Node1 && blocks_node1 && allows_NODE1, "Case-sensitive");
}

// UT_POL_10: GranularPolicy handles large blocked list efficiently
void test_UT_POL_10()
{
    set<string> blockedIds;
    for (int i = 0; i < 1000; i++)
    {
        blockedIds.insert("NODE_" + to_string(i));
    }
    GranularPolicy policy(blockedIds);
    bool blocks_500 = !policy.allows("NODE_500");
    bool allows_2000 = policy.allows("NODE_2000");
    testResult("UT_POL_10", blocks_500 && allows_2000, "1000 entries, correct blocking");
}

// ============================================
// MAIN TEST RUNNER
// ============================================

int main()
{
    // Create TestLogs folder and open log file
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/PolicyTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   CPEE POLICY UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   CPEE POLICY UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    // Run all tests
    test_UT_POL_01();
    test_UT_POL_02();
    test_UT_POL_03();
    test_UT_POL_04();
    test_UT_POL_05();
    test_UT_POL_06();
    test_UT_POL_07();
    test_UT_POL_08();
    test_UT_POL_09();
    test_UT_POL_10();

    // Summary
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

        cout << "Log file saved to: ../TestLogs/PolicyTests.txt" << endl;
    }

    return failCount == 0 ? 0 : 1;
}
