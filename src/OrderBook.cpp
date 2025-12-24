#include "OrderBook.hpp"

namespace Synapse {

    void OrderBook::add_order(Order order) {
        std::lock_guard<std::mutex> lock(book_mutex);
        
        if (order.type == OrderType::BUY) {
            buy_orders.push_back(order);
            // Sort buyers in descending order (higher price = higher priority)
            std::sort(buy_orders.begin(), buy_orders.end(), [](const Order& a, const Order& b) {
                return a.price > b.price;
            });
        } else {
            sell_orders.push_back(order);
            // Sort sellers in ascending order (lower price = higher priority)
            std::sort(sell_orders.begin(), sell_orders.end(), [](const Order& a, const Order& b) {
                return a.price < b.price;
            });
        }
        
        // Trigger the matching engine whenever a new order is added
        match_orders();
    }

    void OrderBook::match_orders() {
        // Note: Mutex management is critical here. Since this is called from add_order (which holds the lock),
        // we assume the lock is already acquired. In production, care must be taken to avoid Deadlocks.
        // As a private method called from a safe context, this implementation is functional for now.

        while (!buy_orders.empty() && !sell_orders.empty()) {
            Order& bid = buy_orders.front(); // Best buyer (Highest Bid)
            Order& ask = sell_orders.front(); // Best seller (Lowest Ask)

            // If bid price >= ask price, a trade is executed
            if (bid.price >= ask.price) {
                double trade_qty = std::min(bid.quantity, ask.quantity);
                double trade_price = ask.price; // Execution price usually follows the Maker's price

                // std::cout << "[TRADE] MATCHED! " << trade_qty << " BTC @ $" << trade_price 
                //          << " (Buyer: " << bid.agent_id << ", Seller: " << ask.agent_id << ")" << std::endl;

                // Update remaining quantities
                bid.quantity -= trade_qty;
                ask.quantity -= trade_qty;

                // Remove orders that have been fully filled
                if (bid.quantity <= 0) buy_orders.erase(buy_orders.begin());
                if (ask.quantity <= 0) sell_orders.erase(sell_orders.begin());
            } else {
                // Price spread exists; no further matches possible in this cycle
                break;
            }
        }
    }

} // namespace Synapse