#include <iostream>
#include <chrono>
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"

// Simulate an AI Agent doing some work
void run_agent_task(int agent_id) {
    (void)agent_id;
    // Simulate heavy calculation
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    
    // Use a string to prevent garbled output in parallel (atomic print is better but keep it simple)
    // Note: In real production code, we use a logging queue.
    // std::cout here might look messy because of concurrency, which proves it works!
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;

    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cout << "[INFO] Synapse Core v0.1.0" << std::endl;

    try {
        // 1. Setup Memory
        Synapse::MemoryArena arena(1024 * 1024);

        // 2. Setup Thread Pool (Auto-detect cores)
        Synapse::ThreadPool pool;

        std::cout << "[TEST] Dispatching 100 agent tasks..." << std::endl;

        for (int i = 0; i < 100; ++i) {
            pool.enqueue([i] {
                // This code runs inside a worker thread
                run_agent_task(i);
                if (i % 10 == 0) {
                     std::cout << "Agent " << i << " processed on Thread ID: " 
                               << std::this_thread::get_id() << std::endl;
                }
            });
        }

        // Wait a bit to let tasks finish (since main exits immediately otherwise)
        std::this_thread::sleep_for(std::chrono::seconds(2));

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}