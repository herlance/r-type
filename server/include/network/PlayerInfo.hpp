#pragma once

#include <SFML/Network.hpp>
#include <string>

namespace rtype::network {

class PlayerInfo {
public:
    PlayerInfo(uint32_t id, const sf::IpAddress& addr, unsigned short p)
        : playerId(id), address(addr), port(p), roomId(-1), isConnected(true) {}

    uint32_t playerId;
    sf::IpAddress address;
    unsigned short port;
    std::string name;
    int roomId;
    bool isConnected;
    std::chrono::steady_clock::time_point lastHeartbeat;
};

} // namespace rtype::network