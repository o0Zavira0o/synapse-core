#include <iostream>
#include <chrono>
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"
#include "AgentManager.hpp"
#include "MessageBus.hpp"
#include "OrderBook.hpp"

// Trader Agent Implementation
class TraderAgent : public Synapse::Agent {
public:
    TraderAgent(uint64_t id, std::string name, Synapse::MessageBus* bus, Synapse::OrderBook* book) 
        : Synapse::Agent(id, name, bus, book) {}

    void update() override {
        // Simulate random processing latency
        // std::this_thread::sleep_for(std::chrono::milliseconds(id % 10));

        if (id % 2 == 0) {
            // Buyer Logic (Price centered around 90,000)
            // Higher ID results in a higher bid price for simulation variety
            double price = 90000.0 + (id * 10); 
            Synapse::Order order = {id, id, "BTC/USD", Synapse::OrderType::BUY, price, 1.0};
            if (order_book) order_book->add_order(order);
        } else {
            // Seller Logic (Price centered around 90,000)
            double price = 90000.0 + ((id-1) * 10); 
            Synapse::Order order = {id, id, "BTC/USD", Synapse::OrderType::SELL, price, 1.0};
            if (order_book) order_book->add_order(order);
        }
    }
};

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::ios_base::sync_with_stdio(false);

    std::cout << "[INFO] Synapse Core v0.4.0 - Matching Engine" << std::endl;

    try {
        Synapse::MemoryArena arena(10 * 1024 * 1024);
        Synapse::ThreadPool pool;
        Synapse::AgentManager manager(pool, arena);
        
        auto* bus = &manager.get_message_bus();
        auto* book = &manager.get_order_book();

        std::cout << "[INIT] Spawning traders..." << std::endl;
        // Spawning 50 traders to generate sufficient market liquidity/activity
        for (int i = 0; i < 50; ++i) { 
            auto agent = std::make_unique<TraderAgent>(i, "Trader-" + std::to_string(i), bus, book);
            manager.register_agent(std::move(agent));
        }

        std::cout << "[RUN] Market Open!" << std::endl;

        // A single cycle is sufficient as agents will place orders and match simultaneously
        manager.run_cycle();
        
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::cout << "[SHUTDOWN] Stopping Market..." << std::endl;
        pool.shutdown();

    } catch (const std::exception& e) {
        std::cerr << "[CRITICAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}