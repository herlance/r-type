/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** ReconnectManager.cpp
*/

// ...existing code...
#include "../../include/network/ReconnectManager.hpp"
#include <iostream>

namespace rtype::network {

bool tryReconnect(std::unordered_map<uint32_t, PlayerInfo> &players,
                  uint32_t playerId,
                  const sf::IpAddress &addr,
                  unsigned short port)
{
    auto it = players.find(playerId);
    if (it == players.end())
        return false;

    // si déjà connecté, on peut remplacer l'address/port (ou décider de kicker l'ancien)
    it->second.address = addr;
    it->second.port = port;
    it->second.isConnected = true;
    it->second.lastHeartbeat = std::chrono::steady_clock::now();

    std::cout << "[Reconnect] Player " << playerId << " reconnected from "
              << addr << ":" << port << std::endl;
    return true;
}

}