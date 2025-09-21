#pragma once
#include <cstdint>
#include <map>
#include <string>

enum class MessageType : uint8_t {
    HELLO = 0x01,
    HELLO_ACK,
    INPUT,
    SNAPSHOT,
    DISCONNECT
};

struct MessageSpec {
    std::string name;
    uint16_t size;
};

class Protocol {
public:
    Protocol();
    const MessageSpec& getSpec(MessageType type) const;
    void printDoc() const;

private:
    std::map<MessageType, MessageSpec> _messages;
};
