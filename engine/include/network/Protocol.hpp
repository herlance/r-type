#pragma once
#ifndef PROTOCOL_HPP
#define PROTOCOL_HPP
#include <map>
#include <string>
#include <iostream>
#include <unordered_map>
#include <stdexcept>

// Cross-platform socket includes
#ifdef _WIN32
    // Ensure a recent Windows SDK feature set for socket APIs
    #ifndef _WIN32_WINNT
    #  define _WIN32_WINNT 0x0601
    #endif
    #include <winsock2.h>
    // Needed for multicast source filter types (e.g., IP_MSFILTER/PIP_MSFILTER)
    #include <mstcpip.h>
    // Important: include mstcpip.h BEFORE ws2tcpip.h so inline helpers see PIP_MSFILTER
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#endif

enum class MessageType : uint8_t {
    HELLO = 0x01,
    HELLO_ACK = 0x02,
    INPUT = 0x03,
    SNAPSHOT = 0x04,
    DISCONNECT = 0x05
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

#endif