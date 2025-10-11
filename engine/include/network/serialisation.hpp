/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** serialisation.hpp
*/


#include <cstdint>
#include <vector>
#include <string>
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

struct SnapshotMsg {
    uint8_t entityCount;
    std::vector<NetEntity> entities;
    int id;         // Unique entity identifier
    int type;       // Entity type: 0=player, 1=enemy, 2=bullet, 3=bonus
    float x, y;     // Entity position
    int health;     // Current health/max health
    int spriteId;   // Sprite/asset identifier for rendering
    bool visible;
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
