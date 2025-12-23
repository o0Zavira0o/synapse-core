#include "WalManager.hpp"
#include <iostream>
#include <stdexcept>

namespace Synapse {

    WalManager::WalManager(const std::string& filename) : filename(filename) {
        // Read as binary, open the file
        file_stream.open(filename, std::ios::in | std::ios::out | std::ios::app | std::ios::binary);
        
        if (!file_stream.is_open()) {
            // If file doesn't exist, create one.
            file_stream.clear();
            file_stream.open(filename, std::ios::out | std::ios::binary);
            file_stream.close();
            // Open again.
            file_stream.open(filename, std::ios::in | std::ios::out | std::ios::app | std::ios::binary);
        }

        if (!file_stream.is_open()) {
            throw std::runtime_error("CRITICAL: Could not open WAL file: " + filename);
        }
        
        std::cout << "[WAL] Write-Ahead Log initialized: " << filename << std::endl;
    }

    WalManager::~WalManager() {
        if (file_stream.is_open()) {
            file_stream.close();
        }
    }

    void WalManager::append_order(const Order& order) {
        if (!file_stream.is_open()) return;

        // 1. Write simple types directly
        file_stream.write(reinterpret_cast<const char*>(&order.id), sizeof(order.id));
        file_stream.write(reinterpret_cast<const char*>(&order.agent_id), sizeof(order.agent_id));
        file_stream.write(reinterpret_cast<const char*>(&order.type), sizeof(order.type));
        file_stream.write(reinterpret_cast<const char*>(&order.price), sizeof(order.price));
        file_stream.write(reinterpret_cast<const char*>(&order.quantity), sizeof(order.quantity));
        file_stream.write(reinterpret_cast<const char*>(&order.is_filled), sizeof(order.is_filled));

        // 2. Handle std::string (Symbol)
        // First write the length of the string
        size_t symbol_len = order.symbol.size();
        file_stream.write(reinterpret_cast<const char*>(&symbol_len), sizeof(symbol_len));
        // Then write the characters
        file_stream.write(order.symbol.data(), symbol_len);

        // Force write to disk immediately (Safety over speed here, can be relaxed later)
        file_stream.flush();
    }

    std::vector<Order> WalManager::load_orders() {
        std::vector<Order> orders;
        
        // Move file cursor to beginning
        file_stream.seekg(0, std::ios::beg);

        while (file_stream.peek() != EOF) {
            Order order;
            
            // 1. Read simple types
            file_stream.read(reinterpret_cast<char*>(&order.id), sizeof(order.id));
            file_stream.read(reinterpret_cast<char*>(&order.agent_id), sizeof(order.agent_id));
            file_stream.read(reinterpret_cast<char*>(&order.type), sizeof(order.type));
            file_stream.read(reinterpret_cast<char*>(&order.price), sizeof(order.price));
            file_stream.read(reinterpret_cast<char*>(&order.quantity), sizeof(order.quantity));
            file_stream.read(reinterpret_cast<char*>(&order.is_filled), sizeof(order.is_filled));

            // 2. Read std::string
            size_t symbol_len;
            file_stream.read(reinterpret_cast<char*>(&symbol_len), sizeof(symbol_len));
            
            if (symbol_len > 0) {
                char* buffer = new char[symbol_len];
                file_stream.read(buffer, symbol_len);
                order.symbol = std::string(buffer, symbol_len);
                delete[] buffer;
            }

            if (file_stream.gcount() > 0) {
                orders.push_back(order);
            }
        }

        // Clear EOF flag so we can write again
        file_stream.clear();
        // Move cursor back to end for appending new orders
        file_stream.seekp(0, std::ios::end);

        std::cout << "[WAL] Replayed " << orders.size() << " orders from disk." << std::endl;
        return orders;
    }

} // namespace Synapse