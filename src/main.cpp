#include <iostream>
#include <chrono>
#include <sstream>
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"
#include "AgentManager.hpp"
#include "OrderBook.hpp"
#include "TcpServer.hpp"
#include "WalManager.hpp"
#include "JsonUtils.hpp" // Added for JSON serialization
#include "MarketMakerAgent.hpp"

// Handles trading commands (logic remains the same as previous versions)
std::string handle_trade_command(const std::string& cmd, Synapse::OrderBook& book, Synapse::WalManager& wal) {
    std::stringstream ss(cmd);
    std::string type_str;
    double price;

    ss >> type_str >> price;

    if (type_str != "BUY" && type_str != "SELL") {
        return "ERROR: Unknown Command";
    }

    Synapse::Order order;
    order.id = std::chrono::system_clock::now().time_since_epoch().count();
    order.agent_id = 9999; // External User
    order.symbol = "BTC/USD";
    order.quantity = 1.0;
    order.price = price;
    order.type = (type_str == "BUY") ? Synapse::OrderType::BUY : Synapse::OrderType::SELL;

    wal.append_order(order);
    book.add_order(order);
    
    return "OK: Order Placed";
}

// Constructs standard HTTP response headers and body
std::string make_http_response(const std::string& json_body) {
    std::stringstream ss;
    ss << "HTTP/1.1 200 OK\r\n";
    ss << "Content-Type: application/json\r\n";
    ss << "Access-Control-Allow-Origin: *\r\n"; // // CORS: Allow all origins for cross-platform access
    ss << "Content-Length: " << json_body.size() << "\r\n";
    ss << "Connection: close\r\n";
    ss << "\r\n"; // End of HTTP headers
    ss << json_body;
    return ss.str();
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::ios_base::sync_with_stdio(false);

    std::cout << "[INFO] Synapse Core v0.7.0 - HTTP API" << std::endl;

    try {
        Synapse::MemoryArena arena(10 * 1024 * 1024);
        Synapse::ThreadPool pool;
        Synapse::AgentManager manager(pool, arena);
        auto& order_book = manager.get_order_book();
        Synapse::WalManager wal("synapse.wal");

        // Load History
        auto history = wal.load_orders();
        for (const auto& o : history) order_book.add_order(o);

        // --- MARKET MAKER BOT ---
        std::cout << "[INIT] Launching Market Maker Bot..." << std::endl;
        auto mm_bot = std::make_unique<Synapse::MarketMakerAgent>(
            777,             // Unique ID assigned to the bot
            "Whale-Bot",     // Agent name
            &manager.get_message_bus(), 
            &order_book, 
            &wal
        );
        manager.register_agent(std::move(mm_bot));
        
        // Dispatching the bot to the thread pool to initiate execution.
        // Since the update() method is not self-looping, the system must 
        // ensure agents are invoked continuously.
        // *Strategy Shift*: Delegate agent management to the AgentManager.
        // Spawning a dedicated thread to constantly trigger 'run_cycle'.
        
        std::thread game_loop([&manager, &pool]() {
            while (true) {
                // Future check: ensure the pool has not been shut down.
                // For the current implementation, we assume a continuous run state.
                manager.run_cycle(); 
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
        });
        game_loop.detach(); // This thread will run indefinitely in the background
        // ------------------------


        // --- The New Handler ---
        auto request_handler = [&](const std::string& msg) -> std::string {
            if (msg.empty()) return "";

            // 1. Check if it's HTTP GET
            if (msg.rfind("GET /book", 0) == 0) { // Starts with "GET /book"
                std::string json = Synapse::JsonUtils::to_json(order_book.get_bids(), order_book.get_asks());
                return make_http_response(json);
            }

            // 2. Otherwise, treat as Telnet Command (BUY/SELL)
            try {
                return handle_trade_command(msg, order_book, wal);
            } catch (...) {
                return "ERROR: Invalid Format";
            }
        };
        // -----------------------

        Synapse::TcpServer server(8080, request_handler);
        server.start();

        std::cout << "[RUN] API available at http://localhost:8080/book" << std::endl;
        std::cout << "[RUN] Telnet trading still active." << std::endl;

        while (true) std::this_thread::sleep_for(std::chrono::seconds(1));

    } catch (const std::exception& e) {
        std::cerr << "[CRITICAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}