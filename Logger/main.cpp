#include "logger.hpp"
#include <filesystem>
#include <iostream>
#include <memory>
#include <thread>
#include <vector>

int main() {
    const std::string logFilePath = "/tmp/logger_driver.log";
    std::filesystem::remove(logFilePath);

    auto plainFormatter = std::make_shared<PlainTextFormatter>();
    auto jsonFormatter = std::make_shared<JsonFormatter>();

    auto consoleSink = std::make_shared<ConsoleSink>();
    auto fileSink = std::make_shared<FileSink>(logFilePath);

    auto consoleDest = std::make_shared<Destination>(plainFormatter, LogLevel::DEBUG, consoleSink);
    auto fileDest = std::make_shared<Destination>(jsonFormatter, LogLevel::WARN, fileSink);

    Logger logger({consoleDest, fileDest});

    std::cout << "=== Single-threaded logging ===\n";
    logger.debug("Starting service initialization");
    logger.info("Listening on port 8080");
    logger.warn("High memory usage detected (82%)");
    logger.error("Failed to parse payload: \"invalid\\json\"\n\tline 2");
    logger.fatal("Database connection pool exhausted");

    std::cout << "\n=== Multi-threaded logging ===\n";
    std::vector<std::thread> workers;
    for (int i = 0; i < 4; ++i) {
        workers.emplace_back([i, &logger]() {
            for (int j = 0; j < 3; ++j) {
                logger.info("Worker " + std::to_string(i) + " processed task " + std::to_string(j));
                if (j == 2) {
                    logger.warn("Worker " + std::to_string(i) + " completed batch");
                }
            }
        });
    }

    for (auto& t : workers) {
        t.join();
    }

    std::cout << "\n=== Driver finished (JSON WARN+ logs written to " << logFilePath << ") ===\n";
    return 0;
}
