#ifndef SYNAPSE_MESSAGE_BUS_HPP
#define SYNAPSE_MESSAGE_BUS_HPP

#include "Message.hpp"
#include <vector>
#include <mutex>
#include <queue>
#include <unordered_map>

namespace Synapse {

    class MessageBus {
    public:
        // Agents put their messages here
        void publish(const Message& msg);

        // Agents check whether they have new messages
        // This retrieves all messages for a specific receiver_id
        std::vector<Message> retrieve_messages(uint64_t receiver_id);

    private:
        std::mutex bus_mutex;
        
        // صندوق پستی هر ایجنت: ID -> List of Messages
        std::unordered_map<uint64_t, std::vector<Message>> mailboxes;
        
        // صندوق عمومی (Broadcast)
        std::vector<Message> broadcast_channel;
    };

} // namespace Synapse

#endif // SYNAPSE_MESSAGE_BUS_HPP