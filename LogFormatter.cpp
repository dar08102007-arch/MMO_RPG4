#include "LogFormatter.h"
#include <sstream>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << '[' << event.timestamp << "] [" << levelName(event.level)
        << "] [" << event.source << "] " << event.message;
    std::string result = out.str();
    for (char& ch : result) {
        if (ch == '\r' || ch == '\n') {
            ch = ' ';
        }
    }
    return result;
}

static void writeJsonString(std::ostream& out, const std::string& value) {
    const char hex[] = "0123456789abcdef";
    out << '"';
    for (unsigned char ch : value) {
        if (ch == '"' || ch == '\\') {
            out << '\\' << static_cast<char>(ch);
        } else if (ch < 32) {
            out << "\\u00" << hex[ch >> 4] << hex[ch & 15];
        } else {
            out << static_cast<char>(ch);
        }
    }
    out << '"';
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    out << "{\"timestamp\":";
    writeJsonString(out, event.timestamp);
    out << ",\"level\":";
    writeJsonString(out, levelName(event.level));
    out << ",\"source\":";
    writeJsonString(out, event.source);
    out << ",\"message\":";
    writeJsonString(out, event.message);
    out << '}';
    return out.str();
}

static void writeCsvField(std::ostream& out, const std::string& value) {
    bool quoted = value.find('"') != std::string::npos;
    if (quoted) {
        out << '"';
    }
    for (char ch : value) {
        if (ch == ';' || ch == '\r' || ch == '\n') {
            ch = ' ';
        }
        if (ch == '"') {
            out << '"';
        }
        out << ch;
    }
    if (quoted) {
        out << '"';
    }
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream out;
    writeCsvField(out, event.timestamp);
    out << ';' << levelName(event.level) << ';';
    writeCsvField(out, event.source);
    out << ';';
    writeCsvField(out, event.message);
    return out.str();
}

std::shared_ptr<const ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") {
        return std::make_shared<TextFormatter>();
    }
    if (type == "json") {
        return std::make_shared<JsonFormatter>();
    }
    if (type == "csv") {
        return std::make_shared<CsvFormatter>();
    }
    return nullptr;
}
