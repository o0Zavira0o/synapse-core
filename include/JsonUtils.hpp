#ifndef SYNAPSE_JSON_UTILS_HPP
#define SYNAPSE_JSON_UTILS_HPP

#include "Order.hpp"
#include <string>
#include <vector>
#include <sstream>
#include <iomanip> // For accuracy

namespace Synapse {

    class JsonUtils {
    public:
        static std::string to_json(const std::vector<Order>& bids, const std::vector<Order>& asks) {
            std::stringstream ss;
            ss << "{";
            
            // Bids Array
            ss << "\"bids\":[";
            for (size_t i = 0; i < bids.size(); ++i) {
                ss << "{\"price\":" << std::fixed << std::setprecision(2) << bids[i].price 
                   << ",\"qty\":" << std::setprecision(4) << bids[i].quantity << "}";
                if (i < bids.size() - 1) ss << ",";
            }
            ss << "],";

            // Asks Array
            ss << "\"asks\":[";
            for (size_t i = 0; i < asks.size(); ++i) {
                ss << "{\"price\":" << std::fixed << std::setprecision(2) << asks[i].price 
                   << ",\"qty\":" << std::setprecision(4) << asks[i].quantity << "}";
                if (i < asks.size() - 1) ss << ",";
            }
            ss << "]";

            ss << "}";
            return ss.str();
        }
    };

} // namespace Synapse

#endif // SYNAPSE_JSON_UTILS_HPP