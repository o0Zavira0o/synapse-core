#include <iostream>
#include <chrono>
#include "MemoryArena.hpp"
#include "ThreadPool.hpp"
#include "AgentManager.hpp"
#include "MessageBus.hpp"

// Smart agent that contact other agents
class SmartAgent : public Synapse::Agent {
public:
    SmartAgent(uint64_t id, std::string name, Synapse::MessageBus* bus) 
        : Synapse::Agent(id, name, bus) {}

    void update() override {
        // 1. Leader Logic (Agent 0 sends commands)
        if (id == 0) {
            // Broadcast a signal to everyone
            send_message(0, "MARKET_SIGNAL", "BUY_BITCOIN");
        } 
        
        // 2. Follower Logic (Everyone reads mail)
        auto inbox = read_messages();
        for (const auto& msg : inbox) {
            // Check if payload is string
            if (std::holds_alternative<std::string>(msg.data)) {
                std::string cmd = std::get<std::string>(msg.data);
                if (cmd == "BUY_BITCOIN") {
                    // Avoid console spam, print only for Agent 1 and 2
                    if (id < 3 && id != 0) {
                        std::cout << "[MSG] Agent " << id << " received order from " 
                                  << msg.sender_id << ": " << cmd << std::endl;
                    }
                }
            }
        }
    }
};

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    std::ios_base::sync_with_stdio(false);

    std::cout << "[INFO] Synapse Core v0.3.0 - Messaging System" << std::endl;

    try {
        Synapse::MemoryArena arena(10 * 1024 * 1024);
        Synapse::ThreadPool pool;
        Synapse::AgentManager manager(pool, arena);

        // Get bus reference
        Synapse::MessageBus* bus = &manager.get_message_bus();

        std::cout << "[INIT] Spawning agents..." << std::endl;
        for (int i = 0; i < 100; ++i) { // 100 agents is enough for msg test
            auto agent = std::make_unique<SmartAgent>(i, "Bot-" + std::to_string(i), bus);
            manager.register_agent(std::move(agent));
        }

        std::cout << "[RUN] Simulation start." << std::endl;

        for (int cycle = 0; cycle < 5; ++cycle) {
            manager.run_cycle();
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }

        // --- FIX SEGMENTATION FAULT ---
        std::cout << "[SHUTDOWN] Stopping ThreadPool..." << std::endl;
        pool.shutdown();
        // ------------------------------

    } catch (const std::exception& e) {
        std::cerr << "[CRITICAL] " << e.what() << std::endl;
        return 1;
    }

    return 0;
}