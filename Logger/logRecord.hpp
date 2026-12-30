#pragma once

#include "logLevel.hpp"
#include <chrono>
#include <string>
#include <utility>

class LogRecord {
private:
    std::chrono::system_clock::time_point timestamp;
    LogLevel level;
    std::string message;
    std::string threadName;

public:
    LogRecord(
        std::chrono::system_clock::time_point timestamp,
        LogLevel level,
        std::string message,
        std::string threadName
    )
        : timestamp(timestamp),
          level(level),
          message(std::move(message)),
          threadName(std::move(threadName)) {}

    std::chrono::system_clock::time_point getTimestamp() const {
        return timestamp;
    }

    LogLevel getLevel() const {
        return level;
    }

    const std::string& getMessage() const {
        return message;
    }

    const std::string& getThreadName() const {
        return threadName;
    }
};
