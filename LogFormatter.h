#pragma once
#include <memory>
#include "LogEvent.h"

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class CsvFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

std::shared_ptr<const ILogFormatter> createFormatter(const std::string& type);
