// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "EnforcementEngineTests.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/StringUtil.cpp" -o "EnforcementEngineTests" && "./EnforcementEngineTests"
#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <memory>
#include <cstdlib>
#include <cstdio>
#include "engine/EnforcementEngine.h"
#include "registry/CentralRegistry.h"
#include "policy/ComprehensivePolicy.h"
#include "policy/GranularPolicy.h"

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;
int fileCounter = 0;

struct TestPaths
{
    string nodes;
    string policies;
};

TestPaths makePaths(const string &tag)
{
    fileCounter++;
    string base = "./tmp_" + tag + "_" + to_string(fileCounter);
    return {base + "_nodes.txt", base + "_policies.txt"};
}

void cleanup(const TestPaths &p)
{
    remove(p.nodes.c_str());
    remove(p.policies.c_str());
}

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

// UT_ENE_01: session allowed when no active policy exists
void test_UT_ENE_01()
{
    TestPaths p = makePaths("ene01");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");
    reg.registerNode("R1");

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "T1", "R1", reason);

    testResult("UT_ENE_01", ok, "No policy -> session allowed");
    cleanup(p);
}

// UT_ENE_02: unknown target node is rejected
void test_UT_ENE_02()
{
    TestPaths p = makePaths("ene02");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("R1");

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "UNKNOWN", "R1", reason);

    testResult("UT_ENE_02", !ok && reason == "Target not registered", "Unknown target rejected");
    cleanup(p);
}

// UT_ENE_03: unknown requester node is rejected
void test_UT_ENE_03()
{
    TestPaths p = makePaths("ene03");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "T1", "UNKNOWN", reason);

    testResult("UT_ENE_03", !ok && reason == "Requester not registered", "Unknown requester rejected");
    cleanup(p);
}

// UT_ENE_04: comprehensive policy blocks all session requests
void test_UT_ENE_04()
{
    TestPaths p = makePaths("ene06");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");
    reg.registerNode("R1");
    reg.deployPolicy("T1", make_unique<ComprehensivePolicy>());

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "T1", "R1", reason);

    bool goodReason = reason.find("COMPREHENSIVE") != string::npos;
    testResult("UT_ENE_04", !ok && goodReason, "Comprehensive blocks all");
    cleanup(p);
}

// UT_ENE_05: granular policy allows requester not in blocked set
void test_UT_ENE_05()
{
    TestPaths p = makePaths("ene07");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");
    reg.registerNode("C");
    set<string> blocked = {"A", "B"};
    reg.deployPolicy("T1", make_unique<GranularPolicy>(blocked));

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "T1", "C", reason);

    bool goodReason = reason.find("GRANULAR") != string::npos;
    testResult("UT_ENE_05", ok && goodReason, "Granular allows non-blocked requester");
    cleanup(p);
}

// UT_ENE_06: granular policy rejects requester present in blocked set
void test_UT_ENE_06()
{
    TestPaths p = makePaths("ene08");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");
    reg.registerNode("A");
    set<string> blocked = {"A", "B"};
    reg.deployPolicy("T1", make_unique<GranularPolicy>(blocked));

    EnforcementEngine eng;
    string reason;
    bool ok = eng.checkSession(reg, "T1", "A", reason);

    bool goodReason = reason.find("GRANULAR") != string::npos;
    testResult("UT_ENE_06", !ok && goodReason, "Granular blocks listed requester");
    cleanup(p);
}

// UT_ENE_07: checkSession does not mutate registry policy state
void test_UT_ENE_07()
{
    TestPaths p = makePaths("ene10");
    CentralRegistry reg(p.nodes, p.policies);
    reg.registerNode("T1");
    reg.registerNode("R1");

    string before = reg.getPolicyStatusString("T1");

    EnforcementEngine eng;
    string reason;
    eng.checkSession(reg, "T1", "R1", reason);

    string after = reg.getPolicyStatusString("T1");
    testResult("UT_ENE_07", before == after, "Engine does not modify registry state");
    cleanup(p);
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/EnforcementEngineTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   ENFORCEMENTENGINE UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   ENFORCEMENTENGINE UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    test_UT_ENE_01();
    test_UT_ENE_02();
    test_UT_ENE_03();
    test_UT_ENE_04();
    test_UT_ENE_05();
    test_UT_ENE_06();
    test_UT_ENE_07();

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
