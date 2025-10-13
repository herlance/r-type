/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** serialisation.hpp
*/

#pragma once
#ifndef RTYPE_SERIALISATION_HPP
#define RTYPE_SERIALISATION_HPP

#include <cstdint>
#include <vector>
#include <string>
#include <unordered_map>
#include "Protocol.hpp"

struct HelloMsg {
    std::string playerName;
    uint8_t version;
};

struct InputMsg {
    uint8_t playerId;
    uint8_t shoot;
    int8_t dx;
    int8_t dy;
};

struct NetEntity {
    uint8_t entityId;
    int16_t x;
    int16_t y;
    uint8_t state;
};

struct EntitySnapshot {
    int id;         // Unique entity identifier
    int type;       // Entity type: 0=player, 1=enemy, 2=projectile, 3=bonus
    float x;
    float y;
    int health;
    int spriteId;
    bool visible;
};

struct SnapshotMsg {
    uint8_t entityCount {0};
    int gameState {0};  // 0=running, 1=game over, 2=victory
    std::vector<EntitySnapshot> entities;
    std::unordered_map<int, int> playerScores;
    std::unordered_map<int, int> playerLives;
};

class Serializer {
    private:
        Serializer() = default;
    public:
        static std::vector<uint8_t> serializeHello(const HelloMsg& msg);
        static HelloMsg deserializeHello(const std::vector<uint8_t>& buf);

        static std::vector<uint8_t> serializeInput(const InputMsg& msg);
        static InputMsg deserializeInput(const std::vector<uint8_t>& buf);

        static std::vector<uint8_t> serializeSnapshot(const SnapshotMsg& msg);
        static SnapshotMsg deserializeSnapshot(const std::vector<uint8_t>& buf);
};

#endif // RTYPE_SERIALISATION_HPP
