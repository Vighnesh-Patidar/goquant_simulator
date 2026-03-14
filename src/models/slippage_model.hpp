#pragma once
#include <string>

class SlippageModel {
public:
    static double compute(const std::string& exchange,
                          const std::string& symbol,
                          const std::string& orderType,
                          double quantity,
                          double volatility,
                          double price,
                          const std::string& feeTier);
};
