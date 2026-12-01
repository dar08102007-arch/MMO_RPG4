#include "LogEvent.h"
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(LogLevel level, const std::string& source, const std::string& message)
    : timestamp(getCurrentTimestamp()), level(level), source(source), message(message) {}

std::string LogEvent::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm utc{};
#ifdef _WIN32
    if (gmtime_s(&utc, &now) != 0) {
        return "1970-01-01T00:00:00Z";
    }
#else
    auto date = std::gmtime(&now);
    if (!date) {
        return "1970-01-01T00:00:00Z";
    }
    utc = *date;
#endif
    std::ostringstream out;
    out << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ");
    return out.str();
}

const char* levelName(LogLevel level) {
    switch (level) {
    case LogLevel::Info: return "INFO";
    case LogLevel::Warning: return "WARNING";
    case LogLevel::Error: return "ERROR";
    case LogLevel::Alert: return "ALERT";
    }
    return "UNKNOWN";
}
