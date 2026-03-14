// logger.hpp
#pragma once
#include <string>

namespace Logger {
    void init(const std::string& filename);
    void log(const std::string& message);
    void logInfo(const std::string& message);
    void logWarning(const std::string& message);
    void logError(const std::string& message);
    void shutdown();
}
