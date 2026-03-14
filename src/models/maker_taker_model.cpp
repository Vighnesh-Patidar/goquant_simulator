#include "maker_taker_model.hpp"
#include <cmath>

double MakerTakerModel::predictProbability(
    const std::string& exchange,
    const std::string& symbol,
    const std::string& orderType,
    double quantity,
    double spread,
    double volatility
) {
    // Example logistic regression parameters
    double b0 = -1.0;
    double b1 = -5.0;  // spread
    double b2 = 2.0;   // volatility
    double b3 = -0.5;  // quantity

    double z = b0 + b1 * spread + b2 * volatility + b3 * quantity;
    double prob = 1.0 / (1.0 + std::exp(-z));
    return prob;  // Probability of being a taker
}
