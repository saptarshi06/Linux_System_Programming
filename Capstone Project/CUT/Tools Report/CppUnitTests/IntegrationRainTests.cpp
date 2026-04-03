// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "IntegrationRainTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "IntegrationRainTests" && "./IntegrationRainTests"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include "controller/CentralController.h"

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;
int fileCounter = 0;

struct Paths
{
    string n;
    string p;
    string l;
};

Paths makePaths(const string &tag)
{
    fileCounter++;
    string base = "./tmp_rain_" + tag + "_" + to_string(fileCounter);
    return {base + "_nodes.txt", base + "_policies.txt", base + ".log"};
}

void cleanup(const Paths &x)
{
    remove(x.n.c_str());
    remove(x.p.c_str());
    remove(x.l.c_str());
}

void testResult(const string &name, bool ok, const string &details = "")
{
    string m = (ok ? "PASS: " : "FAIL: ") + name;
    if (!details.empty())
        m += " (" + details + ")";
    if (ok)
        passCount++;
    else
        failCount++;
    cout << m << endl;
    if (logFile.is_open())
        logFile << m << endl;
}

// IT_RAIN_01: duplicate registration is rejected in controller flow
void test_IT_RAIN_01()
{
    Paths x = makePaths("01");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("REGISTER N1");
    testResult("IT_RAIN_01", out == "ERROR Duplicate nodeId\n", "duplicate register rejected");
    cleanup(x);
}

// IT_RAIN_02: deployment attempt before registration returns error
void test_IT_RAIN_02()
{
    Paths x = makePaths("02");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    string out = c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    testResult("IT_RAIN_02", out == "ERROR Not registered\n", "deploy before register");
    cleanup(x);
}

// IT_RAIN_03: retract without active policy returns error
void test_IT_RAIN_03()
{
    Paths x = makePaths("03");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("RETRACT N1");
    testResult("IT_RAIN_03", out == "ERROR No active policy\n", "retract without policy");
    cleanup(x);
}

// IT_RAIN_04: session request to unknown target is rejected
void test_IT_RAIN_04()
{
    Paths x = makePaths("04");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("SESSION_REQUEST N1 UNKNOWN");
    testResult("IT_RAIN_04", out == "REJECTED Target not registered\n", "toId unknown rejected");
    cleanup(x);
}

// IT_RAIN_05: session request from unknown requester is rejected
void test_IT_RAIN_05()
{
    Paths x = makePaths("05");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("SESSION_REQUEST UNKNOWN N1");
    testResult("IT_RAIN_05", out == "REJECTED Requester not registered\n", "fromId unknown rejected");
    cleanup(x);
}

// IT_RAIN_06: malformed REGISTER command with missing parameter is handled
void test_IT_RAIN_06()
{
    Paths x = makePaths("06");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    string out = c.handleMessage("REGISTER");
    testResult("IT_RAIN_06", out == "ERROR Missing nodeId\n", "malformed missing parameter");
    cleanup(x);
}

// IT_RAIN_07: command parser tolerates trailing spaces in REGISTER
void test_IT_RAIN_07()
{
    Paths x = makePaths("07");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    string out = c.handleMessage("REGISTER N1 ");
    testResult("IT_RAIN_07", out == "REGISTERED N1\n", "extra spaces parsed");
    cleanup(x);
}

// IT_RAIN_08: second deploy is rejected when policy is already active
void test_IT_RAIN_08()
{
    Paths x = makePaths("08");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    string out = c.handleMessage("DEPLOY N1 COMPREHENSIVE");
    testResult("IT_RAIN_08", out == "ERROR Already active policy\n", "second deploy rejected");
    cleanup(x);
}

// IT_RAIN_09: granular deploy without blocked list returns error
void test_IT_RAIN_09()
{
    Paths x = makePaths("09");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER N1");
    string out = c.handleMessage("DEPLOY N1 GRANULAR");
    testResult("IT_RAIN_09", out == "ERROR Missing blocked list\n", "granular missing list");
    cleanup(x);
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/IntegrationRainTests.txt", ios::app);

    string h(50, '=');
    cout << "\n"
         << h << "\n   INTEGRATION RAIN TESTS\n"
         << h << "\n\n";
    if (logFile.is_open())
        logFile << "\n"
                << h << "\n   INTEGRATION RAIN TESTS\n"
                << h << "\n\n";

    test_IT_RAIN_01();
    test_IT_RAIN_02();
    test_IT_RAIN_03();
    test_IT_RAIN_04();
    test_IT_RAIN_05();
    test_IT_RAIN_06();
    test_IT_RAIN_07();
    test_IT_RAIN_08();
    test_IT_RAIN_09();

    cout << "\n"
         << h << "\nTEST SUMMARY\n"
         << h << "\n";
    cout << "Passed: " << passCount << " / " << (passCount + failCount) << "\n";
    cout << "Failed: " << failCount << " / " << (passCount + failCount) << "\n";
    cout << h << "\n\n";
    if (logFile.is_open())
    {
        logFile << "\n"
                << h << "\nTEST SUMMARY\n"
                << h << "\n";
        logFile << "Passed: " << passCount << " / " << (passCount + failCount) << "\n";
        logFile << "Failed: " << failCount << " / " << (passCount + failCount) << "\n";
        logFile << h << "\n\n";
        logFile.close();
    }

    return failCount == 0 ? 0 : 1;
}
