// src/listener/orderbook_listener.cpp
#include "orderbook_listener.hpp"
#include <mutex>

using json = nlohmann::json;

OrderBookListener& OrderBookListener::getInstance() {
    static OrderBookListener instance;
    return instance;
}

void OrderBookListener::setSnapshot(const json& snapshot) {
    std::lock_guard<std::mutex> lock(mutex_);
    latestSnapshot_ = snapshot.dump();
}

json OrderBookListener::getSnapshot() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (latestSnapshot_.empty()) {
        return {};
    }
    return json::parse(latestSnapshot_);
}
