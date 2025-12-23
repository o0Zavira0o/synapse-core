#include "AgentManager.hpp"
#include <iostream>

namespace Synapse {

    AgentManager::AgentManager(ThreadPool& pool, MemoryArena& arena)
        : thread_pool(pool), memory_arena(arena) {
        std::cout << "[MGR] Agent Manager Initialized." << std::endl;
    }

    void AgentManager::register_agent(std::unique_ptr<Agent> agent) {
        std::cout << "[MGR] Registered Agent: " << agent->get_name() 
                  << " (ID: " << agent->get_id() << ")" << std::endl;
        agents.push_back(std::move(agent));
    }

    void AgentManager::run_cycle() {
        // Enqueue a task for each agent into the ThreadPool
        for (auto& agent : agents) {
            // Technical note: We pass a raw pointer to the Threadpool
            // since we guarantee the AgentManager (and thus the agents)
            // will remain in scope throughout the execution.
            Agent* raw_ptr = agent.get();
            
            thread_pool.enqueue([raw_ptr] {
                try {
                    raw_ptr->update();
                } catch (const std::exception& e) {
                    std::cerr << "[ERR] Agent " << raw_ptr->get_id() 
                              << " crashed: " << e.what() << std::endl;
                }
            });
        }
    }

} // namespace Synapse