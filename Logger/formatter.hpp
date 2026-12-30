#pragma once

#include "logLevel.hpp"
#include "logRecord.hpp"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

class Formatter {
public:
    virtual ~Formatter() = default;
    virtual std::string format(const LogRecord& record) const = 0;

protected:
    static std::string formatTimestamp(std::chrono::system_clock::time_point timestamp) {
        std::time_t value = std::chrono::system_clock::to_time_t(timestamp);
        std::tm utc{};
#if defined(_WIN32)
        gmtime_s(&utc, &value);
#else
        gmtime_r(&value, &utc);
#endif

        std::ostringstream out;
        out << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ");
        return out.str();
    }
};

class PlainTextFormatter final : public Formatter {
public:
    std::string format(const LogRecord& record) const override {
        std::ostringstream out;
        out << formatTimestamp(record.getTimestamp())
            << " [" << logLevelToString(record.getLevel()) << "]"
            << " [" << record.getThreadName() << "] "
            << record.getMessage();
        return out.str();
    }
};

class JsonFormatter final : public Formatter {
public:
    std::string format(const LogRecord& record) const override {
        std::ostringstream out;
        out << "{"
            << "\"timestamp\":\"" << formatTimestamp(record.getTimestamp()) << "\","
            << "\"level\":\"" << logLevelToString(record.getLevel()) << "\","
            << "\"thread\":\"" << escape(record.getThreadName()) << "\","
            << "\"message\":\"" << escape(record.getMessage()) << "\""
            << "}";
        return out.str();
    }

private:
    static std::string escape(const std::string& value) {
        std::ostringstream out;
        for (char c : value) {
            switch (c) {
                case '"':
                    out << "\\\"";
                    break;
                case '\\':
                    out << "\\\\";
                    break;
                case '\b':
                    out << "\\b";
                    break;
                case '\f':
                    out << "\\f";
                    break;
                case '\n':
                    out << "\\n";
                    break;
                case '\r':
                    out << "\\r";
                    break;
                case '\t':
                    out << "\\t";
                    break;
                default:
                    out << c;
            }
        }
        return out.str();
    }
};
