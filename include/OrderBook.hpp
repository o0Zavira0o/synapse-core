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

    private:
        std::vector<Order> buy_orders;
        std::vector<Order> sell_orders;
        std::mutex book_mutex; // باید ترد-سیف باشه
    };

} // namespace Synapse

#endif // SYNAPSE_ORDER_BOOK_HPP