// logger.cpp
#include "utils/logger.hpp"
#include <fstream>
#include <iostream>
#include <mutex>
#include <ctime>

static std::ofstream logFile;
static std::mutex logMutex;

void Logger::init(const std::string& filename) {
    logFile.open(filename, std::ios::out | std::ios::app);
    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file: " << filename << "\n";
    }
}

void Logger::shutdown() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

static std::string getTimestamp() {
    std::time_t now = std::time(nullptr);
    char buf[100];
    std::strftime(buf, sizeof(buf), "%F %T", std::localtime(&now));
    return std::string(buf);
}

static void writeLog(const std::string& level, const std::string& message) {
    std::lock_guard<std::mutex> lock(logMutex);
    if (logFile.is_open()) {
        logFile << "[" << getTimestamp() << "] [" << level << "] " << message << "\n";
    }
}

void Logger::log(const std::string& message) { writeLog("LOG", message); }
void Logger::logInfo(const std::string& message) { writeLog("INFO", message); }
void Logger::logWarning(const std::string& message) { writeLog("WARNING", message); }
void Logger::logError(const std::string& message) { writeLog("ERROR", message); }
