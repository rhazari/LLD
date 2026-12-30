#pragma once

#include <fstream>
#include <iostream>
#include <mutex>
#include <stdexcept>
#include <string>

class Sink {
public:
    virtual ~Sink() = default;
    virtual void write(const std::string& formatted) = 0;
};

class ConsoleSink final : public Sink {
private:
    // Shared across all ConsoleSink instances so multiple Destinations
    // writing to std::cout concurrently do not interleave output.
    static std::mutex& consoleMutex() {
        static std::mutex mtx;
        return mtx;
    }

public:
    void write(const std::string& formatted) override {
        std::lock_guard<std::mutex> lock(consoleMutex());
        std::cout << formatted << std::endl;
    }
};


class FileSink final : public Sink {
private:
    std::ofstream file;

public:
    explicit FileSink(const std::string& filePath)
        : file(filePath, std::ios::app) {
        if (!file.is_open()) {
            throw std::runtime_error("failed to open log file");
        }
    }

    void write(const std::string& formatted) override {
        file << formatted << '\n';
        file.flush();

        if (!file) {
            throw std::runtime_error("failed to write log file");
        }
    }
};
