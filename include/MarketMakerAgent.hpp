#ifndef SYNAPSE_MARKET_MAKER_AGENT_HPP
#define SYNAPSE_MARKET_MAKER_AGENT_HPP

#include "Agent.hpp"
#include "OrderBook.hpp"
#include "WalManager.hpp"
#include <random>
#include <iostream>
#include <thread>

namespace Synapse {

    class MarketMakerAgent : public Agent {
    public:
        // We require the WAL manager because every operation must be persisted
        MarketMakerAgent(uint64_t id, std::string name, MessageBus* bus, OrderBook* book, WalManager* wal)
            : Agent(id, name, bus, book), wal_manager(wal) {
            
            // Random number generator setup
            std::random_device rd;
            gen = std::mt19937(rd());
            dist = std::uniform_real_distribution<>(0.0, 1.0);
            current_price = 90000.0; // Initial Bitcoin price point
        }

        void update() override {
            // Price movement simulation (Random Walk)
            // Price shifts either up or down by a maximum of $50
            double move = (dist(gen) - 0.5) * 100.0; 
            current_price += move;
            
            // Preventive check to ensure price doesn't drop below a floor value
            if (current_price < 1000.0) current_price = 1000.0;

            // 1. Place a Buy Order (slightly below the current market price)
            double bid_price = current_price - (dist(gen) * 50.0);
            Order buy_order;
            buy_order.id = std::chrono::system_clock::now().time_since_epoch().count();
            buy_order.agent_id = id;
            buy_order.symbol = "BTC/USD";
            buy_order.type = OrderType::BUY;
            buy_order.price = bid_price;
            buy_order.quantity = (dist(gen) * 2.0) + 0.1; // مقدار رندوم بین 0.1 تا 2.1

            // Persist to disk and update memory
            wal_manager->append_order(buy_order);
            order_book->add_order(buy_order);

            // 2. Place a Sell Order (slightly above the current market price)
            double ask_price = current_price + (dist(gen) * 50.0);
            Order sell_order;
            sell_order.id = buy_order.id + 1; // آیدی متفاوت
            sell_order.agent_id = id;
            sell_order.symbol = "BTC/USD";
            sell_order.type = OrderType::SELL;
            sell_order.price = ask_price;
            sell_order.quantity = (dist(gen) * 2.0) + 0.1;

            wal_manager->append_order(sell_order);
            order_book->add_order(sell_order);

            // Logging disabled to prevent console clutter; uncomment for debugging
            // std::cout << "[MM] Market Maker moved price to " << current_price << std::endl;
            
            // Short delay to mitigate excessive CPU utilization (currently 500ms)
            // std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

    private:
        WalManager* wal_manager;
        double current_price;
        std::mt19937 gen;
        std::uniform_real_distribution<> dist;
    };

} // namespace Synapse

#endif // SYNAPSE_MARKET_MAKER_AGENT_HPP