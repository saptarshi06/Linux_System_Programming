// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "IntegrationSunTests.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "IntegrationSunTests" && "./IntegrationSunTests"
#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <vector>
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
    string base = "./tmp_sun_" + tag + "_" + to_string(fileCounter);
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

// IT_SUN_01: end-to-end lifecycle from register to policy retract works
void test_IT_SUN_01()
{
    Paths x = makePaths("01");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER A");
    c.handleMessage("REGISTER B");
    c.handleMessage("DEPLOY A COMPREHENSIVE");
    string s1 = c.handleMessage("SESSION_REQUEST B A");
    c.handleMessage("RETRACT A");
    string s2 = c.handleMessage("STATUS A");
    bool ok = (s1.rfind("REJECTED", 0) == 0 && s2 == "STATUS NONE\n");
    testResult("IT_SUN_01", ok, "full lifecycle");
    cleanup(x);
}

// IT_SUN_02: granular policy blocks listed requester and allows others
void test_IT_SUN_02()
{
    Paths x = makePaths("02");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER A");
    c.handleMessage("REGISTER B");
    c.handleMessage("REGISTER D");
    c.handleMessage("DEPLOY A GRANULAR B,C");
    string b = c.handleMessage("SESSION_REQUEST B A");
    string d = c.handleMessage("SESSION_REQUEST D A");
    bool ok = (b.rfind("REJECTED", 0) == 0 && d.rfind("CONNECTED", 0) == 0);
    testResult("IT_SUN_02", ok, "granular blocks B, allows D");
    cleanup(x);
}

// IT_SUN_03: concurrent registrations complete successfully for all clients
void test_IT_SUN_03()
{
    Paths x = makePaths("03");
    CentralController c(x.n, x.p, x.l);
    c.initialize();

    vector<thread> workers;
    for (int i = 0; i < 10; i++)
    {
        workers.emplace_back([&c, i]()
                             { c.handleMessage("REGISTER N" + to_string(i)); });
    }
    for (auto &t : workers)
        t.join();

    int okCount = 0;
    for (int i = 0; i < 10; i++)
        if (c.handleMessage("CHECK N" + to_string(i)) == "OK\n")
            okCount++;
    testResult("IT_SUN_03", okCount == 10, "10 clients registered");
    cleanup(x);
}

// IT_SUN_04: policy can be redeployed after retracting previous one
void test_IT_SUN_04()
{
    Paths x = makePaths("04");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER A");
    c.handleMessage("DEPLOY A COMPREHENSIVE");
    c.handleMessage("RETRACT A");
    string out = c.handleMessage("DEPLOY A GRANULAR X,Y");
    string status = c.handleMessage("STATUS A");
    bool ok = (out == "DEPLOYED GRANULAR\n" && status.rfind("STATUS GRANULAR", 0) == 0);
    testResult("IT_SUN_04", ok, "retract then deploy new policy");
    cleanup(x);
}

// IT_SUN_05: session request is connected when no policy is active
void test_IT_SUN_05()
{
    Paths x = makePaths("05");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER A");
    c.handleMessage("REGISTER B");
    string out = c.handleMessage("SESSION_REQUEST B A");
    testResult("IT_SUN_05", out.rfind("CONNECTED", 0) == 0, "session allowed when no policy");
    cleanup(x);
}

// IT_SUN_06: persisted registry/policy state is restored after restart
void test_IT_SUN_06()
{
    Paths x = makePaths("06");
    {
        CentralController c(x.n, x.p, x.l);
        c.initialize();
        c.handleMessage("REGISTER A");
        c.handleMessage("DEPLOY A COMPREHENSIVE");
    }
    {
        CentralController c2(x.n, x.p, x.l);
        c2.initialize();
        string status = c2.handleMessage("STATUS A");
        testResult("IT_SUN_06", status == "STATUS COMPREHENSIVE\n", "state persists after restart");
    }
    cleanup(x);
}

// IT_SUN_07: repeated check operations remain stable across calls
void test_IT_SUN_07()
{
    Paths x = makePaths("07");
    CentralController c(x.n, x.p, x.l);
    c.initialize();
    c.handleMessage("REGISTER A");
    string one = c.handleMessage("CHECK A");
    string two = c.handleMessage("CHECK A");
    testResult("IT_SUN_07", one == "OK\n" && two == "OK\n", "repeated operations after reconnect-like flow");
    cleanup(x);
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/IntegrationSunTests.txt", ios::app);

    string h(50, '=');
    cout << "\n"
         << h << "\n   INTEGRATION SUN TESTS\n"
         << h << "\n\n";
    if (logFile.is_open())
        logFile << "\n"
                << h << "\n   INTEGRATION SUN TESTS\n"
                << h << "\n\n";

    test_IT_SUN_01();
    test_IT_SUN_02();
    test_IT_SUN_03();
    test_IT_SUN_04();
    test_IT_SUN_05();
    test_IT_SUN_06();
    test_IT_SUN_07();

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
