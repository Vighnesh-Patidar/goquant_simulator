#include "fee_model.hpp"

// Example fee table in basis points (bps)
double getFeeBps(const std::string& tier, bool is_maker) {
    if (tier == "regular")       return is_maker ? -1.0 : 5.0;
    else if (tier == "vip1")     return is_maker ? -1.5 : 4.0;
    else if (tier == "vip2")     return is_maker ? -2.0 : 3.0;
    return is_maker ? -1.0 : 5.0; // default fallback
}

double FeeModel::compute(const std::string& exchange,
                         const std::string& symbol,
                         const std::string& orderType,
                         double quantity,
                         double volatility,
                         double price,
                         const std::string& feeTier) {
    // Determine if order is maker or taker
    bool is_maker = (orderType != "market");

    double quantity_usd = quantity * price;
    double fee_bps = getFeeBps(feeTier, is_maker);

    return quantity_usd * (fee_bps / 10000.0);
}
