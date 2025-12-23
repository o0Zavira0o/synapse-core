#include "MessageBus.hpp"

namespace Synapse {

    void MessageBus::publish(const Message& msg) {
        std::lock_guard<std::mutex> lock(bus_mutex);

        if (msg.receiver_id == 0) {
            // Broadcast: This is heavy in real systems, simplistic here
            broadcast_channel.push_back(msg);
        } else {
            // Direct Message
            mailboxes[msg.receiver_id].push_back(msg);
        }
    }

    std::vector<Message> MessageBus::retrieve_messages(uint64_t receiver_id) {
        std::lock_guard<std::mutex> lock(bus_mutex);
        
        std::vector<Message> inbox;

        // 1. Collect broadcasts (Copying is necessary here)
        // Note: In production, we use shared_ptr to avoid copying data
        inbox.insert(inbox.end(), broadcast_channel.begin(), broadcast_channel.end());

        // 2. Collect direct messages
        if (mailboxes.find(receiver_id) != mailboxes.end()) {
            auto& direct_msgs = mailboxes[receiver_id];
            inbox.insert(inbox.end(), direct_msgs.begin(), direct_msgs.end());
            
            // Clear mailbox after delivery
            direct_msgs.clear();
        }

        return inbox;
    }

} // namespace Synapse