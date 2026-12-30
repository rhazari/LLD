#pragma once

#include "destination.hpp"
#include "logLevel.hpp"
#include "logRecord.hpp"
#include <chrono>
#include <memory>
#include <sstream>
#include <string>
#include <thread>
#include <utility>
#include <vector>

class Logger {
private:
    std::vector<std::shared_ptr<Destination>> destinations;

public:
    explicit Logger(std::vector<std::shared_ptr<Destination>> destinations)
        : destinations(std::move(destinations)) {}

    void log(LogLevel level, const std::string& message) {
        LogRecord record(
            std::chrono::system_clock::now(),
            level,
            message,
            currentThreadName()
        );

        for (const auto& destination : destinations) {
            // Skip null entries defensively in case a caller passes an empty shared_ptr.
            if (destination) {
                destination->write(record);
            }
        }
    }

    void debug(const std::string& message) {
        log(LogLevel::DEBUG, message);
    }

    void info(const std::string& message) {
        log(LogLevel::INFO, message);
    }

    void warn(const std::string& message) {
        log(LogLevel::WARN, message);
    }

    void error(const std::string& message) {
        log(LogLevel::ERROR, message);
    }

    void fatal(const std::string& message) {
        log(LogLevel::FATAL, message);
    }

private:
    std::string currentThreadName() const {
        std::ostringstream out;
        out << std::this_thread::get_id();
        return out.str();
    }
};
