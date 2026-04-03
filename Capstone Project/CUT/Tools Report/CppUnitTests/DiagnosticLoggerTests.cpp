// RUN THIS CODE: g++ -std=c++17 -I"../../Code/src" "DiagnosticLoggerTests.cpp" "../../Code/src/utils/DiagnosticLogger.cpp" -o "DiagnosticLoggerTests" && "./DiagnosticLoggerTests"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include "utils/DiagnosticLogger.h"

using namespace std;

int passCount = 0, failCount = 0;
ofstream logFile;
int fileCounter = 0;

string makeLogPath(const string &tag)
{
    fileCounter++;
    return "./tmp_" + tag + "_" + to_string(fileCounter) + ".log";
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

string readAll(const string &filePath)
{
    ifstream in(filePath);
    if (!in.is_open())
        return "";
    string all, line;
    while (getline(in, line))
        all += line + "\n";
    return all;
}

int countLines(const string &filePath)
{
    ifstream in(filePath);
    if (!in.is_open())
        return 0;
    int count = 0;
    string line;
    while (getline(in, line))
        count++;
    return count;
}

// UT_LOG_01: logger creates output file on first write
void test_UT_LOG_01()
{
    string p = makeLogPath("log01");
    DiagnosticLogger logger(p);
    logger.logToFile(LogLevel::INFO, "first");

    ifstream in(p);
    bool ok = in.is_open();
    testResult("UT_LOG_01", ok, "Logger creates file");

    in.close();
    remove(p.c_str());
}

// UT_LOG_02: log entry includes level tag and message text
void test_UT_LOG_02()
{
    string p = makeLogPath("log02");
    DiagnosticLogger logger(p);
    logger.logToFile(LogLevel::INFO, "test");

    string content = readAll(p);
    bool ok = (content.find("[INFO]") != string::npos && content.find("test") != string::npos);
    testResult("UT_LOG_02", ok, "Entry contains level and message");

    remove(p.c_str());
}

// UT_LOG_03: all supported log levels are serialized correctly
void test_UT_LOG_03()
{
    string p = makeLogPath("log03");
    DiagnosticLogger logger(p);
    logger.logToFile(LogLevel::FATAL, "f");
    logger.logToFile(LogLevel::INFO, "i");
    logger.logToFile(LogLevel::WARNING, "w");
    logger.logToFile(LogLevel::DEBUG, "d");

    string content = readAll(p);
    bool ok = (content.find("[FATAL]") != string::npos &&
               content.find("[INFO]") != string::npos &&
               content.find("[WARNING]") != string::npos &&
               content.find("[DEBUG]") != string::npos);
    testResult("UT_LOG_03", ok, "All log levels stringified");

    remove(p.c_str());
}

// UT_LOG_04: repeated writes append entries without truncation
void test_UT_LOG_04()
{
    string p = makeLogPath("log04");
    DiagnosticLogger logger(p);
    for (int i = 0; i < 10; i++)
        logger.logToFile(LogLevel::INFO, "entry");

    int lines = countLines(p);
    testResult("UT_LOG_04", lines == 10, "Append mode accumulates entries");

    remove(p.c_str());
}

// UT_LOG_05: invalid path is handled without crashing
void test_UT_LOG_05()
{
    string p = ""; // invalid path
    DiagnosticLogger logger(p);
    logger.logToFile(LogLevel::INFO, "x");

    testResult("UT_LOG_05", true, "Open failure handled without crash");
}

int main()
{
    system("mkdir -p \"../TestLogs\"");
    logFile.open("../TestLogs/DiagnosticLoggerTests.txt", ios::app);

    string header = string(50, '=');
    cout << "\n"
         << header << endl;
    cout << "   DIAGNOSTICLOGGER UNIT TESTS" << endl;
    cout << header << "\n"
         << endl;

    if (logFile.is_open())
    {
        logFile << "\n"
                << header << endl;
        logFile << "   DIAGNOSTICLOGGER UNIT TESTS" << endl;
        logFile << header << "\n"
                << endl;
    }

    test_UT_LOG_01();
    test_UT_LOG_02();
    test_UT_LOG_03();
    test_UT_LOG_04();
    test_UT_LOG_05();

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
