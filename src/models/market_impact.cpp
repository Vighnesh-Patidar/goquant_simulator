#include "market_impact.hpp"
#include <cmath>

MarketImpactResult MarketImpactModel::calculate(const std::string& exchange,
                                                const std::string& asset,
                                                double quantity,
                                                double volatility,
                                                double price) {
    // Example coefficients — may vary by exchange/asset in a real model
    const double gamma = 1e-7;  // permanent impact coefficient
    const double eta = 1e-5;    // temporary impact coefficient
    const double T = 1.0;       // assumed time horizon for market order

    double permanentImpact = gamma * quantity;
    double temporaryImpact = eta * (quantity / T);
    double totalImpact = (permanentImpact + temporaryImpact) * price;

    return {
        .permanent = permanentImpact * price,
        .temporary = temporaryImpact * price,
        .total = totalImpact
    };
}
