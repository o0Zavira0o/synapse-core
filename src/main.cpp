#include <iostream>
#include <vector>
#include "MemoryArena.hpp"

// A dummy struct to test allocation
struct AgentMessage {
    int id;
    double data[10];
};

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::cout << "[INFO] Synapse Core v0.1.0" << std::endl;

    try {
        // 1. Initialize Memory Arena (Let's grab 1 MB)
        Synapse::MemoryArena arena(1024 * 1024);

        // 2. Simulate High-Frequency Allocations
        std::cout << "[TEST] Allocating 5000 agent messages..." << std::endl;
        
        for (int i = 0; i < 5000; ++i) {
            // Instead of 'new', we ask arena for memory
            void* raw_mem = arena.allocate(sizeof(AgentMessage));
            
            // Placement New (Advanced C++): Construct object in that memory
            AgentMessage* msg = new(raw_mem) AgentMessage();
            msg->id = i;
        }

        std::cout << "[INFO] Used Memory: " << arena.get_used_memory() << " bytes" << std::endl;
        std::cout << "[INFO] Total Capacity: " << arena.get_total_size() << " bytes" << std::endl;

        // 3. Instant Wipe
        arena.reset();
        std::cout << "[INFO] Used Memory after reset: " << arena.get_used_memory() << " bytes" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}