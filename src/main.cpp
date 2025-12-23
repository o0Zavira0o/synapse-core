#include <iostream>
#include <chrono>
#include <sstream>
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"
#include "AgentManager.hpp"
#include "OrderBook.hpp"
#include "TcpServer.hpp"
#include "WalManager.hpp" 

void handle_client_command(const std::string& cmd, Synapse::OrderBook& book, Synapse::WalManager& wal, uint64_t agent_id) {
    std::stringstream ss(cmd);
    std::string type_str;
    double price;

    ss >> type_str >> price;

    Synapse::Order order;
    order.id = std::chrono::system_clock::now().time_since_epoch().count(); // Simple Unique ID
    order.agent_id = agent_id;
    order.symbol = "BTC/USD";
    order.quantity = 1.0;

    if (type_str == "BUY") {
        order.type = Synapse::OrderType::BUY;
    } else if (type_str == "SELL") {
        order.type = Synapse::OrderType::SELL;
    } else {
        throw std::runtime_error("Unknown command");
    }

    // Assign the order price
    order.price = price;

    // 1. Write to disk first for Persistence (WAL)
    wal.append_order(order);

    // 2. Load into memory (OrderBook)
    book.add_order(order);
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::ios_base::sync_with_stdio(false);

    std::cout << "[INFO] Synapse Core v0.6.0 - Persistent" << std::endl;

    try {
        Synapse::MemoryArena arena(10 * 1024 * 1024);
        Synapse::ThreadPool pool;
        Synapse::AgentManager manager(pool, arena);
        auto& order_book = manager.get_order_book();

        // Initialize the Write-Ahead Logging (WAL) system
        Synapse::WalManager wal("synapse.wal");

        // --- RECOVERY MODE ---
        // Restore orders from the previous session
        std::vector<Synapse::Order> history = wal.load_orders();
        for (const auto& old_order : history) {
            order_book.add_order(old_order);
        }
        // ---------------------

        auto packet_handler = [&](const std::string& msg) -> std::string {
            if (msg.empty()) return "EMPTY";
            uint64_t external_id = 9999; 
            
            try {
                // Pass the WAL manager to the handler for persistence
                handle_client_command(msg, order_book, wal, external_id);
                return "OK: Order Persisted & Queued";
            } catch (...) {
                return "ERROR: Invalid Format";
            }
        };

        Synapse::TcpServer server(8080, packet_handler);
        server.start();

        std::cout << "[RUN] System Ready. WAL enabled." << std::endl;

        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

    } catch (const std::exception& e) {
        std::cerr << "[CRITICAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}