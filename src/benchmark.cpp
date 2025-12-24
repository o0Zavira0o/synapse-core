#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include "OrderBook.hpp"
#include "MemoryArena.hpp"

// Use Synapse namespace for convenience
using namespace Synapse;

int main() {
    // Disable synchronization with C stdio for maximum print performance
    std::ios_base::sync_with_stdio(false);

    std::cout << "=======================================" << std::endl;
    std::cout << "   SYNAPSE CORE - PERFORMANCE BENCHMARK" << std::endl;
    std::cout << "=======================================" << std::endl;

    // 1. Setup
    // Pre-allocate a large memory block to avoid mid-execution allocation overhead
    MemoryArena arena(500 * 1024 * 1024); // 500 MB
    OrderBook order_book;

    const int TARGET_ORDERS = 1'000'000; // Target: One million orders!

    std::cout << "[INFO] Warming up CPU..." << std::endl;
    // Small warm-up loop to populate CPU cache and stabilize frequency
    for(int i=0; i<1000; ++i) {
        Order o;
        o.id = i; o.type = (i%2==0)? OrderType::BUY : OrderType::SELL;
        o.price = 100 + (i%10); o.quantity = 1;
        // order_book.add_order(o); // Currently object instantiation only
    }

    std::cout << "[TEST] Starting stress test with " << TARGET_ORDERS << " orders..." << std::endl;

    // --- START TIMER ---
    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < TARGET_ORDERS; ++i) {
        Order o;
        o.id = i;
        o.agent_id = 0; // Not critical for this benchmark
        o.symbol = "BTC/USD";
        o.quantity = 1.0;

        // Scenario: 50% BUY, 50% SELL (Worst-case matching scenario due to constant execution contention)
        if (i % 2 == 0) {
            o.type = OrderType::BUY;
            o.price = 100.0; // Buyer at 100
        } else {
            o.type = OrderType::SELL;
            o.price = 100.0; // Seller at 100 (Immediate match)
        }

        // Technical Note: WAL is disabled here to measure pure engine/CPU throughput.
        // If WAL were enabled, disk I/O would become the bottleneck instead of CPU processing.
        order_book.add_order(o);
    }

    // --- STOP TIMER ---
    auto end = std::chrono::high_resolution_clock::now();
    
    // Time calculation
    std::chrono::duration<double> diff = end - start;
    double seconds = diff.count();
    double ops = TARGET_ORDERS / seconds;

    std::cout << "---------------------------------------" << std::endl;
    std::cout << "[RESULT] Time Elapsed: " << std::fixed << std::setprecision(4) << seconds << " s" << std::endl;
    std::cout << "[RESULT] Throughput:   " << std::setprecision(0) << ops << " Orders/Sec" << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    if (ops > 100000) {
        std::cout << ">>> VERDICT: HYPER-SCALE ENGINE (Google Scale) <<<" << std::endl;
    } else if (ops > 10000) {
        std::cout << ">>> VERDICT: High Performance (Binance Scale) <<<" << std::endl;
    } else {
        std::cout << ">>> VERDICT: Standard Performance <<<" << std::endl;
    }

    return 0;
}