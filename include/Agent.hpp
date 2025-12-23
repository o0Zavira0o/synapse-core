#ifndef SYNAPSE_AGENT_HPP
#define SYNAPSE_AGENT_HPP

#include <string>
#include <cstdint>
#include <vector>
#include "MessageBus.hpp"
#include "OrderBook.hpp" 

namespace Synapse {

    class Agent {
    public:
        // Constructor updated to take MessageBus
        Agent(uint64_t id, std::string name, MessageBus* bus, OrderBook* book) 
            : id(id), name(std::move(name)), msg_bus(bus), order_book(book) {}
        
        virtual ~Agent() = default;
        virtual void update() = 0;

        uint64_t get_id() const { return id; }
        const std::string& get_name() const { return name; }

    protected:
        uint64_t id;
        std::string name;
        MessageBus* msg_bus; // Provide access to messaging system
        OrderBook* order_book; // Provide access to order book

        // Helper to send messages easily
        void send_message(uint64_t target_id, const std::string& topic, const Payload& data) {
            if (msg_bus) {
                msg_bus->publish({id, target_id, topic, data, 0});
            }
        }

        // Helper to read inbox
        std::vector<Message> read_messages() {
            if (msg_bus) {
                return msg_bus->retrieve_messages(id);
            }
            return {};
        }
    };

} // namespace Synapse

#endif // SYNAPSE_AGENT_HPP