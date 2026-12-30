#pragma once

#include "formatter.hpp"
#include "logLevel.hpp"
#include "logRecord.hpp"
#include "sink.hpp"
#include <iostream>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <utility>

class Destination {
private:
    std::shared_ptr<Formatter> formatter;
    LogLevel minLevel;
    std::shared_ptr<Sink> sink;
    std::mutex mutex;

public:
    Destination(
        std::shared_ptr<Formatter> formatter,
        LogLevel minLevel,
        std::shared_ptr<Sink> sink
    )
        : formatter(std::move(formatter)),
          minLevel(minLevel),
          sink(std::move(sink)) {
        // Fail fast on invalid dependencies rather than dereferencing null in write().
        if (!this->formatter) {
            throw std::invalid_argument("Destination formatter cannot be null");
        }
        if (!this->sink) {
            throw std::invalid_argument("Destination sink cannot be null");
        }
    }

    void write(const LogRecord& record) {
        if (static_cast<int>(record.getLevel()) < static_cast<int>(minLevel)) {
            return;
        }

        std::string formatted = formatter->format(record);

        std::lock_guard<std::mutex> guard(mutex);
        try {
            sink->write(formatted);
        } catch (const std::exception& e) {
            std::cerr << "logger: sink write failed: " << e.what() << std::endl;
        }
    }
};


