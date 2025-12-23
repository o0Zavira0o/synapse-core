/**
 * @file Message.hpp
 * @brief Defines the data structure for inter-agent communication.
 */

#ifndef SYNAPSE_MESSAGE_HPP
#define SYNAPSE_MESSAGE_HPP

#include <string>
#include <cstdint>
#include <variant> // C++17 feature for type-safe unions

namespace Synapse {

    // Types of data payload a message can carry
    // For now we usse simple int and string
    using Payload = std::variant<int, double, std::string>;

    struct Message {
        uint64_t sender_id;
        uint64_t receiver_id; // If 0, it's a BROADCAST (for everyone)
        std::string topic;    // e.g., "MARKET_DATA", "ORDER_SIGNAL"
        Payload data;
        uint64_t timestamp;
    };

} // namespace Synapse

#endif // SYNAPSE_MESSAGE_HPP