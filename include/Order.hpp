#ifndef SYNAPSE_ORDER_HPP
#define SYNAPSE_ORDER_HPP

#include <cstdint>
#include <string>

namespace Synapse {

    enum class OrderType { BUY, SELL };

    struct Order {
        uint64_t id;          // Unique identifier for the order
        uint64_t agent_id;    // Id of the agent that placed the order
        std::string symbol;   // Target asset (e.g. BTC/USD)
        OrderType type;       // Buy or Sell operation
        double price;         // Order Price
        double quantity;      // Order quantity/volume
        
        // Flag for easier debugging of fulfillment status
        bool is_filled = false; 
    };

} // namespace Synapse

#endif // SYNAPSE_ORDER_HPP