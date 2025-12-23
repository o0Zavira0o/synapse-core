#include <iostream>
#include <chrono>
#include <sstream> // For parsing string
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"
#include "AgentManager.hpp"
#include "OrderBook.hpp"
#include "TcpServer.hpp" 

// A simple parser for text based commands
// Format: "BUY 90000" or "SELL 90500"
void handle_client_command(const std::string& cmd, Synapse::OrderBook& book, uint64_t agent_id) {
    std::stringstream ss(cmd);
    std::string type_str;
    double price;

    ss >> type_str >> price;

    if (type_str == "BUY") {
        book.add_order({agent_id, agent_id, "BTC/USD", Synapse::OrderType::BUY, price, 1.0});
    } else if (type_str == "SELL") {
        book.add_order({agent_id, agent_id, "BTC/USD", Synapse::OrderType::SELL, price, 1.0});
    }
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::ios_base::sync_with_stdio(false);

    std::cout << "[INFO] Synapse Core v0.5.0 - Networked" << std::endl;

    try {
        Synapse::MemoryArena arena(10 * 1024 * 1024);
        Synapse::ThreadPool pool;
        Synapse::AgentManager manager(pool, arena);
        auto& order_book = manager.get_order_book();

        // Define server behavior upon receiving a message
        auto packet_handler = [&](const std::string& msg) -> std::string {
            if (msg.empty()) return "EMPTY";
            
            // Assign a dummy ID to the external client for now
            uint64_t external_id = 9999; 
            
            try {
                handle_client_command(msg, order_book, external_id);
                return "OK: Order Received";
            } catch (...) {
                return "ERROR: Invalid Format";
            }
        };

        // Initialize and start the server on port 8080
        Synapse::TcpServer server(8080, packet_handler);
        server.start();

        std::cout << "[RUN] Synapse is online. Use 'telnet localhost 8080' to trade." << std::endl;

        // Loop forever until Ctrl+C
        while (true) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }

    } catch (const std::exception& e) {
        std::cerr << "[CRITICAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}