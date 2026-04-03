// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "CentralControllerTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "CentralControllerTests" && "./CentralControllerTests"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include "controller/CentralController.h"

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;
int fileCounter = 0;

struct TestPaths
{
    string nodes;
    string policies;
    string logs;
};

TestPaths makePaths(const string &tag)
{
    fileCounter++;
    string base = "./tmp_" + tag + "_" + to_string(fileCounter);
    return {base + "_nodes.txt", base + "_policies.txt", base + "_controller.log"};
}

void cleanup(const TestPaths &p)
{
    remove(p.nodes.c_str());
    remove(p.policies.c_str());
    remove(p.logs.c_str());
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

// UT_CC_01: REGISTER returns success for new node
void test_UT_CC_01()
{
    TestPaths p = makePaths("cc01");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    string out = c.handleMessage("REGISTER N1");
    testResult("UT_CC_01", out == "REGISTERED N1\n", "handleRegister valid node");
    cleanup(p);
}

// UT_CC_02: duplicate REGISTER request returns error
void test_UT_CC_02()
{
    TestPaths p = makePaths("cc02");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("REGISTER N1");
    testResult("UT_CC_02", out == "ERROR Duplicate nodeId\n", "duplicate register rejected");
    cleanup(p);
}

// UT_CC_03: REGISTER without nodeId returns missing parameter error
void test_UT_CC_03()
{
    TestPaths p = makePaths("cc03");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    string out = c.handleMessage("REGISTER");
    testResult("UT_CC_03", out == "ERROR Missing nodeId\n", "empty nodeId rejected");
    cleanup(p);
}

// UT_CC_04: CHECK returns OK for registered node
void test_UT_CC_04()
{
    TestPaths p = makePaths("cc04");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("CHECK N1");
    testResult("UT_CC_04", out == "OK\n", "CHECK registered/authorized");
    cleanup(p);
}

// UT_CC_05: CHECK returns NOT_REGISTERED for unknown node
void test_UT_CC_05()
{
    TestPaths p = makePaths("cc05");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    string out = c.handleMessage("CHECK UNKNOWN");
    testResult("UT_CC_05", out == "NOT_REGISTERED\n", "CHECK unknown node");
    cleanup(p);
}

// UT_CC_06: DEPLOY COMPREHENSIVE succeeds for registered node
void test_UT_CC_06()
{
    TestPaths p = makePaths("cc07");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    testResult("UT_CC_06", out == "DEPLOYED COMPREHENSIVE\n", "deploy comprehensive success");
    cleanup(p);
}

// UT_CC_07: DEPLOY GRANULAR succeeds with blocked list
void test_UT_CC_07()
{
    TestPaths p = makePaths("cc08");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("DEPLOY N1 GRANULAR A,B");
    testResult("UT_CC_07", out == "DEPLOYED GRANULAR\n", "deploy granular success");
    cleanup(p);
}

// UT_CC_08: DEPLOY fails for unregistered target node
void test_UT_CC_08()
{
    TestPaths p = makePaths("cc09");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    string out = c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    testResult("UT_CC_08", out == "ERROR Not registered\n", "deploy unregistered node");
    cleanup(p);
}

// UT_CC_09: DEPLOY GRANULAR without list returns error
void test_UT_CC_09()
{
    TestPaths p = makePaths("cc12");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("DEPLOY N1 GRANULAR");
    testResult("UT_CC_09", out == "ERROR Missing blocked list\n", "granular missing list");
    cleanup(p);
}

// UT_CC_10: RETRACT succeeds once and fails when no active policy remains
void test_UT_CC_10()
{
    TestPaths p = makePaths("cc14");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    string okOut = c.handleMessage("RETRACT N1");
    string failOut = c.handleMessage("RETRACT N1");
    bool ok = (okOut == "RETRACTED\n" && failOut == "ERROR No active policy\n");
    testResult("UT_CC_10", ok, "retract success then no active policy");
    cleanup(p);
}

// UT_CC_11: STATUS transitions from NONE to COMPREHENSIVE after deploy
void test_UT_CC_11()
{
    TestPaths p = makePaths("cc17");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string s1 = c.handleMessage("STATUS N1");
    c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    string s2 = c.handleMessage("STATUS N1");
    bool ok = (s1 == "STATUS NONE\n" && s2 == "STATUS COMPREHENSIVE\n");
    testResult("UT_CC_11", ok, "status none then comprehensive");
    cleanup(p);
}

// UT_CC_12: SESSION_REQUEST returns connected, rejected, and self-reject outcomes
void test_UT_CC_12()
{
    TestPaths p = makePaths("cc19");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    c.handleMessage("REGISTER N1");
    c.handleMessage("REGISTER R1");

    string connected = c.handleMessage("SESSION_REQUEST R1 N1");
    c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    string rejected = c.handleMessage("SESSION_REQUEST R1 N1");
    string self = c.handleMessage("SESSION_REQUEST N1 N1");

    bool okConnected = connected.rfind("CONNECTED", 0) == 0;
    bool okRejected = rejected.rfind("REJECTED", 0) == 0;
    bool okSelf = self == "REJECTED Self Connection not allowed\n";

    testResult("UT_CC_12", okConnected && okRejected && okSelf, "session request outcomes");
    cleanup(p);
}

// UT_CC_13: unknown command returns expected error
void test_UT_CC_13()
{
    TestPaths p = makePaths("cc22");
    CentralController c(p.nodes, p.policies, p.logs);
    c.initialize();
    string out = c.handleMessage("HELLO");
    testResult("UT_CC_13", out == "ERROR Unknown command\n", "unknown command handled");
    cleanup(p);
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/CentralControllerTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   CENTRALCONTROLLER UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   CENTRALCONTROLLER UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    test_UT_CC_01();
    test_UT_CC_02();
    test_UT_CC_03();
    test_UT_CC_04();
    test_UT_CC_05();
    test_UT_CC_06();
    test_UT_CC_07();
    test_UT_CC_08();
    test_UT_CC_09();
    test_UT_CC_10();
    test_UT_CC_11();
    test_UT_CC_12();
    test_UT_CC_13();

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
