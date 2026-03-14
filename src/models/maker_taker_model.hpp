#pragma once
#include <string>

class MakerTakerModel {
public:
    static double predictProbability(
        const std::string& exchange,
        const std::string& symbol,
        const std::string& orderType,
        double quantity,
        double spread,
        double volatility
    );
};
