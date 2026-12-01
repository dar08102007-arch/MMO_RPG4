#pragma once
#include <string>

enum class LogLevel { Info, Warning, Error, Alert };

struct LogEvent {
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel level, const std::string& source, const std::string& message);
    static std::string getCurrentTimestamp();
};

const char* levelName(LogLevel level);
