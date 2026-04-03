// RUN THIS CODE: g++ -std=c++17 -pthread -I"../../Code/src" "NodeAgentTests.cpp" -o "NodeAgentTests" && "./NodeAgentTests"
#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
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

#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

using string = std::string;
using fromId = std::string;
using toId = std::string;
#include "../../Code/src/client/NodeAgent.cpp"

void runMockServer(int port, const string &expectedLine, const string &reply)
{
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(port);

    bind(serverFd, (sockaddr *)&addr, sizeof(addr));
    listen(serverFd, 1);

    int clientFd = accept(serverFd, nullptr, nullptr);

    string got;
    char ch;
    while (recv(clientFd, &ch, 1, 0) > 0)
    {
        if (ch == '\n')
            break;
        got.push_back(ch);
    }

    string out = (got == expectedLine) ? reply : "ERROR BAD_INPUT";
    out += "\n";
    send(clientFd, out.c_str(), out.size(), 0);

    close(clientFd);
    close(serverFd);
}

// UT_NA_01: agent connects and registers node successfully
void test_UT_NA_01()
{
    int port = 19091;
    thread t(runMockServer, port, "REGISTER N1", "REGISTERED N1");
    this_thread::sleep_for(chrono::milliseconds(100));

    NodeAgent agent("127.0.0.1", port);
    bool connected = agent.connectToServer();
    string reply;
    bool ok = connected && agent.registerNode("N1", reply) && reply == "REGISTERED N1";
    testResult("UT_NA_01", ok, "connect + register success");

    agent.closeConnection();
    t.join();
}

// UT_NA_02: connection fails when server is unavailable
void test_UT_NA_02()
{
    NodeAgent agent("127.0.0.1", 19999);
    bool ok = !agent.connectToServer();
    testResult("UT_NA_02", ok, "connect fails when server absent");
}

// UT_NA_03: CHECK command format and response are correct
void test_UT_NA_03()
{
    int port = 19093;
    thread t(runMockServer, port, "CHECK N1", "OK");
    this_thread::sleep_for(chrono::milliseconds(100));

    NodeAgent agent("127.0.0.1", port);
    string reply;
    bool ok = agent.connectToServer() && agent.checkRegistered("N1", reply) && reply == "OK";
    testResult("UT_NA_03", ok, "CHECK command format");

    agent.closeConnection();
    t.join();
}

// UT_NA_04: DEPLOY COMPREHENSIVE request is sent correctly
void test_UT_NA_04()
{
    int port = 19094;
    thread t(runMockServer, port, "DEPLOY N1 COMPREHENSIVE", "DEPLOYED COMPREHENSIVE");
    this_thread::sleep_for(chrono::milliseconds(100));

    NodeAgent agent("127.0.0.1", port);
    string reply;
    bool ok = agent.connectToServer() && agent.deployComprehensivePolicy("N1", reply);
    testResult("UT_NA_04", ok, "DEPLOY COMPREHENSIVE format");

    agent.closeConnection();
    t.join();
}

// UT_NA_05: DEPLOY GRANULAR request includes blocked list correctly
void test_UT_NA_05()
{
    int port = 19095;
    thread t(runMockServer, port, "DEPLOY N1 GRANULAR A,B", "DEPLOYED GRANULAR");
    this_thread::sleep_for(chrono::milliseconds(100));

    NodeAgent agent("127.0.0.1", port);
    string reply;
    bool ok = agent.connectToServer() && agent.deployGranularPolicy("N1", "A,B", reply);
    testResult("UT_NA_05", ok, "DEPLOY GRANULAR format");

    agent.closeConnection();
    t.join();
}

// UT_NA_06: SESSION_REQUEST command and reply handling are correct
void test_UT_NA_06()
{
    int port = 19096;
    thread t(runMockServer, port, "SESSION_REQUEST R1 T1", "CONNECTED");
    this_thread::sleep_for(chrono::milliseconds(100));

    NodeAgent agent("127.0.0.1", port);
    string reply;
    bool ok = agent.connectToServer() && agent.sendSessionRequest("R1", "T1", reply) && reply == "CONNECTED";
    testResult("UT_NA_06", ok, "SESSION_REQUEST format and reply");

    agent.closeConnection();
    t.join();
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/NodeAgentTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << "\n   NODEAGENT UNIT TESTS\n"
         << header << "\n\n";
    if (logFile.is_open())
        logFile << "\n"
                << header << "\n   NODEAGENT UNIT TESTS\n"
                << header << "\n\n";

    test_UT_NA_01();
    test_UT_NA_02();
    test_UT_NA_03();
    test_UT_NA_04();
    test_UT_NA_05();
    test_UT_NA_06();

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
