#pragma once
#include <map>
#include <cstdint>
#include "clientsession.hpp"

class ClientManager {
public:
    uint8_t addClient(const sockaddr_in& addr);
    void removeClient(uint8_t id);
    ClientSession* findByAddr(const sockaddr_in& addr);

private:
    std::map<uint8_t, ClientSession> _clients;
};
