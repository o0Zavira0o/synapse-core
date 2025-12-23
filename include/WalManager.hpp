/**
 * @file WalManager.hpp
 * @brief Write-Ahead Logging system for crash recovery.
 */

#ifndef SYNAPSE_WAL_MANAGER_HPP
#define SYNAPSE_WAL_MANAGER_HPP

#include "Order.hpp"
#include <string>
#include <fstream>
#include <vector>

namespace Synapse {

    class WalManager {
    public:
        // Opens the log file (creates it if it does not exist)
        explicit WalManager(const std::string& filename);
        ~WalManager();

        // Appends the order to the end of the file (Sequential write)
        void append_order(const Order& order);

        // Reads all orders from the file (Used during system startup/recovery)
        std::vector<Order> load_orders();

    private:
        std::string filename;
        std::fstream file_stream;
    };

} // namespace Synapse

#endif // SYNAPSE_WAL_MANAGER_HPP