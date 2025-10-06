/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** serializer.cpp
*/

#include "../../include/network/serialisation.hpp"
#include <stdexcept>
#include <vector>

std::vector<uint8_t> Serializer::serializeHello(const HelloMsg& msg)
{
    std::vector<uint8_t> buffer;
    buffer.push_back(static_cast<uint8_t>(MessageType::HELLO));
    buffer.push_back(msg.version);
    buffer.insert(buffer.end(), msg.playerName.begin(), msg.playerName.end());
    buffer.push_back('\0');
    return buffer;
}

HelloMsg Serializer::deserializeHello(const std::vector<uint8_t>& buf)
{
    HelloMsg msg;
    if (buf.size() < 2) throw std::runtime_error("Buffer trop petit pour HelloMsg");

    msg.version = buf[1];
    msg.playerName = std::string(buf.begin() + 2, buf.end() - 1);
    return msg;
}

std::vector<uint8_t> Serializer::serializeInput(const InputMsg& msg)
{
    return {
        static_cast<uint8_t>(MessageType::INPUT),
        msg.playerId,
        msg.shoot,
        static_cast<uint8_t>(msg.dx),
        static_cast<uint8_t>(msg.dy)
    };
}

InputMsg Serializer::deserializeInput(const std::vector<uint8_t>& buf)
{
    if (buf.size() < 5) throw std::runtime_error("Buffer trop petit pour InputMsg");
    InputMsg msg;
    msg.playerId = buf[1];
    msg.shoot = buf[2];
    msg.dx = static_cast<int8_t>(buf[3]);
    msg.dy = static_cast<int8_t>(buf[4]);
    return msg;
}

std::vector<uint8_t> Serializer::serializeSnapshot(const SnapshotMsg& msg)
{
    std::vector<uint8_t> buffer;

    buffer.push_back(static_cast<uint8_t>(MessageType::SNAPSHOT));
    buffer.push_back(msg.entityCount);
    for (const auto& ent : msg.entities) {
        buffer.push_back(ent.entityId);
        buffer.push_back(ent.x & 0xFF);
        buffer.push_back((ent.x >> 8) & 0xFF);
        buffer.push_back(ent.y & 0xFF);
        buffer.push_back((ent.y >> 8) & 0xFF);
        buffer.push_back(ent.state);
    }
    return buffer;
}

SnapshotMsg Serializer::deserializeSnapshot(const std::vector<uint8_t>& buf)
{
    if (buf.size() < 2) throw std::runtime_error("Buffer trop petit pour Snapshot");
    SnapshotMsg msg;
    msg.entityCount = buf[1];

    size_t offset = 2;
    for (int i = 0; i < msg.entityCount; i++) {
        if (offset + 6 > buf.size()) break;
        NetEntity ent;
        ent.entityId = buf[offset++];
        ent.x = static_cast<int16_t>(buf[offset] | (buf[offset + 1] << 8)); offset += 2;
        ent.y = static_cast<int16_t>(buf[offset] | (buf[offset + 1] << 8)); offset += 2;
        ent.state = buf[offset++];
        msg.entities.push_back(ent);
    }
    return msg;
}

