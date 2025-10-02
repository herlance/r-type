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
