/*
** EPITECH PROJECT, 2025
** G-CPP-500-COT-5-1-rtype-4
** File description:
** ReconnectManager.cpp
*/

#include "../../engine/include/ReconnectManager.hpp"

void ReconnectManager::saveState(const Player& p, uint32_t roomId)
{
    std::lock_guard<std::mutex> lock(_mtx);
    _states[p.id] = {
        roomId,
        p.x,
        p.y,
        p.active
    };
}

bool ReconnectManager::restorePlayer(uint32_t playerId, SavedPlayerState& out)
{
    std::lock_guard<std::mutex> lock(_mtx);
    auto it = _states.find(playerId);
    
    if (it == _states.end())
        return false;

    out = it->second;
    return true;
}