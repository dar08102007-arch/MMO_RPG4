#pragma once
#include <fstream>
#include <utility>
#include "LogFormatter.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::shared_ptr<const ILogFormatter> formatter);

protected:
    std::string format(const LogEvent& event) const;

private:
    std::shared_ptr<const ILogFormatter> formatter_;
};

class ConsoleLogger : public ILogger {
public:
    void log(const LogEvent& event) override;
};

class FileLogger : public ILogger {
public:
    explicit FileLogger(const std::string& path);
    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;
    void log(const LogEvent& event) override;

private:
    std::ofstream file_;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
};

class LoggingProxy : public ILogger {
public:
    LoggingProxy();
    void log(const LogEvent& event) override;
    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<const ILogFormatter> formatter) override;
    bool setLoggerFromString(const std::string& type, const std::string& path);
    bool setFormatterFromString(const std::string& type);

private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<const ILogFormatter> formatter_;
};
