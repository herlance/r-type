#pragma once
#include <netinet/in.h>
#include <cstdint>

class ClientSession {
public:
    ClientSession(uint8_t id, const sockaddr_in& addr);

    uint8_t getId() const;
    const sockaddr_in& getAddr() const;
    void updateLastSeen();

private:
    uint8_t _id;
    sockaddr_in _addr;
    bool _connected;
    uint64_t _lastSeen;
};
