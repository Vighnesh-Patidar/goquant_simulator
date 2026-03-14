#pragma once
#include <mutex>
#include <string>
#include <nlohmann/json.hpp>

class OrderBookListener {
public:
    void setSnapshot(const nlohmann::json& snapshot);
    nlohmann::json getSnapshot();

    static OrderBookListener& getInstance();

private:
    std::string latestSnapshot_;
    std::mutex mutex_;

    OrderBookListener() = default;
    OrderBookListener(const OrderBookListener&) = delete;
    OrderBookListener& operator=(const OrderBookListener&) = delete;
};
