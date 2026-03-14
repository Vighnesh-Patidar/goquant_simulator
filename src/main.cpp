#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <utility>

#include <SDL.h>
#include "gui.hpp"
#include "websocket/websocket.hpp"
#include "listener/orderbook_listener.hpp"
#include "models/slippage_model.hpp"
#include "models/fee_model.hpp"
#include "models/market_impact.hpp"
#include "models/maker_taker_model.hpp"
#include "utils/logger.hpp"

using json = nlohmann::json;

int main() {
    // === Logger Init ===
    Logger::init("logs/simulation.log");
    Logger::logInfo("=== Simulator Started ===");

    // === Static Inputs ===
    const std::string exchange = "OKX";
    const std::string symbol = "BTC-USDT-SWAP";
    const std::string orderType = "market";
    const double usdQuantity = 100.0;
    const double volatility = 0.02;  // 2%
    const std::string feeTier = "Tier1";

    // === Start WebSocket Thread ===
    WebSocketClient client(
        "ws.gomarket-cpp.goquant.io",
        "443",
        "/ws/l2-orderbook/okx/BTC-USDT-SWAP",
        "wss"
    );

    std::thread wsThread([&client]() {
        client.connect_and_listen();
    });

    GUI::init();  // Setup GUI

    // === Main Simulation Loop ===
    while (!GUI::shouldClose()) {
        auto tickStart = std::chrono::high_resolution_clock::now(); 

        json snapshot = OrderBookListener::getInstance().getSnapshot();

        if (snapshot.contains("asks") && snapshot.contains("bids") &&
            snapshot["asks"].is_array() && snapshot["bids"].is_array() &&
            !snapshot["asks"].empty() && !snapshot["bids"].empty()) {
            
            Logger::logInfo("✅ Valid snapshot received");

            const double bestAsk = std::stod(snapshot["asks"][0][0].get<std::string>());
            const double bestBid = std::stod(snapshot["bids"][0][0].get<std::string>());
            const double midPrice = (bestBid + bestAsk) / 2.0;
            const double quantity = usdQuantity / midPrice;
            const double spread = bestAsk - bestBid;

            // === Model Computations ===
            const double slippage = SlippageModel::compute(exchange, symbol, orderType, quantity, volatility, midPrice, feeTier);
            const double fees = FeeModel::compute(exchange, symbol, orderType, quantity, volatility, midPrice, feeTier);
            const MarketImpactResult impact = MarketImpactModel::calculate(exchange, symbol, quantity, volatility, midPrice);
            const double marketImpact = impact.total;
            const double netCost = slippage + fees + marketImpact;
            const double takerProb = MakerTakerModel::predictProbability(exchange, symbol, orderType, quantity, spread, volatility);
            const double makerProb = 1.0 - takerProb;
            const double streamInterval = client.getLastStreamInterval();

            auto tickEnd = std::chrono::high_resolution_clock::now();  
            std::chrono::duration<double, std::milli> tickLatency = tickEnd - tickStart;

            // === Logging Metrics ===
            Logger::log("BestBid=" + std::to_string(bestBid) +
                        ", BestAsk=" + std::to_string(bestAsk) +
                        ", Mid=" + std::to_string(midPrice));

            Logger::log("Qty=" + std::to_string(quantity) +
                        ", Slippage=" + std::to_string(slippage) +
                        ", Fees=" + std::to_string(fees) +
                        ", MarketImpact=" + std::to_string(marketImpact) +
                        " (perm=" + std::to_string(impact.permanent) + ", temp=" + std::to_string(impact.temporary) + ")");

            Logger::log("MakerProb=" + std::to_string(makerProb) +
                        ", TakerProb=" + std::to_string(takerProb) +
                        ", NetCost=" + std::to_string(netCost));

            Logger::log("Latency=" + std::to_string(tickLatency.count()) +
                        " ms, StreamInterval=" + std::to_string(streamInterval) + " ms");

            // === GUI Update ===
            auto guiStart = std::chrono::high_resolution_clock::now();

            std::vector<std::pair<std::string, std::string>> inputMetrics = {
                {"Exchange", exchange},
                {"Symbol", symbol},
                {"Order Type", orderType},
                {"USD Qty", std::to_string(usdQuantity)},
                {"Volatility", std::to_string(volatility)},
                {"bestAsk", std::to_string(bestAsk)},
                {"bestBid", std::to_string(bestBid)},
                {"Fee Tier", feeTier}
            };

            std::vector<std::pair<std::string, std::string>> outputMetrics = {
                {"Mid Price", std::to_string(midPrice)},
                {"Slippage", std::to_string(slippage) + " USD"},
                {"Fees", std::to_string(fees) + " USD"},
                {"Market Impact", std::to_string(marketImpact) + " USD"},
                {"Net Cost", std::to_string(netCost) + " USD"},
                {"Maker Prob", std::to_string(makerProb)},
                {"Taker Prob", std::to_string(takerProb)},
                {"Latency", std::to_string(tickLatency.count()) + " ms"}
            };

            GUI::render(outputMetrics, inputMetrics);

            auto guiEnd = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double, std::milli> guiLatency = guiEnd - guiStart;

            // === CLI Output ===
            std::cout << "\033[2J\033[1;1H"; // Clear screen
            std::cout << "========== Trade Simulation ==========\n";
            std::cout << "Exchange        : " << exchange << "\n";
            std::cout << "Symbol          : " << symbol << "\n";
            std::cout << "Order Type      : " << orderType << "\n";
            std::cout << "Mid Price       : " << midPrice << " USD\n";
            std::cout << "Quantity        : " << quantity << " (" << usdQuantity << " USD)\n";
            std::cout << "--------------------------------------\n";
            std::cout << "Slippage        : " << slippage << " USD\n";
            std::cout << "Fees            : " << fees << " USD\n";
            std::cout << "Market Impact   : " << marketImpact << " USD\n";
            std::cout << "  - Permanent   : " << impact.permanent << " USD\n";
            std::cout << "  - Temporary   : " << impact.temporary << " USD\n";
            std::cout << "Maker Prob      : " << makerProb << "\n";
            std::cout << "Taker Prob      : " << takerProb << "\n";
            std::cout << "Tick Latency    : " << tickLatency.count() << " ms\n";
            std::cout << "Stream Interval : " << streamInterval << " ms\n";
            std::cout << "GUI Tick Latency: " << guiLatency.count() << " ms\n";
            std::cout << "--------------------------------------\n";
            std::cout << "Net Cost        : " << netCost << " USD\n";
            std::cout << "======================================\n";

        } else {
            std::cerr << "[Warning] Waiting for valid snapshot...\n";
            Logger::log("⚠️ Waiting for valid snapshot...");
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));  // Avoid CPU overuse
    }

    // === Cleanup ===
    GUI::shutdown();
    Logger::logInfo("Shutting down simulator.");
    Logger::shutdown();
    wsThread.join();
    return 0;
}
