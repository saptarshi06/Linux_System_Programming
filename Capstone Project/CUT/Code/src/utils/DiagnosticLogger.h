#ifndef DIAGNOSTICLOGGER_H
#define DIAGNOSTICLOGGER_H

#include <string>

// Central log file location – change only here
#define CONTROLLER_LOG_FILE "data/controller.log"

enum class LogLevel {
    FATAL,
    INFO,
    WARNING,
    DEBUG
};

class DiagnosticLogger {
public:
    static DiagnosticLogger& getInstance();

    void logToFile(LogLevel level, const std::string& message);

    // Delete copy/move constructors and assignment operators
    DiagnosticLogger(const DiagnosticLogger&) = delete;
    DiagnosticLogger(DiagnosticLogger&&) = delete;
    DiagnosticLogger& operator=(const DiagnosticLogger&) = delete;
    DiagnosticLogger& operator=(DiagnosticLogger&&) = delete;

private:
    DiagnosticLogger();
    ~DiagnosticLogger() = default;
};

// -------- Convenience Macros ----------
#define LOG_FATAL(msg)   DiagnosticLogger::getInstance().logToFile(LogLevel::FATAL, msg)
#define LOG_INFO(msg)    DiagnosticLogger::getInstance().logToFile(LogLevel::INFO, msg)
#define LOG_WARNING(msg) DiagnosticLogger::getInstance().logToFile(LogLevel::WARNING, msg)
#define LOG_DEBUG(msg)   DiagnosticLogger::getInstance().logToFile(LogLevel::DEBUG, msg)

#endif