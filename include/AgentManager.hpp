#ifndef SYNAPSE_AGENT_MANAGER_HPP
#define SYNAPSE_AGENT_MANAGER_HPP

#include "Agent.hpp"
#include "ThreadPool.hpp"
#include "MemoryArena.hpp"
#include <vector>
#include <memory>
#include <unordered_map>
#include <MessageBus.hpp>
#include "OrderBook.hpp"

namespace Synapse {

    class AgentManager {
    public:
        // Receives references to the ThreadPool and MemoryArena, as it does not own them.
        AgentManager(ThreadPool& pool, MemoryArena& arena);

        // Registers a new agent into the system
        void register_agent(std::unique_ptr<Agent> agent);

        // Commands all agents to execure one cycle (a single tick)
        void run_cycle();

        // Getter for message bus
        MessageBus& get_message_bus() { return message_bus; }
        // Getter for OrderBook
        OrderBook& get_order_book() { return order_book; }

    private:
        ThreadPool& thread_pool;
        MemoryArena& memory_arena;
        MessageBus message_bus;
        OrderBook order_book;
        
        // List of all active agents within the system
        std::vector<std::unique_ptr<Agent>> agents;
    };

} // namespace Synapse

#endif // SYNAPSE_AGENT_MANAGER_HPP