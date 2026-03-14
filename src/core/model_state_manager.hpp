// src/core/model_state_manager.hpp
#pragma once
#include <mutex>
#include <unordered_map>
#include <string>
#include <optional>

class ModelStateManager {
public:
    static ModelStateManager& getInstance();

    void setValue(const std::string& key, double value);
    std::optional<double> getValue(const std::string& key);

private:
    std::unordered_map<std::string, double> modelValues_;
    std::mutex mutex_;

    ModelStateManager() = default;
    ModelStateManager(const ModelStateManager&) = delete;
    ModelStateManager& operator=(const ModelStateManager&) = delete;
};
