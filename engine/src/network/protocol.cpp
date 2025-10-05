#include "../../include/network/Protocol.hpp"
#include <stdexcept>
#include <vector>

Protocol::Protocol() {
    _messages[MessageType::HELLO] = {"HELLO", 17};
    _messages[MessageType::HELLO_ACK] = {"HELLO_ACK", 2};
    _messages[MessageType::INPUT] = {"INPUT", 4};
    _messages[MessageType::SNAPSHOT] = {"SNAPSHOT", 0};
    _messages[MessageType::DISCONNECT] = {"DISCONNECT", 1};
}

const MessageSpec& Protocol::getSpec(MessageType type) const
{
    auto it = _messages.find(type);
    if (it == _messages.end())
        throw std::runtime_error("Type de message inconnu");
    return it->second;
}
