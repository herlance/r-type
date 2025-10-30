/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** Reconnection.hpp
*/

#ifndef SNAPSHOTPARSER_HPP
    #define SNAPSHOTPARSER_HPP
#include <vector>
#include <stdexcept>
#include <iostream>
#include <unordered_map>
#include <netinet/in.h>
#include <cstdint>
#include <mutex>

struct ReconnectRequest {
    uint8_t type;      // 0x03
    uint32_t playerId; // htonl(...)
};

struct ReconnectAck {
    uint8_t type;      // 0x04
    uint32_t playerId;
    uint32_t roomId;   // htonl(...)
    float posX;        // htonf
    float posY;        // htonf
};

struct PlayerState {
    uint32_t roomId;
    float posX;
    float posY;
    bool active;
};

class ReconnectManager {
public:
    void saveState(uint32_t playerId, const PlayerState& state);
    bool tryRestore(uint32_t playerId, PlayerState& outState);

private:
    std::unordered_map<uint32_t, PlayerState> _states;
    std::mutex _mtx;
};

#endif