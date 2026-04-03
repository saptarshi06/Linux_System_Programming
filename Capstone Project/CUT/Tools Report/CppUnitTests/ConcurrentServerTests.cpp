// RUN THIS CODE: g++ -std=c++17 -pthread -I"../../Code/src" "ConcurrentServerTests.cpp" "../../Code/src/server/ConcurrentServer.cpp" "../../Code/src/controller/CentralController.cpp" "../../Code/src/manager/PolicyManager.cpp" "../../Code/src/engine/EnforcementEngine.cpp" "../../Code/src/registry/CentralRegistry.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" "../../Code/src/utils/StringUtil.cpp" -o "ConcurrentServerTests" && "./ConcurrentServerTests"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;

void testResult(const string &testName, bool condition, const string &details = "")
{
    string message = (condition ? "PASS: " : "FAIL: ") + testName;
    if (!details.empty())
        message += " (" + details + ")";
    if (condition)
        passCount++;
    else
        failCount++;
    cout << message << endl;
    if (logFile.is_open())
        logFile << message << endl;
}

#include <thread>
#include <chrono>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "server/ConcurrentServer.h"

string sendOneLineAndReceive(int port, const string &line)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(fd, (sockaddr *)&addr, sizeof(addr)) < 0)
        return "";

    string msg = line + "\n";
    send(fd, msg.c_str(), msg.size(), 0);

    string out;
    char ch;
    while (recv(fd, &ch, 1, 0) > 0)
    {
        if (ch == '\n')
            break;
        out.push_back(ch);
    }
    close(fd);
    return out;
}

// UT_EP_01: server accepts one client and processes REGISTER command
void test_UT_EP_01()
{
    int port = 19110;
    string nodes = "./tmp_ep1_nodes.txt";
    string pols = "./tmp_ep1_pols.txt";
    string logs = "./tmp_ep1.log";

    pid_t pid = fork();
    if (pid == 0)
    {
        ConcurrentServer server(port, nodes, pols, logs);
        if (server.start())
            server.runEventLoop();
        _exit(0);
    }

    this_thread::sleep_for(chrono::milliseconds(300));
    string out = sendOneLineAndReceive(port, "REGISTER N1");
    bool ok = (out == "REGISTERED N1");
    testResult("UT_EP_01", ok, "Server accepts client and handles REGISTER");

    kill(pid, SIGTERM);
    this_thread::sleep_for(chrono::milliseconds(100));
    remove(nodes.c_str());
    remove(pols.c_str());
    remove(logs.c_str());
}

// UT_EP_02: server handles multiple sequential client requests correctly
void test_UT_EP_02()
{
    int port = 19111;
    string nodes = "./tmp_ep2_nodes.txt";
    string pols = "./tmp_ep2_pols.txt";
    string logs = "./tmp_ep2.log";

    pid_t pid = fork();
    if (pid == 0)
    {
        ConcurrentServer server(port, nodes, pols, logs);
        if (server.start())
            server.runEventLoop();
        _exit(0);
    }

    this_thread::sleep_for(chrono::milliseconds(300));
    string out1 = sendOneLineAndReceive(port, "REGISTER N1");
    string out2 = sendOneLineAndReceive(port, "CHECK N1");
    bool ok = (out1 == "REGISTERED N1" && out2 == "OK");
    testResult("UT_EP_02", ok, "Multiple requests processed correctly");

    kill(pid, SIGTERM);
    this_thread::sleep_for(chrono::milliseconds(100));
    remove(nodes.c_str());
    remove(pols.c_str());
    remove(logs.c_str());
}

// UT_EP_03: unknown command path returns expected error response
void test_UT_EP_03()
{
    int port = 19112;
    string nodes = "./tmp_ep3_nodes.txt";
    string pols = "./tmp_ep3_pols.txt";
    string logs = "./tmp_ep3.log";

    pid_t pid = fork();
    if (pid == 0)
    {
        ConcurrentServer server(port, nodes, pols, logs);
        if (server.start())
            server.runEventLoop();
        _exit(0);
    }

    this_thread::sleep_for(chrono::milliseconds(300));
    string out = sendOneLineAndReceive(port, "HELLO");
    bool ok = (out == "ERROR Unknown command");
    testResult("UT_EP_03", ok, "Unknown command handled");

    kill(pid, SIGTERM);
    this_thread::sleep_for(chrono::milliseconds(100));
    remove(nodes.c_str());
    remove(pols.c_str());
    remove(logs.c_str());
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/ConcurrentServerTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << "\n   CONCURRENTSERVER UNIT TESTS\n"
         << header << "\n\n";
    if (logFile.is_open())
        logFile << "\n"
                << header << "\n   CONCURRENTSERVER UNIT TESTS\n"
                << header << "\n\n";

    test_UT_EP_01();
    test_UT_EP_02();
    test_UT_EP_03();

    cout << "\n"
         << header << "\nTEST SUMMARY\n"
         << header << "\n";
    cout << "Passed: " << passCount << " / " << (passCount + failCount) << "\n";
    cout << "Failed: " << failCount << " / " << (passCount + failCount) << "\n";
    cout << header << "\n\n";

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << "\nTEST SUMMARY\n"
                << header << "\n";
        logFile << "Passed: " << passCount << " / " << (passCount + failCount) << "\n";
        logFile << "Failed: " << failCount << " / " << (passCount + failCount) << "\n";
        logFile << header << "\n\n";
        logFile.close();
    }

    return failCount == 0 ? 0 : 1;
}
