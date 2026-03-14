#include "slippage_model.hpp"

// Hypothetical coefficients (can be tuned)
constexpr double ALPHA = 0.5;              // base slippage in bps
constexpr double BETA_QUANTITY = 0.0003;   // per USD
constexpr double BETA_VOLATILITY = 15.0;   // per unit volatility

double SlippageModel::compute(const std::string& exchange,
                               const std::string& symbol,
                               const std::string& orderType,
                               double quantity,
                               double volatility,
                               double price,
                               const std::string& feeTier) {
    double quantity_usd = quantity * price;

    double slippage_bps = ALPHA + BETA_QUANTITY * quantity_usd + BETA_VOLATILITY * volatility;
    return (slippage_bps / 10000.0) * quantity_usd;  // convert bps to dollar impact
}
