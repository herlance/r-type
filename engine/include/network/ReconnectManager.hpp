// ...existing code...
#pragma once

#include <cstdint>
#include <unordered_map>
#include <SFML/Network.hpp>
#include "../../server/include/network/PlayerInfo.hpp"

namespace rtype::network {

/**
 * Try to re-associate an existing playerId with a new addr/port.
 * Returns true if the playerId existed and was reconnected.
 */
bool tryReconnect(std::unordered_map<uint32_t, PlayerInfo> &players,
                  uint32_t playerId,
                  const sf::IpAddress &addr,
                  unsigned short port);

}