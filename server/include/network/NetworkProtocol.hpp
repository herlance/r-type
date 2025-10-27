#pragma once

#include <SFML/Network.hpp>
#include <cstdint>

namespace rtype::network {

// Types de messages réseau
enum class MessageType : uint8_t {
    // Messages Hub
    CONNECT_REQUEST,    // Client -> Hub
    CONNECT_RESPONSE,   // Hub -> Client
    DISCONNECT,         // Client -> Hub
    
    // Messages Matchmaking
    JOIN_QUEUE,        // Client -> Hub
    MATCH_FOUND,       // Hub -> Client
    GAME_READY,        // Hub -> Client
    
    // Messages In-Game
    GAME_START,        // Room -> Clients
    GAME_UPDATE,       // Room <-> Clients
    PLAYER_ACTION,     // Client -> Room
    GAME_END          // Room -> Clients
};

// Structure de base pour tous les paquets
struct PacketHeader {
    MessageType type;
    uint32_t playerId;
    uint32_t roomId;
};

} // namespace rtype::network