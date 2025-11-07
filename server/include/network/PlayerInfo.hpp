// ...existing code...
#pragma once

#include <SFML/Network.hpp>
#include <string>
#include <cstdint>
#include <chrono>

namespace rtype::network {

class PlayerInfo {
public:
    PlayerInfo() :
        playerId(0),
        address(sf::IpAddress::None),
        port(0),
        name(),
        roomId(-1),
        isConnected(false),
        lastHeartbeat(std::chrono::steady_clock::now())
    {}

    PlayerInfo(uint32_t id, const sf::IpAddress& addr, unsigned short p)
        : playerId(id), address(addr), port(p), name(), roomId(-1),
          isConnected(true), lastHeartbeat(std::chrono::steady_clock::now()) {}

    uint32_t playerId;
    sf::IpAddress address;
    unsigned short port;
    std::string name;
    int roomId;
    bool isConnected;
    std::chrono::steady_clock::time_point lastHeartbeat;
};

}