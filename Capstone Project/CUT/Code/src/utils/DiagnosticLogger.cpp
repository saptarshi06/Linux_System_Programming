#include <DiagnosticLogger.h>
#include <fstream>
#include <ctime>
#include <iostream>

using namespace std;

static string levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::FATAL:   return "FATAL";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::DEBUG:   return "DEBUG";
    }
    return "UNKNOWN";
}

DiagnosticLogger::DiagnosticLogger() {
    // Constructor does nothing – path is hardcoded via macro
}

DiagnosticLogger& DiagnosticLogger::getInstance() {
    static DiagnosticLogger instance;
    return instance;
}

void DiagnosticLogger::logToFile(LogLevel level, const string& message) {
    // 1. Write to the log file
    ofstream out(CONTROLLER_LOG_FILE, ios::app);
    if (!out.is_open()) {
        cerr << "Logger Error: cannot open " << CONTROLLER_LOG_FILE << "\n";
        return;
    }

    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char timebuf[64];
    strftime(timebuf, sizeof(timebuf), "%Y-%m-%d %H:%M:%S", t);

    out << "[" << timebuf << "]"
        << "[" << levelToString(level) << "] "
        << message << "\n";

    // 2. Also print to the console (server terminal)
    cout << "[" << timebuf << "]"
         << "[" << levelToString(level) << "] "
         << message << endl;
}