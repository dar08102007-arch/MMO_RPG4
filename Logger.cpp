#include "Logger.h"
#include <filesystem>
#include <iostream>

void ILogger::setFormatter(std::shared_ptr<const ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

std::string ILogger::format(const LogEvent& event) const {
    if (formatter_) {
        return formatter_->format(event);
    }
    return TextFormatter().format(event);
}

void ConsoleLogger::log(const LogEvent& event) {
    std::cout << format(event) << '\n';
}

FileLogger::FileLogger(const std::string& path)
    : file_(std::filesystem::u8path(path), std::ios::binary | std::ios::app) {
    if (!file_) {
        throw std::ios_base::failure("Не удалось открыть журнал: " + path);
    }
}

void FileLogger::log(const LogEvent& event) {
    file_ << format(event) << '\n';
    file_.flush();
    if (!file_) {
        throw std::ios_base::failure("Не удалось записать событие в файл журнала");
    }
}

LoggingProxy::LoggingProxy()
    : currentLogger_(std::make_unique<ConsoleLogger>()), formatter_(createFormatter("text")) {
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::log(const LogEvent& event) {
    try {
        currentLogger_->log(event);
    } catch (const std::ios_base::failure& error) {
        std::cerr << "Ошибка журнала. " << error.what() << '\n';
        setLogger(std::make_unique<NullLogger>());
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (logger) {
        logger->setFormatter(formatter_);
        currentLogger_ = std::move(logger);
    }
}

void LoggingProxy::setFormatter(std::shared_ptr<const ILogFormatter> formatter) {
    if (formatter) {
        formatter_ = std::move(formatter);
        currentLogger_->setFormatter(formatter_);
    }
}

bool LoggingProxy::setLoggerFromString(const std::string& type, const std::string& path) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>());
    } else if (type == "file" && !path.empty()) {
        setLogger(std::make_unique<FileLogger>(path));
    } else if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
    } else {
        return false;
    }
    return true;
}

bool LoggingProxy::setFormatterFromString(const std::string& type) {
    auto formatter = createFormatter(type);
    if (!formatter) {
        return false;
    }
    setFormatter(std::move(formatter));
    return true;
}
