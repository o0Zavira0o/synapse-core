#ifndef SYNAPSE_ORDER_BOOK_HPP
#define SYNAPSE_ORDER_BOOK_HPP

#include "Order.hpp"
#include <vector>
#include <mutex>
#include <algorithm>
#include <iostream>

namespace Synapse {

    class OrderBook {
    public:
        // Registers a new order into the book
        void add_order(Order order);

        // Execute the matching logic (Match Engine Logic)
        void match_orders();
        
        //Retrieves copies of the order lists for display/monitoring purposes
        std::vector<Order> get_bids() const { 
            // Technical Note: A lock should be acquired here in a production environment;
            // currently omitted for rapid prototyping/fast reading.
            return buy_orders; 
        }
        std::vector<Order> get_asks() const { 
            return sell_orders; 
        }

    private:
        std::vector<Order> buy_orders;
        std::vector<Order> sell_orders;
        std::mutex book_mutex; // Must be Trade-Safe
    };

} // namespace Synapse

#endif // SYNAPSE_ORDER_BOOK_HPP