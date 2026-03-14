#pragma once
#include <string>

struct MarketImpactResult {
    double permanent;
    double temporary;
    double total;
};

class MarketImpactModel {
public:
    static MarketImpactResult calculate(const std::string& exchange,
                                        const std::string& asset,
                                        double quantity,
                                        double volatility,
                                        double price);
};
